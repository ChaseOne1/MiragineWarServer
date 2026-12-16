#include "SoldierAI.hh"
#include "game/System/Network.hh"
#include "game/System/Physics.hh"
#include "game/Component/SoldierAI.hh"
#include "game/Component/SoldierStats.hh"
#include "game/Component/TargetShape.hh"
#include "game/Component/PhysicsBody.hh"
#include "MWProtocol/Constants.hh"

using game::comp::SoldierStats;
using game::comp::TargetShape, game::comp::PhysicsBody;
using game::sys::SoldierAI;

cpShapeFilter SoldierAI::GetFilterForCamp(std::uint8_t camp)
{
    if (camp == CP_NO_GROUP) LOGE("the camp value cannot be 0");

    return cpShapeFilterNew(static_cast<cpGroup>(camp),
        CP_ALL_CATEGORIES, CP_ALL_CATEGORIES);
}

static cpBool CollisionBegin(cpArbiter* arb, cpSpace* space, void* data)
{
    cpShape *sensor = nullptr, *soldier = nullptr;
    cpArbiterGetShapes(arb, &sensor, &soldier);

    entt::registry& registry = *static_cast<entt::registry*>(data);

    entt::entity me = static_cast<entt::entity>(
        reinterpret_cast<std::uintptr_t>(cpShapeGetUserData(sensor)));
    entt::entity target = static_cast<entt::entity>(
        reinterpret_cast<std::uintptr_t>(cpShapeGetUserData(soldier)));

    auto& ai = registry.get<game::comp::SoldierAI>(me);
    if (registry.valid(ai.m_target)
        && !registry.get<game::comp::SoldierAI>(ai.m_target).m_states.nexus) {
        return cpFalse;
    }

    ai.m_target = target;
    if (!ai.m_states.nexus) ai.m_states.chase = ai.m_states.dirty = true;
    LOGT("entity {} target {}", entt::to_integral(me), entt::to_integral(target));

    return cpTrue;
}

SoldierAI::SoldierAI(entt::registry& registry, Physics& physics, Network& network)
    : m_registry(registry)
    , m_physics(physics)
    , m_network(network)
{
    m_registry.on_construct<TargetShape>().connect<&SoldierAI::OnTargetShapeConstruct>(this);
    m_registry.on_construct<game::comp::SoldierAI>().connect<&SoldierAI::OnSoldierAIConstruct>(this);

    cpCollisionHandler* handler = cpSpaceAddCollisionHandler(
        physics, Physics::TARGET_SHAPE_TYPE, Physics::COLLISION_SHAPE_TYPE);
    handler->beginFunc = CollisionBegin;
    handler->userData = &m_registry;
}

void SoldierAI::OnTargetShapeConstruct(entt::registry& registry, entt::entity entity)
{
    auto& tshape = registry.get<TargetShape>(entity);

    if (auto* ai = registry.try_get<comp::SoldierAI>(entity)) {
        const cpShapeFilter filter = GetFilterForCamp(ai->m_camp);
        cpShapeSetFilter(tshape, filter);
        cpShapeSetCollisionType(tshape, Physics::TARGET_SHAPE_TYPE);
        cpShapeSetUserData(tshape, reinterpret_cast<cpDataPointer>(static_cast<uintptr_t>(entity)));
    } else {
        LOGE("failed to set filter for {} due to lack of SoldierAI", entt::to_integral(entity));
    }

    cpSpaceAddShape(m_physics, tshape);
}

void SoldierAI::OnTargetShapeDestroy(entt::registry& registry, entt::entity entity)
{
    auto& shape = registry.get<TargetShape>(entity);
    cpSpaceRemoveShape(m_physics, shape);
    cpShapeFree(shape);
}

void SoldierAI::OnSoldierAIConstruct(entt::registry& registry, entt::entity entity)
{
    auto& ai = registry.get<game::comp::SoldierAI>(entity);
    if (ai.m_states.nexus) m_nexus.emplace_front(entity);
}

void SoldierAI::Tick()
{
    auto view = m_registry.view<game::comp::SoldierAI, game::comp::PhysicsBody, game::comp::SoldierStats>();
    for (auto entity : view) {
        // retarget
        game::comp::SoldierAI& ai = view.get<game::comp::SoldierAI>(entity);
        if (!m_registry.valid(ai.m_target)) {
            auto nexus = std::find_if(m_nexus.cbegin(), m_nexus.cend(),
                [this, &ai](entt::entity nexus) {
                    const auto& nexus_ai = m_registry.get<game::comp::SoldierAI>(nexus);
                    return nexus_ai.m_states.nexus && nexus_ai.m_camp != ai.m_camp;
                });
            ai.m_target = nexus == m_nexus.end() ? entt::null : *nexus;
            if(!m_registry.valid(ai.m_target)) LOGE("no opponent nexus can be targeted");
            LOGT("entity {} target nexus {}", entt::to_integral(entity), entt::to_integral(ai.m_target));
        }

        PhysicsBody& body = view.get<PhysicsBody>(entity);
        const SoldierStats& stats = view.get<SoldierStats>(entity);
        const cpVect target_posn = m_registry.get<PhysicsBody>(ai.m_target).position();
        const cpVect dist = cpvsub(target_posn, body.position());
        // 计算：在攻击范围内 / 超出攻击范围+阈值
        const bool in_attack_range = (std::fabs(dist.x) <= stats.m_range.x && std::fabs(dist.y) <= stats.m_range.y);
        const bool out_of_range_with_threshold = (std::fabs(dist.x) > stats.m_range.x + 0.9f || std::fabs(dist.y) > stats.m_range.y + 0.9f);
        // attack or chase
        if (in_attack_range) {
            if (ai.m_states.attack) continue;
            ai.m_states.attack = true; ai.m_states.chase = false; ai.m_states.dirty = true;
            body.velocity(cpvzero);
        } else if (!ai.m_states.nexus && out_of_range_with_threshold) {
            if (ai.m_states.attack) {
                ai.m_states.attack = false; ai.m_states.chase = true; ai.m_states.dirty = true;
            }
            // redirect
            const cpVect direction = cpvnormalize(dist);
            body.velocity(cpvmult(direction, stats.move_speed));
        }
    }

    Synchronize();
}

void SoldierAI::Synchronize()
{
    SLNet::BitStream bitstream;
    using SLNet::MessageID;
    using namespace proto;

    // write status control message id
    bitstream.Write(static_cast<MessageID>(ID_STATUS_CONTROL));

    auto view = m_registry.view<game::comp::SoldierAI, PhysicsBody>();

    for (auto entity : view) {
        auto& ai = view.get<game::comp::SoldierAI>(entity);
        auto& body = view.get<PhysicsBody>(entity);
        if(!ai.m_states.dirty && !body.m_sync_velocity) continue;

        // write id
        entt::id_type id = entt::to_integral(entity);
        bitstream.SerializeBitsFromIntegerRange(true, id, REMOTE_ID_MIN, REMOTE_ID_MAX);

        // write flags
        StatusCtrlPacketFlags flags { 0 };
        flags.velocity = body.m_sync_velocity;
        flags.states = ai.m_states.dirty;
        bitstream.Write(flags);

        // wtire velocity
        if (body.m_sync_velocity) {
            body.m_sync_velocity = false;
            const cpVect velocity = body.velocity();
            float x = velocity.x, y = velocity.y;
            bitstream.SerializeFloat16(true, x, VELOCITY_X_MIN, VELOCITY_X_MAX);
            bitstream.SerializeFloat16(true, y, VELOCITY_Y_MIN, VELOCITY_Y_MAX);
        }

        // write states
        if (ai.m_states.dirty) {
            ai.m_states.dirty = false;
            bitstream.Write(ai.m_states);
        }
    }

    if(bitstream.GetNumberOfBytesUsed() <= sizeof(MessageID)) return;
    m_network.Send(&bitstream,
        PacketPriority::IMMEDIATE_PRIORITY, PacketReliability::RELIABLE_ORDERED,
        1, true); // same with RPC Channel
}

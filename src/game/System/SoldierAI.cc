#include "SoldierAI.hh"
#include "game/System/Physics.hh"
#include "game/Component/SoldierAI.hh"
#include "game/Component/SoldierStats.hh"
#include "game/Component/TargetShape.hh"
#include "game/Component/PhysicsBody.hh"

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
    if(!ai.m_states.nexus) ai.m_states.chase = true;
    LOGT("entity {} target {}", entt::to_integral(me), entt::to_integral(target));

    // the velocity will be set in Tick

    return cpTrue;
}

SoldierAI::SoldierAI(entt::registry& registry, Physics& physics)
    : m_registry(registry)
    , m_physics(physics)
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
    auto view = m_registry.view<game::comp::SoldierAI, game::comp::PhysicsBody>();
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

        if (!ai.m_states.chase) continue;

        // TODO: check if the target has entered the attack range

        // redirect
        PhysicsBody& body = view.get<PhysicsBody>(entity);
        auto pn = m_registry.get<PhysicsBody>(ai.m_target).position();
        const cpVect direction = cpvnormalize(cpvsub(
            m_registry.get<PhysicsBody>(ai.m_target).position(), body.position()));
        body.velocity(cpvmult(direction, m_registry.get<SoldierStats>(entity).move_speed));
    }
}

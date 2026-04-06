#include "Physics.hh"
#include "game/Component/PhysicsBody.hh"
#include "game/Component/CollisionShape.hh"
#include "game/Component/SoldierAI.hh"
#include "MWProtocol/PositionSyncPacket.hh"

using namespace game::sys;
using game::comp::PhysicsBody, game::comp::CollisionShape;

Physics::Physics(Time& time, entt::registry& registry, Network& network)
    : m_time(time)
    , m_registry(registry)
    , m_network(network)
    , m_space(cpSpaceNew())
{
    cpSpaceSetGravity(m_space, cpvzero);
    // TODO: cpSpaceUseSpatialHash(m_space, , int count)

    m_registry.on_construct<PhysicsBody>().connect<&Physics::OnPhysicsBodyConstruct>(this);
    m_registry.on_destroy<PhysicsBody>().connect<&Physics::OnPhysicsBodyDestroy>(this);
    m_registry.on_construct<CollisionShape>().connect<&Physics::OnCollisionShapeConstruct>(this);
    m_registry.on_destroy<CollisionShape>().connect<&Physics::OnCollisionShapeDestroy>(this);
}

void Physics::OnPhysicsBodyConstruct(entt::registry& registry, entt::entity entity)
{
    // TODO: if the entity has soldier stats, get the prop from ths stats

    cpBody* body = registry.get<PhysicsBody>(entity).m_body;
    cpSpaceAddBody(m_space, body);
    cpBodySetUserData(body, reinterpret_cast<cpDataPointer>(static_cast<uint32_t>(entity)));
}

void Physics::OnPhysicsBodyDestroy(entt::registry& registry, entt::entity entity)
{
    // remove all shape
    registry.remove<CollisionShape>(entity);

    cpBody* body = registry.get<PhysicsBody>(entity).m_body;
    cpSpaceRemoveBody(m_space, body);
    cpBodyFree(body);
}

void Physics::OnCollisionShapeConstruct(entt::registry& registry, entt::entity entity)
{
    cpSpaceAddShape(m_space, registry.get<CollisionShape>(entity).m_shape);
}

void Physics::OnCollisionShapeDestroy(entt::registry& registry, entt::entity entity)
{
    CollisionShape& shape = registry.get<CollisionShape>(entity);
    cpSpaceRemoveShape(m_space, shape.m_shape);
    cpShapeFree(shape.m_shape);
}

void Physics::Synchronize()
{
    SLNet::BitStream bitstream;
    using SLNet::MessageID;

    // write timestamp message id
    bitstream.Write(static_cast<MessageID>(ID_TIMESTAMP));
    // write timestamp
    bitstream.Write(SLNet::GetTime());
    // write actual position sync message id
    bitstream.Write(static_cast<MessageID>(proto::MessageID::ID_POSITION_SYNC));

    using namespace proto;
    using game::comp::SoldierAI;
    auto view = m_registry.view<PhysicsBody, SoldierAI>();
    for (auto entity : view) {
        const SoldierAI& ai = view.get<SoldierAI>(entity);
        if (!ai.m_states.run) continue;

        PhysicsBody& body = view.get<PhysicsBody>(entity);

        // write id
        entt::id_type id = entt::to_integral(entity);
        bitstream.SerializeBitsFromIntegerRange(true, id, REMOTE_ID_MIN, REMOTE_ID_MAX);

        // write flags
        PositionSyncPacketFlags flags { 0 };
        flags.velocity = body.m_flags.sync_velocity;
        bitstream.Write(flags);

        // write position
        const cpVect position = body.position();
        float x = position.x, y = position.y;
        bitstream.SerializeFloat16(true, x, POSITION_X_MIN, POSITION_X_MAX);
        bitstream.SerializeFloat16(true, y, POSITION_Y_MIN, POSITION_Y_MAX);

        if (!flags.velocity) continue;

        // write velocity
        const cpVect velocity = body.velocity();
        x = velocity.x, y = velocity.y;
        bitstream.SerializeFloat16(true, x, VELOCITY_X_MIN, VELOCITY_X_MAX);
        bitstream.SerializeFloat16(true, y, VELOCITY_Y_MIN, VELOCITY_Y_MAX);

        body.m_flags.sync_velocity = false;
    }

    m_network.Send(&bitstream,
        PacketPriority::IMMEDIATE_PRIORITY, PacketReliability::UNRELIABLE_SEQUENCED,
        0, true);
}

Physics::~Physics()
{
    m_registry.clear<game::comp::CollisionShape>();
    m_registry.clear<game::comp::PhysicsBody>();

    cpSpaceFree(m_space);
}

void Physics::Tick()
{
    cpSpaceStep(m_space, m_time.FixedDeltaTimeSec());
    Synchronize();
}

#pragma once

namespace game::sys {
class Network;
class Time;

class Physics
{
private:
    Time& m_time;
    entt::registry& m_registry;
    Network& m_network;

    cpSpace* m_space;

private:
    void OnPhysicsBodyConstruct(entt::registry&, entt::entity);
    void OnPhysicsBodyDestroy(entt::registry&, entt::entity);
    void OnCollisionShapeConstruct(entt::registry&, entt::entity);
    void OnCollisionShapeDestroy(entt::registry&, entt::entity);

    void Synchronize();

public:
    static constexpr cpCollisionType TARGET_SHAPE_TYPE = 1;
    static constexpr cpCollisionType COLLISION_SHAPE_TYPE = 2;

public:
    Physics(Time& time, entt::registry& registry, Network& network);

    ~Physics();

    operator cpSpace*() const noexcept { return m_space; }

    void Tick();
};
}

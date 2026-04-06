#pragma once
#include "game/System/Network.hh"
#include "game/System/Time.hh"

namespace game::sys {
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
    Physics(Time& time, entt::registry& registry, Network& network);

    ~Physics();

    operator cpSpace*() { return m_space; }

    void Tick();
};
}

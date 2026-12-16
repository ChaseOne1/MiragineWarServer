#pragma once

namespace game::sys {
class Physics;
class Network;

class SoldierAI
{
    entt::registry& m_registry;
    Physics& m_physics;
    Network& m_network;

    std::forward_list<entt::entity> m_nexus;

private:
    void OnTargetShapeConstruct(entt::registry&, entt::entity);
    void OnTargetShapeDestroy(entt::registry&, entt::entity);
    void OnSoldierAIConstruct(entt::registry&, entt::entity);
    void OnSoldierAIDestroy(entt::registry&, entt::entity);

    void Synchronize();

public:
    SoldierAI(entt::registry& registry, Physics& physics, Network& network);
    ~SoldierAI() = default;

    static cpShapeFilter GetFilterForCamp(std::uint8_t camp);

    void Tick();
};
}

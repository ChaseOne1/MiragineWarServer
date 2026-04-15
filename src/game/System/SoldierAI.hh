#pragma once

namespace game::sys {
class Physics;

class SoldierAI
{
    entt::registry& m_registry;
    Physics& m_physics;

    std::forward_list<entt::entity> m_nexus;

private:
    void OnTargetShapeConstruct(entt::registry&, entt::entity);
    void OnTargetShapeDestroy(entt::registry&, entt::entity);
    void OnSoldierAIConstruct(entt::registry&, entt::entity);
    void OnSoldierAIDestroy(entt::registry&, entt::entity);

public:
    SoldierAI(entt::registry& registry, Physics& physics);
    ~SoldierAI() = default;

    static cpShapeFilter GetFilterForCamp(std::uint8_t camp);

    void Tick();
};
}

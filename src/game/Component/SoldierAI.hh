#pragma once

namespace game::comp {
struct SoldierAI
{
public:
    enum class State : std::uint32_t
    {
        INVALID = 0,
        RUN = 1 << 0,
    };

    struct SoldierStates
    {
        bool chase = false;
        bool nexus = false;
    };

public:
    SoldierStates m_states;
    std::uint8_t m_camp;
    entt::entity m_target = entt::null;

public:
    SoldierAI(std::uint8_t camp, bool nexus = false)
        : m_camp(camp)
    {
        m_states.nexus = nexus;
    }

    ~SoldierAI() = default;
};
}

#include "mirrow/srefl/srefl_begin.hpp"
// clang-format off
srefl_class(game::comp::SoldierAI::SoldierStates,
    ctors(
        ctor()
    )

    fields(
        field(&game::comp::SoldierAI::SoldierStates::chase)
    )
)

srefl_class(game::comp::SoldierAI,
    ctors(
        ctor(std::uint8_t, bool)
    )

    fields(
        field(&game::comp::SoldierAI::m_states),
        field(&game::comp::SoldierAI::m_camp),
        field(&game::comp::SoldierAI::m_target)
    )
)
// clang-format on
#include "mirrow/srefl/srefl_end.hpp"

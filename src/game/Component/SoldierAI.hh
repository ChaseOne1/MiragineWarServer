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
        bool run = false;
    };

public:
    SoldierStates m_states;

public:
    SoldierAI() = default;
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
        field(&game::comp::SoldierAI::SoldierStates::run)
    )
)

srefl_class(game::comp::SoldierAI,
    ctors(
        ctor()
    )

    fields(
        field(&game::comp::SoldierAI::m_states)
    )
)
// clang-format on
#include "mirrow/srefl/srefl_end.hpp"

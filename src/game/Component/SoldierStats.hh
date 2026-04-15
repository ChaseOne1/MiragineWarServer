#pragma once

namespace game::comp {
struct SoldierStats
{
    cpFloat move_speed = 0.f;
};
}

#include "mirrow/srefl/srefl_begin.hpp"
// clang-format off
srefl_class(game::comp::SoldierStats,
    ctors(
        ctor()
    )
    fields(
        field(&game::comp::SoldierStats::move_speed)
    )
)
// clang-format on
#include "mirrow/srefl/srefl_end.hpp"

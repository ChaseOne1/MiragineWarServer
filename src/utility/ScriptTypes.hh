#pragma once

#include "mirrow/srefl/srefl_begin.hpp"
// clang-format off

srefl_class(cpVect,
    ctors(
        ctor(float, float)
    )
    fields(
        field(&cpVect::x),
        field(&cpVect::y)
    )
)

// clang-format on
#include "mirrow/srefl/srefl_end.hpp"

#pragma once

namespace game::comp {
struct TargetShape
{
public:
    cpShape* m_shape;

public:
    TargetShape(cpShape* shape)
        : m_shape(shape)
    {
        cpShapeSetSensor(m_shape, cpTrue);
        cpShapeSetElasticity(m_shape, 0.f);
        cpShapeSetFriction(m_shape, 0.f);
    }

    operator cpShape*() const noexcept { return m_shape; }
};
}

#include "mirrow/srefl/srefl_begin.hpp"
// clang-format off
srefl_class(game::comp::TargetShape,
    ctors(
        ctor(cpShape*)
    )
)
// clang-format on
#include "mirrow/srefl/srefl_end.hpp"

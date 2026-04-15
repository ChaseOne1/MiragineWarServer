#pragma once

namespace game::comp {
struct CollisionShape
{
    cpShape* m_shape;

    CollisionShape(cpShape* shape)
        : m_shape(shape)
    {
        cpShapeSetFriction(m_shape, 0.f);
        cpShapeSetElasticity(m_shape, 0.f);
    }

    operator cpShape*() const noexcept { return m_shape; }
};
}

#include "mirrow/srefl/srefl_begin.hpp"
// clang-format off
srefl_class(game::comp::CollisionShape,
    ctors(
        ctor(cpShape*)
    )
)
// clang-format on
#include "mirrow/srefl/srefl_end.hpp"

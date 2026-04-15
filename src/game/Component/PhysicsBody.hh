#pragma once

namespace game::comp {
struct PhysicsBody
{
public:
    cpBody* m_body;

    struct
    {
        bool sync_velocity = false;
    } m_flags;

public:
    PhysicsBody(cpFloat mass)
        : m_body(cpBodyNew(mass, INFINITY))
    { }

    PhysicsBody(cpBody* body)
        : m_body(body)
    { }

    // cpBodyFree is called by Physics system
    ~PhysicsBody() = default;

    operator cpBody*() { return m_body; }

    cpVect get_position() { return cpBodyGetPosition(m_body); }
    cpVect position() const noexcept { return cpBodyGetPosition(m_body); }

    void set_position(const cpVect& pos) { position(pos); }
    void position(const cpVect& pos) noexcept { cpBodySetPosition(m_body, pos); }

    cpVect get_velocity() { return cpBodyGetVelocity(m_body); }
    cpVect velocity() const noexcept { return cpBodyGetVelocity(m_body); }

    void set_velocity(const cpVect& vel) { velocity(vel); }
    void velocity(const cpVect& vel) noexcept
    {
        cpBodySetVelocity(m_body, vel);
        m_flags.sync_velocity = true;
    }

    void set_type(cpBodyType type) { cpBodySetType(m_body, type); }
};
}

#include "mirrow/srefl/srefl_begin.hpp"
// clang-format off
srefl_class(game::comp::PhysicsBody,
    ctors(
        ctor(cpFloat)
    )

    fields(
        field(&game::comp::PhysicsBody::m_body),
        field(&game::comp::PhysicsBody::get_position),
        field(&game::comp::PhysicsBody::set_position),
        field(&game::comp::PhysicsBody::get_velocity),
        field(&game::comp::PhysicsBody::set_velocity),
        field(&game::comp::PhysicsBody::set_type)
    )
)
// clang-format on
#include "mirrow/srefl/srefl_end.hpp"

#include "ScriptManager.hh"
#include "game/Component/CollisionShape.hh"
#include "game/Component/PhysicsBody.hh"
#include "game/Component/SoldierAI.hh"
#include "game/Component/SoldierStats.hh"
#include "game/Component/TargetShape.hh"
// ignore unused warning, this file including reflection infomation
#include "ScriptTypes.hh"

using namespace utility;

ScriptManager::ScriptManager()
{
    m_state.open_libraries(sol::lib::base, sol::lib::package, sol::lib::math,
        sol::lib::string, sol::lib::table);

    const std::string curr_path = m_state["package"]["path"];
    m_state["package"]["path"] = curr_path + ";" + SCRIPT_ROOT_PATH.string() + "?.lua";
}

namespace utility::detail::comp {
template <typename Ctor, typename C>
struct LuaEmplaceBound;

template <template <typename...> typename Ctor, typename... Ts, typename C>
struct LuaEmplaceBound<Ctor<Ts...>, C>
{
    // XXX: here is a copy
    static decltype(auto) Emplace(sol::this_environment env, sol::stack_table entity, Ts... args)
    {
        entt::registry& registry = *static_cast<sol::environment>(env).get<entt::registry*>(LUA_REGISTRY_KEY);

        if constexpr (std::is_void_v<std::invoke_result_t<decltype(&entt::registry::emplace_or_replace<C, Ts...>),
                          entt::registry*, entt::entity, Ts...>>)
            registry.emplace_or_replace<C>(entity.raw_get<entt::entity>("id"), std::move(args)...);
        else
            return registry.emplace_or_replace<C>(entity.raw_get<entt::entity>("id"), std::move(args)...);
    }
};

template <typename C>
static decltype(auto) LuaRemove(sol::this_environment env, sol::stack_table entity)
{
    entt::registry& registry = *static_cast<sol::environment>(env).get<entt::registry*>(LUA_REGISTRY_KEY);
    return registry.remove<C>(entity.raw_get<entt::entity>("id"));
}

template <typename C>
static decltype(auto) LuaGet(sol::this_environment env, sol::stack_table entity)
{
    const entt::registry& registry = *static_cast<sol::environment>(env).get<entt::registry*>(LUA_REGISTRY_KEY);
    return registry.get<C>(entity.raw_get<entt::entity>("id"));
}

template <typename C>
static decltype(auto) LuaHas(sol::this_environment env, sol::stack_table entity)
{
    const entt::registry& registry = *static_cast<sol::environment>(env).get<entt::registry*>(LUA_REGISTRY_KEY);
    return registry.all_of<C>(entity.raw_get<entt::entity>("id"));
}

template <typename Ctors, typename C>
struct OverloadSet;

template <template <typename...> typename Ctors, typename... ArgsTuples, typename C>
struct OverloadSet<Ctors<ArgsTuples...>, C>
{
    inline static const sol::overload_set value = sol::overload(&LuaEmplaceBound<ArgsTuples, C>::Emplace...);
};

template <typename T>
static void RegisterComponent(sol::state& state)
{
    auto refl = mirrow::srefl::reflect<T>();
    LOGT("RegisterComponent: {}", refl.name());

    const std::string require_code = fmt::format(R"(return require("builtin.components.{}"))", refl.name());
    sol::table prototype = state.script(require_code);
    auto instance_type = state.new_usertype<T>(fmt::format("_{}_", refl.name()));

    // bind constructors
    if constexpr (refl.has_ctors()) {
        using ctors = typename decltype(refl)::type::ctors;
        if constexpr (mirrow::util::list_size_v<ctors> == 1) {
            using ctor = mirrow::util::list_head_t<typename decltype(refl)::type::ctors>;
            prototype["new"] = &detail::comp::LuaEmplaceBound<ctor, T>::Emplace; // T.new(entity, ...)
        } else {
            prototype["new"] = detail::comp::OverloadSet<ctors, T>::value; // T.new(entity, ...)
        };
    }

    // bind ordinary methods
    prototype["has"] = &detail::comp::LuaHas<T>;
    prototype["get"] = &detail::comp::LuaGet<T>;
    prototype["remove"] = &detail::comp::LuaRemove<T>;

    // bind fields
    refl.visit_fields([&instance_type](auto&& field) { instance_type[field.name()] = field.pointer(); });
}
}

void ScriptManager::RegisterComponents()
{
    using detail::comp::RegisterComponent;
    using namespace game::comp;
    RegisterComponent<PhysicsBody>(m_state);
    RegisterComponent<CollisionShape>(m_state);
    RegisterComponent<SoldierAI>(m_state);
    RegisterComponent<SoldierStats>(m_state);
    RegisterComponent<TargetShape>(m_state);
}

namespace utility::detail::type {
template <typename Ctor, typename T>
struct LuaConstructBound;

template <template <typename...> typename Ctor, typename... Ts, typename T>
struct LuaConstructBound<Ctor<Ts...>, T>
{
    // XXX: here is a copy
    static decltype(auto) Construct(Ts... args) { return T { std::move(args)... }; }
};

template <typename Ctors, typename C>
struct OverloadSet;

template <template <typename...> typename Ctors, typename... ArgsTuples, typename C>
struct OverloadSet<Ctors<ArgsTuples...>, C>
{
    inline static const sol::overload_set value = sol::overload(&LuaConstructBound<ArgsTuples, C>::Construct...);
};

template <typename T>
static void RegisterType(sol::state& state)
{
    auto refl = mirrow::srefl::reflect<T>();
    LOGT("RegisterType: {}", refl.name());

    const std::string require_code = fmt::format(R"(return require("builtin.types.{}"))", refl.name());
    sol::table prototype = state.script(require_code);
    sol::usertype<T> type = state.new_usertype<T>(fmt::format("_{}_", refl.name()));

    // bind constructors
    if constexpr (refl.has_ctors()) {
        using ctors = typename decltype(refl)::type::ctors;
        if constexpr (mirrow::util::list_size_v<ctors> == 1) {
            using ctor = mirrow::util::list_head_t<typename decltype(refl)::type::ctors>;
            prototype["new"] = &LuaConstructBound<ctor, T>::Construct; // T.new(...)
        } else {
            prototype["new"] = OverloadSet<ctors, T>::value; // T.new(...)
        }
    }

    // bind fields
    refl.visit_fields([&type](auto&& field) { type[field.name()] = field.pointer(); });
}
}

void ScriptManager::RegisterTypes()
{
    using detail::type::RegisterType;
    using namespace game::comp;
    RegisterType<cpVect>(m_state);
    RegisterType<SoldierAI::SoldierStates>(m_state);
}

void ScriptManager::RegisterEntity()
{
    sol::table entity = m_state.script(R"(return require("builtin.entity"))");
    entity["new"] = [this](sol::this_environment env) mutable { 
        entt::registry& registry = *static_cast<sol::environment>(env).get<entt::registry*>(detail::LUA_REGISTRY_KEY);
        return m_state.create_table_with(
                "id", registry.create(),
                "valid", [&](sol::stack_table entity) { return registry.valid(entity.raw_get<entt::entity>("id")); },
                "destroy", [&](sol::stack_table entity) { registry.destroy(entity.raw_get<entt::entity>("id")); }); };
}

void ScriptManager::RegisterChipmunk()
{
    sol::table chipmunk = m_state.script(R"(return require("builtin.chipmunk"))");

    chipmunk["cpBoxShapeNew"] = &cpBoxShapeNew;
    chipmunk["cpCircleShapeNew"] = &cpCircleShapeNew;
}

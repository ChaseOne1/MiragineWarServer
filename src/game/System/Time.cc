#include "Time.hh"

using namespace game::sys;
using namespace std::chrono;

Time::Time(sol::environment& env)
    : mc_game_start_time(Clock_t::now())
    , m_real_last(mc_game_start_time)
{
    sol::state_view state(env.lua_state());
    sol::table time = state.script(R"(return require("builtin.time"))", env);
    time["clock_now_s"] = [this]() -> lua_Integer { return ClockNowSec(); };
    time["clock_now_ms"] = [this]() -> lua_Integer { return ClockNowMSec(); };
    time["now_s"] = [this]() -> lua_Integer { return NowSec(); };
    time["now_ms"] = [this]() -> lua_Integer { return NowMSec(); };
    time["real_now_s"] = [this]() -> lua_Integer { return RealNowSec(); };
    time["real_now_ms"] = [this]() -> lua_Integer { return RealNowMSec(); };
    time["delta_time_s"] = [this]() -> lua_Number { return DeltaTimeSec(); };
    time["delta_time_ms"] = [this]() -> lua_Integer { return DeltaTimeMSec(); };
    time["real_delta_time_s"] = [this]() -> lua_Number { return RealDeltaTimeSec(); };
    time["real_delta_time_ms"] = [this]() -> lua_Integer { return RealDeltaTimeMSec(); };
}

void Time::Tick()
{
    const time_point<Clock_t> now = Clock_t::now();

    m_real_delta_time = duration_cast<milliseconds>(now - m_real_last);
    m_real_now += m_real_delta_time;

    m_delta_time = duration_cast<milliseconds>(m_real_delta_time * m_time_scale);
    m_now += m_delta_time;

    m_fixed_accumulator += m_delta_time;

    m_real_last = now;
}

bool Time::FixedTick() noexcept
{
    if (m_fixed_accumulator < msc_fixed_delta_time) return false;

    m_fixed_accumulator -= msc_fixed_delta_time;

    return true;
}

#include "Timer.hh"

using namespace game::sys;

Timer::Timer(Time& time, sol::environment& env)
    : m_time(time)
{
    sol::state_view state(env.lua_state());
    sol::table timer = state.script(R"(return require("builtin.timer"))", env);
    timer["add_timer"] = [this](lua_Integer ms, sol::protected_function f, bool callNow)
        -> lua_Integer { return AddTimer(std::chrono::milliseconds(ms), f, callNow); };
    timer["del_timer"] = [this](TimerId id) { DelTimer(id); };
}

void Timer::Tick()
{
    std::vector<TimerInfo*> rescheduled;
    const auto now = m_time.Now();

    while (!m_TimerHeap.empty()) {
        if (TimerInfo* timer = m_TimerHeap.top(); !timer->m_Active) {
            m_TimerHeap.pop();
            m_TimerMap.erase(timer->m_TimerId);
        } else if (timer->m_NextCallTime <= now) {
            m_TimerHeap.pop();
            if (timer->m_Callable()) {
                timer->m_NextCallTime += timer->m_Interval;
                rescheduled.push_back(timer);
            } else {
                // TODO: store the invalid timers and clean outside the loop
                m_TimerMap.erase(timer->m_TimerId);
            }
        } else break;
    }

    for (auto timer : rescheduled) {
        m_TimerHeap.emplace(timer);
    }
}

void Timer::DelTimer(TimerId timerId)
{
    if (auto iter = m_TimerMap.find(timerId); iter != m_TimerMap.end()) {
        iter->second.m_Active = false;
    }
}

#pragma once
#include "Time.hh"
#include "utility/ScriptContext.hh"

namespace game::sys {
class Timer
{
public:
    using TimerId = std::uint32_t;
    static constexpr TimerId TimerIdNull = 0;

private:
    struct TimerInfo
    {
        Time::TimePoint_t m_NextCallTime;
        const std::chrono::milliseconds m_Interval;
        const TimerId m_TimerId;
        bool m_Active = true;
        std::function<bool()> m_Callable;

    public:
        TimerInfo(TimerId timerId, Time::TimePoint_t now, std::chrono::milliseconds interval, std::function<bool()> callable)
            : m_NextCallTime(now + interval)
            , m_Interval(interval)
            , m_TimerId(timerId)
            , m_Callable(std::move(callable))
        { }
    };

    struct TimerInfoPtrCompare
    {
        bool operator()(TimerInfo* lhs, TimerInfo* rhs) const
        {
            return lhs->m_NextCallTime > rhs->m_NextCallTime;
        }
    };

private:
    Time& m_time;
    TimerId m_NextTimerId = 1u;
    std::priority_queue<TimerInfo*, std::vector<TimerInfo*>, TimerInfoPtrCompare> m_TimerHeap;
    std::unordered_map<TimerId, TimerInfo> m_TimerMap;

public:
    Timer(Time& time, sol::environment& env);
    ~Timer() = default;

public:
    void Tick();

    template <typename F, typename = std::enable_if<std::is_invocable_r_v<bool, F>>>
    TimerId AddTimer(std::chrono::milliseconds interval, F&& callable, bool callNow = false)
    {
        const auto [piter, succ] = m_TimerMap.emplace(m_NextTimerId,
            TimerInfo { m_NextTimerId, m_time.Now(), interval, std::forward<F>(callable) });
        if (!succ) return TimerIdNull;

        m_TimerHeap.emplace(&piter->second);

        if (callNow) piter->second.m_Callable();

        return m_NextTimerId++;
    }

    void DelTimer(TimerId timerId);
};
}

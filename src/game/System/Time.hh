#pragma once

namespace game::sys {
class Time
{
public:
    using Clock_t = std::chrono::steady_clock;
    using TimePoint_t = std::chrono::time_point<Clock_t>;

    static constexpr std::chrono::milliseconds msc_fixed_delta_time { 50 };

private:
    const std::chrono::time_point<Clock_t> mc_game_start_time;

    std::chrono::time_point<Clock_t> m_real_last, m_now, m_real_now;
    std::chrono::milliseconds m_delta_time, m_real_delta_time;
    std::chrono::milliseconds m_fixed_accumulator {};

    float m_time_scale = 1.f;

public:
    Time(sol::environment& env);
    ~Time() = default;

    void Tick();

    static void RegisterToLua();

    bool FixedTick() noexcept;

    TimePoint_t GameStartTime() const noexcept { return mc_game_start_time; }
    uint64_t GameStartTimeSec() const noexcept { return std::chrono::duration_cast<std::chrono::seconds>(GameStartTime().time_since_epoch()).count(); }
    uint64_t GameStartTimeMSec() const noexcept { return std::chrono::duration_cast<std::chrono::milliseconds>(GameStartTime().time_since_epoch()).count(); }

    TimePoint_t ClockNow() const noexcept { return Clock_t::now(); }
    uint64_t ClockNowSec() const noexcept { return std::chrono::duration_cast<std::chrono::seconds>(Clock_t::now().time_since_epoch()).count(); }
    uint64_t ClockNowMSec() const noexcept { return std::chrono::duration_cast<std::chrono::milliseconds>(Clock_t::now().time_since_epoch()).count(); }

    TimePoint_t Now() const noexcept { return m_now; }
    uint64_t NowSec() const noexcept { return std::chrono::duration_cast<std::chrono::seconds>(Now().time_since_epoch()).count(); }
    uint64_t NowMSec() const noexcept { return std::chrono::duration_cast<std::chrono::milliseconds>(Now().time_since_epoch()).count(); }

    TimePoint_t RealNow() const noexcept { return m_real_now; }
    uint64_t RealNowSec() const noexcept { return std::chrono::duration_cast<std::chrono::seconds>(RealNow().time_since_epoch()).count(); }
    uint64_t RealNowMSec() const noexcept { return std::chrono::duration_cast<std::chrono::milliseconds>(RealNow().time_since_epoch()).count(); }

    std::chrono::milliseconds DeltaTime() const noexcept { return m_delta_time; }
    double DeltaTimeSec() const noexcept { return std::chrono::duration_cast<std::chrono::duration<double>>(DeltaTime()).count(); }
    uint64_t DeltaTimeMSec() const noexcept { return DeltaTime().count(); }

    constexpr std::chrono::milliseconds FixedDeltaTime() const noexcept { return msc_fixed_delta_time; }
    constexpr double FixedDeltaTimeSec() const noexcept { return std::chrono::duration_cast<std::chrono::duration<double>>(FixedDeltaTime()).count(); }
    constexpr uint64_t FixedDeltaTimeMSec() const noexcept { return FixedDeltaTime().count(); }

    std::chrono::milliseconds RealDeltaTime() const noexcept { return m_real_delta_time; }
    double RealDeltaTimeSec() const noexcept { return std::chrono::duration_cast<std::chrono::duration<double>>(RealDeltaTime()).count(); }
    uint64_t RealDeltaTimeMSec() const noexcept { return RealDeltaTime().count(); }
};
}

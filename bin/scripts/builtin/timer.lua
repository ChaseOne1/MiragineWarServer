
---@alias TimerID integer

return {
    --- if callback returns true, repeat; otherwise, cancel automatically
    ---@param interval_ms integer
    ---@param callback fun():boolean
    ---@param call_now boolean
    ---@return TimerID
    add_timer = function(interval_ms, callback, call_now) error("undefined") return 0 end,

    --- if timer_id does not exist, no error will occur
    ---@param timer_id TimerID
    del_timer = function(timer_id) error("undefined") end,
}

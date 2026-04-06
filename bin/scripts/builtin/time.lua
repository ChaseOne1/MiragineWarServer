return {
    ---@return integer
    clock_now_s = function() error("undefined") return 0 end,

    ---@return integer
    clock_now_ms = function() error("undefined") return 0 end,

    ---@return integer
    now_s = function() error("undefined") return 0 end,

    ---@return integer
    now_ms = function() error("undefined") return 0 end,

    ---@return integer
    real_now_s = function() error("undefined") return 0 end,

    ---@return integer
    real_now_ms = function() error("undefined") return 0 end,

    ---@return number
    delta_time_s = function() error("undefined") return 0.0 end,

    ---@return integer
    delta_time_ms = function() error("undefined") return 0 end,

    ---@return number
    real_delta_time_s = function() error("undefined") return 0.0 end,

    ---@return integer
    real_delta_time_ms = function() error("undefined") return 0 end,
}

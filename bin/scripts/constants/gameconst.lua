local enumration <const> = require("constants.enumerations")

local M = {
    match = {
        coin_init = 100,
        income_init = 0,
        income_max = 8000,
        population_init = 60,
        population_max = 60,
    },

    world = {
        region = { x = 0.0, y = 0.0, w = 1024.0, h = 256.0 },
        red_home = { x = 0.0, y = 128.0 },
        blue_home = { x = 1024.0, y = 128.0 },
    }
}

---@param camp Camp
function M.world.get_camp_home(camp)
    if camp == enumration.Camp.RED then
        return M.world.red_home
    else
        return M.world.blue_home
    end
end

return M

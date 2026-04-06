local gameconst <const> = require("constants.gameconst")
local enumration <const> = require("constants.enumerations")

---@class Player
---@field guid string
---@field camp Camp
---@field coin integer
---@field income integer
---@field population integer

local Match = {
    finished = function() error("undefined") end,

    ---@type Player
    player1 = {
        guid = "",
        camp = enumration.Camp.RED,
        coin = gameconst.match.coin_init,
        income = gameconst.match.income_init,
        population = gameconst.match.population_init,
    },

    ---@type Player
    player2 = {
        guid = "",
        camp = enumration.Camp.BLUE,
        coin = gameconst.match.coin_init,
        income = gameconst.match.income_init,
        population = gameconst.match.population_init,
    },
}

---@param guid string
---@return Player
function Match.get_player(guid)
    if Match.player1.guid == guid then
        return Match.player1
    else
        return Match.player2
    end
end

---@param guid string
---@return Player
function Match.get_another(guid)
    if Match.player1.guid == guid then
        return Match.player2
    else
        return Match.player1
    end
end

return Match

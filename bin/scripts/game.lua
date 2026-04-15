local M = {}

local CombatService <const> = require("protocols.CombatService")
local Timer <const> = require("builtin.timer")
local Network <const> = require("builtin.network")
local Match <const> = require("builtin.match")
local Soldier <const> = require("models.soldier")
local cpVect <const> = require("builtin.types.cpVect")
local gameconst <const> = require("constants.gameconst")
local enumerations <const> = require("constants.enumerations")
local Nexus <const> = require("models.nexus")

---@param camp Camp
---@param soldier_idx integer
local function spawn_soldier(camp, soldier_idx)
    local home_posn <const> = gameconst.world.get_camp_home(camp)

    local soldier = Soldier.new(soldier_idx, camp)
    if not soldier then return end

    local floating <const> = { x = math.random(32), y = math.random(-32, 32) }
    --local floating <const> = { x = math.random(10), y = math.random(gameconst.world.region.h) }
    local posn = cpVect.new(home_posn.x, home_posn.y + floating.y)

    if camp == enumerations.Camp.RED then
        posn.x = posn.x + floating.x
    else
        posn.x = posn.x - floating.x
    end

    soldier.body:set_position(posn)

    return soldier
end

local function InquireFormationRsp(formation_list)
    local data <const> = require("data.soldiers")
    local player = Match.get_player(CombatService.client.guid)

    -- calculate resource
    player.coin = player.coin + player.income
    player.income = gameconst.match.income_init
    player.population = gameconst.match.population_max

    -- consume resource
    local spawning_list = {}
    local bought = true
    while bought do
        bought = false
        for _, soldier_id in ipairs(formation_list) do
            if player.population < data[soldier_id].population
                or player.coin < data[soldier_id].coin then
                goto continue
            end
            player.coin = player.coin - data[soldier_id].coin
            player.population = player.population - data[soldier_id].population
            player.income = player.income + data[soldier_id].income
            spawning_list[soldier_id] = (spawning_list[soldier_id] or 0) + 1
            bought = true
            ::continue::
        end
    end

    -- spawn soldiers
    local soldiers = {}
    local soldier_indices <const> = require("protocols.soldiers")
    for _, idx in pairs(soldier_indices) do
        for _ = 1, spawning_list[idx] or 0, 1 do
            soldiers[spawn_soldier(player.camp, idx).id] = idx
        end
    end

    -- resource limit
    player.income = math.min(player.income, gameconst.match.income_max)

    print(string.format("%d: coin=%d income=%d population=%d", player.camp, player.coin, player.income, player.population))

    -- notify source
    CombatService.client.MyFormationSpawnNotify(soldiers)
    CombatService.client.MyResourcesStatusNotify({
        coin = player.coin,
        income = player.income,
        population = player.population
    })
    -- notify another
    CombatService.client.guid = Match.get_another(player.guid).guid
    CombatService.client.OpponentFormationSpawnNotify(soldiers)
    CombatService.client.OpponentResourcesStatusNotify({
        coin = player.coin,
        income = player.income,
        population = player.population
    })
    CombatService.client.guid = ""
end

local function on_player_exit(_)
    Timer.del_timer(Game.timer_sid)
    Match.finished();
end

local function start_round()
    CombatService.client.guid = Match.player1.guid
    CombatService.client.InquireFormationReq()
    CombatService.client.guid = Match.player2.guid
    CombatService.client.InquireFormationReq()
    CombatService.server.InquireFormationRsp = InquireFormationRsp;
    CombatService.client.guid = ""
    return true
end

local function create_nexus()
    local soldiers <const> = require("protocols.soldiers")

    local red = Nexus.new(enumerations.Camp.RED)
    if not red then error("failed to create red nexus") end
    red.body:set_position(cpVect.new(gameconst.world.red_home.x, gameconst.world.red_home.y))
    local blue = Nexus.new(enumerations.Camp.BLUE)
    if not blue then error("failed to create blue nexus") end
    blue.body:set_position(cpVect.new(gameconst.world.blue_home.x, gameconst.world.blue_home.y))

    table.insert(Game.nexus, red)
    table.insert(Game.nexus, blue)

end

function M.init()

    Game = { first_round_time_ms = 7000, round_time_ms = 32500, timer_sid = 0, nexus = {} }

    print(string.format("the game between %s and %s starting...",
        Match.player1.guid, Match.player2.guid))

    create_nexus()

    Game.timer_sid = Timer.add_timer(Game.first_round_time_ms, function()
        start_round()
        Game.timer_sid = Timer.add_timer(Game.round_time_ms, start_round, false)
        return false
    end, false)

    local mids <const> = require("constants.enumerations").NetMessageID
    Network.subscribe(mids.DISCONNECTION_NOTIFICATION, on_player_exit)
    Network.subscribe(mids.CONNECTION_LOST, on_player_exit)
end

return M

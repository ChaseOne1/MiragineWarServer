local M = {}

local service = require("protocols.MatchmakingService")
local network <const> = require("builtin.network")
local enumerations <const> = require("constants.enumerations")

---@param packet InboundPacket
local function OnPlayerExit(packet)
    if packet:guid() == MatchMaking.pending_player.guid then
        print(string.format("pending player %s(%s) exited",
            MatchMaking.pending_player.name, packet:guid()))
        MatchMaking.pending_player = {}
    end
end

---@param name string
local function MatchmakingReq(name)
    print(string.format("[RPC][R] %d -> MatchmakingReq |", service.client.guid), name)
    if MatchMaking.pending_player.guid and MatchMaking.pending_player.guid ~= service.client.guid then
        network.create_game(MatchMaking.pending_player.guid, service.client.guid)
        service.client.MatchmakingRsp(MatchMaking.pending_player.name, enumerations.Camp.RED)
        service.client.guid = MatchMaking.pending_player.guid
        service.client.MatchmakingRsp(name, enumerations.Camp.BLUE)
        MatchMaking.pending_player = {}
    else
        MatchMaking.pending_player.name = name
        MatchMaking.pending_player.guid = service.client.guid
    end
end

function M.init()
    MatchMaking = { pending_player = { guid = nil, name = nil } }

    service.server.MatchmakingReq = MatchmakingReq

    local mids <const> = require("constants.enumerations").NetMessageID
    network.subscribe(mids.DISCONNECTION_NOTIFICATION, OnPlayerExit)
    network.subscribe(mids.CONNECTION_LOST, OnPlayerExit)
end

return M

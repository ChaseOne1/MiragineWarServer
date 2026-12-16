---@class Soldier : Entity
---@field stats SoldierStats
---@field body PhysicsBody
---@field cshape CollisionShape
---@field tshape TargetShape
---@field ai SoldierAI
local soldier = {}
soldier.__index = soldier

local SoldierStats <const> = require("builtin.components.SoldierStats")
local PhysicsBody <const> = require("builtin.components.PhysicsBody")
local CollisionShape <const> = require("builtin.components.CollisionShape")
local Entity <const> = require("builtin.entity")
local Chipmunk <const> = require("builtin.chipmunk")
local cpVect <const> = require("builtin.types.cpVect")
local Camp <const> = require("constants.enumerations").Camp
local SoldierAI <const> = require("builtin.components.SoldierAI")
local TargetShape <const> = require("builtin.components.TargetShape")

---@param soldier_id integer
---@param camp Camp
---@return Soldier|Entity|nil
function soldier.new(soldier_id, camp)
    local data <const> = require("data.soldiers")[soldier_id]
    if not data then error("invalid soldier id", 2) return nil end

    local self = setmetatable(Entity.new(), soldier)

    self.stats = SoldierStats.new(self)
    self.stats.move_speed = data.move_speed
    self.stats.m_range = cpVect.new(data.range[1], data.range[2])

    local nexus_id <const> = require("protocols.soldiers").Nexus
    self.ai = SoldierAI.new(self, camp, soldier_id == nexus_id)
    self.ai.m_states.chase = soldier_id ~= nexus_id

    -- mass cannot be 0 to avoid NaN position caused by division by zero in velocity physics calculations
    self.body = PhysicsBody.new(self, 1.0)
    self.cshape = CollisionShape.new(self, Chipmunk.cpCircleShapeNew(self.body.m_body, 10.0, cpVect.new(0.0, 0.0)))

    local mirrowed <const> = camp == Camp.RED and 1.0 or -1.0
    self.body:set_velocity(cpVect.new(data.move_speed * mirrowed, 0.0))

    self.tshape = TargetShape.new(self, Chipmunk.cpCircleShapeNew(self.body.m_body, 128.0, cpVect.new(0.0, 0.0)))

    return self
end

return soldier

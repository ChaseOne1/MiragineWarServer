---@class Soldier : Entity
---@field body PhysicsBody
---@field cshape CollisionShape
---@field ai SoldierAI
local soldier = {}
soldier.__index = soldier

local PhysicsBody <const> = require("builtin.components.PhysicsBody")
local CollisionShape <const> = require("builtin.components.CollisionShape")
local Entity <const> = require("builtin.entity")
local Chipmunk <const> = require("builtin.chipmunk")
local cpVect <const> = require("builtin.types.cpVect")
local Camp <const> = require("constants.enumerations").Camp
local SoldierAI <const> = require("builtin.components.SoldierAI")

---@param soldier_id integer
---@param camp Camp
function soldier.new(soldier_id, camp)
    local data <const> = require("data.soldiers")[soldier_id]
    if not data then error("invalid soldier id", 2) return nil end

    local self = setmetatable(Entity.new(), soldier)

    -- mass cannot be 0 to avoid NaN position caused by division by zero in velocity physics calculations
    self.body = PhysicsBody.new(self, 1.0)
    self.cshape = CollisionShape.new(self, Chipmunk.cpBoxShapeNew(self.body.m_body, 10, 10, 1.0))

    local mirrowed <const> = camp == Camp.RED and 1.0 or -1.0
    self.body:set_velocity(cpVect.new(data.move_speed * mirrowed, 0.0))

    -- TODO: status camp
    self.ai = SoldierAI.new(self)
    self.ai.m_states.run = true

    return self
end

return soldier

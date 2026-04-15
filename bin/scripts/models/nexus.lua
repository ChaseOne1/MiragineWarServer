---@class Nexus : Entity
---@field stats SoldierStats
---@field body PhysicsBody
---@field cshape CollisionShape
---@field tshape TargetShape
---@field ai SoldierAI
local Nexus = {}
Nexus.__index = Nexus

local SoldierStats <const> = require("builtin.components.SoldierStats")
local PhysicsBody <const> = require("builtin.components.PhysicsBody")
local CollisionShape <const> = require("builtin.components.CollisionShape")
local Entity <const> = require("builtin.entity")
local Chipmunk <const> = require("builtin.chipmunk")
local cpVect <const> = require("builtin.types.cpVect")
local SoldierAI <const> = require("builtin.components.SoldierAI")
local TargetShape <const> = require("builtin.components.TargetShape")
local soldiers <const> = require("protocols.soldiers")
local enumerations <const> = require("constants.enumerations")

---@param camp Camp
---@return Nexus|Entity|nil
function Nexus.new(camp)
    local data <const> = require("data.soldiers")[soldiers.Nexus]

    local self = setmetatable(Entity.new(), Nexus)

    self.stats = SoldierStats.new(self)
    self.stats.move_speed = data.move_speed

    self.ai = SoldierAI.new(self, camp, true)

    -- mass cannot be 0 to avoid NaN position caused by division by zero in velocity physics calculations
    self.body = PhysicsBody.new(self, 1.0)
    self.body:set_type(enumerations.BodyType.CP_BODY_TYPE_STATIC)
    self.cshape = CollisionShape.new(self, Chipmunk.cpCircleShapeNew(self.body.m_body, 8.0, cpVect.new(0.0, 0.0)))

    self.tshape = TargetShape.new(self, Chipmunk.cpCircleShapeNew(self.body.m_body, 20.0, cpVect.new(0.0, 0.0)))

    return self
end

return Nexus

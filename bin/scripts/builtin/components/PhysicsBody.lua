---@class PhysicsBody
local M = { m_body = nil }
local cpVect <const> = require("builtin.types.cpVect")

function M.new(entity, mass)
    error("undefined")
    return M
end

function M.remove(entity) error("undefined") end

function M.has(entity)
    error("undefined")
    return false
end

function M.get(entity)
    error("undefined")
    return M
end

function M:get_position()
    error("undefined")
    return cpVect
end

function M:set_position(cpvect) error("undefined") end

function M:get_velocity()
    error("undefined")
    return cpVect
end

function M:set_velocity(cpvect) error("undefined") end

---@param type BodyType
function M:set_type(type) error("undefined") end

return M

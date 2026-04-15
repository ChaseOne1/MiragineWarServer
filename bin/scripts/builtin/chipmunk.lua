local M = {}

local cpShape <const> = require("builtin.types.cpShape")

---@param body cpBody
---@param width number
---@param height number
---@param radius number
---@return cpShape
function M.cpBoxShapeNew(body, width, height, radius)
    error("undefined")
    return cpShape
end

---@param body cpBody
---@param radius number
---@param offset cpVect
---@return cpShape
function M.cpCircleShapeNew(body, radius, offset)
    error("undefined")
    return cpShape
end

return M

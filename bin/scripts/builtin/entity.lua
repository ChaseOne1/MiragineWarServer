---@class Entity
---@field id integer
local M = {}

---@return Entity
function M.new() return M end

---@return boolean
function M:valid() return false end

function M:destroy() end

return M

local M = {
    SoldierAnim = {
        ANIM_IDLE   = 1,
        ANIM_RUN    = 2,
        ANIM_ATTACK = 3,
        ANIM_DIE    = 4,
        ANIM_NUM    = 4, -- index starts from 1 in lua
    },

    Color = {
        BLACK = { r = 0, g = 0, b = 0, a = 255 },
        WHITE = { r = 255, g = 255, b = 255, a = 255 }
    },

    ---@alias NetMessageID 21|22
    NetMessageID = {
        DISCONNECTION_NOTIFICATION = 21,
        CONNECTION_LOST = 22,
    },

    ---@alias Camp 0|1
    Camp = {
        RED = 0,
        BLUE = 1,
    }
}

return M

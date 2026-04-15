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

    ---@alias Camp 1|2
    Camp = {
        RED = 1,
        BLUE = 2,
    },

    ---@alias BodyType 0|1|2
    BodyType = {
        CP_BODY_TYPE_DYNAMIC = 0,
        CP_BODY_TYPE_KINEMATIC = 1,
        CP_BODY_TYPE_STATIC = 2,
    }
}

return M

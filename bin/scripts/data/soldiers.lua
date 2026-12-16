local soldiers <const> = require("protocols.soldiers")

return {
    -- TODO: delay_attack_after_state_change, attack_effect,
    -- NOTE: the damage is floating between damage[0] and damage[1]
    [soldiers.Nexus]      = { coin = 0,    income = 0,   population = 0, hp = 100,  move_speed = 0.0,  range = { 18.0, 15.0 }, damage = { 5, 5 },     attack_speed = 0.83, ammored = false },
    [soldiers.RECRUIT]    = { coin = 20,   income = 4,   population = 1, hp = 45,   move_speed = 22.5, range = { 18.0, 15.0 }, damage = { 5, 5 },     attack_speed = 0.83, ammored = false },
    [soldiers.VETERAN]    = { coin = 30,   income = 5,   population = 1, hp = 65,   move_speed = 22.5, range = { 18.0, 15.0 }, damage = { 6, 10 },    attack_speed = 0.86, ammored = false },
    [soldiers.ZOMBIE]     = { coin = 35,   income = 6,   population = 1, hp = 125,  move_speed = 22.5, range = { 18.0, 15.0 }, damage = { 16, 16 },   attack_speed = 2.0,  ammored = true },
    [soldiers.SAMURAI]    = { coin = 30,   income = 6,   population = 1, hp = 96,   move_speed = 22.5, range = { 18.0, 15.0 }, damage = { 10, 20 },   attack_speed = 1.3,  ammored = true },
    [soldiers.SWORDSMAN]  = { coin = 40,   income = 7,   population = 1, hp = 100,  move_speed = 22.5, range = { 18.0, 15.0 }, damage = { 10, 20 },   attack_speed = 1.3,  ammored = true },
    [soldiers.NINJA]      = { coin = 45,   income = 8,   population = 1, hp = 100,  move_speed = 32.0, range = { 18.5, 15.0 }, damage = { 22, 10 },   attack_speed = 1.3,  ammored = false },
    [soldiers.SISTER]     = { coin = 45,   income = 8,   population = 1, hp = 75,   move_speed = 22.5, range = { 22.5, 15.0 }, damage = { 11, 12 },   attack_speed = 2.4,  ammored = false },
    [soldiers.ARMOREDMAN] = { coin = 45,   income = 8,   population = 1, hp = 160,  move_speed = 25.0, range = { 18.0, 15.0 }, damage = { 12, 15 },   attack_speed = 1.5,  ammored = true },
    [soldiers.MONK]       = { coin = 100,  income = 15,  population = 2, hp = 225,  move_speed = 26.9, range = { 18.0, 15.0 }, damage = { 18, 38 },   attack_speed = 1.5,  ammored = false },
    [soldiers.VAMPIRE]    = { coin = 125,  income = 19,  population = 2, hp = 140,  move_speed = 22.5, range = { 22.5, 15.0 }, damage = { 11, 42 },   attack_speed = 2.4,  ammored = true },
    [soldiers.KNIGHT]     = { coin = 150,  income = 21,  population = 2, hp = 240,  move_speed = 40.0, range = { 18.0, 15.0 }, damage = { 30, 30 },   attack_speed = 1.0,  ammored = true },
    [soldiers.IMMORTAL]   = { coin = 180,  income = 27,  population = 2, hp = 350,  move_speed = 22.5, range = { 18.0, 15.0 }, damage = { 20, 50 },   attack_speed = 1.45, ammored = true },
    [soldiers.ARCANIST]   = { coin = 220,  income = 33,  population = 2, hp = 210,  move_speed = 22.5, range = { 18.0, 15.0 }, damage = { 50, 25 },   attack_speed = 2.4,  ammored = true },
    [soldiers.GENERAL]    = { coin = 295,  income = 41,  population = 2, hp = 450,  move_speed = 29.5, range = { 18.0, 15.0 }, damage = { 15, 36 },   attack_speed = 1.08, ammored = true },
    [soldiers.DREADLORD]  = { coin = 800,  income = 100, population = 4, hp = 800,  move_speed = 22.5, range = { 18.4, 15.0 }, damage = { 80, 80 },   attack_speed = 1.18, ammored = true },
    [soldiers.HIGHLORD]   = { coin = 1500, income = 160, population = 7, hp = 1200, move_speed = 28.1, range = { 18.5, 15.0 }, damage = { 155, 155 }, attack_speed = 1.59, ammored = true },
}

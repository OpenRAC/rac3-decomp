#include "common.h"

/* localdecomp:start func_L39_00668D60 */
typedef struct Vt_00668D60 { u8 pad0[0x34]; void (*f34)(void *, s32, s32, s32, s32); } Vt_00668D60;
typedef struct Sub_00668D60 { u8 pad0[0x98]; s32 w98; } Sub_00668D60;
typedef struct Ply_00668D60 {
    u8 pad0[0x14];
    Vt_00668D60 *vt;
    u8 pad18[0x1A0A - 0x18];
    u8 b1A0A;
    u8 pad1A0B[0x1A14 - 0x1A0B];
    u8 b1A14;
    u8 pad1A15[0x2524 - 0x1A15];
    Sub_00668D60 *p2524;
    u8 pad2528[0x2534 - 0x2528];
    s32 w2534;
} Ply_00668D60;
typedef struct Obj_00668D60 {
    u8 pad0[0x10];
    u8 pos10[0x24];
    u16 h34;
    u8 pad36[0x96 - 0x36];
    s16 h96;
    s32 w98;
    u8 pad9C[0xA8 - 0x9C];
    u8 bA8;
    u8 padA9;
    s16 hAA;
    u8 padAC[0xBC - 0xAC];
    u8 bBC;
} Obj_00668D60;
typedef struct Tgt_00668D60 {
    u8 pad0[0x20];
    Obj_00668D60 *o20;
    u8 pad24[5];
    u8 b29;
} Tgt_00668D60;
typedef struct Slf_00668D60 {
    u8 pad0[0x270];
    u8 pos270[0x60];
    Obj_00668D60 *moby;
    u8 pad2D4[4];
    Ply_00668D60 *driver;
    Ply_00668D60 *gunner;
    u8 pad2E0[8];
    s32 destroy_time;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 flags;
    u8 pad2FC[0x308 - 0x2FC];
    f32 health;
    u8 pad30C[0x328 - 0x30C];
    s32 w328;
} Slf_00668D60;

extern Tgt_00668D60 *func_L01_00447490(void *, s32, s32);
extern f32 func_L01_004474E8(void *, void *);
extern s32 func_L39_00626998(void *, void *, s32);
extern s32 func_00132100(f32);
extern void func_L39_00667208(void *, u32, s32, s32);
extern s32 func_L39_0061BF68(void *);
extern void func_L01_003F1F20(s32, s32);
extern s32 func_L39_005F3488(s32, s32, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452310(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern u8 D_001A5E38[];
extern s32 D_001A5E3C[];
extern s32 D_001A5DF8[];
extern f32 D_001DAAEC_sda;
extern f32 D_001DAAF0_sda;
__asm__(".extern D_001DAAEC_sda, 4");
__asm__(".extern D_001DAAF0_sda, 4");

/* Handles damage and destruction of a vehicle: ignores hits from the riders' own team, and on
   the console in charge sends the new health (event 15) and the destroy request (event 6). When
   the destruction timer expires it throws the riders out (or kills them), spawns the explosion
   and marks the moby wrecked (state 10). */
void func_L39_00668D60(Slf_00668D60 *vehicle) {
    Tgt_00668D60 *hit;
    f32 damage;
    f32 new_health;
    f32 vec[4];
    Ply_00668D60 *x;
    s32 local_index;

    hit = func_L01_00447490(vehicle->moby, -1, 0);
    if (hit != 0 && hit->o20 != 0) {
        if ((vehicle->driver != 0 && func_L39_00626998(vehicle->driver, hit->o20, 0) == 0) ||
            (vehicle->gunner != 0 && func_L39_00626998(vehicle->gunner, hit->o20, 0) == 0)) {
            vehicle->moby->bA8 = 0xFF;
            return;
        }
    }
    damage = func_L01_004474E8(vehicle->moby, hit);
    if (damage != 0.0f) {
        if ((vehicle->driver == 0 && vehicle->gunner == 0 && D_001A5E38[0] != 0) || (vehicle->driver != 0 && vehicle->driver->b1A14 != 0) ||
            (vehicle->gunner != 0 && vehicle->gunner->b1A14 != 0)) {
            if (hit->b29 >= 3 && (hit->o20 == 0 || hit->o20->hAA != 0x15A5)) {
                damage *= 2.2f;
            }
            new_health = vehicle->health - damage;
            if (vehicle->driver != 0) {
                func_L39_00626998(vehicle->driver, hit->o20, 0);
            }
            if (vehicle->gunner != 0) {
                func_L39_00626998(vehicle->gunner, hit->o20, 0);
            }
            func_L39_00667208(vehicle, func_00132100(new_health), 0xF, -1);
        }
    }
    if (vehicle->health < 0.0f) {
        vehicle->health = 0.0f;
    }
    if (vehicle->health <= 0.0f) {
        func_L39_00667208(vehicle, 0xFFFFFFFF, 6, D_001A5E3C[0]);
    }
    vehicle->moby->bA8 = 0xFF;
    if ((vehicle->moby->bBC == 9 && D_001A5DF8[0] >= vehicle->destroy_time) || (vehicle->moby->bBC == 0xB && vehicle->destroy_time <= 0)) {
        vehicle->moby->w98 = 0;
        vehicle->moby->h34 |= 0x41;
        if (vehicle->driver != 0) {
            local_index = func_L39_0061BF68(vehicle->driver);
            if (local_index >= 0) {
                vehicle->w328 = local_index + 1;
            }
            if (vehicle->flags & 0x4000000) {
                vehicle->driver->vt->f34(vehicle->driver, 0x39, 1, 0, 1);
            } else {
                vehicle->driver->p2524->w98 = 0;
                vehicle->driver->b1A0A = 1;
            }
            if (vehicle->driver->b1A14 != 0) {
                func_L01_003F1F20(0x1C, vehicle->driver->w2534);
            }
        }
        if (vehicle->gunner != 0) {
            local_index = func_L39_0061BF68(vehicle->gunner);
            if (local_index >= 0) {
                vehicle->w328 = local_index + 1;
            }
            if (vehicle->flags & 0x4000000) {
                vehicle->gunner->vt->f34(vehicle->gunner, 0x39, 1, 0, 1);
            } else {
                vehicle->gunner->p2524->w98 = 0;
                vehicle->gunner->b1A0A = 1;
            }
            if (vehicle->gunner->b1A14 != 0) {
                func_L01_003F1F20(0x1C, vehicle->gunner->w2534);
            }
        }
        if (vehicle->moby->hAA == 0x10C2) {
            func_L39_005F3488(0, 0, vehicle->moby, 0x10C2);
        }
        func_0038CF68(vec, vehicle->pos270, 0.10000001f);
        if (vehicle->moby->bBC != 0xB) {
            func_L01_003303B8(vehicle->moby->pos10, 1, 25, 20, 20, 20, 45, 2, 1.5f, 10.0f, D_001DAAEC_sda, D_001DAAF0_sda,
                              0, 0, 0, 0, 1, 0, 0x1010001, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00452310(vehicle->moby, 0x3FF, vec, 1, 35, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
        } else {
            func_L01_00451FE0(vehicle->moby, 0x3FF, vec, 0xFF, 1.0f, 1.5f, 0.5f, 0.75f, 1.0f, 0xB4, 0, 0, 0x23, -1.0f, 1.0f, 1.0f, 0, 3);
        }
        vehicle->moby->bBC = 0xA;
        vehicle->moby->h96 = 0;
    }
}
/* localdecomp:end func_L39_00668D60 */

/* localdecomp:start func_L39_006692A0 */
typedef int Q_006692A0 __attribute__((mode(TI)));
typedef union V_006692A0 {
    Q_006692A0 q;
    f32 f[4];
} V_006692A0;
typedef union Buf_006692A0 {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} Buf_006692A0;
typedef struct Obj_006692A0 {
    u8 pad0[0x10];
    V_006692A0 v10;
    u8 pad20[0xAA - 0x20];
    s16 hAA;
    u8 padAC[0xBC - 0xAC];
    u8 bBC;
    u8 padBD[3];
    V_006692A0 vC0;
    V_006692A0 vD0;
    V_006692A0 vE0;
    V_006692A0 vF0;
} Obj_006692A0;
typedef struct Sub2530_006692A0 { u8 pad0[0x27B]; u8 b27B; } Sub2530_006692A0;
typedef struct Sub2534_006692A0 { u8 pad0[0x1A4]; s32 w1A4; } Sub2534_006692A0;
typedef struct Plr_006692A0 {
    s32 w0;
    u8 pad4[0x20 - 0x4];
    V_006692A0 v20;
    V_006692A0 v30;
    V_006692A0 v40;
    u8 pad50[0xA0 - 0x50];
    V_006692A0 vA0;
    V_006692A0 vB0;
    u8 padC0[0x2CC - 0xC0];
    Obj_006692A0 *p2CC;
    u8 pad2D0[0x2F0 - 0x2D0];
    s32 w2F0;
    u8 pad2F4[0x19E4 - 0x2F4];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x2450 - 0x19E7];
    s32 w2450;
    u8 pad2454[0x2476 - 0x2454];
    u8 b2476;
    u8 pad2477[0x24C9 - 0x2477];
    u8 b24C9;
    u8 pad24CA[0x251C - 0x24CA];
    s32 w251C;
    u8 pad2520[0x252C - 0x2520];
    void *p252C;
    Sub2530_006692A0 *p2530;
    Sub2534_006692A0 *pad;
    u8 pad2538[0x2544 - 0x2538];
    s32 w2544;
    s32 team;
    s32 seat_state;
    s32 w2550;
} Plr_006692A0;
typedef struct Slf_006692A0 {
    u8 pad0[0x2D0];
    Obj_006692A0 *moby;
    u8 pad2D4[4];
    Plr_006692A0 *driver;
    Plr_006692A0 *gunner;
    u8 pad2E0[0x2F8 - 0x2E0];
    s32 flags;
    s16 type;
    u8 pad2FE[0x308 - 0x2FE];
    f32 health;
    u8 pad30C[0x328 - 0x30C];
    s32 w328;
} Slf_006692A0;
typedef struct Ent_006692A0 {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x1C - 0xC];
} Ent_006692A0;
typedef struct Fn_006692A0 {
    u8 pad0[0xC];
    void (*fC)(void *);
    u8 pad10[0x1C - 0x10];
} Fn_006692A0;
typedef struct G_006692A0 {
    u8 pad0[0x16C];
    s32 w16C;
    u8 pad170[0x6AC - 0x170];
    u8 b6AC;
} G_006692A0;
typedef struct Cnt_006692A0 { s32 count; } Cnt_006692A0;

extern u8 D_L39_004997E0[];
extern Cnt_006692A0 *D_L39_00241120;
extern G_006692A0 D_001A5CD0;
extern Ent_006692A0 D_L39_004840A0[];
extern Fn_006692A0 D_L39_0033AB08_006692A0[];

extern Plr_006692A0 *func_L39_0061BF38(s32);
extern void func_L39_00668660(void *, void *, s32);
extern void func_L39_00667700(void *, void *, s32);
extern void func_L01_004606A8(void *);
extern void func_L39_0061CFC8(void *, void *, void *, s32, s32);
extern void func_L39_00621370(void *);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L01_00451F60(s32, s32, s32);

/* Reads the encrypted 32-bit value whose index byte is at q: gathers 8 table bytes chosen by the
   index and address, XORs them with the address and returns the second word, or 0 when the index
   is 0. */
static __inline__ u32 decU_006692A0(u8 *q) {
    Buf_006692A0 buf;
    s32 n, k, m, i;
    u8 *out;
    u32 value;

    if (*q == 0) {
        value = 0;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        out = buf.b;
        for (i = 0; i < 40; i += 5) {
            *out++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        value = buf.w[1];
    }
    return value;
}

/* Reads the encrypted float whose index byte is at q, the same way as the integer read; 0.0 when
   the index is 0. */
static __inline__ f32 decF_006692A0(u8 *q) {
    Buf_006692A0 buf;
    s32 n, k, m, i;
    u8 *out;
    f32 value;

    if (*q == 0) {
        value = 0.0f;
    } else {
        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        out = buf.b;
        for (i = 0; i < 40; i += 5) {
            *out++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        value = buf.f[1];
    }
    return value;
}

/* Returns 1 when the hero's encrypted value at +0x19E6 is 0x14, probably the death state. */
static __inline__ u8 isDead_006692A0(Plr_006692A0 *hero) {
    return decU_006692A0(&hero->b19E6) == 0x14;
}

/* Returns 1 when the hero's +0x2530 object has its byte +0x27B set and the encrypted state at
   +0x19E4 equals st. */
static __inline__ s32 isState_006692A0(Plr_006692A0 *hero, u32 state) {
    u8 result;

    if (hero->p2530 != 0) {
        result = 0;
        if (hero->p2530->b27B != 0 && (decU_006692A0(&hero->b19E4) ^ state) == 0) {
            result |= 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/* Returns 1 when the hero's encrypted float at +0x2476, probably health, is zero or less. */
static __inline__ u8 isDown_006692A0(Plr_006692A0 *hero) {
    f32 zero_value = 0.0f; if (!(decF_006692A0(&hero->b2476) <= zero_value)) return 0; return 1;
}

/* Returns 1 when the hero's encrypted float at +0x2476, probably health, is above zero. */
static __inline__ u8 isAlive_006692A0(Plr_006692A0 *hero) {
    f32 zero_value = 0.0f; if (!(decF_006692A0(&hero->b2476) > zero_value)) return 0; return 1;
}

/* Records the vehicle as the hero's requested one and queues a seat request event for it (side 0
   the driver seat, 1 the gunner seat). Returns 1. */
static __inline__ u8 attach_006692A0(Slf_006692A0 *vehicle, Plr_006692A0 *hero, s32 seat) {
    hero->w2550 = 0;
    hero->p252C = vehicle;
    func_L39_00667208(vehicle, hero->w0, seat, D_001A5CD0.w16C);
    return 1;
}

/* Per-frame seat handling for one vehicle: ejects a local driver who pressed to get out, died or
   is in a blocking state, keeps a seated driver on the vehicle, and sends seat requests for
   local heroes near it who press the button. done is set once a seat action has been taken. */
void func_L39_006692A0(Slf_006692A0 *vehicle, u8 *done) {
    f32 vec[4] __attribute__((aligned(16)));
    Plr_006692A0 *hero;
    s32 local_index;
    s32 i;
    s32 t;

    local_index = func_L39_0061BF68(vehicle->driver);
    if (local_index >= 0) {
        hero = func_L39_0061BF38(local_index);
        if ((hero->w2F0 >= 0x1A && vehicle->moby->bBC != 0xB && (hero->pad->w1A4 & 0x10)) || isDown_006692A0(hero) ||
            (u8)isState_006692A0(hero, 0x31)) {
            func_L39_00668660(vehicle, vec, 1);
            *done = 1;
            vehicle->flags |= 2;
            func_L39_00667700(vehicle, hero, 1);
            func_L01_004606A8(hero->pad);
            vehicle->w328 = local_index + 1;
            if (!(vehicle->flags & 0x10000000)) {
                func_L39_0061CFC8(hero, vec, &hero->vB0, 1, 0);
            }
        } else if (hero->seat_state == 5 || hero->seat_state == 3) {
            if (D_L39_0033AB08_006692A0[vehicle->type].fC != 0) {
                (D_L39_0033AB08_006692A0 + vehicle->type)->fC(vehicle->moby);
            }
            if (!(vehicle->flags & 0x2000000)) {
                hero->w2450 = 0x1D;
            }
            if (!(vehicle->flags & 0x10000000)) {
                hero->vA0.q = vehicle->moby->v10.q;
                hero->vB0.q = vehicle->moby->vF0.q;
                hero->v20.q = vehicle->moby->vC0.q;
                hero->v30.q = vehicle->moby->vD0.q;
                hero->v40.q = vehicle->moby->vE0.q;
                func_L39_00621370(hero);
            }
        }
    }
    for (i = 0; i < D_L39_00241120->count; i++) {
        hero = func_L39_0061BF38(i);
        if (*done == 0 && vehicle->driver == 0 && hero->w251C == 0 && D_001A5CD0.b6AC == 0 &&
            (hero->p2CC == 0 || hero->p2CC->hAA != 0x10C3) && hero->seat_state == 0 &&
            (decU_006692A0(&hero->b19E4) ^ 0x31) != 0 && (decU_006692A0(&hero->b19E4) ^ 0x37) != 0 &&
            ((t = D_L39_004840A0[hero->w2544].w0) == 0 || t == 7) &&
            (vehicle->gunner == 0 || vehicle->gunner->team == hero->team) &&
            isAlive_006692A0(hero) && vehicle->health > 0.0f &&
            (!(vehicle->flags & 0x400) || ((vehicle->flags & 0x100) && hero->team == 0) || ((vehicle->flags & 0x200) && hero->team == 1)) &&
            !isDead_006692A0(hero) &&
            (((vehicle->flags & 0x1000000) && vehicle->moby->v10.f[2] - 2.5f <= hero->vA0.f[2] && hero->vA0.f[2] <= vehicle->moby->v10.f[2] + 3.0f &&
              func_L01_0040E570(&vehicle->moby->v10, &hero->vA0) < 8.0f) ||
             (!(vehicle->flags & 0x1000000) && vehicle->moby->v10.f[2] - 2.5f <= hero->vA0.f[2] && hero->vA0.f[2] <= vehicle->moby->v10.f[2] + 3.0f &&
              func_L01_0040E570(&vehicle->moby->v10, &hero->vA0) < 20.0f))) {
            D_L39_004840A0[hero->w2544].w0 = 7;
            D_L39_004840A0[hero->w2544].w8 = 10;
            D_L39_004840A0[hero->w2544].w4 = 0;
            if (vehicle->flags & 0x1000000) {
                func_L01_00451F60(0x8C5, 4, hero->b24C9);
            } else {
                func_L01_00451F60(0x8C2, 4, hero->b24C9);
            }
            if (hero->pad->w1A4 & 0x10) {
                hero->seat_state = 1;
                attach_006692A0(vehicle, hero, 0);
            }
        }
        /* The gunner seat is offered only to the driver's team. */
        if (vehicle->driver != 0 && D_001A5CD0.b6AC == 0 && !(vehicle->flags & 0x100000) && vehicle->driver->team == hero->team &&
            (hero->p2CC == 0 || hero->p2CC->hAA != 0x10C3) && vehicle->gunner == 0 &&
            (decU_006692A0(&hero->b19E4) ^ 0x31) != 0 && (decU_006692A0(&hero->b19E4) ^ 0x37) != 0 && hero->seat_state == 0 &&
            isAlive_006692A0(hero) && vehicle->health > 0.0f &&
            (!(vehicle->flags & 0x400) || ((vehicle->flags & 0x100) && hero->team == 0) || ((vehicle->flags & 0x200) && hero->team == 1)) &&
            !isDead_006692A0(hero) &&
            ((t = D_L39_004840A0[hero->w2544].w0) == 0 || t == 7) &&
            vehicle->moby->v10.f[2] - 2.5f <= hero->vA0.f[2] && hero->vA0.f[2] <= vehicle->moby->v10.f[2] + 3.0f &&
            func_L01_0040E570(&vehicle->moby->v10, &hero->vA0) < 20.0f) {
            D_L39_004840A0[hero->w2544].w0 = 7;
            D_L39_004840A0[hero->w2544].w8 = 10;
            D_L39_004840A0[hero->w2544].w4 = 0;
            func_L01_00451F60(0x8C3, 4, hero->b24C9);
            if (hero->pad->w1A4 & 0x10) {
                hero->seat_state = 2;
                *done = attach_006692A0(vehicle, hero, 1);
            }
        }
        if (vehicle->driver == hero && (hero->pad->w1A4 & 2) && (vehicle->moby->hAA == 0x107C || vehicle->moby->hAA == 0x107E) &&
            vehicle->moby->bBC != 0xB && vehicle->moby->bBC != 10 && hero->seat_state != 3 && vehicle->gunner == 0) {
            hero->seat_state = 3;
            *done = attach_006692A0(vehicle, hero, 1);
        }
        if (vehicle->gunner == hero && hero->w251C == 0 && (hero->pad->w1A4 & 2) && vehicle->moby->bBC != 0xB &&
            vehicle->moby->bBC != 10 && hero->seat_state != 4 && (vehicle->moby->hAA == 0x107C || vehicle->moby->hAA == 0x107E) &&
            vehicle->driver == 0) {
            hero->seat_state = 4;
            *done = attach_006692A0(vehicle, hero, 0);
        }
    }
}
/* localdecomp:end func_L39_006692A0 */

/* localdecomp:start func_L39_0066A028 */
typedef int u128_t __attribute__((mode(TI)));
typedef union Vec_0066A028 {
    u128_t q;
    f32 f[4];
} Vec_0066A028;
typedef union Buf_0066A028 {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} Buf_0066A028;
typedef struct S_0066A028 { s32 a, b, c, d, e, f, g; } S_0066A028;
typedef struct Ent_0066A028 {
    s32 a, b, c, d, e;
    void (*f)(void *);
    s32 g;
} Ent_0066A028;
typedef struct Tgt_0066A028 {
    u8 pad0[0x10];
    u128_t q10;
    u8 pad20[0xBC - 0x20];
    u8 bBC;
    u8 padBD[3];
    u128_t qC0;
    u128_t qD0;
    u128_t qE0;
    u128_t qF0;
} Tgt_0066A028;
typedef struct Obj_0066A028 {
    u8 pad0[0x210];
    Vec_0066A028 q210;
    Vec_0066A028 q220;
    u8 pad230[0x2D0 - 0x230];
    Tgt_0066A028 *moby;
    u8 pad2D4[0x2E4 - 0x2D4];
    s32 aim_send_time;
    u8 pad2E8[0x2F8 - 0x2E8];
    s32 flags;
    s16 type;
    u8 pad2FE[0x328 - 0x2FE];
    s32 w328;
} Obj_0066A028;
typedef struct Sub2530_0066A028 {
    u8 pad0[0x27B];
    u8 b27B;
} Sub2530_0066A028;
typedef struct Sub2534_0066A028 {
    u8 pad0[0x1A4];
    s32 w1A4;
} Sub2534_0066A028;
typedef struct Ply_0066A028 {
    u8 pad0[0x20];
    u128_t q20;
    u128_t q30;
    u128_t q40;
    u8 pad50[0xA0 - 0x50];
    u128_t qA0;
    u128_t qB0;
    u8 padC0[0x2F0 - 0xC0];
    s32 w2F0;
    u8 pad2F4[0x19E4 - 0x2F4];
    u8 b19E4;
    u8 pad19E5[0x1A14 - 0x19E5];
    u8 b1A14;
    u8 pad1A15[0x2450 - 0x1A15];
    s32 w2450;
    u8 pad2454[0x2476 - 0x2454];
    u8 b2476;
    u8 pad2477[0x24C9 - 0x2477];
    u8 b24C9;
    u8 pad24CA[0x2528 - 0x24CA];
    Obj_0066A028 *vehicle;
    u8 pad252C[4];
    Sub2530_0066A028 *p2530;
    Sub2534_0066A028 *p2534;
    u8 pad2538[0x254C - 0x2538];
    s32 seat_state;
} Ply_0066A028;

extern u8 D_L39_004997E0[];
extern S_0066A028 D_L39_0033AB08[];
extern void func_L39_00621370(void *);
extern void func_L01_004606A8(void *);
extern void func_L39_00668660(void *, void *, s32);
extern void func_L39_006673E8(void *, void *, s32);
extern void func_L39_0061CFC8(void *, void *, void *, s32, s32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L39_006670C0(void *, s32, s32, s32, s32);

/* Reads the encrypted 32-bit value whose index byte is at q: gathers 8 table bytes chosen by the
   index and address, XORs them with the address and returns the second word, or 0 when the index
   is 0. */
static __inline__ u32 DecU_0066A028(u8 *q) {
    Buf_0066A028 buf;
    u32 value;

    if (*q == 0) {
        value = 0;
    } else {
        u32 x;
        s32 n = *q;
        s32 k = ((u32)q - n) & 7;
        s32 m = n + 1;
        s32 i;
        u8 *out = buf.b;

        for (i = 0; i < 40; i += 5) {
            *out++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        buf.w[0] = x;
        buf.w[1] ^= x;
        value = buf.w[1];
    }
    return value;
}

/* Reads the encrypted float whose index byte is at q, the same way as the integer read; 0.0 when
   the index is 0. */
static __inline__ f32 DecF_0066A028(u8 *q) {
    Buf_0066A028 buf;
    u32 x;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *out;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    x = buf.w[0] ^ (u32)q;
    buf.w[0] = x;
    buf.w[1] ^= x;
    return buf.f[1];
}

/* Returns 1 when the encrypted float at q is at most v. */
static __inline__ s32 LeF_0066A028(u8 *q, f32 limit) {
    return DecF_0066A028(q) <= limit;
}

/* Per-frame update of a local hero in the gunner seat: runs the vehicle class's callback, holds
   the hero on the vehicle, lets him out (exit button, death or blocking state, unless done is
   set), and sends the aim vector when it has changed, at most every 0x39 frames. */
void func_L39_0066A028(Ply_0066A028 *hero, s32 done) {
    Obj_0066A028 *vehicle;
    Vec_0066A028 exit_pos;
    s32 now;
    u8 in_vehicle_state;

    if (hero->seat_state != 6) {
        return;
    }
    vehicle = hero->vehicle;
    if (vehicle == 0) {
        return;
    }
    if (D_L39_0033AB08[vehicle->type].f != 0) {
        ((Ent_0066A028 *)D_L39_0033AB08)[vehicle->type].f(vehicle->moby);
    }
    if (hero->b1A14 == 0) {
        return;
    }
    now = D_001A5DF8[0];
    if (!(vehicle->flags & 0x8000000)) {
        hero->w2450 = 0x1D;
    }
    hero->qA0 = vehicle->moby->q10;
    hero->qB0 = vehicle->moby->qF0;
    hero->q20 = vehicle->moby->qC0;
    hero->q30 = vehicle->moby->qD0;
    hero->q40 = vehicle->moby->qE0;
    func_L39_00621370(hero);
    if (done == 0 && vehicle->moby->bBC != 0xB) {
        if ((hero->w2F0 >= 0x1A && (hero->p2534->w1A4 & 0x10)) || (u8)LeF_0066A028(&hero->b2476, 0.0f) || (in_vehicle_state = (hero->p2530 != 0 ? (hero->p2530->b27B != 0 && (DecU_0066A028(&hero->b19E4) ^ 0x31) == 0) : 0))) {
            func_L01_004606A8(hero->p2534);
            vehicle->w328 = hero->b24C9 + 1;
            func_L39_00668660(vehicle, &exit_pos, 0);
            func_L39_006673E8(vehicle, hero, 1);
            func_L39_0061CFC8(hero, &exit_pos, &hero->qB0, 1, 0);
        }
    }
    if (now >= vehicle->aim_send_time + 0x39) {
        if (func_0038DBA0(vehicle->q220.f[0], vehicle->q210.f[0]) > 0.03f ||
            func_0038DBA0(vehicle->q220.f[1], vehicle->q210.f[1]) > 0.03f ||
            func_0038DBA0(vehicle->q220.f[2], vehicle->q210.f[2]) > 0.03f) {
            vehicle->aim_send_time = now;
            func_L39_006670C0(vehicle, now, 0, 0, 1);
            vehicle->q220 = vehicle->q210;
        }
    }
}
/* localdecomp:end func_L39_0066A028 */

#include "common.h"

/* localdecomp:start func_L39_00629DE0 */
/* from this file's func_L39_0055AD78 loop (L39_005598D8.c) */
typedef struct {
    u8 pad0[0xB8];
    f32 fB8;
    u8 padBC[0x3E4 - 0xBC];
    s16 h3E4;
    u8 pad3E6;
    u8 b3E7;
    u8 pad3E8[0x1310 - 0x3E8];
    s32 w1310;
    u8 pad1314[0x19E4 - 0x1314];
    u8 b19E4;
    u8 pad19E5[0x1A06 - 0x19E5];
    u8 b1A06;
} Obj_00629DE0;
extern u8 D_L39_004997E0[];
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L39_006212E8(void *);
extern void func_L39_00632D78(void *, s32, f32);
extern f32 func_L39_00633C78(void *, void *, s32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);

/* Returns which way the hero pushes the stick relative to where he faces: 0 and 1 the two sides
   (probably left and right), 2 ahead, 3 behind. While strafing it uses the side already stored
   at +0x3E7. */
s32 func_L39_00629DE0(Obj_00629DE0 *hero) {
    s32 direction = 2;
    f32 relative_angle;
    if (hero->h3E4 != 0 || (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, *(s32 *)((u8 *)hero + 0x2534)) != 0 && func_L39_006212E8(hero) != 10)) {
        u8 *state_handle = &hero->b19E4;
        s32 state = 0;
        long handle_value = *state_handle;
        if (handle_value != 0) {
            u32 buf[2];
            u8 *out;
            s32 i;
            s32 column;
            s32 rotation;
            s32 slot = *state_handle;
            column = slot + 1;
            rotation = ((s32)state_handle - slot) & 7;
            out = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
            }
            buf[0] ^= (u32)state_handle;
            buf[1] ^= buf[0];
            state = buf[1];
        }
        if ((state ^ 0x10) != 0) {
            u8 side = hero->b3E7;
            if (side == 0) {
                direction = 0;
            } else if (side == 3) {
                direction = 3;
            } else {
                direction = (side == 2) ? 2 : 1;
            }
            return direction;
        }
    }
    func_L39_00632D78(hero, 0, 1.0f);
    if (hero->b1A06 != 0) {
        relative_angle = func_L39_00633C78(hero, (u8 *)hero + 0xFC0, 0);
    } else {
        relative_angle = func_0038DB00(*(f32 *)((u8 *)hero + 0xFD0), hero->fB8);
    }
    if (func_0038DBA0(relative_angle, 3.1415927f) < 0.7853982f) {
        direction = 3;
    } else if (func_0038DBA0(relative_angle, -1.5707964f) < 0.7853982f) {
        direction = 1;
    } else if (func_0038DBA0(relative_angle, 1.5707964f) < 0.7853982f) {
        direction = 0;
    }
    return direction;
}
/* localdecomp:end func_L39_00629DE0 */

/* localdecomp:start func_L39_00629FE0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00629FE0;
typedef struct {
    u8 pad0[0x1C];
    s32 cuboid;
    f32 max_range;
} P_00629FE0;
typedef struct {
    u8 pad0[0x10];
    V_00629FE0 pos;
    u8 pad20[0x31 - 0x20];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    P_00629FE0 *p68;
} E_00629FE0;
extern E_00629FE0 *D_L39_00264B68[];
extern f32 func_0038CF00(void *, void *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L39_00639350(u8 *, void *, s32 *, f32, f32, f32, f32);

/* Picks the hero's auto-aim target from the 32-entry target list: the best-scoring moby in
   range, height and aiming cone that is inside its required area, then stores it at +0x15E0 and
   sets +0x15EE when nothing blocks the line to it. */
void func_L39_00629FE0(u8 *hero, s32 wide_cone) {
    E_00629FE0 *target;
    E_00629FE0 *best_target;
    f32 best_score;
    s32 i;

    hero[0x15EE] = 0;
    best_score = 1e8f;
    best_target = 0;
    for (i = 0; i < 32 && (target = D_L39_00264B68[i]) != 0; i++) {
        P_00629FE0 *target_vars;
        f32 distance;
        f32 cone_a, cone_b;
        f32 score;
        f32 range;
        f32 own_range;
        f32 yaw;
        s32 rejected;
        u32 state;
        if (target->h34 & 1) {
            continue;
        }
        if (*(f32 *)(hero + 0xA8) - target->pos.z > 3.0f) {
            continue;
        }
        target_vars = target->p68;
        distance = func_0038CF00(hero + 0xA0, &target->pos);
        if (target_vars->max_range != 0.0f && distance > target_vars->max_range) {
            continue;
        }
        if (distance > 16.0f) {
            continue;
        }
        cone_a = 0.7853982f;
        {
            u8 *q = hero + 0x19E4;
            u8 buf[16];
            s32 n, k, m, j;
            u8 *bp;
            if (*q == 0) {
                state = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                bp = buf;
                for (j = 0; j < 40; j += 5) {
                    *bp++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
                }
                ((u32 *)buf)[0] ^= (u32)q;
                ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
                state = ((u32 *)buf)[1];
            }
        }
        if ((state ^ 0x2C) == 0 || wide_cone != 0) {
            cone_a = 1.4835298f;
        }
        cone_b = 0.7853982f;
        {
            u8 *q = hero + 0x19E4;
            u8 buf[16];
            s32 n, k, m, j;
            u8 *bp;
            if (*q == 0) {
                state = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                bp = buf;
                for (j = 0; j < 40; j += 5) {
                    *bp++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
                }
                ((u32 *)buf)[0] ^= (u32)q;
                ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
                state = ((u32 *)buf)[1];
            }
        }
        if ((state ^ 0x2C) == 0 || wide_cone != 0) {
            cone_b = 1.4835298f;
        }
        {
            u8 *q = hero + 0x19E4;
            u8 buf[16];
            s32 n, k, m, j;
            u8 *bp;
            if (*q == 0) {
                state = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                bp = buf;
                for (j = 0; j < 40; j += 5) {
                    *bp++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
                }
                ((u32 *)buf)[0] ^= (u32)q;
                ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
                state = ((u32 *)buf)[1];
            }
        }
        if ((state ^ 1) == 0) {
            cone_b = 0.08726646f;
            cone_a = cone_b;
        } else {
        {
            u8 *q = hero + 0x19E4;
            u8 buf[16];
            s32 n, k, m, j;
            u8 *bp;
            if (*q == 0) {
                state = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                m = n + 1;
                bp = buf;
                for (j = 0; j < 40; j += 5) {
                    *bp++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
                }
                ((u32 *)buf)[0] ^= (u32)q;
                ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
                state = ((u32 *)buf)[1];
            }
        }
        if ((state ^ 0x1D) == 0 || hero[0x24FE] != 0) {
            cone_b = 0.08726646f;
            cone_a = cone_b;
        }
        }
        own_range = target_vars->max_range;
        yaw = *(f32 *)(hero + 0xB8);
        range = 16.0f;
        if (own_range != 0.0f) {
            range = own_range;
        }
        score = func_L39_00639350(hero, target, &rejected, yaw, range, cone_a, cone_b);
        if (rejected != 0) {
            continue;
        }
        if (target->b31 == 0) {
            score += 10.0f;
        }
        if (target_vars->cuboid >= 0 && func_00382380(hero + 0xA0, target_vars->cuboid, 0) != 0) {
            continue;
        }
        if (score < best_score) {
            best_score = score;
            best_target = target;
        }
    }
    *(E_00629FE0 **)(hero + 0x15E0) = best_target;
    if (best_target != 0) {
        V_00629FE0 from;
        V_00629FE0 to;
        from = *(V_00629FE0 *)(hero + 0xA0);
        from.z += 0.5f;
        to = best_target->pos;
        if (func_003D3CB0(&from, &to, 2, best_target, 0) == 0) {
            if (*(s32 *)(hero + 0x2CC) != 0) {
                to.z = from.z;
                if (func_003D3CB0(&from, &to, 4, *(void **)(hero + 0x2524), 0) != 0) {
                    return;
                }
            }
            *(f32 *)(hero + 0x15E8) = best_score;
            hero[0x15EE] = 1;
        }
    }
}
/* localdecomp:end func_L39_00629FE0 */

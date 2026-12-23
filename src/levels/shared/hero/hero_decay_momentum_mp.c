#include "common.h"

/* localdecomp:start func_L39_0062D0C8 */
/* log:
 * v1: vec_add_ab + qzero from vu0.h
 */
#include "vu0.h"

extern f32 func_L39_006325D8(void *, void *);
extern void func_L39_00632558(void *, void *, void *, f32);
extern void func_L39_00632298(void *, void *, void *, f32);

/* Shortens the horizontal momentum kept at +0x190 by decel and adds what is left to the
   velocity; once it is under 0.001 the vector is cleared. */
void func_L39_0062D0C8(u8 *hero, f32 decel) {
    u8 *momentum = hero + 0x190;
    f32 speed = func_L39_006325D8(hero, momentum);
    f32 new_speed;

    if (0.001f < speed) {
        func_L39_00632558(hero, momentum, momentum, 0.0f);
        new_speed = speed - decel;
        if (new_speed < 0.0f) {
            new_speed = 0.0f;
        }
        func_L39_00632298(hero, momentum, momentum, new_speed);
        vec_add_ab(hero + 0x120, hero + 0x120, momentum);
    } else {
        qzero(momentum);
    }
}
/* localdecomp:end func_L39_0062D0C8 */

/* localdecomp:start func_L39_0062D190 */
#include "vu0.h"

typedef int q_0062D190 __attribute__((mode(TI)));

typedef union {
    q_0062D190 q;
    u8 b[8];
    u32 w[2];
} Buf_0062D190;

typedef struct {
    u8 pad0[0x120];
    vu0_v4 velocity;
    u8 pad130[0x1A4 - 0x130];
    f32 f1A4;
    f32 f1A8;
    u8 pad1AC[0x216 - 0x1AC];
    u8 b216;
    u8 pad217[0x2DA - 0x217];
    s16 h2DA;
    u8 pad2DC[0x3E4 - 0x2DC];
    s16 h3E4;
    u8 pad3E6[0xFB0 - 0x3E6];
    f32 target_speed;
    f32 speed;
    u8 padFB8[0xFC0 - 0xFB8];
    q_0062D190 move_vector;
    f32 move_angle;
    u8 padFD4[0x1310 - 0xFD4];
    s32 w1310;
    u8 pad1314[0x1534 - 0x1314];
    s16 h1534;
    u8 pad1536[0x15A0 - 0x1536];
    q_0062D190 q15A0;
    u8 pad15B0[0x19E4 - 0x15B0];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1A06 - 0x19E7];
    u8 b1A06;
    u8 pad1A07[0x2534 - 0x1A07];
    s32 w2534;
} G_0062D190;

extern u8 D_L39_004997E0[];
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CED8(void *);
extern void func_0038CFB8(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_L39_00632818(void *, void *);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 func_L39_006212E8(void *);
extern f32 func_L39_006325D8(void *, void *);
extern void func_L39_00632558(void *, void *, void *, f32);
extern void func_L39_00632298(void *, void *, void *, f32);

/* Steers the hero's velocity toward the stick's target (move angle and target speed, or the move
   vector under other gravity) by at most accel a tick, up to 3 times that when turning against
   it, and updates his current speed at +0xFB4. */
void func_L39_0062D190(G_0062D190 *hero, f32 accel) {
    vu0_v4 target;
    Buf_0062D190 tmp;
    vu0_v4 flat_velocity;
    f32 move_angle;
    f32 factor;
    f32 target_length;
    f32 velocity_length;

    switch (hero->b1A06) {
    case 0:
        move_angle = hero->move_angle;
        factor = hero->target_speed;
        {
            u8 *handle = &hero->b19E6;
            u32 value;
            if (*handle == 0) {
                value = 0;
            } else {
                u32 accel;
                u32 word;
                s32 slot;
                s32 rotation;
                s32 column;
                s32 i;
                u8 *out;

                slot = *handle;
                rotation = ((u32)handle - slot) & 7;
                column = slot + 1;
                out = tmp.b;
                for (i = 0; i < 40; i += 5) {
                    *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
                }
                accel = tmp.w[0] ^ (u32)handle;
                word = tmp.w[1] ^ accel;
                tmp.w[0] = accel;
                tmp.w[1] = word;
                value = word;
            }
            if ((value ^ 4) == 0 && hero->h1534 != 0 && hero->b216 != 0) {
                factor = 0.10000001f;
            }
        }
        if (hero->h2DA != 0) {
            {
                u8 *handle = &hero->b19E4;
                u32 value;
                if (*handle == 0) {
                    value = 0;
                } else {
                    u32 accel;
                    u32 word;
                    s32 slot;
                    s32 rotation;
                    s32 column;
                    s32 i;
                    u8 *out;

                    slot = *handle;
                    rotation = ((u32)handle - slot) & 7;
                    column = slot + 1;
                    out = tmp.b;
                    for (i = 0; i < 40; i += 5) {
                        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
                    }
                    accel = tmp.w[0] ^ (u32)handle;
                    word = tmp.w[1] ^ accel;
                    tmp.w[0] = accel;
                    tmp.w[1] = word;
                    value = word;
                }
                if ((value ^ 0xE) == 0 && 0.020000001f < factor) {
                    factor = 0.020000001f;
                }
            }
        }
        target.x = func_0038D098(move_angle) * factor;
        target.y = func_0038D0B0(move_angle) * factor;
        target.z = hero->velocity.z;
        factor = -(hero->velocity.x * target.x + hero->velocity.y * target.y);
        target_length = func_0038CED8(&target);
        velocity_length = func_0038CED8(&hero->velocity);
        if (target_length == 0.0f || velocity_length == 0.0f) {
            factor = 0.0f;
        } else {
            factor /= target_length;
            factor /= velocity_length;
        }
        factor += 1.0f;
        factor *= 1.5f;
        if (3.0f < factor) {
            factor = 3.0f;
        }
        if (factor < 1.0f) {
            factor = 1.0f;
        }
        vec_sub_ab(&target, &target, &hero->velocity);
        accel *= factor;
        if (accel < func_0038CED8(&target)) {
            func_0038CFB8(&target, &target, accel);
        }
        vec_add_ab(&hero->velocity, &hero->velocity, &target);
        tmp.q = hero->q15A0;
        hero->speed = hero->f1A8 - func_L39_00632818(hero, &tmp);
        if (hero->h3E4 != 0 ||
            (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->w2534) != 0 && func_L39_006212E8(hero) != 10)) {
            {
                u8 *handle = &hero->b19E4;
                u32 value;
                if (*handle == 0) {
                    value = 0;
                } else {
                    u32 accel;
                    u32 word;
                    s32 slot;
                    s32 rotation;
                    s32 column;
                    s32 i;
                    u8 *out;

                    slot = *handle;
                    rotation = ((u32)handle - slot) & 7;
                    column = slot + 1;
                    out = tmp.b;
                    for (i = 0; i < 40; i += 5) {
                        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
                    }
                    accel = tmp.w[0] ^ (u32)handle;
                    word = tmp.w[1] ^ accel;
                    tmp.w[0] = accel;
                    tmp.w[1] = word;
                    value = word;
                }
                if ((value ^ 0x10) != 0) {
                    hero->speed = hero->f1A4;
                }
            }
        }
        break;
    case 1:
    case 2:
        tmp.q = hero->move_vector;
        factor = hero->target_speed;
        func_L39_00632558(hero, &target, &tmp, 0.0f);
        func_0038CF68(&target, &target, factor);
        func_L39_00632558(hero, &flat_velocity, &hero->velocity, 0.0f);
        factor = -func_0038CE68(&flat_velocity, &target);
        target_length = func_L39_006325D8(hero, &target);
        velocity_length = func_L39_006325D8(hero, &hero->velocity);
        if (target_length == 0.0f || velocity_length == 0.0f) {
            factor = 0.0f;
        } else {
            factor /= target_length;
            factor /= velocity_length;
        }
        factor += 1.0f;
        factor *= 1.5f;
        if (3.0f < factor) {
            factor = 3.0f;
        }
        if (factor < 1.0f) {
            factor = 1.0f;
        }
        vec_sub_ab(&target, &target, &hero->velocity);
        func_L39_00632558(hero, &target, &target, 0.0f);
        accel *= factor;
        if (accel < func_L39_006325D8(hero, &target)) {
            func_L39_00632298(hero, &target, &target, accel);
        }
        vec_add_ab(&hero->velocity, &hero->velocity, &target);
        hero->speed = hero->f1A8;
        if (hero->h3E4 != 0 ||
            (hero->w1310 == 1 && func_L01_004606E8(0x28, 2, 0, hero->w2534) != 0 && func_L39_006212E8(hero) != 10)) {
            {
                u8 *handle = &hero->b19E4;
                Buf_0062D190 tmp;
                u32 value;
                if (*handle == 0) {
                    value = 0;
                } else {
                    u32 accel;
                    u32 word;
                    s32 slot;
                    s32 rotation;
                    s32 column;
                    s32 i;
                    u8 *out;

                    slot = *handle;
                    rotation = ((u32)handle - slot) & 7;
                    column = slot + 1;
                    out = tmp.b;
                    for (i = 0; i < 40; i += 5) {
                        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
                    }
                    accel = tmp.w[0] ^ (u32)handle;
                    word = tmp.w[1] ^ accel;
                    tmp.w[0] = accel;
                    tmp.w[1] = word;
                    value = word;
                }
                if ((value ^ 0x10) != 0) {
                    hero->speed = hero->f1A4;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L39_0062D190 */

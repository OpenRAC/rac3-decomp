#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_003B2158 (src/levels/shared/L03_003B1E38.c). */
#include "common.h"

/* localdecomp:start func_L03_003B06A0 */
#include "vu0.h"

typedef int Q_003B2158 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x80];
    vu0_v4 position;
    u8 pad90[0x50];
    vu0_v4 direction;
    u8 padF0[0x20];
    vu0_v4 velocity;
} HeroAim_003B06A0;
extern HeroAim_003B06A0 hero_us;
extern u8 hero_pickup_point_us[];
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_00388770(void *);
extern s32 func_00388398(void *);
extern f32 func_003893C8(f32, f32);
extern f32 func_003887A0(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* PROVISIONAL, VU0 j-constraint form. Both paths share the vector subtraction. */
static __inline__ void aim_load_target_003B2158(vu0_q *x, vu0_q *y, const void *a, const void *b) {
    __asm__("lqc2 %1, %3\n\tlqc2 %0, %2"
            : "=j"(*x), "=j"(*y) : "m"(*(const vu0_v4 *)a), "m"(*(const vu0_v4 *)b));
}

static __inline__ void aim_load_adjusted_003B2158(vu0_q *x, vu0_q *y, const void *a, const void *b) {
    __asm__("lqc2 %0, %2\n\tlqc2 %1, %3"
            : "=j"(*x), "=j"(*y) : "m"(*(const vu0_v4 *)a), "m"(*(const vu0_v4 *)b));
}

void moby_look_at_hero_us(void *arg) {
    u8 *s = arg;
    u8 *t;
    f32 k1;
    f32 k2;
    f32 dir[4];
    f32 tgt[4];
    f32 pos[4];
    f32 ang;
    f32 yaw;
    f32 pitch;

    t = *(u8 **)(s + 0x68);
    k1 = 0.02f;
    k2 = 0.3f;
    if (s[0x42] == 2) {
        yaw = 0.0f;
        pitch = yaw;
    } else {
        vu0_q x, y, result;
        if (*(s32 *)(t + 0x128) != 0) {
            aim_load_target_003B2158(&x, &y, t + 0x100, s + 0x10);
        } else {
            if (func_00388800(s + 0x10, &hero_us.position) < 8.0f) {
                ang = func_00388A28(hero_us.direction.x - *(f32 *)(s + 0x10), hero_us.direction.y - *(f32 *)(s + 0x14));
                if (func_00389468(*(f32 *)(s + 0xF8), ang) < 1.5707964f) {
                    if (func_00388770(&hero_us.velocity) > 0.01f) {
                        *(s32 *)(t + 0x114) = 120;
                    } else {
                        func_00388398(t + 0x114);
                    }
                    goto timer;
                }
            }
            if (*(s32 *)(t + 0x114) != 0) {
                *(s32 *)(t + 0x114) = 0;
                *(Q_003B2158 *)(t + 0x100) = *(Q_003B2158 *)hero_pickup_point_us;
            }
        timer:
            if (func_00388398(t + 0x118)) {
                vec_add_ab(t + 0x100, s + 0x10, s + 0xC0);
            }
            if (*(s32 *)(t + 0x114) != 0) {
                k1 = 0.04f;
                k2 = 0.3f;
                *(Q_003B2158 *)tgt = *(Q_003B2158 *)hero_pickup_point_us;
            } else {
                *(Q_003B2158 *)tgt = *(Q_003B2158 *)(t + 0x100);
            }
            *(Q_003B2158 *)pos = *(Q_003B2158 *)(s + 0x10);
            pos[2] += 2.0f;
            aim_load_adjusted_003B2158(&x, &y, tgt, pos);
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(result) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dir) : "j"(result));
        yaw = func_003893C8(func_00388A28(dir[0], dir[1]), *(f32 *)(s + 0xF8));
        pitch = -func_00388A28(func_003887A0(dir), dir[2]);
    }
    if (yaw > 1.2217305f) {
        yaw = 1.2217305f;
    } else if (yaw < -1.2217305f) {
        yaw = -1.2217305f;
    }
    if (pitch > 0.5235988f) {
        pitch = 0.5235988f;
    } else if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    *(f32 *)(t + 0x68) = yaw * 0.8f;
    *(f32 *)(t + 0xE8) = yaw * 0.2f;
    *(f32 *)(t + 0x64) = pitch;
    joint_layer_drive(s, t, 0, k1, k2);
    joint_layer_drive(s, t + 0x80, 1, k1, k2);
}
/* localdecomp:end func_L03_003B06A0 */

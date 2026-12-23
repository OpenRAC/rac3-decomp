#include "common.h"

typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; void *w68; } M_3D5548;
typedef struct {
    void (*fn0)(void *);
} Iface;
typedef struct {
    char pad0[0x30];
    int timer;
    char pad34[0x3E - 0x34];
    unsigned char b62;
    char pad3F[0x40 - 0x3F];
    float f64;
} Vars;
typedef struct {
    char pad0[0x30];
    unsigned char b48;
    char pad31[0x32 - 0x31];
    short h50;
} Obj;

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L12_003D4B18.c, which this file was cut from */
extern f32 func_0038CEA8(void *);

/* localdecomp:start func_L12_003D5210 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D5210;
__asm__(".extern D_L12_001DEF6C, 4");
extern f32 D_L12_001DEF6C;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_004669B0(void *, s32, void *, u32, s32, f32, f32, f32, f32);
extern void func_L01_004668A0(void *, void *, s32, s32, s32, f32);

/* Spawns the rocket's exhaust for one frame: a smoke puff behind it and a second, grey puff
   halfway along the distance it travels. */
void func_L12_003D5210(u8 *moby, void *velocity, V4_003D5210 *next_pos) {
    V4_003D5210 next;
    V4_003D5210 smoke_velocity;
    V4_003D5210 smoke_pos;
    V4_003D5210 half_step;
    s32 shade;
    u32 color;
    f32 speed;
    f32 size;

    next = *next_pos;
    smoke_pos = *(V4_003D5210 *)(moby + 0x10);
    func_0038CE20(&smoke_pos, moby + 0xC0, -1.2f);
    vec_add_ab(&smoke_pos, &smoke_pos, moby + 0x10);
    speed = func_0038CEA8(velocity) * D_L12_001DEF6C;
    func_0038CE20(&smoke_velocity, moby + 0xC0, speed);
    shade = func_00382498(0x20, 0x40);
    color = 0x7F000000 | ((shade + 8) << 16) | (shade << 8) | shade;
    func_L01_004669B0(&smoke_pos, func_00382498(0, 2) - 1, &smoke_velocity, color, 0, 0.25f, 0.8f, 1.01f, func_003824E0(0.75f, 1.0f) * 210000.0f);
    vec_sub_ba(&half_step, moby + 0x10, &next);
    func_0038CE20(&half_step, &half_step, 0.5f);
    vec_add_ab(&smoke_pos, &smoke_pos, &half_step);
    shade = func_00382498(0x40, 0x80);
    color = 0x40000000 | (shade << 16) | (shade << 8) | shade;
    size = func_003824E0(1.25f, 1.75f) * 210000.0f;
    func_L01_004668A0(&smoke_pos, &smoke_velocity, color, 0x101010, (func_00382498(0x19, 0x1E) * 5 + 2) / 6, size);
}
/* localdecomp:end func_L12_003D5210 */

/* localdecomp:start func_L12_003D5418 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003D5418;

extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00448690(void *, s32, f32, f32);
extern void func_0038D308(void *, void *);
extern void func_0038CE20(void *, void *, f32);

/* Steers the rocket toward a point: eases its pitch and yaw at speed (faster for pitch in states
   2 and 3) and rebuilds its velocity from the new facing. */
void func_L12_003D5418(void *moby_ptr, void *velocity_ptr, void *point, f32 speed) {
    u8 *moby = moby_ptr;
    u8 *velocity = velocity_ptr;
    V4_003D5418 target;
    V4_003D5418 delta;
    f32 pitch_rate;
    f32 yaw;

    target = *(V4_003D5418 *)point;
    vec_sub_ba(&delta, &target, moby + 0x10);
    pitch_rate = speed * 1.3f;
    if (moby[0x20] == 3) {
        pitch_rate *= 1.5f;
        yaw = 1.5707964f;
    } else {
        yaw = -func_0038D160(func_0038CED8(&delta), delta.z);
        if (moby[0x20] == 2) {
            pitch_rate *= 0.75f;
        }
    }
    func_L01_00448690(moby + 0xF4, 0, yaw, pitch_rate);
    if (moby[0x20] == 3) {
        speed *= 0.25f;
    } else if (moby[0x20] == 2) {
        speed *= 0.5f;
    }
    yaw = func_0038D160(delta.x, delta.y);
    func_L01_00448690(moby + 0xF8, 0, yaw, speed);
    func_0038D308(moby + 0xC0, moby + 0xF0);
    func_0038CE20(velocity, moby + 0xC0, *(f32 *)(velocity + 0x38));
}
/* localdecomp:end func_L12_003D5418 */

/* localdecomp:start func_L12_003D5570 */
#include "vu0.h"
extern u8 D_001A4BE0[];
extern vu0_v4 D_001A4CB0;
extern vu0_v4 D_001A4D00;
__asm__(".extern D_L12_001DEF74, 4");
extern f32 D_L12_001DEF74;
__asm__(".extern D_L12_001DEF78, 4");
extern f32 D_L12_001DEF78;
__asm__(".extern D_L12_001DEF7C, 4");
extern f32 D_L12_001DEF7C;
__asm__(".extern D_L12_001DEF80, 4");
extern f32 D_L12_001DEF80;
__asm__(".extern D_L12_001DEF88, 4");
extern f32 D_L12_001DEF88;
__asm__(".extern D_L12_001DEF8C, 4");
extern f32 D_L12_001DEF8C;
__asm__(".extern D_L12_001DEF94, 4");
extern f32 D_L12_001DEF94;
__asm__(".extern D_L12_001DEF98, 4");
extern f32 D_L12_001DEF98;
__asm__(".extern D_L12_001DEF9C, 4");
extern f32 D_L12_001DEF9C;
__asm__(".extern D_L12_001DEFA0, 4");
extern f32 D_L12_001DEFA0;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern u8 *func_00382348(void *);
extern s32 func_00382498(s32, s32);
extern f32 func_0038CED8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L12_003D5418(void *, void *, void *, f32);

/* Picks the point the rocket heads for this frame, leading a moving hero and keeping some height
   while far away, sets its state from the remaining distance and steers it. It drops the target
   if it is gone or, in state 1, already passed. */
void func_L12_003D5570(u8 *moby, u8 *pvars) {
    vu0_v4 hero_velocity;
    vu0_v4 to_goal;
    vu0_v4 goal;
    vu0_v4 aim_point;
    u8 *target;
    u8 *vehicle;
    u8 *health_record;
    u8 *target_moby;
    s32 in_hover_vehicle;
    s32 in_other_vehicle;
    f32 distance;
    f32 flat_distance;
    f32 turn_rate;

    in_hover_vehicle = 0;
    in_other_vehicle = 0;
    target = *(u8 **)(pvars + 0x28);
    if (target == 0) {
        if ((u32)(moby[0x20] - 2) >= 2) {
            return;
        }
        *(u128_t *)&goal = *(u128_t *)(pvars + 0x10);
    } else {
        u8 *h = D_001A4BE0;

        if (target == *(u8 **)(h + 0x25C0)) {
            if (*(s32 *)(h + 0x2850) <= 0) {
                *(s32 *)(pvars + 0x28) = 0;
                return;
            }
            vehicle = *(u8 **)(h + 0x19E0);
            if (vehicle != 0) {
                *(u128_t *)&goal = *(u128_t *)(h + 0xD0);
                if (*(s16 *)(vehicle + 0xAA) == 0x1A17) {
                    in_hover_vehicle = 1;
                } else {
                    in_other_vehicle = 1;
                }
            }
            if (in_hover_vehicle == 0 && (in_other_vehicle != 0 || moby[0x20] == 3 || moby[0x20] == 2)) {
                *(u128_t *)&goal = *(u128_t *)&D_001A4CB0;
            } else {
                if (in_hover_vehicle != 0) {
                    u8 *hero = D_001A4BE0;

                    func_0038CE20(&hero_velocity, *(u8 **)(*(u8 **)(*(u8 **)(hero + 0x19E0) + 0x68) + 0x6D0) + 0xC0, 0.5f);
                } else {
                    *(u128_t *)&hero_velocity = *(u128_t *)&D_001A4D00;
                }
                distance = func_0038CF00(&D_001A4CB0, moby + 0x10);
                func_0038CE20(&to_goal, &hero_velocity, distance / *(f32 *)(pvars + 0x38));
                to_goal.z = 0.0f;
                vec_add_ab(&goal, &D_001A4CB0, &to_goal);
                vec_sub_ab(&to_goal, &goal, moby + 0x10);
                vec_sub_ab(&hero_velocity, &D_001A4CB0, moby + 0x10);
                if (func_0038CE68(&to_goal, &hero_velocity) < 0.3f) {
                    *(u128_t *)&goal = *(u128_t *)&D_001A4CB0;
                }
            }
        } else {
            health_record = func_00382348(target);
            if (health_record != 0 && *(f32 *)health_record <= 0.0f) {
                *(s32 *)(pvars + 0x28) = 0;
                return;
            }
            target_moby = *(u8 **)(pvars + 0x28);
            if (target_moby == 0 || target_moby[0x20] == 0xFE || target_moby[0x20] == 0xFD) {
                *(s32 *)(pvars + 0x28) = 0;
                return;
            }
            *(u128_t *)&goal = *(u128_t *)(target_moby + 0x10);
            if (health_record != 0) {
                goal.z = goal.z + *(f32 *)(health_record + 0x10);
            }
        }
        *(u128_t *)(pvars + 0x10) = *(u128_t *)&goal;
    }
    vec_sub_ab(&to_goal, &goal, moby + 0x10);
    if (in_hover_vehicle == 0 && moby[0x20] == 1) {
        if (func_0038CE68(&to_goal, moby + 0xC0) < 0.0f) {
            *(s32 *)(pvars + 0x28) = 0;
            if (*(s32 *)(pvars + 0x24) >= 0x22) {
                *(s32 *)(pvars + 0x24) = func_00382498(0x11, 0x21);
            }
            return;
        }
    }
    if (in_hover_vehicle != 0) {
        if (func_0038CED8(&to_goal) < D_L12_001DEF9C) {
            *(u128_t *)&aim_point = *(u128_t *)&goal;
        } else {
            func_0038CF68(&aim_point, &to_goal, D_L12_001DEFA0);
            vec_add_ab(&aim_point, &aim_point, moby + 0x10);
            aim_point.z = goal.z + D_L12_001DEFA0;
        }
        turn_rate = D_L12_001DEF98;
    } else if (in_other_vehicle != 0) {
        *(u128_t *)&aim_point = *(u128_t *)&goal;
        turn_rate = D_L12_001DEF94;
    } else {
        flat_distance = func_0038CED8(&to_goal);
        if (flat_distance < D_L12_001DEF8C) {
            if (moby[0x20] != 3) {
                func_L01_004450F0(moby, 3, -1);
            }
            *(u128_t *)&aim_point = *(u128_t *)&goal;
            turn_rate = D_L12_001DEF88;
        } else if (flat_distance < D_L12_001DEF7C) {
            if (moby[0x20] == 1) {
                *(s32 *)(moby + 0x98) = 0;
                func_L01_004450F0(moby, 2, -1);
            }
            func_0038CF68(&aim_point, &to_goal, D_L12_001DEF78);
            vec_add_ab(&aim_point, &aim_point, moby + 0x10);
            aim_point.z = goal.z + D_L12_001DEF80;
            turn_rate = D_L12_001DEF88;
        } else {
            if (D_L12_001DEF7C + 0.25f < flat_distance) {
                if (moby[0x20] == 2) {
                    func_L01_004450F0(moby, 1, -1);
                }
            }
            func_0038CF68(&aim_point, &to_goal, D_L12_001DEF78);
            vec_add_ab(&aim_point, &aim_point, moby + 0x10);
            aim_point.z = goal.z + D_L12_001DEF78;
            turn_rate = D_L12_001DEF74;
        }
    }
    func_L12_003D5418(moby, pvars, &aim_point, turn_rate);
}
/* localdecomp:end func_L12_003D5570 */

#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_U_L07_003CA8B0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CC2B0;

struct Obj_3CCAF0;
extern void blade_bot_init_us(struct Obj_3CCAF0 *);
extern void blade_bot_common_update(u8 *);
extern void blade_bot_set_state_us(void *, s32);
extern void blade_bot_circle_step(void *);
extern void blade_bot_close_in(void *, f32);
extern void moby_anim_leap(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 blade_bot_pick_attack(void *, s32);
extern void blade_bot_start_approach(void *);
extern void blade_bot_attack_update(void *);
extern void blade_bot_dodge_end(void *);
extern void blade_bot_taunt_end(void *);
extern void blade_bot_hit_joints_low(void *);
extern void blade_bot_hit_joints_high(void *);
extern void blade_bot_hit_blade(void *);
extern s32 blade_bot_can_engage(void *);
extern s32 moby_state_entered(void *);
extern void walker_step_in_place(void *);
extern void walker_turn_towards(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 walker_step_facing_point(void *, void *);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void ninjabot_throw(void *, void *, void *, void *, s32, s32, f32);
extern s32 func_0038CB00(void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 annihilation_moby_base_us;
extern s32 cuboids_annihilation_us;
__asm__(".extern D_L07_001DF41C, 16");
__asm__(".extern D_L07_001DF500, 16");

void blade_bot_update_us(u8 *obj) {
    V4_003CC2B0 d10;
    V4_003CC2B0 v20;
    u8 *p;
    u8 *t;
    f32 dist, ang;
    s32 base;
    s32 r;

    if (obj[0x20] == 0) blade_bot_init_us((struct Obj_3CCAF0 *)obj);
    blade_bot_common_update(obj);
    p = *(u8 **)(obj + 0x68);

    switch (obj[0x20]) {
    case 1:
        if (*(s16 *)(p + 0x144) == 1) moby_set_state(obj, 5, -1);
        break;
    case 2:
        walker_step_in_place(obj);
        if (enemy_knockback_update(obj, p + 0x70) & 2) {
            if (obj[0x94] >= 6) blade_bot_set_state_us(obj, 6);
            else blade_bot_set_state_us(obj, 5);
        }
        break;
    case 3:
        if (moby_state_entered(obj)) *(s16 *)(p + 0x42E) = *(u16 *)(p + 0x42C);
        if (blade_bot_can_engage(obj)) {
            if (func_0038CB00(p + 0x42E)) blade_bot_set_state_us(obj, 4);
        }
        break;
    case 4:
        base = annihilation_moby_base_us + (*(s32 *)(p + 0x428) << 8);
        teleport_fade_start(obj, (void *)(base + 0x10), (void *)(base + 0xF0), 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
        blade_bot_set_state_us(obj, 5);
        break;
    case 5:
        if (blade_bot_can_engage(obj)) {
            if (*(s32 *)(p + 0x40C) != -1) blade_bot_set_state_us(obj, 0x18);
            else blade_bot_set_state_us(obj, 6);
        }
        break;
    case 6:
        if (!blade_bot_can_engage(obj)) {
            blade_bot_set_state_us(obj, 5);
            break;
        }
        if (*(s32 *)(p + 0x40C) != -1) {
            blade_bot_set_state_us(obj, 0x18);
            break;
        }
        r = blade_bot_pick_attack(obj, 0);
        if (r != -1) {
            p[0x405] = 1;
            p[0x404] = r;
            p[0x406] = 0;
            blade_bot_start_approach(obj);
        }
        break;
    case 7:
        blade_bot_close_in(obj, 6.0f);
        break;
    case 8:
        blade_bot_close_in(obj, 10.0f);
        break;
    case 9:
        blade_bot_circle_step(obj);
        if (obj[0x60] & 2) blade_bot_set_state_us(obj, 0xA);
        break;
    case 10:
        if (!blade_bot_can_engage(obj)) blade_bot_set_state_us(obj, 5);
        else blade_bot_close_in(obj, -1.0f);
        break;
    case 11:
        if (obj[0x60] & 2) blade_bot_set_state_us(obj, p[0x404] + 0xC);
        break;
    case 12:
        if (p[0x406] == 0) {
            f32 d12 = moby_anim_frame_number(obj);
            if (d12 >= 14.0f && d12 <= 24.0f) blade_bot_hit_joints_low(obj);
        }
        blade_bot_attack_update(obj);
        break;
    case 13:
        if (p[0x406] == 0) {
            f32 d13 = moby_anim_frame_number(obj);
            if (d13 >= 12.0f && d13 <= 20.0f) blade_bot_hit_joints_high(obj);
        }
        blade_bot_attack_update(obj);
        break;
    case 14:
        if (p[0x406] == 0) {
            f32 d14 = moby_anim_frame_number(obj);
            if (d14 >= 15.0f && d14 <= 21.0f) blade_bot_hit_blade(obj);
        }
        blade_bot_attack_update(obj);
        break;
    case 15:
        if (p[0x406] == 0) {
            f32 d15 = moby_anim_frame_number(obj);
            if (d15 >= 22.0f && d15 <= 26.0f) blade_bot_hit_blade(obj);
        }
        moby_anim_leap(obj, 0xD, 0, 1, moby_anim_frame_number(obj), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        blade_bot_attack_update(obj);
        break;
    case 16:
        p[0x430] = 0;
        moby_anim_leap(obj, 0xD, 0, 1, moby_anim_frame_number(obj), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        blade_bot_attack_update(obj);
        break;
    case 17:
        if (anim_frame_reached_us(obj, 14.0f)) {
            if (obj[0x42] == 0xE) {
                V4_003CC2B0 *pv = &v20;
                V4_003CC2B0 *pd;
                func_003C2F58(obj, 4, pv);
                pd = &d10;
                vec_sub_ab(&d10, p + 0x130, &v20);
                func_0038CF68(pd, pd, 0.4166667f);
                ninjabot_throw(obj, pd, pv, obj + 0xF0, 1, 0, (f32)p[0x45]);
            }
        }
        blade_bot_attack_update(obj);
        break;
    case 18:
        moby_anim_leap(obj, 8, 1, 1, moby_anim_frame_number(obj), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        blade_bot_dodge_end(obj);
        break;
    case 19:
        moby_anim_leap(obj, 7, 1, -1, moby_anim_frame_number(obj), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        blade_bot_dodge_end(obj);
        break;
    case 20:
        moby_anim_leap(obj, 9, 0, -1, moby_anim_frame_number(obj), 1.5f, 3.0f, 8.0f, 24.0f, 16.0f);
        blade_bot_dodge_end(obj);
        break;
    case 21:
    case 22:
    case 23:
        blade_bot_taunt_end(obj);
        break;
    case 24:
        t = (u8 *)(cuboids_annihilation_us + (*(s32 *)(p + 0x40C) << 7));
        if (*(s16 *)(p + 0x144) != 1) blade_bot_set_state_us(obj, 5);
        t += 0x30;
        dist = func_0038CF38(obj + 0x10, t);
        if (dist <= 1.0f) {
            ang = func_0038D160(*(f32 *)(p + 0x130) - *(f32 *)(obj + 0x10), *(f32 *)(p + 0x134) - *(f32 *)(obj + 0x14));
            if (func_0038DBA0(*(f32 *)(obj + 0xF8), ang) < 0.43633232f || obj[0x42] == 0xE) {
                if (obj[0x43] != 0xE) func_003C3A10(obj, 0xE, 0, 0xF);
                if (anim_frame_reached_us(obj, 14.0f) && obj[0x42] == 0xE) {
                    V4_003CC2B0 *pv = &v20;
                    V4_003CC2B0 *pd;
                    func_003C2F58(obj, 4, pv);
                    pd = &d10;
                    vec_sub_ab(&d10, p + 0x130, &v20);
                    func_0038CF68(pd, pd, 0.4166667f);
                    ninjabot_throw(obj, pd, pv, obj + 0xF0, 1, 0, 1.0f);
                }
                if (obj[0x60] & 2) {
                    if (obj[0x43] != 3) func_003C3A10(obj, 3, 0, 10);
                }
            } else {
                if (obj[0x43] != 3) func_003C3A10(obj, 3, 0, 10);
                {
                    u8 *tgt = *(u8 **)(p + 0x140);
                    ang = func_0038D160(*(f32 *)(tgt + 0x10) - *(f32 *)(obj + 0x10), *(f32 *)(tgt + 0x14) - *(f32 *)(obj + 0x14));
                }
                walker_turn_towards(obj, ang);
            }
        } else {
            if (obj[0x43] != 3) func_003C3A10(obj, 3, 0, 10);
            walker_step_facing_point(obj, t);
        }
        break;
    default:
        break;
    }
}
/* localdecomp:end func_U_L07_003CA8B0 */

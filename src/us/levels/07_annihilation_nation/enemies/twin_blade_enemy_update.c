#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_U_L07_00350F58 */
#include "vu0.h"
extern void twin_blade_enemy_init_us(u8 *);
extern void twin_blade_enemy_upkeep_us(u8 *);
extern void twin_blade_enemy_set_state_us(s32, s32);
extern void twin_blade_enemy_close_in(u8 *);
extern void twin_blade_enemy_walk_to_range(u8 *, f32);
extern void twin_blade_enemy_approach(u8 *, f32);
extern void twin_blade_enemy_hop(u8 *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void twin_blade_enemy_pick_approach(u8 *);
extern s32 twin_blade_enemy_choose_attack(u8 *, u8);
extern s32 twin_blade_enemy_try_hop(s32);
extern void twin_blade_enemy_end_swing(u8 *, f32);
extern void twin_blade_enemy_end_hop(s32);
extern void twin_blade_enemy_taunt_update(s32);
extern void twin_blade_enemy_swing_hit_a(u8 *);
extern void twin_blade_enemy_swing_hit_b(u8 *);
extern void twin_blade_enemy_blade_hit(u8 *);
extern void enemy_group_kill(u8 *);
extern s32 enemy_group_token_take(s32, s32);
extern s32 walker_step_in_place(void *);
extern s32 walker_step_in_place_yaw(u8 *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 func_0038CB00(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038D160(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void func_003C2F58(u8 *, s32, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void ninjabot_throw(void *, void *, void *, void *, s32, s32, f32);
extern s32 zero_vector_l07_us;
__asm__(".extern D_L07_001D66B0, 16");

void twin_blade_enemy_update_us(u8 *self) {
    u8 *v;
    vu0_v4 a;
    vu0_v4 b;
    s32 r;
    f32 ang;

    if (self[0x20] == 0) twin_blade_enemy_init_us(self);
    twin_blade_enemy_upkeep_us(self);
    v = *(u8 **)(self + 0x68);
    switch (self[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place(self);
        if (func_0038CB00(v + 0x24E)) twin_blade_enemy_set_state_us((s32)self, 3);
        break;
    case 3:
        walker_step_in_place(self);
        twin_blade_enemy_set_state_us((s32)self, 4);
        break;
    case 4:
        walker_step_facing_point(self, *(u8 **)(v + 0x240) + 0x10);
        if (dist2_xy(*(u8 **)(v + 0x240) + 0x10, self + 0x10) < 484.0f) {
            v[0x25E] = 1;
            twin_blade_enemy_set_state_us((s32)self, 6);
        }
        break;
    case 5:
        walker_step_in_place(self);
        r = enemy_knockback_update(self, v + 0x70);
        if (r & 1) {
            *(vu0_q *)&a = *(vu0_q *)(self + 0x10);
            a.z += *(f32 *)(v + 0x40);
            func_L01_0032FE90(&a, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_0044ED60(self, 0x3FFF, &zero_vector_l07_us, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            enemy_group_kill(self);
            func_003A52A0(9, 0, self);
        } else if (r & 2) {
            if (v[0x25E] != 0) {
                if (self[0x94] >= 7) {
                    twin_blade_enemy_set_state_us((s32)self, 7);
                } else {
                    twin_blade_enemy_set_state_us((s32)self, 6);
                }
            } else {
                twin_blade_enemy_set_state_us((s32)self, 4);
            }
        }
        break;
    case 6:
        walker_step_in_place(self);
        if (enemy_group_token_take(*(s32 *)(v + 0x240), (s32)self) != 0) {
            twin_blade_enemy_set_state_us((s32)self, 7);
        } else {
            twin_blade_enemy_set_state_us((s32)self, 24);
        }
        break;
    case 7:
        walker_step_in_place(self);
        r = twin_blade_enemy_choose_attack(self, 0);
        if (r != -1) {
            v[0x466] = 0;
            v[0x464] = r;
            v[0x465] = 1;
            twin_blade_enemy_pick_approach(self);
        }
        break;
    case 8:
        twin_blade_enemy_approach(self, 6.0f);
        break;
    case 9:
        twin_blade_enemy_approach(self, 10.0f);
        break;
    case 10:
        twin_blade_enemy_close_in(self);
        if (self[0x60] & 2) twin_blade_enemy_set_state_us((s32)self, 11);
        break;
    case 11:
        twin_blade_enemy_approach(self, -1.0f);
        break;
    case 12:
        if (self[0x60] & 2) twin_blade_enemy_set_state_us((s32)self, v[0x464] + 13);
        break;
    case 13:
        walker_step_in_place_yaw(self,
            func_0038D160(*(f32 *)(v + 0x130) - *(f32 *)(self + 0x10),
                          *(f32 *)(v + 0x134) - *(f32 *)(self + 0x14)));
        if (v[0x466] == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 14.0f && t <= 24.0f) twin_blade_enemy_swing_hit_a(self);
        }
        twin_blade_enemy_end_swing(self, 25.0f);
        break;
    case 14:
        walker_step_in_place(self);
        if (v[0x466] == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 12.0f && t <= 20.0f) twin_blade_enemy_swing_hit_b(self);
        }
        twin_blade_enemy_end_swing(self, 25.0f);
        break;
    case 15:
        walker_step_in_place(self);
        if (v[0x466] == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 15.0f && t <= 21.0f) twin_blade_enemy_blade_hit(self);
        }
        twin_blade_enemy_end_swing(self, 30.0f);
        break;
    case 16:
        if (v[0x466] == 0) {
            f32 t = moby_anim_frame_number(self);
            if (t >= 22.0f && t <= 26.0f) twin_blade_enemy_blade_hit(self);
        }
        twin_blade_enemy_hop(self, 13, 0, 1, moby_anim_frame_number(self), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        angle_approach(self + 0xF8,
                          func_0038D160(*(f32 *)(v + 0x130) - *(f32 *)(self + 0x10),
                                        *(f32 *)(v + 0x134) - *(f32 *)(self + 0x14)),
                          v + 0x204, *(f32 *)(v + 0x164), *(f32 *)(v + 0x168), *(f32 *)(v + 0x16C), 0);
        twin_blade_enemy_end_swing(self, 30.0f);
        break;
    case 17:
        walker_step_in_place(self);
        if (anim_frame_reached_us(self, 14.0f) && self[0x42] == 14) {
            func_003C2F58(self, 4, &b);
            ang = func_0038DB00(func_0038D160(*(f32 *)(v + 0x130) - b.x, *(f32 *)(v + 0x134) - b.y),
                                *(f32 *)(self + 0xF8));
            if (ang > 0.7853982f) ang = 0.7853982f;
            else if (ang < -0.7853982f) ang = -0.7853982f;
            ang = func_0038DAB8(*(f32 *)(self + 0xF8), ang);
            a.x = func_0038D098(ang) * 0.8333334f;
            a.y = func_0038D0B0(ang) * 0.8333334f;
            a.z = 0.0f;
            ninjabot_throw(self, &a, &b, self + 0xF0, 0x10001, 1, 1.0f);
        }
        twin_blade_enemy_end_swing(self, 15.5f);
        break;
    case 18:
        twin_blade_enemy_hop(self, 8, 1, 1, moby_anim_frame_number(self), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        twin_blade_enemy_end_hop((s32)self);
        break;
    case 19:
        twin_blade_enemy_hop(self, 7, 1, -1, moby_anim_frame_number(self), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        twin_blade_enemy_end_hop((s32)self);
        break;
    case 20:
        twin_blade_enemy_hop(self, 9, 0, -1, moby_anim_frame_number(self), 1.5f, 3.0f, 8.0f, 24.0f, 16.0f);
        twin_blade_enemy_end_hop((s32)self);
        break;
    case 21:
    case 22:
    case 23:
        twin_blade_enemy_taunt_update((s32)self);
        break;
    case 24:
        twin_blade_enemy_walk_to_range(self, 5.5f);
        if (enemy_group_token_take(*(s32 *)(v + 0x240), (s32)self) != 0) {
            twin_blade_enemy_set_state_us((s32)self, 6);
        } else if (dist2_xy(self + 0x10, v + 0x130) < 36.0f) {
            twin_blade_enemy_try_hop((s32)self);
        }
        break;
    }
}
/* localdecomp:end func_U_L07_00350F58 */

#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_U_L07_003B5C58 */
#include "vu0.h"
typedef struct { u8 b[16]; } ArenaBossDamageBlock;
extern u8 annihilation_camera_us[];
extern u8 *annihilation_moby_base_us;
extern s32 zero_vector_l07_us;
__asm__(".extern D_L07_001D66B0, 16");
extern void arena_boss_init_us(u8 *);
extern void arena_boss_take_damage(u8 *);
extern s32 walker_step_in_place(void *);
extern s32 func_0038CB00(void *);
extern void arena_boss_set_state(void *, s32);
extern void arena_boss_leap_to_cuboid(u8 *);
extern s32 moby_state_entered(void *);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void arena_boss_flame_burst(u8 *);
extern void cone_wave_spawn(void *, void *, s32, f32);
extern void arena_boss_return_and_attack(u8 *);
extern f32 moby_anim_frame_number(void *);
extern void whip_request_hit(s32);
extern void func_U_L07_003A5CA8(s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void arena_boss_leap_around_target(u8 *);
extern void arena_boss_jets(void *);
extern void arena_boss_face_target(u8 *);
extern s32 walker_step_facing_point(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_00382468(s32);
extern void arena_boss_leap_near_target(u8 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void enemy_group_kill(void *);
extern void arena_boss_run_travel_callback(int, void (*)(void));

void func_U_L07_003B5C58(u8 *self) {
    u8 *p;

    if (self[0x20] == 0) arena_boss_init_us(self);
    arena_boss_take_damage(self);
    p = *(u8 **)(self + 0x68);
    switch (self[0x20]) {
    case 1:
        break;
    case 2:
        walker_step_in_place(self);
        if (func_0038CB00(p + 0x19E)) arena_boss_set_state(self, 3);
        break;
    case 3:
        p[0x1AE] = 1;
        arena_boss_leap_to_cuboid(self);
        break;
    case 5:
        if (moby_state_entered(self)) {
            *(u16 *)(self + 0x34) |= 0x5000;
            if (*(s16 *)(p + 0x29C) == 0) {
                sound_stream_queue_add(16, (s32)self, 0, 120);
                *(s16 *)(p + 0x29C) = 400;
            }
        }
        if (self[0x60] & 2) arena_boss_set_state(self, 6);
        break;
    case 6:
        if (moby_state_entered(self)) p[0x29A] = 0;
        walker_step_in_place(self);
        *(f32 *)(p + 0x218) = func_0038DB00(func_0038D160(*(f32 *)(p + 0x70) - *(f32 *)(self + 0x10),
                                                          *(f32 *)(p + 0x74) - *(f32 *)(self + 0x14)),
                                            *(f32 *)(self + 0xF8));
        if (self[0x42] == 6 && anim_frame_reached_us(self, 20.5f)) {
            vu0_v4 pos;
            {
                u8 *g = annihilation_camera_us;
                f32 a;
                p[0x29A]++;
                *(f32 *)(g + 0x20) = 0.1f;
                *(s32 *)(g + 0x28) = 30;
                *(s32 *)(g + 0x2C) = 0;
                *(f32 *)(g + 0x40) = 0.1f;
                *(s32 *)(g + 0x48) = 30;
                arena_boss_flame_burst(self);
                pos = *(vu0_v4 *)(self + 0x10);
                a = func_0038DAB8(*(f32 *)(self + 0xF8), *(f32 *)(p + 0x1F8));
                cone_wave_spawn(self, &pos, p[0x44], a);
            }
        }
        if (self[0x60] & 2) {
            if (p[0x296] == 0) {
                if (p[0x29A] >= 4) arena_boss_set_state(self, 7);
            } else if (p[0x29A] >= 5) {
                arena_boss_return_and_attack(self);
            }
        }
        break;
    case 7:
        walker_step_in_place(self);
        if (self[0x60] & 2) arena_boss_return_and_attack(self);
        break;
    case 8:
        if (self[0x42] == 4) {
            f32 d = moby_anim_frame_number(self);
            if (d >= 30.0f && d <= 50.0f) whip_request_hit(*(s32 *)(p + 0x288));
            if (anim_frame_reached_us(self, 20.0f)) func_U_L07_003A5CA8(*(s32 *)(p + 0x288), 1, 10);
            if (anim_frame_reached_us(self, 45.0f)) {
                class_sound_play(10, 0, self, 0x1A1F);
                func_U_L07_003A5CA8(*(s32 *)(p + 0x288), 2, 10);
            }
        }
        walker_step_in_place(self);
        if (self[0x60] & 2) {
            func_U_L07_003A5CA8(*(s32 *)(p + 0x288), 0, 10);
            arena_boss_leap_around_target(self);
        }
        break;
    case 9:
        if (self[0x42] == 5) {
            f32 d = moby_anim_frame_number(self);
            if (d >= 30.0f && d <= 90.0f) whip_request_hit(*(s32 *)(p + 0x288));
            if (anim_frame_reached_us(self, 15.0f) || anim_frame_reached_us(self, 55.0f))
                func_U_L07_003A5CA8(*(s32 *)(p + 0x288), 1, 10);
            if (anim_frame_reached_us(self, 45.0f) || anim_frame_reached_us(self, 80.0f)) {
                class_sound_play(10, 0, self, 0x1A1F);
                func_U_L07_003A5CA8(*(s32 *)(p + 0x288), 2, 10);
            }
        }
        walker_step_in_place(self);
        if (self[0x60] & 2) {
            func_U_L07_003A5CA8(*(s32 *)(p + 0x288), 0, 10);
            arena_boss_leap_around_target(self);
        }
        break;
    case 10:
        if (moby_state_entered(self)) {
            u8 *q = p + 0x90;
            *(s32 *)(q + 0x38) |= 0x415;
            *(f32 *)(q + 0x20) = 0.05f;
            *(f32 *)(q + 0x28) = 0.33333334f;
            *(f32 *)(q + 0x24) = 0.05f;
        }
        if (self[0x42] == 1 && moby_anim_frame_number(self) > 5.0f) {
            arena_boss_jets(self);
            arena_boss_face_target(self);
            walker_step_facing_point(self, p + 0x270);
        } else {
            walker_step_in_place(self);
        }
        if (self[0x60] & 2) arena_boss_set_state(self, 11);
        break;
    case 11: {
        vu0_v4 v;
        vu0_v4 *pv;
        f32 t;
        if (moby_state_entered(self)) *(f32 *)(p + 0x28C) = func_0038CF38(self + 0x10, p + 0x270);
        arena_boss_jets(self);
        arena_boss_run_travel_callback((s32)self, *(void (**)(void))(p + 0x290));
        arena_boss_face_target(self);
        pv = &v;
        *pv = *(vu0_v4 *)(p + 0x270);
        t = func_0038CF38(self + 0x10, pv);
        v.z += t * 20.0f / *(f32 *)(p + 0x28C) + 2.0f;
        if (walker_step_facing_point(self, pv) & 0x80) arena_boss_set_state(self, 12);
        break;
    }
    case 12:
        arena_boss_run_travel_callback((s32)self, *(void (**)(void))(p + 0x290));
        if (self[0x42] != 3 || moby_anim_frame_number(self) <= 3.0f) {
            arena_boss_jets(self);
            arena_boss_face_target(self);
            walker_step_facing_point(self, p + 0x270);
        } else {
            if (moby_state_entered(self)) {
                if (p[0x297] != 14) {
                    u8 *g = annihilation_camera_us;
                    *(s32 *)(g + 0x2C) = 0;
                    *(f32 *)(g + 0x20) = 0.05f;
                    *(s32 *)(g + 0x28) = 15;
                    *(s32 *)(g + 0x48) = 15;
                    *(f32 *)(g + 0x40) = 0.05f;
                }
                arena_boss_flame_burst(self);
            }
            *(s32 *)(p + 0xC8) &= ~0x415;
            walker_step_in_place(self);
        }
        if (self[0x60] & 2) {
            if (p[0x296] == 0 && (p[0x29B] & 1)) {
                sound_stream_queue_add(9, (s32)self, 0, 120);
                p[0x29B] |= 1;
            }
            arena_boss_set_state(self, p[0x297]);
        }
        break;
    case 13:
        if (moby_state_entered(self)) {
            *(s32 *)(p + 0xC8) &= ~0x415;
            *(u16 *)(self + 0x34) &= ~0x5000;
            if (*(f32 *)(p + 0x138) > 0.0f) *(f32 *)(p + 0x138) = 0.0f;
            if (p[0x296] == 1) sound_stream_queue_add(3, (s32)(annihilation_moby_base_us + (*(s32 *)(p + 0x280) << 8)), 0, 120);
        }
        walker_step_in_place(self);
        if (self[0x60] & 2) arena_boss_leap_to_cuboid(self);
        break;
    case 14:
        if (moby_state_entered(self)) *(s16 *)(p + 0x294) = func_00382468(120) + 240;
        walker_step_in_place(self);
        func_0038CB00(p + 0x294);
        if (self[0xBC] == 3) {
            arena_boss_leap_near_target(self);
        } else if (*(s16 *)(p + 0x294) == 0) {
            if (self[0xBC] == 2) {
                arena_boss_set_state(self, 15);
                self[0xBC] = 0;
            } else if (self[0xBC] == 1) {
                arena_boss_set_state(self, 16);
                self[0xBC] = 0;
            }
        }
        break;
    case 15:
    case 16:
        walker_step_in_place(self);
        if (self[0x60] & 2) arena_boss_set_state(self, 14);
        break;
    case 17:
        walker_step_in_place(self);
        if (self[0x60] & 2) {
            ArenaBossDamageBlock saved = *(ArenaBossDamageBlock *)(p + 0x180);
            moby_set_colour(self, saved.b[4], saved.b[5], saved.b[6]);
            sound_stream_queue_add(7, (s32)(annihilation_moby_base_us + (*(s32 *)(p + 0x280) << 8)), 0, 120);
            func_L01_0044ED60(self, 0x3FFF, &zero_vector_l07_us, 3.0f, 6.0f, 10.0f, 16.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                              255, 180, 0, 0, 35, 0, 3);
            enemy_group_kill(self);
        }
        break;
    }
}
/* localdecomp:end func_U_L07_003B5C58 */

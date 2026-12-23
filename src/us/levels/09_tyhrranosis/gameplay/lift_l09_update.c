#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003E9FD0 (src/levels/09_tyhrranosis/L09_003E9FD0.c) */
/* localdecomp:start func_L09_003E8270 */
#include "vu0.h"

extern u8 hero_us[];
extern u8 *hero_pad_us;
extern s32 message_slot0_owner_tyhrranosis_us[];
extern u8 *moby_array_base_tyhrranosis_us;
extern f32 chunk_fade_tyhrranosis_us;
__asm__(".extern D_L09_001DF330, 8");
extern s32 lift_chunk2_hero_position_tyhrranosis_us[2];
__asm__(".extern D_L09_001DF340, 8");
extern s32 lift_chunk2_hero_angles_tyhrranosis_us[2];
__asm__(".extern D_L09_001DF350, 8");
extern s32 lift_chunk1_hero_position_tyhrranosis_us[2];
__asm__(".extern D_L09_001DF360, 8");
extern s32 lift_chunk1_hero_angles_tyhrranosis_us[2];
extern f32 lift_chunk2_boarding_yaw_tyhrranosis_us;
extern f32 lift_chunk1_boarding_yaw_tyhrranosis_us;
extern s32 loaded_chunk_tyhrranosis_us[];
extern void moby_set_state(void *, s32, s32);
extern void lift_l09_init(u8 *);
extern s32 moby_state_entered(void *);
extern void class_sounds_stop(s32, void *);
extern void moby_set_phase(u8 *, u8);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern void camera_set_distance(s32, s32, f32, f32);
extern void hero_state_stop_or_run_us(void);
extern void hero_change_state_tyhrranosis_us(s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 func_003883C8(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void level_chunk_load(s32, s32);
extern f32 func_003BE6A8(f32, f32, f32);
extern void func_003BF838(void *, void *, void *, void *);

void lift_l09_update(u8 *a0) {
    u8 *v = *(u8 **)(a0 + 0x68);
    vu0_v4 d;
    u8 *h;

    lift_l09_init(a0);
    switch (a0[0x20]) {
    case 1:
        if (moby_state_entered(a0)) {
            class_sounds_stop(0, a0);
            moby_set_phase(a0, 0);
        }
        {
        s32 x = a0[0xBC];
        s16 y = x;
        u8 b;
        if (x == 0 && hero_us[0x25E4] == 0 && *(s16 *)(hero_us + 0x288C) == 0
            && *(u8 **)(hero_us + 0x35C) == a0 && *(s32 *)(hero_us + 0x360) >= 2) {
            message_slot_show(0, 9, 0x11EA, 1, 0, 0, 0);
            if (message_slot0_owner_tyhrranosis_us[0] == 9 && (*(s32 *)(hero_pad_us + 0x1A4) & 0x10)) {
                moby_set_phase(moby_array_base_tyhrranosis_us + (*(s32 *)(v + 0x78) << 8), 1);
                hero_move_to(a0 + 0x10, 0, lift_chunk1_boarding_yaw_tyhrranosis_us);
                moby_set_phase(a0, 1);
            }
        } else if ((b = y) == 1) {
            if (hero_move_to_status() == 2) {
                camera_set_distance(0, 0, 2.5f, 0.003f);
                hero_state_stop_or_run_us();
                hero_change_state_tyhrranosis_us(0x74, 1);
                moby_set_state(a0, 2, -1);
            } else if (a0[0xBC] == b) {
                if (hero_move_to_status()) {
                    camera_set_distance(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (loaded_chunk_tyhrranosis_us[0] == 1) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a0)) {
            *(s16 *)(v + 0x74) = 180;
            *(f32 *)(v + 0x70) = 0.00555555569f;
            func_0039FE80(0, 4, a0);
        }
        if (func_003883C8(v + 0x74)) {
            if (loaded_chunk_tyhrranosis_us[0] != 1) {
                hero_teleport(lift_chunk1_hero_position_tyhrranosis_us, lift_chunk1_hero_angles_tyhrranosis_us, 0x74, 1);
                chunk_fade_tyhrranosis_us = 1.5f;
                level_chunk_load(1, 0);
            }
            moby_set_state(a0, 3, -1);
        } else {
            *(f32 *)(a0 + 0x18) = func_003BE6A8(*(f32 *)(v + 0x7C) + 10.0f, *(f32 *)(v + 0x7C),
                                                (f32)*(s16 *)(v + 0x74) * *(f32 *)(v + 0x70));
            camera_set_distance(0, 0, 2.5f, 0.003f);
            if (*(s16 *)(v + 0x74) < 60) {
                chunk_fade_tyhrranosis_us += 0.05f;
                if (chunk_fade_tyhrranosis_us >= 1.0f) {
                    chunk_fade_tyhrranosis_us = 1.0f;
                }
            }
        }
        break;
    case 3:
        if (moby_state_entered(a0)) {
            class_sounds_stop(0, a0);
            moby_set_phase(a0, 0);
        }
        h = hero_us;
        if ((*(u8 **)(h + 0x35C) == a0 && *(s32 *)(h + 0x360) >= 2)
            || loaded_chunk_tyhrranosis_us[0] == 2) {
            moby_set_state(a0, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0)) {
            *(s16 *)(v + 0x74) = 180;
            *(f32 *)(v + 0x70) = 0.00555555569f;
            func_0039FE80(0, 4, a0);
        }
        if (func_003883C8(v + 0x74)) {
            if (a0[0xBC] == 1) {
                hero_change_state_tyhrranosis_us(0, 1);
            }
            moby_set_state(a0, 1, -1);
        } else {
            *(f32 *)(a0 + 0x18) = func_003BE6A8(*(f32 *)(v + 0x7C), *(f32 *)(v + 0x7C) + 10.0f,
                                                (f32)*(s16 *)(v + 0x74) * *(f32 *)(v + 0x70));
            if (*(s16 *)(v + 0x74) < 0xA0) {
                chunk_fade_tyhrranosis_us -= 0.05f;
                if (chunk_fade_tyhrranosis_us <= 0.0f) {
                    chunk_fade_tyhrranosis_us = 0.0f;
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(a0)) {
            class_sounds_stop(0, a0);
            moby_set_phase(a0, 0);
        }
        h = hero_us;
        if ((*(u8 **)(h + 0x35C) == a0 && *(s32 *)(h + 0x360) >= 2)
            || loaded_chunk_tyhrranosis_us[0] == 1) {
            moby_set_state(a0, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(a0)) {
            *(s16 *)(v + 0x74) = 180;
            *(f32 *)(v + 0x70) = 0.00555555569f;
            func_0039FE80(0, 4, a0);
        }
        if (func_003883C8(v + 0x74)) {
            if (a0[0xBC] == 1) {
                hero_change_state_tyhrranosis_us(0, 1);
            }
            moby_set_state(a0, 7, -1);
        } else {
            *(f32 *)(a0 + 0x18) = func_003BE6A8(*(f32 *)(v + 0x7C), *(f32 *)(v + 0x7C) - 10.0f,
                                                (f32)*(s16 *)(v + 0x74) * *(f32 *)(v + 0x70));
            if (*(s16 *)(v + 0x74) < 0xA0) {
                chunk_fade_tyhrranosis_us -= 0.05f;
                if (chunk_fade_tyhrranosis_us <= 0.0f) {
                    chunk_fade_tyhrranosis_us = 0.0f;
                }
            }
        }
        break;
    case 7:
        if (moby_state_entered(a0)) {
            class_sounds_stop(0, a0);
            moby_set_phase(a0, 0);
        }
        {
        s32 x = a0[0xBC];
        s16 y = x;
        u8 b;
        if (x == 0 && hero_us[0x25E4] == 0 && *(s16 *)(hero_us + 0x288C) == 0
            && *(u8 **)(hero_us + 0x35C) == a0 && *(s32 *)(hero_us + 0x360) >= 2) {
            message_slot_show(0, 9, 0x11EB, 1, 0, 0, 0);
            if (message_slot0_owner_tyhrranosis_us[0] == 9 && (*(s32 *)(hero_pad_us + 0x1A4) & 0x10)) {
                moby_set_phase(moby_array_base_tyhrranosis_us + (*(s32 *)(v + 0x78) << 8), 1);
                hero_move_to(a0 + 0x10, 0, lift_chunk2_boarding_yaw_tyhrranosis_us);
                moby_set_phase(a0, 1);
            }
        } else if ((b = y) == 1) {
            if (hero_move_to_status() == 2) {
                camera_set_distance(0, 0, 2.5f, 0.003f);
                hero_state_stop_or_run_us();
                hero_change_state_tyhrranosis_us(0x74, 1);
                moby_set_state(a0, 8, -1);
            } else if (a0[0xBC] == b) {
                if (hero_move_to_status()) {
                    camera_set_distance(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (loaded_chunk_tyhrranosis_us[0] == 2) {
            moby_set_state(a0, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(a0)) {
            *(s16 *)(v + 0x74) = 180;
            *(f32 *)(v + 0x70) = 0.00555555569f;
            func_0039FE80(0, 4, a0);
        }
        if (func_003883C8(v + 0x74)) {
            if (loaded_chunk_tyhrranosis_us[0] != 2 && loaded_chunk_tyhrranosis_us[0] != 0) {
                hero_teleport(lift_chunk2_hero_position_tyhrranosis_us, lift_chunk2_hero_angles_tyhrranosis_us, 0x74, 1);
                chunk_fade_tyhrranosis_us = 1.5f;
                level_chunk_load(2, 0);
            }
            moby_set_state(a0, 5, -1);
        } else {
            *(f32 *)(a0 + 0x18) = func_003BE6A8(*(f32 *)(v + 0x7C) - 10.0f, *(f32 *)(v + 0x7C),
                                                (f32)*(s16 *)(v + 0x74) * *(f32 *)(v + 0x70));
            camera_set_distance(0, 0, 2.5f, 0.003f);
            if (*(s16 *)(v + 0x74) < 60) {
                chunk_fade_tyhrranosis_us += 0.05f;
                if (chunk_fade_tyhrranosis_us >= 1.0f) {
                    chunk_fade_tyhrranosis_us = 1.0f;
                }
            }
        }
        break;
    }
    vec_sub_ba(&d, a0 + 0x10, v + 0x80);
    func_003BF838(v + 0x30, &d, a0 + 0xF0, a0 + 0xF0);
    *(vu0_v4 *)(v + 0x80) = *(vu0_v4 *)(a0 + 0x10);
}
/* localdecomp:end func_L09_003E8270 */

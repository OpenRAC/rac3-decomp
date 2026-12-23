#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_003E9FD0 */
#include "vu0.h"

extern u8 hero[];
extern u8 *hero_pad;
extern s32 message_slot0_owner[];
extern u8 *moby_array;
extern f32 chunk_fade_tyhrranosis;
__asm__(".extern D_L09_001DF2F0, 8");
extern s32 lift_chunk2_hero_position_tyhrranosis[2];
__asm__(".extern D_L09_001DF300, 8");
extern s32 lift_chunk2_hero_angles_tyhrranosis[2];
__asm__(".extern D_L09_001DF310, 8");
extern s32 lift_chunk1_hero_position_tyhrranosis[2];
__asm__(".extern D_L09_001DF320, 8");
extern s32 lift_chunk1_hero_angles_tyhrranosis[2];
extern f32 lift_chunk2_boarding_yaw_tyhrranosis;
extern f32 lift_chunk1_boarding_yaw_tyhrranosis;
extern s32 loaded_chunk_tyhrranosis[];
extern void moby_set_state(void *, s32, s32);
extern void lift_l09_init(u8 *);
extern s32 moby_state_entered(void *);
extern void class_sounds_stop(s32, void *);
extern void moby_set_phase(u8 *, u8);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern void camera_set_distance(s32, s32, f32, f32);
extern void hero_state_stop_or_run(void);
extern void hero_change_state_tyhrranosis(s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 timer_tick_short(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void level_chunk_load(s32, s32);
extern f32 cosine_ease(f32, f32, f32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update for a lift that moves 10 units with a cosine ease. At one end a message offers to use
   it and the triangle button walks the hero into place; rides change the loaded level chunk,
   with a fade (probably) driven by `chunk_fade_tyhrranosis`. */
void lift_l09_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 movement;
    u8 *hero_base;

    lift_l09_init(moby);
    switch (moby[0x20]) {
    case 1:
        if (moby_state_entered(moby)) {
            class_sounds_stop(0, moby);
            moby_set_phase(moby, 0);
        }
        {
        s32 phase = moby[0xBC];
        s16 y = phase;
        u8 b;
        if (phase == 0 && hero[0x25E4] == 0 && *(s16 *)(hero + 0x288C) == 0
            && *(u8 **)(hero + 0x35C) == moby && *(s32 *)(hero + 0x360) >= 2) {
            message_slot_show(0, 9, 0x11EA, 1, 0, 0, 0);
            if (message_slot0_owner[0] == 9 && (*(s32 *)(hero_pad + 0x1A4) & 0x10)) {
                moby_set_phase(moby_array + (*(s32 *)(pvars + 0x78) << 8), 1);
                hero_move_to(moby + 0x10, 0, lift_chunk1_boarding_yaw_tyhrranosis);
                moby_set_phase(moby, 1);
            }
        } else if ((b = y) == 1) {
            if (hero_move_to_status() == 2) {
                camera_set_distance(0, 0, 2.5f, 0.003f);
                hero_state_stop_or_run();
                hero_change_state_tyhrranosis(0x74, 1);
                moby_set_state(moby, 2, -1);
            } else if (moby[0xBC] == b) {
                if (hero_move_to_status()) {
                    camera_set_distance(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (loaded_chunk_tyhrranosis[0] == 1) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(s16 *)(pvars + 0x74) = 150;
            *(f32 *)(pvars + 0x70) = 0.006666667f;
            moby_play_sound(0, 4, moby);
        }
        if (timer_tick_short(pvars + 0x74)) {
            if (loaded_chunk_tyhrranosis[0] != 1) {
                hero_teleport(lift_chunk1_hero_position_tyhrranosis, lift_chunk1_hero_angles_tyhrranosis, 0x74, 1);
                chunk_fade_tyhrranosis = 1.5f;
                level_chunk_load(1, 0);
            }
            moby_set_state(moby, 3, -1);
        } else {
            *(f32 *)(moby + 0x18) = cosine_ease(*(f32 *)(pvars + 0x7C) + 10.0f, *(f32 *)(pvars + 0x7C),
                                                (f32)*(s16 *)(pvars + 0x74) * *(f32 *)(pvars + 0x70));
            camera_set_distance(0, 0, 2.5f, 0.003f);
            if (*(s16 *)(pvars + 0x74) < 50) {
                chunk_fade_tyhrranosis += 0.060000002f;
                if (chunk_fade_tyhrranosis >= 1.0f) {
                    chunk_fade_tyhrranosis = 1.0f;
                }
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            class_sounds_stop(0, moby);
            moby_set_phase(moby, 0);
        }
        hero_base = hero;
        if ((*(u8 **)(hero_base + 0x35C) == moby && *(s32 *)(hero_base + 0x360) >= 2)
            || loaded_chunk_tyhrranosis[0] == 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            *(s16 *)(pvars + 0x74) = 150;
            *(f32 *)(pvars + 0x70) = 0.006666667f;
            moby_play_sound(0, 4, moby);
        }
        if (timer_tick_short(pvars + 0x74)) {
            if (moby[0xBC] == 1) {
                hero_change_state_tyhrranosis(0, 1);
            }
            moby_set_state(moby, 1, -1);
        } else {
            *(f32 *)(moby + 0x18) = cosine_ease(*(f32 *)(pvars + 0x7C), *(f32 *)(pvars + 0x7C) + 10.0f,
                                                (f32)*(s16 *)(pvars + 0x74) * *(f32 *)(pvars + 0x70));
            if (*(s16 *)(pvars + 0x74) < 0x85) {
                chunk_fade_tyhrranosis -= 0.060000002f;
                if (chunk_fade_tyhrranosis <= 0.0f) {
                    chunk_fade_tyhrranosis = 0.0f;
                }
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            class_sounds_stop(0, moby);
            moby_set_phase(moby, 0);
        }
        hero_base = hero;
        if ((*(u8 **)(hero_base + 0x35C) == moby && *(s32 *)(hero_base + 0x360) >= 2)
            || loaded_chunk_tyhrranosis[0] == 1) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            *(s16 *)(pvars + 0x74) = 150;
            *(f32 *)(pvars + 0x70) = 0.006666667f;
            moby_play_sound(0, 4, moby);
        }
        if (timer_tick_short(pvars + 0x74)) {
            if (moby[0xBC] == 1) {
                hero_change_state_tyhrranosis(0, 1);
            }
            moby_set_state(moby, 7, -1);
        } else {
            *(f32 *)(moby + 0x18) = cosine_ease(*(f32 *)(pvars + 0x7C), *(f32 *)(pvars + 0x7C) - 10.0f,
                                                (f32)*(s16 *)(pvars + 0x74) * *(f32 *)(pvars + 0x70));
            if (*(s16 *)(pvars + 0x74) < 0x85) {
                chunk_fade_tyhrranosis -= 0.060000002f;
                if (chunk_fade_tyhrranosis <= 0.0f) {
                    chunk_fade_tyhrranosis = 0.0f;
                }
            }
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            class_sounds_stop(0, moby);
            moby_set_phase(moby, 0);
        }
        {
        s32 phase = moby[0xBC];
        s16 y = phase;
        u8 b;
        if (phase == 0 && hero[0x25E4] == 0 && *(s16 *)(hero + 0x288C) == 0
            && *(u8 **)(hero + 0x35C) == moby && *(s32 *)(hero + 0x360) >= 2) {
            message_slot_show(0, 9, 0x11EB, 1, 0, 0, 0);
            if (message_slot0_owner[0] == 9 && (*(s32 *)(hero_pad + 0x1A4) & 0x10)) {
                moby_set_phase(moby_array + (*(s32 *)(pvars + 0x78) << 8), 1);
                hero_move_to(moby + 0x10, 0, lift_chunk2_boarding_yaw_tyhrranosis);
                moby_set_phase(moby, 1);
            }
        } else if ((b = y) == 1) {
            if (hero_move_to_status() == 2) {
                camera_set_distance(0, 0, 2.5f, 0.003f);
                hero_state_stop_or_run();
                hero_change_state_tyhrranosis(0x74, 1);
                moby_set_state(moby, 8, -1);
            } else if (moby[0xBC] == b) {
                if (hero_move_to_status()) {
                    camera_set_distance(0, 0, 2.5f, 0.003f);
                }
            }
        }
        }
        if (loaded_chunk_tyhrranosis[0] == 2) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            *(s16 *)(pvars + 0x74) = 150;
            *(f32 *)(pvars + 0x70) = 0.006666667f;
            moby_play_sound(0, 4, moby);
        }
        if (timer_tick_short(pvars + 0x74)) {
            if (loaded_chunk_tyhrranosis[0] != 2 && loaded_chunk_tyhrranosis[0] != 0) {
                hero_teleport(lift_chunk2_hero_position_tyhrranosis, lift_chunk2_hero_angles_tyhrranosis, 0x74, 1);
                chunk_fade_tyhrranosis = 1.5f;
                level_chunk_load(2, 0);
            }
            moby_set_state(moby, 5, -1);
        } else {
            *(f32 *)(moby + 0x18) = cosine_ease(*(f32 *)(pvars + 0x7C) - 10.0f, *(f32 *)(pvars + 0x7C),
                                                (f32)*(s16 *)(pvars + 0x74) * *(f32 *)(pvars + 0x70));
            camera_set_distance(0, 0, 2.5f, 0.003f);
            if (*(s16 *)(pvars + 0x74) < 50) {
                chunk_fade_tyhrranosis += 0.060000002f;
                if (chunk_fade_tyhrranosis >= 1.0f) {
                    chunk_fade_tyhrranosis = 1.0f;
                }
            }
        }
        break;
    }
    vec_sub_ba(&movement, moby + 0x10, pvars + 0x80);
    moby_record_motion(pvars + 0x30, &movement, moby + 0xF0, moby + 0xF0);
    *(vu0_v4 *)(pvars + 0x80) = *(vu0_v4 *)(moby + 0x10);
}
/* localdecomp:end func_L09_003E9FD0 */

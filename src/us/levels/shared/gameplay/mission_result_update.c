#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003B4FB0 (src/levels/shared/L01_003B4FB0.c) */
extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array_base_veldin_us;
extern s32 func_00388398(u8 *);
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B37B0 */
typedef struct {
    u8 *w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
} MissionResultVars;
typedef struct { u8 p0[0x18]; void (*f18)(void); } V_3B4FB0;
extern u8 *moby_array_base_veldin_us;
extern s32 mission_reward_item_ids_us[2];
__asm__(".extern D_L01_001DE788, 8");
extern s32 player_bolts_us[];
extern u8 story_flags_us[];
extern s32 D_001D545C_003B37B0;
__asm__(".extern D_001D545C_003B37B0, 16");
extern s16 D_001A4DBC[];
extern f32 pickup_radius_us[];
extern f32 screen_fade_level_us[2];
extern void mission_result_init(u8 *);
extern void mission_result_teleport_hero(s32, s32, s32);
extern void challenge_terminal_finish(void *);
extern void challenge_message_set(s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 mission_reward(u8 *);
extern void func_003DFF90(s32);
extern s32 mission_has_completion(void *);
extern s32 mission_is_completed(void *);
extern void item_give(s32);
extern void mission_complete(void *);
extern void func_0039FF28(s32, s32, s32);
extern void hero_death_done_us(void);
extern void moby_set_triggered(u8 *, s32);
extern void hero_change_state_us(s32, s32);
extern V_3B4FB0 *class_vtable_get_kind0(s32, s32);
extern s32 game_mode_in_cutscene(void);

void mission_result_update_us(u8 *o) {
    MissionResultVars *s1;
    u8 *s0;
    u8 *t;
    s32 v;
    s32 k;
    u32 x;
    s32 b;
    V_3B4FB0 *r;

    s1 = *(MissionResultVars **)(o + 0x68);
    if (o[0x20] == 0) {
        ((void (*)(u8 *, void *))mission_result_init)(o, s1);
    }
    switch (o[0x20]) {
    case 1:
        *(u16 *)(o + 0x34) |= 2;
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            if (s1->w10 != 0) {
                s1->w14 = 2;
            } else {
                s1->w14 = 0xF0;
            }
            if (s1->wC != 0) {
                if (s1->w18 != -1) {
                    t = moby_array_base_veldin_us + (s1->w18 << 8);
                    t[0x30] = 0xFF;
                    *(u16 *)(t + 0x34) &= 0xFFFD;
                }
                s0 = *(u8 **)(s1->w0 + 0x68);
                if (*(s32 *)(s0 + 0x54) != 0) {
                    v = mission_reward(s1->w0);
                    s1->w1C = v;
                    player_bolts_us[0] += v;
                    func_003DFF90(0xB4);
                } else {
                    s1->w1C = 0;
                }
                if (s0[0x52] != 0 && (mission_has_completion(s1->w0) == 0 || mission_is_completed(s1->w0) == 0)) {
                    k = mission_reward_item_ids_us[s0[0x52]];
                    s1->w20 = k;
                    item_give(k);
                } else {
                    s1->w20 = 0;
                }
                if (s1->w18 != -1) {
                    x = (*(s32 *)s0 & 0x7FF) + ((D_001D545C_003B37B0 & 0x1F) << 11);
                    story_flags_us[0xE6] = x;
                    story_flags_us[0xE5] = x >> 8;
                }
                b = story_flags_us[0xBD];
                mission_complete(s1->w0);
                if (b == 0 && story_flags_us[0xBD] != 0) {
                    s1->w24 = 1;
                    func_0039FF28(1, 0, 0);
                } else {
                    s1->w24 = 0;
                }
                D_001A4DBC[0] = 0x12C;
            }
        }
        if (s1->wC != 0 && s1->w10 == 0) {
            pickup_radius_us[0] = 300.0f;
        }
        if (func_00388398((u8 *)&s1->w14) != 0) {
            if (s1->wC == 0) {
                hero_death_done_us();
            }
            if (s1->w18 != -1 && s1->wC != 0) {
                moby_set_triggered(moby_array_base_veldin_us + (s1->w18 << 8), 1);
                if (D_001D545C_003B37B0 == 0x1A) {
                    hero_change_state_us(0x74, 1);
                }
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 3, -1);
            } else if (s1->w10 != 0) {
                if (s1->wC != 0 && s1->w4 != 0) {
                    ((void (*)(u8 *, s32, s32))moby_set_state)(o, 5, -1);
                } else {
                    ((void (*)(u8 *, s32, s32))moby_set_state)(o, 7, -1);
                }
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 4, -1);
            }
        } else if (s1->w10 == 0) {
            if (s1->wC != 0) {
                challenge_message_set(0xA82, s1->w1C, s1->w20, s1->w24);
            } else {
                challenge_message_set(0xA83, 0, 0, 0);
            }
        }
        break;
    case 3:
        if (moby_state_entered(o) != 0) {
            r = class_vtable_get_kind0(0x19E1, 0x6C);
            r->f18();
        }
        if (game_mode_in_cutscene() == 0) {
            story_flags_us[0xE5] = 0;
            story_flags_us[0xE6] = 0;
            if (s1->wC != 0 && s1->w4 != 0) {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 5, -1);
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 7, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(o) != 0) {
            s1->w14 = 0x28;
        }
        if (s1->wC != 0) {
            challenge_message_set(0xA82, s1->w1C, s1->w20, s1->w24);
        } else {
            challenge_message_set(0xA83, 0, 0, 0);
        }
        if (func_00388398((u8 *)&s1->w14) != 0) {
            screen_fade_level_us[0] = 2.0f;
            if (s1->wC != 0 && s1->w4 != 0) {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 5, -1);
            } else {
                ((void (*)(u8 *, s32, s32))moby_set_state)(o, 7, -1);
            }
        } else {
            screen_fade_level_us[0] = (1.0f - (f32)s1->w14 / 40.0f) * 1.1f;
        }
        break;
    case 5:
        ((void (*)(u8 *, void *, s32))mission_result_teleport_hero)(o, s1, s1->w8);
        ((void (*)(u8 *, s32, s32))moby_set_state)(o, 6, -1);
        break;
    case 6:
        if (moby_state_entered(o) != 0) {
            s1->w14 = 0x14;
        }
        if (func_00388398((u8 *)&s1->w14) != 0) {
            screen_fade_level_us[0] = 0.0f;
            ((void (*)(u8 *, s32, s32))moby_set_state)(o, 7, -1);
        } else {
            screen_fade_level_us[0] = ((f32)s1->w14 / 20.0f) * 1.1f;
        }
        break;
    case 7:
        challenge_terminal_finish(s1->w0);
        ((void (*)(u8 *, s32, s32))moby_set_state)(o, 1, -1);
        break;
    }
}
/* localdecomp:end func_L01_003B37B0 */

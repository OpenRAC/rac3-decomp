#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_003A51F0 (src/levels/shared/L02_003A51F0.c): 0.04 -> 0.0333333; 71 -> 85; 84 -> 101; 0.06 -> 0.05; 108 -> 130 */
/* localdecomp:start func_L02_003A32D0 */
typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
} TravelTriggerVars;

typedef struct {
    u8 p0[0x30];
    u8 v30[0x8];
    f32 f38;
    u8 p3C[0x34];
    u8 v70[0x8];
    f32 f78;
} TravelCuboid;

extern void camera_flythrough_reset(s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void camera_flythrough_start(s32);
extern void hero_move_to(void *, s32, f32);
extern void func_0038E5B8(s32, s32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void checkpoint_save(u8 *, u8 *);
extern void message_show(s32, s32, s32);
extern s32 camera_flythrough_finished(s32);
extern void hero_change_state_florana_us(s32, s32);

extern s32 level_current_us;
extern u8 *hero_pad_us;
extern u8 hero_position_us[];
extern u8 story_flags_us[];
extern s32 message_slot0_owner_florana_us[];
extern u8 *cuboids_florana_us;
extern f32 screen_fade_level_florana_us;

void travel_trigger_update_us(u8 *a0) {
    TravelTriggerVars *p = *(TravelTriggerVars **)(a0 + 0x68);
    s32 mode;

    if (p->w10 != -1 && a0[0xBC] == 0) {
        a0[0xBC] = 1;
        camera_flythrough_reset(p->w10);
    }
    if (a0[0x20] == 0) {
        a0[0x30] = 0xFF;
        if (level_current_us == 4) {
            if (func_0037E0F0(hero_position_us, p->w0, 0)) {
                message_slot_show(0, 9, 0xA48, 1, 0, 0, 0);
                if (*(s32 *)(hero_pad_us + 0x1A4) == 0x10 && message_slot0_owner_florana_us[0] == 9) {
                    moby_set_state(a0, 1, -1);
                }
            }
        } else if (level_current_us == 8 || level_current_us == 0x1B || level_current_us == 0x1C) {
            if (level_current_us == 8 && p->w8 == 0x1B && story_flags_us[0x17] == 1) {
            } else if (func_0037E0F0(hero_position_us, p->w0, 0)) {
                switch (p->wC) {
                case 1:
                    break;
                case 0:
                    message_slot_show(0, 9, 0xC53, 1, 0, 0, 0);
                    break;
                case 2:
                    message_slot_show(0, 9, 0x850, 1, 0, 0, 0);
                    break;
                case 3:
                    message_slot_show(0, 9, 0xC54, 1, 0, 0, 0);
                    break;
                default:
                    message_slot_show(0, 9, 0x850, 1, 0, 0, 0);
                    break;
                }
                mode = level_current_us;
                if ((mode == 0x1B && p->wC == 1)
                    || (*(s32 *)(hero_pad_us + 0x1A4) == 0x10 && message_slot0_owner_florana_us[0] == 9)) {
                    if (p->w4 == -1) {
                        if (mode == 0x1C && p->w8 == 8) {
                            story_flags_us[0x17] = 1;
                        }
                        if (p->w8 == 0x1B) {
                            story_flags_us[0x17] = 1;
                        }
                        if (p->w10 != -1) {
                            moby_set_state(a0, 3, -1);
                            camera_flythrough_start(p->w10);
                        } else if (p->w14 != -1) {
                            TravelCuboid *r;
                            moby_set_state(a0, 4, -1);
                            r = (TravelCuboid *)(cuboids_florana_us + (p->w14 << 7));
                            hero_move_to(r->v30, 0, r->f78);
                        } else {
                            func_0038E5B8(p->w8, 1);
                        }
                    } else {
                        moby_set_state(a0, 1, -1);
                    }
                }
            }
        } else {
            if (func_0037E0F0(hero_position_us, p->w0, 0)) {
                moby_set_state(a0, 1, -1);
            }
        }
    }
    if (a0[0x20] == 1) {
        f32 one = 1.0f;
        func_003BEBF8(&screen_fade_level_florana_us, one, 0.0333333351f);
        if (screen_fade_level_florana_us == one) {
            screen_fade_level_florana_us = 1.5f;
        }
        if (one <= screen_fade_level_florana_us) {
            TravelCuboid *r;
            level_chunk_load(p->w8, 0);
            r = (TravelCuboid *)(cuboids_florana_us + (p->w4 << 7));
            hero_teleport(r->v30, r->v70, 0, 1);
            checkpoint_save(r->v30, r->v70);
            if (level_current_us == 2 && r->f38 < 50.0f) {
                message_show(0xC7A, -1, 0);
            }
            moby_set_state(a0, 2, -1);
        }
    }
    if (a0[0x20] == 2) {
        f32 zero = 0.0f;
        func_003BEBF8(&screen_fade_level_florana_us, zero, 0.0333333351f);
        if (screen_fade_level_florana_us <= zero) {
            screen_fade_level_florana_us = zero;
            moby_set_state(a0, 0, -1);
        }
    }
    if (a0[0x20] == 3) {
        if (camera_flythrough_finished(p->w10)) {
            func_0038E5B8(p->w8, 1);
        }
    }
    if (a0[0x20] == 4) {
        *(u16 *)(a0 + 0x96) += 1;
        if (*(u16 *)(a0 + 0x96) == 0x55) {
            hero_change_state_florana_us(0x69, 1);
        }
        if (*(u16 *)(a0 + 0x96) >= 0x65) {
            func_003BEBF8(&screen_fade_level_florana_us, 1.0f, 0.0500000045f);
        }
        if (*(u16 *)(a0 + 0x96) == 0x82) {
            func_0038E5B8(p->w8, 1);
        }
    }
}
/* localdecomp:end func_L02_003A32D0 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_help_track` in src/levels/shared/hero/hero_reset.c: stats use unscaled
 * frame counts and the hint timers run at 60 Hz.
 */
/* localdecomp:start func_L01_004DD928 */
#include "vu0.h"
extern u8 item_weapon_rows_us[], item_owned_us[];
extern s32 play_time_ticks_us;
extern s32 hero_pad_us;
extern s32 hero_record_last_state_us;
__asm__(".extern D_L01_001DBFE4, 4");
extern s32 D_L01_001DFBC0_004DD928;
extern s32 level_current_us;
extern s32 hero_max_health_us[];

/* one stat record: u16 count (saturating), u32 time (frame counter), u32 mask of levels */
extern struct HelpSlots usage_records_us[], help_slots_us[];
extern struct Hero hero_us;
extern struct StoryFlags story_flags_us;
extern HelpWeaponRow D_L01_002C5640_004DD928[];

/* Per-frame bookkeeping for help messages and records: counts entries into some states, watches
   for a quick left-right stick flick, and shows help messages for conditions such as the number
   of guns owned or maximum health. */
void hero_help_track_us(void)
{
    extern s32 help_show(s32, s32);
    extern s32 challenge_mode_active(void);
    extern s32 item_can_quick_select(s32);
    extern void help_queue_update(void);
    extern s32 hero_camera_allowed(void);
    extern s32 pad_pressed_within(s32, s32, s32, s32);
    extern void objectives_refresh_all_us(void);
    s32 st, neg, n, cnt, i, v;
    f32 ax;
    vu0_v4 stick;

    st = hero_us.state;
    if (hero_record_last_state_us != st) {
        if (st == 0xD || st == 0xF) {
            {
                struct HelpSlots *q;
                s32 x;
                q = usage_records_us;
                if (q[5].count <= 0xFFFE)
                    q[5].count++;
                x = play_time_ticks_us;
                if (q[5].time < x)
                    q[5].time = x;
                q[5].mask = q[5].mask | (1 << level_current_us) | 0x80000000;
            }
        } else if (st == 0xA || st == 0x10) {
            {
                struct HelpSlots *q;
                s32 x;
                q = usage_records_us;
                if (q[4].count <= 0xFFFE)
                    q[4].count++;
                x = play_time_ticks_us;
                if (q[4].time < x)
                    q[4].time = x;
                q[4].mask = q[4].mask | (1 << level_current_us) | 0x80000000;
            }
        } else if (st == 8) {
            {
                struct HelpSlots *q;
                s32 x;
                q = usage_records_us;
                if (q[2].count <= 0xFFFE)
                    q[2].count++;
                x = play_time_ticks_us;
                if (q[2].time < x)
                    q[2].time = x;
                q[2].mask = q[2].mask | (1 << level_current_us) | 0x80000000;
            }
        }
        hero_record_last_state_us = hero_us.state;
    }
    if (help_slots_us[29].count == 0 && level_current_us < 5) {
        if (usage_records_us[39].count == 0 && hero_us.state != 1 && hero_us.state != 0x1D) {
            qzero(&stick);
            stick.x = ((struct Pad *)hero_pad_us)->rx;
            stick.y = ((struct Pad *)hero_pad_us)->ry;
            ax = fabs_asm(stick.x);
            neg = stick.x < 0.0f;
            switch (hero_us.unk_710) {
            case 0:
                if (0.8f < ax) {
                    hero_us.unk_714 = neg;
                    hero_us.unk_710 = 1;
                    hero_us.unk_718 = 0;
                    hero_us.unk_71C = 0;
                }
                break;
            case 1:
                n = hero_us.unk_718 + 1;
                hero_us.unk_718 = n;
                if (ax < 0.2f) {
                    if (n > 10) {
                        hero_us.unk_71C = 0;
                        hero_us.unk_710 = 2;
                    } else {
                        hero_us.unk_710 = 0;
                    }
                } else if (hero_us.unk_714 != neg) {
                    if (n > 10) {
                        hero_us.unk_71C = 0;
                        hero_us.unk_710 = 3;
                    } else {
                        hero_us.unk_710 = 0;
                    }
                }
                break;
            case 2:
                hero_us.unk_71C++;
                if (0.8f < ax && neg != hero_us.unk_714) {
                    hero_us.unk_71C = 0;
                    hero_us.unk_710 = 3;
                } else if (hero_us.unk_71C > 120) {
                    hero_us.unk_710 = 0;
                }
                break;
            case 3:
                n = hero_us.unk_71C + 1;
                hero_us.unk_71C = n;
                if (n > 0x28 && hero_us.unk_718 + 0x14 < n) {
                    {
                        struct HelpSlots *q;
                        s32 x;
                        q = usage_records_us;
                        if (q[40].count <= 0xFFFE)
                            q[40].count++;
                        x = play_time_ticks_us;
                        if (q[40].time < x)
                            q[40].time = x;
                        q[40].mask = q[40].mask | (1 << level_current_us) | 0x80000000;
                    }
                    if (usage_records_us[40].count > 1)
                        help_show(0xB7A, 0x1D);
                    hero_us.unk_710 = 0;
                } else if (ax < 0.2f || neg == hero_us.unk_714) {
                    hero_us.unk_710 = 0;
                }
                break;
            }
        }
    }
    if (D_L01_001DFBC0_004DD928 < 0x78) {
        if (level_current_us == 2 || level_current_us == 4 || level_current_us == 7) {
            v = play_time_ticks_us;
            if ((u32)(v - usage_records_us[20].time) > 216000 && (u32)(v - help_slots_us[60].time) > 216000 &&
                !(help_slots_us[60].mask & 0x80000000)) {
                help_show(0xB99, 0x3C);
            }
        }
    }
    if (D_L01_001DFBC0_004DD928 > 0 && (D_L01_001DFBC0_004DD928 & 0x7F) == 0) {
        if (story_flags_us.unk_DF < 7) {
            cnt = 0;
            for (i = 0; i < 0x9C; i++) {
                if ((D_L01_002C5640_004DD928 + item_weapon_rows_us[i])->unk_08 == 0 && i != 9 && item_owned_us[i] != 0) {
                    if (item_can_quick_select(i))
                        cnt++;
                }
                if (story_flags_us.unk_85 == 0 && (i == 0xB || i == 0x14)) {
                    if (item_owned_us[i])
                        cnt--;
                }
                if (story_flags_us.unk_D6 != 0 && story_flags_us.unk_D6 == i) {
                    if (item_owned_us[i])
                        cnt--;
                }
            }
            if (usage_records_us[21].count == 0) {
                if (cnt >= 9 && help_slots_us[19].count == 0) {
                    if (help_show(0xB3E, 0x13)) {
                        story_flags_us.unk_DF |= 1;
                        objectives_refresh_all_us();
                    }
                } else if (cnt > 0x10 && !(story_flags_us.unk_DF & 2)) {
                    if (help_show(0xB3E, 0x13)) {
                        story_flags_us.unk_DF |= 2;
                        objectives_refresh_all_us();
                    }
                }
            }
            if (cnt >= 9 && !(story_flags_us.unk_DF & 4)) {
                if (hero_camera_allowed()) {
                    if (help_show(0x14FC, 0x11F)) {
                        story_flags_us.unk_DF |= 4;
                        objectives_refresh_all_us();
                    }
                } else {
                    if (help_show(0x14FB, 0x11E)) {
                        story_flags_us.unk_DF |= 4;
                        objectives_refresh_all_us();
                    }
                }
            }
        }
        /* rac2's voice line 0xa23 (rac2 src/pal/levels/shared/L00_002A6688-mode.c: f229c == 17 && f1bc > 250
         * && its history record 0x7a unseen), here help 0x14 between 0x13 and 0x15. Retail keeps only the first
         * two tests' lw/bne/lw/slti: the arm is a dead store (st is not read again), so flow deletes it, flow2's
         * one-pass tidy drops the third test's jump but not the slti's (its block still has two successors),
         * and jump2 deletes that jump once its arm is empty, leaving the compare. No live form exists: a live
         * arm emits code retail lacks, and an arm cse or jump can delete (empty, constant, fresh local) takes
         * the whole test with it (114) or leaves only lw/li (104). Precedent: rac2 src/pal/game/00335118-g8.c
         * (`if (missing > 0) played = vars->item + 1;`: flow deletes the arm and jump2 the emptied test). */
        if (hero_us.state_type == 0x11 && hero_us.state_type_frames > 300 && help_slots_us[20].count == 0)
            st = hero_us.state;
        if (help_slots_us[21].count == 0) {
            if (challenge_mode_active()) {
                if (hero_max_health_us[0] == 200)
                    help_show(0xB40, 0x15);
            } else {
                if (hero_max_health_us[0] == 100)
                    help_show(0xB40, 0x15);
            }
        }
    }
    if (hero_us.lockon_strafing == 0 && (hero_us.look_cam_mode != 1 || pad_pressed_within(0x28, 2, 0, 0) == 0)) {
        hero_us.unk_220 = 0;
    } else if (hero_us.state != 0) {
        hero_us.unk_220++;
    }
    if (hero_us.unk_220 > 0x3C) {
        {
            struct HelpSlots *q;
            s32 x;
            q = usage_records_us;
            if (q[37].count <= 0xFFFE)
                q[37].count++;
            x = play_time_ticks_us;
            if (q[37].time < x)
                q[37].time = x;
            q[37].mask = q[37].mask | (1 << level_current_us) | 0x80000000;
        }
    }
    help_queue_update();
}
/* localdecomp:end func_L01_004DD928 */

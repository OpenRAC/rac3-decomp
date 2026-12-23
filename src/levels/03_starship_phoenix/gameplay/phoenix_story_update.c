#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"

typedef struct StoryTargetMoby {
    u8 pad0[0x30];
    u8 f30;
    u8 pad31[0x33];
    void (*f64)(struct StoryTargetMoby *);
    u8 pad68[0x98];
} StoryTargetMoby;

typedef struct { s32 f0; s32 f4; u8 pad8[4]; s32 fC; u8 pad10[0x14]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; u8 pad44[0x26]; s16 f6A; u8 f6C; } PhoenixStoryVars;

/* localdecomp:start func_L03_00321DD0 */
extern s32 help_slot_63_levels[];
extern s32 help_slot_106_levels[];
extern s32 D_00142C10[];
__asm__(".extern D_001D545C, 16");
extern s32 level_current;
extern u8 item_owned[];
extern u8 story_flags[];
extern u8 hero_position[];
extern void phoenix_music_update(void *);
extern void phoenix_area_help_update(void *);
extern void phoenix_story_start_moby(u8 *, s32);
extern void skin_unlock_earned(void);
extern s32 game_mode_in_cutscene(void);
extern void help_show(s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_set_triggered(u8 *, s32);
extern void objectives_refresh_all(void);
extern s32 timer_tick_short(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern StoryTargetMoby *moby_array;

/* Update of a Starship Phoenix controller, probably its story director. In state 0 it picks one
   of the mobys named in its pvars by story progress and starts it; in states 1 to 3 it plays
   help messages and triggers a moby as the hero enters cuboids. */
void phoenix_story_update(u8 *moby) {
    PhoenixStoryVars *vars = *(PhoenixStoryVars **)(moby + 0x68);
    s32 chosen_index;

    phoenix_music_update(moby);
    phoenix_area_help_update(moby);
    switch (moby[0x20]) {
    case 0:
        skin_unlock_earned();
        if (item_owned[0x22] != 0) {
            chosen_index = vars->f40;
        } else if (story_flags[0x28] != 0) {
            chosen_index = vars->f3C;
        } else if (story_flags[0x20] != 0) {
            chosen_index = vars->f38;
        } else if (story_flags[0x3D] != 0) {
            chosen_index = vars->f34;
        } else if (story_flags[0x74] != 0) {
            chosen_index = vars->f30;
        } else if (item_owned[0x1E] == 0) {
            goto L24;
        } else {
            if (story_flags[0xC] == 0) {
                story_flags[0xC] = 1;
                objectives_refresh_all();
                story_flags[0x16] = 1;
                objectives_refresh_all();
            }
            chosen_index = vars->f28;
        }
        phoenix_story_start_moby(moby, chosen_index);
        break;
    L24:
        phoenix_story_start_moby(moby, vars->f24);
        vars->f6C = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (story_flags[8] != 0) {
            moby_set_state(moby, 2, -1);
            break;
        }
        if (game_mode_in_cutscene() == 0) {
            s32 m = help_slot_63_levels[0];
            s32 bit = 1 << level_current;
            if (!(m & bit)) {
                help_show(0xB9C, 0x3F);
            }
        }
        if (vars->f6C == 0xFF) {
            if (point_in_cuboid(hero_position, vars->fC, 0) != 0) {
                vars->f6C = 0;
                vars->f6A = 3000;
                help_show(0xA1C, 9);
            }
        } else if (timer_tick_short(&vars->f6A) != 0) {
            vars->f6A = 3000;
            if (point_in_cuboid(hero_position, vars->f0, 0) != 0) {
                vars->f6C = (vars->f6C + 1) % 3;
                help_show(0xA1C + vars->f6C, 9 + vars->f6C);
            }
        }
        break;
    case 2:
        if (story_flags[9] != 0) {
            moby_set_state(moby, 4, -1);
        } else if (point_in_cuboid(hero_position, vars->f4, 0) != 0) {
            story_flags[9] = 1;
            objectives_refresh_all();
            moby_set_triggered((u8 *)(moby_array + vars->f2C), 1);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (game_mode_in_cutscene() == 0) {
            if ((D_00142C10[0] & 0x20000) != 0) {
                s32 m = help_slot_106_levels[0];
                s32 bit = 1 << level_current;
                if (!(m & bit)) {
                    help_show(0xCB8, 0x6A);
                }
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
    default:
        break;
    }
}
/* localdecomp:end func_L03_00321DD0 */

/* localdecomp:start func_L03_003220D8 */
typedef struct { u8 pad0[0x20]; s32 f20; u8 pad24[0x30]; s32 f54; s32 f58; s32 f5C; s32 f60; } S_003220D8;
extern StoryTargetMoby *moby_array;
extern u8 hero_position[];
extern s16 music_primary_track[];
extern s32 vr_course_is_running(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void music_request_track(s32, s32);
/* Picks the music track from the controller's pvars (one while a course is running, another
   while the hero is in a cuboid, else the default) and requests it if it is not already the
   wanted one. */
void phoenix_music_update(void *moby) {
    S_003220D8 *vars = *(S_003220D8 **)((u8 *)moby + 0x68);
    s32 track = vars->f54;
    if (vr_course_is_running(moby_array + vars->f20) != 0) {
        track = vars->f58;
    } else if (point_in_cuboid(hero_position, vars->f60, 0) != 0) {
        track = vars->f5C;
    }
    if (music_primary_track[0] != track) {
        music_request_track(track, -1);
    }
}
/* localdecomp:end func_L03_003220D8 */

/* localdecomp:start func_L03_00322160 */
typedef struct S_00322160 {
    u8 pad0[8];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0x24];
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    u8 pad54[0x10];
    s32 f64;
    u16 f68;
} S_00322160;

typedef struct PhoenixStoryMoby {
    u8 pad0[0x68];
    S_00322160 *f68;
} PhoenixStoryMoby;

extern s32 D_00142C10[];
__asm__(".extern D_00142C10, 16");
extern u8 story_flags[];
__asm__(".extern D_001426E0, 16");
extern s16 armor_worn[];
__asm__(".extern D_001426A0, 16");
typedef struct HelpSlotCounts {
    u8 pad0[0x30]; u16 f30; u8 pad32[0x16]; u16 f48; u8 pad4A[0xA]; u16 f54;
    u8 pad56[0xA]; u16 f60; u8 pad62[0x2E]; u16 f90; u8 pad92[0xA]; u16 f9C; u8 pad9E[0xA]; u16 fA8;
    u8 padAA[0x156]; u32 f200; u8 pad204[0x630]; u16 f834;
} HelpSlotCounts;
extern HelpSlotCounts help_slots;
extern u16 D_001A7D00[];
__asm__(".extern D_001A7D00, 16");
extern u8 hero_position[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 vidcomic_issue_1_available;
__asm__(".extern D_001D554F, 16");
extern u8 vidcomic_issue_2_available[3];
__asm__(".extern D_001D5550, 16");
extern u8 D_001D5588;
__asm__(".extern D_001D5588, 16");
extern void help_show(s32, s32);
extern void help_queue_add(s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void objectives_refresh_all(void);

/* Shows the area help messages: each plays when the hero is inside its cuboid and its help slot
   has not been shown yet. Also shows one-time messages kept as flag bits. */
void phoenix_area_help_update(void *moby_arg) {
    PhoenixStoryMoby *moby = moby_arg;
    S_00322160 *vars = moby->f68;
    s32 i;
    u8 *pending;

    if (D_00142C10[0] & 0x10000) {
        vars->f68++;
        if ((s16)vars->f68 >= 0x2EF) {
            if (!(help_slots.f200 & (1 << level_current)) && D_001A7D00[0] == 0) {
                help_show(0xB87, 0x2A);
            }
        }
        if (help_slots.f90 == 0 && vidcomic_issue_1_available == 0) {
            if (point_in_cuboid(hero_position, vars->f10, 0)) help_show(0xA1F, 0xC);
        }
        if (help_slots.fA8 == 0) {
            if (point_in_cuboid(hero_position, vars->f48, 0)) help_show(0xA21, 0xE);
        }
    }
    if (help_slots.f834 == 0) {
        if (point_in_cuboid(hero_position, vars->f44, 0)) help_show(0xEF5, 0xAF);
    }
    if (help_slots.f9C == 0) {
        if (point_in_cuboid(hero_position, vars->f8, 0)) help_show(0xA20, 0xD);
    }
    if (help_slots.f54 == 0) {
        if (point_in_cuboid(hero_position, vars->f14, 0)) help_show(0xA1A, 7);
    }
    if (help_slots.f48 == 0) {
        if (point_in_cuboid(hero_position, vars->f18, 0)) help_show(0xA19, 6);
    }
    if (help_slots.f30 == 0) {
        if (point_in_cuboid(hero_position, vars->f1C, 0)) help_show(0xA17, 4);
    }
    if (point_in_cuboid(hero_position, vars->f50, 0)) {
        for (i = 0; i < 3; i++) {
            s32 has_seen_bit = (u32)i < 8;

            pending = (u8 *)((s32)vidcomic_issue_2_available + i);
            if (!has_seen_bit) {
                if (!*pending) continue;
            } else {
                if (!(((story_flags[0x76] >> i) ^ 1) & 1)) continue;
                if (!*pending) continue;
            }
            do {
                switch (i) {
                case 0:
                    break;
                case 1:
                    help_show(0x1602, 0x136);
                    break;
                case 2:
                    help_show(0x1603, 0x137);
                    break;
                }
            } while (0);
            if (has_seen_bit) story_flags[0x76] |= 1 << i;
            objectives_refresh_all();
        }
    }
    if ((story_flags[0x3E] & 8) && !(story_flags[0x75] & 8) && armor_worn[0] < 3) {
        if ((&D_001D5588)[8]) {
            if (point_in_cuboid(hero_position, vars->f4C, 0)) {
                story_flags[0x75] |= 8;
                objectives_refresh_all();
                help_show(0xC9A, 0x5D);
                help_queue_add(0x15FB, 0x132);
            }
        }
    }
    if (story_flags[9]) {
        if (help_slots.f60 == 0) {
            if (point_in_cuboid(hero_position, vars->f64, 0)) help_show(0xA1B, 8);
        }
    }
}
/* localdecomp:end func_L03_00322160 */

/* localdecomp:start func_L03_00322548 */
extern void moby_set_triggered(u8 *, s32);
extern void moby_set_state(u8 *, s32, s32);

extern StoryTargetMoby *moby_array;

/* Starts the moby at the given index: marks it triggered, sets its byte +0x30 to 0xFF (probably
   so it always updates), runs its update once, then puts the controller in state 4. */
void phoenix_story_start_moby(u8 *controller, s32 moby_index) {
    StoryTargetMoby *target = moby_array + moby_index;

    moby_set_triggered((u8 *)target, 1);
    target->f30 = 0xFF;
    target->f64(target);
    moby_set_state(controller, 4, -1);
}
/* localdecomp:end func_L03_00322548 */

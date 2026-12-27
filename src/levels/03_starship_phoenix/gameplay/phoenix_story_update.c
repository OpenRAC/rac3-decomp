#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

typedef struct StoryTargetMoby {
    u8 pad0[0x30];
    u8 update_dist;
    u8 pad31[0x33];
    void (*update)(struct StoryTargetMoby *);
    u8 pad68[0x98];
} StoryTargetMoby;


/* localdecomp:start func_L03_00321DD0 */
extern s32 help_slot_63_levels[];
extern s32 help_slot_106_levels[];
extern s32 D_00142C10[];
__asm__(".extern D_001D545C, 16");
extern s32 level_current;
extern u8 item_owned[];
extern u8 story_flags[];
extern u8 hero_position[];
extern void phoenix_music_update(struct Moby *);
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
void phoenix_story_update(struct Moby *moby) {
    struct PhoenixVars *vars = moby->pvar;
    s32 chosen_index;

    phoenix_music_update(moby);
    phoenix_area_help_update(moby);
    switch (moby->state) {
    case 0:
        skin_unlock_earned();
        if (item_owned[0x22] != 0) {
            chosen_index = vars->chosen_index_40;
        } else if (story_flags[0x28] != 0) {
            chosen_index = vars->chosen_index_3C;
        } else if (story_flags[0x20] != 0) {
            chosen_index = vars->chosen_index_38;
        } else if (story_flags[0x3D] != 0) {
            chosen_index = vars->chosen_index_34;
        } else if (story_flags[0x74] != 0) {
            chosen_index = vars->chosen_index_30;
        } else if (item_owned[0x1E] == 0) {
            goto L24;
        } else {
            if (story_flags[0xC] == 0) {
                story_flags[0xC] = 1;
                objectives_refresh_all();
                story_flags[0x16] = 1;
                objectives_refresh_all();
            }
            chosen_index = vars->chosen_index_28;
        }
        phoenix_story_start_moby(moby, chosen_index);
        break;
    L24:
        phoenix_story_start_moby(moby, vars->moby_index);
        vars->unk_6C = 0xFF;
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
        if (vars->unk_6C == 0xFF) {
            if (point_in_cuboid(hero_position, vars->cuboid_index3, 0) != 0) {
                vars->unk_6C = 0;
                vars->timer = 3000;
                help_show(0xA1C, 9);
            }
        } else if (timer_tick_short(&vars->timer) != 0) {
            vars->timer = 3000;
            if (point_in_cuboid(hero_position, vars->cuboid_index, 0) != 0) {
                vars->unk_6C = (vars->unk_6C + 1) % 3;
                help_show(0xA1C + vars->unk_6C, 9 + vars->unk_6C);
            }
        }
        break;
    case 2:
        if (story_flags[9] != 0) {
            moby_set_state(moby, 4, -1);
        } else if (point_in_cuboid(hero_position, vars->cuboid_index2, 0) != 0) {
            story_flags[9] = 1;
            objectives_refresh_all();
            moby_set_triggered((u8 *)(moby_array + vars->unk_2C), 1);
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
extern s16 music_primary_track[];
extern s32 vr_course_is_running(void *);
extern void music_request_track(s32, s32);
/* Picks the music track from the controller's pvars (one while a course is running, another
   while the hero is in a cuboid, else the default) and requests it if it is not already the
   wanted one. */
void phoenix_music_update(struct Moby *moby) {
    struct PhoenixVars *vars = moby->pvar;
    s32 track = vars->track_54;
    if (vr_course_is_running(moby_array + vars->unk_20) != 0) {
        track = vars->track_58;
    } else if (point_in_cuboid(hero_position, vars->cuboid_index4, 0) != 0) {
        track = vars->track_5C;
    }
    if (music_primary_track[0] != track) {
        music_request_track(track, -1);
    }
}
/* localdecomp:end func_L03_003220D8 */

/* localdecomp:start func_L03_00322160 */


__asm__(".extern D_00142C10, 16");
__asm__(".extern D_001426E0, 16");
extern s16 armor_worn[];
__asm__(".extern D_001426A0, 16");
extern HelpSlotCounts help_slots;
extern u16 D_001A7D00[];
__asm__(".extern D_001A7D00, 16");
__asm__(".extern D_001D545C, 16");
extern u8 vidcomic_issue_1_available;
__asm__(".extern D_001D554F, 16");
extern u8 vidcomic_issue_2_available[3];
__asm__(".extern D_001D5550, 16");
extern u8 D_001D5588;
__asm__(".extern D_001D5588, 16");
extern void help_queue_add(s32, s32);

/* Shows the area help messages: each plays when the hero is inside its cuboid and its help slot
   has not been shown yet. Also shows one-time messages kept as flag bits. */
void phoenix_area_help_update(void *moby_arg) {
    struct Moby *moby = moby_arg;
    PhoenixAreaHelpUpdateView *vars = moby->pvar;
    s32 i;
    u8 *pending;

    if (D_00142C10[0] & 0x10000) {
        vars->counter++;
        if ((s16)vars->counter >= 0x2EF) {
            if (!(help_slots.unk_200 & (1 << level_current)) && D_001A7D00[0] == 0) {
                help_show(0xB87, 0x2A);
            }
        }
        if (help_slots.unk_90 == 0 && vidcomic_issue_1_available == 0) {
            if (point_in_cuboid(hero_position, vars->cuboid_index2, 0)) help_show(0xA1F, 0xC);
        }
        if (help_slots.unk_A8 == 0) {
            if (point_in_cuboid(hero_position, vars->unk_48, 0)) help_show(0xA21, 0xE);
        }
    }
    if (help_slots.unk_834 == 0) {
        if (point_in_cuboid(hero_position, vars->unk_44, 0)) help_show(0xEF5, 0xAF);
    }
    if (help_slots.unk_9C == 0) {
        if (point_in_cuboid(hero_position, vars->cuboid_index, 0)) help_show(0xA20, 0xD);
    }
    if (help_slots.unk_54 == 0) {
        if (point_in_cuboid(hero_position, vars->cuboid_index3, 0)) help_show(0xA1A, 7);
    }
    if (help_slots.unk_48 == 0) {
        if (point_in_cuboid(hero_position, vars->cuboid_index4, 0)) help_show(0xA19, 6);
    }
    if (help_slots.unk_30 == 0) {
        if (point_in_cuboid(hero_position, vars->cuboid_index5, 0)) help_show(0xA17, 4);
    }
    if (point_in_cuboid(hero_position, vars->unk_50, 0)) {
        for (i = 0; i < 3; i++) {
            s32 has_seen_bit = (u32)i < 8;

            pending = (vidcomic_issue_2_available + i);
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
            if (point_in_cuboid(hero_position, vars->unk_4C, 0)) {
                story_flags[0x75] |= 8;
                objectives_refresh_all();
                help_show(0xC9A, 0x5D);
                help_queue_add(0x15FB, 0x132);
            }
        }
    }
    if (story_flags[9]) {
        if (help_slots.unk_60 == 0) {
            if (point_in_cuboid(hero_position, vars->unk_64, 0)) help_show(0xA1B, 8);
        }
    }
}
/* localdecomp:end func_L03_00322160 */

/* localdecomp:start func_L03_00322548 */


/* Starts the moby at the given index: marks it triggered, sets its byte +0x30 to 0xFF (probably
   so it always updates), runs its update once, then puts the controller in state 4. */
void phoenix_story_start_moby(u8 *controller, s32 moby_index) {
    StoryTargetMoby *target = moby_array + moby_index;

    moby_set_triggered((u8 *)target, 1);
    target->update_dist = 0xFF;
    target->update(target);
    moby_set_state(controller, 4, -1);
}
/* localdecomp:end func_L03_00322548 */

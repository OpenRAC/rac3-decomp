#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/vidcomic/vidcomic_console_update.h"
#include "pvars/shared_gameplay.h"
#include "pvars/starship_phoenix.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"

/* localdecomp:start func_L03_00397698 */
typedef struct {
    /* 0x00 */ int moby_index;
    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ int pending_bolts;
    /* 0x1C */ u8 c1c;
    /* 0x1D */ u8 c1d;
    /* 0x1E */ u8 c1e;
    /* 0x1F */ u8 level;
} VidcomicConsoleVars;
extern s32 level_change_source_level; __asm__(".extern D_001D4CF0, 16");
extern s32 level_current; __asm__(".extern D_001D545C_sda_00397698, 4");
extern s32 game_mode_current_sda_00397698; __asm__(".extern D_001D6694_sda_00397698, 4");
extern s32 game_mode_current; __asm__(".extern D_L03_001D6694, 16");
extern u8 story_flag_08[]; __asm__(".extern D_001426E8, 16");
extern s32 level_frame_count; __asm__(".extern D_001DF4C0_sda, 4");
extern s32 player_bolts[]; __asm__(".extern D_00142660, 16");
extern char *moby_array; __asm__(".extern D_L03_001DF99C, 16");
extern s32 D_00142C10[]; __asm__(".extern D_00142C10, 16");
extern s32 message_slot0_owner[]; __asm__(".extern D_L03_002D09B0, 16");
extern struct Pad *hero_pad; __asm__(".extern D_001D52FC_sda_00397698, 4");
extern s32 D_001DE320_sda; __asm__(".extern D_001DE320_sda, 4");
extern s32 D_001DE330_sda; __asm__(".extern D_001DE330_sda, 4");
extern s32 D_001DE2F0_sda; __asm__(".extern D_001DE2F0_sda, 4");
extern u8 D_001DE308_sda; __asm__(".extern D_001DE308_sda, 4");
extern void vidcomic_console_init();
extern int game_mode_in_cutscene();
extern int vidcomic_grant_reward(void *);
extern int vidcomic_hero_can_use(struct Moby *);
extern void vidcomic_find_playable(struct Moby *);
extern void moby_set_triggered(void *, int);
extern int moby_state_entered(void *);
extern void camera_scripted_set(int, void *, void *, int, int, int);
extern void camera_end_current(int, int);
extern s32 message_slot_show(int, int, int, int, int, int, int);
extern void moby_set_state(void *, int, int);
extern void game_mode_push(int, int, int, int, int);
extern void level_visit_start(int);
extern void pad_reset_input(void *);
/* Update of the vid-comic console (probably): pays out bolts and first-time rewards after an
   issue, then runs the states for using it, its messages, the issue menu and starting a level. */
void vidcomic_console_update(struct Moby *moby) {
    VidcomicConsoleVars *pvars = moby->pvar;
    int arg;
    int pending_bolts;
    int mode;
    if (moby->state == 0) {
        vidcomic_console_init(moby);
        mode = game_mode_current_sda_00397698;
    } else {
        if ((u32)(level_change_source_level - 0x1F) < 5) level_change_source_level = level_current;
        mode = game_mode_current;
    }
    if (mode == 2) return;
    if (game_mode_in_cutscene() != 0) return;
    switch (moby->state) {
    case 3:
        if (story_flag_08[0] == 0) return;
        if (level_frame_count < 6) return;
        if (game_mode_in_cutscene() != 0) return;
        if (pvars->c1c != 0) {
            vidcomic_grant_reward(moby);
            pvars->c1c = 0;
        }
        pending_bolts = pvars->pending_bolts;
        if (pending_bolts != 0) {
            player_bolts[0] += pending_bolts;
            pvars->pending_bolts = 0;
        }
        if (vidcomic_hero_can_use(moby) == 0) return;
        vidcomic_find_playable(moby);
        if (pvars->c1d & 1) {
            moby_set_triggered(moby_array + (pvars->moby_index << 8), 1);
            if (D_00142C10[0] & 0x80000) {
                moby_set_state(moby, 6, -1);
                return;
            } else {
                moby_set_state(moby, 1, -1);
                return;
            }
        } else {
            moby_set_state(moby, 6, -1);
            return;
        }
    case 10:
        if (moby_state_entered(moby) != 0) camera_scripted_set(0, &D_001DE320_sda, &D_001DE330_sda, 4, 0, 0);
        moby->state_time++;
        if (D_001DE2F0_sda < moby->state_time) {
            camera_end_current(0, 2);
            moby_set_state(moby, 3, -1);
        }
        return;
    case 6:
        if (pvars->c1e != 0) {
            moby_set_state(moby, 9, -1);
            return;
        } else {
            moby_set_state(moby, 5, -1);
            return;
        }
    case 5:
        message_slot_show(0, 1, 0xA22, 1, 0, 0, 0);
        if (message_slot0_owner[0] == 1 && (hero_pad->pressed & 0x10)) moby_set_state(moby, 7, -1);
        if (vidcomic_hero_can_use(moby) != 0) return;
        moby_set_state(moby, 3, -1);
        return;
    case 9:
        message_slot_show(0, 1, 0xA23, 1, 0, 0, 0);
        if (message_slot0_owner[0] == 1 && (hero_pad->pressed & 0x10)) moby_set_state(moby, 4, -1);
    case 7:
        if (vidcomic_hero_can_use(moby) != 0) return;
        moby_set_state(moby, 3, -1);
        return;
    case 4:
        game_mode_push(3, 1, 0xF, 0, 0);
        moby_set_state(moby, 3, -1);
        return;
    case 1:
        if ((D_00142C10[0] & 0x80000) == 0) return;
        level_visit_start(D_001DE308_sda);
        pad_reset_input(hero_pad);
        moby_set_state(moby, 3, -1);
        return;
    case 8:
        if (game_mode_in_cutscene() != 0) return;
        level_visit_start(pvars->level);
        moby_set_state(moby, 3, -1);
        return;
    case 2:
    default:
        return;
    }
}
/* localdecomp:end func_L03_00397698 */

/* localdecomp:start func_L03_003979F0 */
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ int cuboid_index;
    /* 0x14 */ char unk_14[4];
    /* 0x18 */ int unk_18;
    /* 0x1C */ char p1c;
} S_003979F0b;
extern void *D_001DE310_sda_003979F0; __asm__(".extern D_001DE310_sda_003979F0, 4");
extern s32 level_change_source_level_sda; __asm__(".extern D_001D4CF0_sda, 4");
extern s32 level_change_source_level; __asm__(".extern D_001D4CF0, 16");
extern u8 story_flags[];
extern u8 *cuboids; __asm__(".extern D_L03_001DFA80, 16");
extern void hero_teleport(u8 *, u8 *, int, int);
extern void autosave_request(int, int);


/* Sets up the console. When the hero comes back from a vid-comic level it collects the bolts won
   there, grants that issue's reward and moves the hero back in front of it. */
void vidcomic_console_init(struct Moby *moby) {
    S_003979F0b *pvars = (((struct Moby *)moby)->pvar);
    int i;
    int rewarded;
    D_001DE310_sda_003979F0 = moby;
    vidcomic_find_playable(moby);
    if ((u32)(level_change_source_level - 0x1F) < 5) {
        pvars->unk_18 = 0;
        for (i = 2; i >= 0; i--) {
            pvars->unk_18 <<= 8;
            pvars->unk_18 += story_flags[0x57 - (2 - i)];
        }
        story_flags[0x55] = 0;
        story_flags[0x56] = 0;
        story_flags[0x57] = 0;
        pvars->p1c = level_change_source_level;
        rewarded = vidcomic_grant_reward(moby) & 0xFF;
        pvars->p1c = 0;
        hero_teleport(cuboids + (pvars->cuboid_index << 7) + 0x30, cuboids + (pvars->cuboid_index << 7) + 0x70, 0, 1);
        if (moby->state == 0) {
            if (rewarded) {
                int previous_level = level_change_source_level_sda;
                level_change_source_level_sda = 3;
                autosave_request(1, -1);
                level_change_source_level = previous_level;
                moby_set_state(moby, 10, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
    } else {
        moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L03_003979F0 */

/* localdecomp:start func_L03_00397B38 */
extern u8 item_owned_flags[8]; __asm__(".extern D_001D5530, 16");
/* Rebuilds the mask and count of playable vid-comic issues: an issue must be found and, after
   the first, the one before it completed. */
void vidcomic_find_playable(struct Moby *moby) {
    struct VidcomicFindPlayableVars *pvars = moby->pvar;
    struct StoryFlag *progress = story_flags;
    int issue = 0;
    u32 previous;
    u32 level;
    pvars->unk_1D = 0;
    pvars->counter = 0;
    do {
        level = (&D_001DE308_sda)[issue];
        if (item_owned_flags[level] != 0) {
            if (issue != 0) {
                previous = (&D_001DE308_sda)[issue - 1];
                previous -= 0x1E;
            }
            if (issue == 0 || (previous < 8 && !(((progress->unk_54 >> ((&D_001DE308_sda)[issue - 1] - 0x1E)) ^ 1) & 1))) {
                pvars->unk_1D |= 1 << issue;
                pvars->counter++;
            }
        }
        issue++;
    } while (issue < 6);
}
/* localdecomp:end func_L03_00397B38 */

/* localdecomp:start func_L03_00397BF0 */
extern struct HelpState help_state;
extern u16 D_00143954[];
extern struct Hero hero;
extern s32 point_in_cuboid(void *, s32, s32);
/* Returns 1 if the hero is inside the console's cuboid and free to use it. */
s32 vidcomic_hero_can_use(struct Moby *moby) {
    struct VidcomicHeroCanUseVars *pvars = moby->pvar;
    s32 usable = 0;
    if ((help_state.state != 0 || help_state.request != -1) && D_00143954[0] != 0) {
    } else if (hero.body_kind == 0 && hero.guise_timer == 0) {
        usable = point_in_cuboid(&hero.pos, pvars->cuboid_index, 0) != 0;
    }
    return usable;
}
/* localdecomp:end func_L03_00397BF0 */

/* localdecomp:start func_L03_00397C78 */
typedef struct {
    /* 0x00 */ char pad[0x30];
    /* 0x30 */ unsigned char unk_30;
    /* 0x31 */ char pad2[0x33];
    /* 0x64 */ void (*unk_64)(void *);
} S_00397C78;
extern char *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern void hero_change_state(int, int);
/* Plays the scene moby of the given index: marks it triggered, runs its update once, lets go of
   the hero and puts the console in state 3. */
void vidcomic_play_reward_scene(struct Moby *console, int scene_index) {
    S_00397C78 *scene = (S_00397C78 *)(moby_array + (scene_index << 8));
    moby_set_triggered(scene, 1);
    scene->unk_30 = 0xFF;
    scene->unk_64(scene);
    console->update_dist = 0x40;
    hero_change_state(0, 1);
    moby_set_state(console, 3, -1);
}
/* localdecomp:end func_L03_00397C78 */

/* localdecomp:start func_L03_00397CF8 */
typedef struct {
    /* 0x00 */ char unk_00[4];
    /* 0x04 */ int scene;
    /* 0x08 */ int scene2;
    /* 0x0C */ int scene3;
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ u8 state;
} S_00397CF8b;
typedef struct {
    /* 0x00 */ char p[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ char unk_31[0x37];
    /* 0x68 */ S_00397CF8b *pvars;
} S_00397CF8a;
extern u8 story_flag_0b[]; __asm__(".extern D_001426EB, 16");
extern u8 vidcomic_done_flags[]; __asm__(".extern D_00142734, 16");
extern s32 D_00142C24[]; __asm__(".extern D_00142C24, 16");
extern s32 D_00142C20[]; __asm__(".extern D_00142C20, 16");
extern s32 scene_seen_bits_1[]; __asm__(".extern D_00142BC4, 16");
extern char popup_queue[]; __asm__(".extern D_L03_001E8FC0, 16");
extern int popup_queue_push(void *, int);
extern void popup_queue_show_next(void *);
/* Grants the one-time reward of the finished issue (level id in pvars+0x1C) if it has not been
   given. Returns 0 when it starts a reward scene, otherwise 1. */
int vidcomic_grant_reward(void *moby) {
    S_00397CF8a *console = moby;
    S_00397CF8b *pvars = console->pvars;
    int scene;
    char *messages;
    unsigned long owned;
    switch (pvars->state) {
    case 0x1F:
        if (story_flag_0b[0] == 0) return 1;
        owned = D_00142C24[0];
        if (((owned >> 5) & 1) == 1) return 1;
        scene = pvars->scene;
        goto tailA;
    case 0x20:
        if ((vidcomic_done_flags[0] & 4) == 0) return 1;
        owned = D_00142C20[0];
        if (((owned >> 1) & 1) == 1) return 1;
        scene = pvars->scene2;
        goto tailA;
    case 0x21:
        if ((vidcomic_done_flags[0] & 8) == 0) return 1;
        owned = scene_seen_bits_1[0];
        if (((owned >> 4) & 1) == 0) {
            messages = popup_queue;
            scene = 0x24;
            goto tailB;
        }
        return 1;
    case 0x22:
        if ((vidcomic_done_flags[0] & 0x10) == 0) return 1;
        owned = scene_seen_bits_1[0];
        if (((owned >> 6) & 1) == 0) {
            messages = popup_queue;
            scene = 0x26;
        tailB:
            if (popup_queue_push(messages, scene)) popup_queue_show_next(messages);
        }
        return 1;
    case 0x23:
        if ((vidcomic_done_flags[0] & 0x20) == 0) return 1;
        owned = D_00142C24[0];
        if (((owned >> 4) & 1) == 1) return 1;
        scene = pvars->scene3;
    tailA:
        vidcomic_play_reward_scene(console, scene);
        console->unk_30 = 0xFF;
        return 0;
    default:
        return 1;
    }
}
/* localdecomp:end func_L03_00397CF8 */

/* localdecomp:start func_L03_00397E78 */
typedef struct {
    /* 0x00 */ char pad[0x68];
    /* 0x68 */ char *pvars;
} S_00397E78;
extern S_00397E78 *D_001DE310_sda;
__asm__(".extern D_001DE310_sda, 4");
/* Stores a in the console's pvars+0x1C, the finished-issue slot. */
void vidcomic_set_finished_issue(int level) {
    struct VidcomicVars *pvars = D_001DE310_sda->pvars;
    if (pvars != 0) {
        pvars->unk_00[28] = level;
    }
}
/* localdecomp:end func_L03_00397E78 */

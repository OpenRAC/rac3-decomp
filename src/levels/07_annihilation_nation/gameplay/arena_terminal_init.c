#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_terminal_init.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* localdecomp:start func_L07_003C0BE8 */
typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x10];
    s32 f1C;
} ArenaTerminalInitVars;

extern u8 *arena_terminal_moby;
__asm__(".extern D_001DE550_sda, 4");
extern char *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern u8 story_flags[];
extern u8 item_owned_1e_us[];
extern s32 D_00142C30[];
extern u8 item_owned_flags[] __attribute__((section(".sdata")));

extern void level_chunk_load(s32, s32);
extern void music_request_track(s32, s32);
extern void moby_set_triggered(char *, s32);
extern void moby_set_state(s32, s32, s32);
extern void arena_reward_trigger_a(char *);
extern void arena_reward_trigger_b(char *);

/* Initializes the arena terminal. On the first visit it sends the terminal straight to the
   introductory path (state 10); otherwise it fires a pending reward trigger if one is owed and
   picks the starting state. */
void arena_terminal_init(u8 *moby) {
    ArenaTerminalInitVars *vars;
    char *linked;

    level_chunk_load(1, 0);
    vars = *(ArenaTerminalInitVars **)(moby + 0x68);
    arena_terminal_moby = moby;
    music_request_track(vars->f1C, -1);

    if ((D_00142C30[0] & 0x10000) == 0) {
        linked = annihilation_moby_base + (vars->f8 << 8);
        moby_set_triggered(linked, 1);
        (*(void (**)(char *))(linked + 0x64))(linked);
        moby_set_state((s32)moby, 0xA, -1);
        return;
    }
    if (story_flags[0x8F] != 0 && item_owned_1e_us[0] == 0) {
        arena_reward_trigger_a((char *)moby);
        moby_set_state((s32)moby, 1, -1);
        return;
    }
    if (story_flags[0x91] != 0 && item_owned_flags[0xD] == 0) {
        arena_reward_trigger_b((char *)moby);
        moby_set_state((s32)moby, 1, -1);
        return;
    }
    moby_set_state((s32)moby, 2, -1);
}
/* localdecomp:end func_L07_003C0BE8 */

/* localdecomp:start func_L07_003C0D00 */
void camera_end_current(s32, s32);
void moby_set_state(s32, s32, s32);
void hero_change_state(s32, s32);

/* Leaves the arena menu: returns the hero to idle, ends the scripted camera and puts the
   terminal back in its waiting state. */
void arena_menu_close(s32 moby) {
    hero_change_state(0, 1);
    camera_end_current(0, 2);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003C0D00 */

/* localdecomp:start func_L07_003C0D48 */
extern u8 *arena_terminal_moby;
__asm__(".extern D_001DE550_sda, 4");
extern u8 arena_menu_prize_text_003C0D48 __asm__("D_L07_001E1710");
__asm__(".extern D_L07_001E1710, 16");
extern u8 arena_menu_win_count_text_003C0D48 __asm__("D_L07_001E1708");
__asm__(".extern D_L07_001E1708, 16");
extern void gui_element_set_text(s32, void *);
extern s32 text_get(s32);
extern void arena_challenge_masks(void *, void *, void *, void *);
extern void arena_menu_refresh(void *);
extern void hero_change_state(s32, s32);
extern void moby_set_state(s32, s32, s32);

/* Opens the arena challenge menu: fills in the labels, works out which challenges are completed
   and which are open, draws the list and freezes the hero. */
void arena_menu_open(void) {
    u8 *moby = arena_terminal_moby;
    u8 *vars = *(u8 **)(moby + 0x68);

    gui_element_set_text(0x47001E, &arena_menu_prize_text_003C0D48);
    gui_element_set_text(0x470019, (void *)text_get(0xC45));
    gui_element_set_text(0x47001A, &arena_menu_win_count_text_003C0D48);
    gui_element_set_text(0x470007, (void *)text_get(0xC44));
    arena_challenge_masks(vars + 0x20, vars + 0x24, vars + 0x39, vars + 0x3A);
    arena_menu_refresh(moby);
    hero_change_state(0x74, 1);
    moby_set_state((s32)moby, 4, -1);
}
/* localdecomp:end func_L07_003C0D48 */

/* localdecomp:start func_L07_003C0E08 */
extern char *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");

extern void arena_challenge_start(s32 a);
void moby_set_state(s32, s32, s32);
/* Starts a challenge of the first kind by calling `arena_challenge_start` on the terminal's second
   linked moby, then sets state 6. kind is not used. */
void arena_start_wave_challenge(O_B *moby, s32 kind) {
    arena_challenge_start((s32)(annihilation_moby_base + (moby->p68->idx << 8)));
    moby_set_state((s32)moby, 6, -1);
}
/* localdecomp:end func_L07_003C0E08 */

/* localdecomp:start func_L07_003C0E58 */
extern char *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern void hero_teleport(void *a, void *b, s32 c, s32 d);
extern void arena_l07_challenge_start(void *p, s32 flag);

/* Starts a challenge of the second kind: moves the hero to the terminal's first linked moby,
   starts it with the given variant and sets state 5. */
void arena_start_course_challenge(char *moby, s32 variant) {
    char *controller = annihilation_moby_base + (**(s32 **)(moby + 0x68) << 8);
    hero_teleport(controller + 0x10, controller + 0xF0, 0x74, 1);
    arena_l07_challenge_start(controller, variant & 0xFF);
    moby_set_state(moby, 5, -1);
}
/* localdecomp:end func_L07_003C0E58 */

/* localdecomp:start func_L07_003C0ED8 */
typedef struct { u8 pad0[4]; s16 h4; u8 pad6[0x1E]; } ArenaNextRoundRow;
extern ArenaNextRoundRow arena_challenge_menu_table[];
extern void arena_start_selected_challenge(u8 *);
/* Moves on from a won challenge: starts its follow-on round if the table names one, otherwise
   sets state 8 to fade out. */
void arena_next_round(u8 *moby, s32 challenge) {
    u8 *vars = *(u8 **)(moby + 0x68);
    ArenaNextRoundRow *entry = &arena_challenge_menu_table[challenge];
    if (entry->h4 == -1) {
        moby_set_state(moby, 8, -1);
    } else {
        vars[0x38] = entry->h4;
        arena_start_selected_challenge(moby);
    }
}
/* localdecomp:end func_L07_003C0ED8 */

/* localdecomp:start func_L07_003C0F40 */
typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[4];
    u8 b38;
    u8 pad39[2];
    u8 b3B;
} ArenaStartVars;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 pad4[0x20];
} ArenaChallengeKindRow;

extern ArenaChallengeKindRow arena_challenge_menu_table_003C0F40[];
extern void arena_start_wave_challenge(O_B *, s32);
extern void arena_start_course_challenge(char *, s32);
extern void weapon_objects_end(s32, s32);
extern void items_refill_ammo(void);
extern void hero_change_state(s32, s32);

/* Starts the currently selected challenge with the routine for its kind, clears the previous
   result and returns the hero to idle. */
void arena_start_selected_challenge(u8 *moby) {
    ArenaStartVars *vars = *(ArenaStartVars **)(moby + 0x68);
    ArenaChallengeKindRow *entry = &arena_challenge_menu_table_003C0F40[vars->b38];

    if (entry->b0 == 0) {
        arena_start_wave_challenge((O_B *)moby, entry->h2);
    } else {
        arena_start_course_challenge((char *)moby, entry->h2);
    }
    weapon_objects_end(0, 0);
    items_refill_ammo();
    vars->f30 = 0;
    vars->b3B = 0;
    hero_change_state(0, 1);
}
/* localdecomp:end func_L07_003C0F40 */

/* localdecomp:start func_L07_003C0FC8 */
extern u8 story_flags[];

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
} ArenaUnlockRow;

extern ArenaNextRoundRow arena_challenge_menu_table[];
extern s32 arena_requirement_met(s32);

/* Builds the bit masks of completed and open challenges (31 in all) and their counts. A
   challenge is open when its requirement is met, every prerequisite challenge is completed and
   it has not been completed itself. */
void arena_challenge_masks(void *done_mask_out, void *open_mask_out, void *done_count_out, void *open_count_out) {
    s32 *done_mask = done_mask_out;
    s32 *open_mask = open_mask_out;
    u8 *done_count = done_count_out;
    u8 *open_count = open_count_out;
    s32 i;
    s32 j;

    *done_mask = 0;
    *done_count = 0;
    *open_mask = 0;
    *open_count = 0;
    for (i = 0; i < 0x1F; i++) {
        if (story_flags[0x8E + i] != 0) {
            *done_mask |= 1 << i;
            (*done_count)++;
        }
    }
    for (j = 0; j < 0x1F; j++) {
        ArenaUnlockRow *entry = &((ArenaUnlockRow *)arena_challenge_menu_table)[j];

        if (entry->f1C != -1) {
            if (arena_requirement_met(entry->f1C) == 0) {
                continue;
            }
        }
        if ((entry->f20 & *done_mask) != entry->f20) {
            continue;
        }
        *open_mask |= 1 << j;
        (*open_count)++;
    }
    *open_mask &= ~*done_mask;
    *open_count -= *done_count;
}
/* localdecomp:end func_L07_003C0FC8 */

/* localdecomp:start func_L07_003C1120 */
extern u8 annihilation_alt_scale_flag[];
/* Tells whether a challenge requirement is met: requirement 0 needs the progress byte
   `annihilation_alt_scale_flag`, any other value always passes. */
s32 arena_requirement_met(s32 requirement) {
    if (requirement == 0) {
        return annihilation_alt_scale_flag[0];
    }
    return 1;
}
/* localdecomp:end func_L07_003C1120 */

/* localdecomp:start func_L07_003C1138 */
typedef struct { u8 pad0[0x68]; u8 *p68; } ArenaWinMoby;

typedef struct {
    u8 pad0[0xC];
    u8 bC;
    u8 padD[3];
    s32 f10;
    u8 pad14[0x10];
} ArenaRewardRow;

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[4];
    u8 b38;
    u8 pad39[2];
    u8 b3B;
} ArenaResultVars;

extern ArenaRewardRow arena_challenge_menu_table_003C1138[];
extern u8 story_flags[];
extern s32 player_bolts[];
extern u8 D_001D54B9_003C1138;
__asm__(".extern D_001D54B9_003C1138, 16");
extern u8 arena_menu_cursor;
extern u8 arena_menu_scroll;

extern s32 arena_grant_reward();
extern s32 arena_prize_bolts(s32);
extern void skill_point_award(s32);
extern void autosave_request(s32, s32);
extern void moby_set_state(s32, s32, s32);

/* Records a won challenge: grants its one-off reward or else pays the bolt prize, counts the
   win, awards a skill point and notes when all 31 are done, then shows the result screen. */
void arena_challenge_won(ArenaWinMoby *moby, s32 challenge) {
    ArenaRewardRow *entry = &arena_challenge_menu_table_003C1138[challenge];
    ArenaResultVars *vars = (ArenaResultVars *)moby->p68;
    s32 prize;
    s32 i;
    s32 all_done;

    if (arena_grant_reward(moby, entry->f10) == 0 || entry->bC != 0) {
        prize = arena_prize_bolts(challenge);
        vars->f30 = prize;
        player_bolts[0] += prize;
    } else {
        vars->f30 = -1;
    }

    if (story_flags[challenge + 0x8E] < 0xFF) {
        story_flags[challenge + 0x8E]++;
    }

    if (D_001D54B9_003C1138 == 0) {
        if (story_flags[0x9C] != 0 && story_flags[0xAC] != 0) {
            skill_point_award(9);
        }
    }

    if (story_flags[0xBC] == 0) {
        all_done = 1;
        i = 0;
        for (;;) {
            if (i >= 0x1F) {
                break;
            }
            if (story_flags[i + 0x8E] == 0) {
                all_done = 0;
                break;
            }
            i++;
        }
        if (all_done) {
            vars->b3B = 1;
            story_flags[0xBC] = 1;
        }
    }

    autosave_request(1, -1);
    arena_menu_scroll = 0;
    arena_menu_cursor = 0;
    moby_set_state((s32)moby, 7, -1);
}
/* localdecomp:end func_L07_003C1138 */

/* localdecomp:start func_L07_003C12A8 */
typedef struct { u8 pad0[0x68]; u8 *p68; } ArenaRewardMoby;

extern u8 item_owned_1e_us[];
extern u8 D_001426F5[];
extern u8 D_001D553D_003C12A8;
extern u8 vidcomic_issue_3_available;
__asm__(".extern D_001D553D_003C12A8, 16");
__asm__(".extern D_001D5551_003C12A8, 16");
extern void objectives_refresh_all(void);
extern void arena_reward_trigger_a(char *);
extern void arena_reward_trigger_b(char *);

/* Grants the one-off reward of the given type if the player does not have it yet, queuing the
   trigger to run when the terminal returns. Returns 1 if the reward counts as new (no bolts are
   paid then). */
s32 arena_grant_reward(ArenaRewardMoby *moby, s32 reward) {
    u8 *vars = moby->p68;
    s32 granted = 0;

    switch (reward) {
    case 2:
        if (vidcomic_issue_3_available != 0) break;
        return 1;
    case 0:
        if (item_owned_1e_us[0] != 0) break;
        *(void **)(vars + 0x2C) = arena_reward_trigger_a;
        D_001426F5[0] = 1;
        objectives_refresh_all();
        granted = 1;
        break;
    case 1:
        if (D_001D553D_003C12A8 != 0) break;
        *(void **)(vars + 0x2C) = arena_reward_trigger_b;
        granted = 1;
        break;
    }
    return granted;
}
/* localdecomp:end func_L07_003C12A8 */

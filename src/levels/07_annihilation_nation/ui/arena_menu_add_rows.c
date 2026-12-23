#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* declared by functions of L07_003C0710.c, which this file was cut from */
extern char *annihilation_moby_base;
extern u8 story_flags[];
extern void moby_set_triggered(char *, s32);
extern void moby_set_state(s32, s32, s32);
extern void arena_reward_trigger_a(char *);
extern void arena_reward_trigger_b(char *);
void moby_set_state(s32, s32, s32);
extern void gui_element_set_text(s32, void *);
extern s32 text_get(s32);
typedef struct { u8 pad0[4]; s16 h4; u8 pad6[0x1E]; } ArenaNextRoundRow;
extern ArenaNextRoundRow arena_challenge_menu_table[];
extern u8 annihilation_alt_scale_flag[];
extern u8 arena_menu_cursor;
extern u8 arena_menu_scroll;

/* localdecomp:start func_L07_003C19C8 */
typedef struct {
    u8 pad0[0x68];
    u8 *p68;
} ArenaMenuListMoby;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0xC];
} E_003C19C8;

extern ArenaNextRoundRow arena_challenge_menu_table[];
typedef struct { u8 pad0[0x14]; s32 f14; u8 pad18[0xC]; } ArenaTitleRow;

extern u8 arena_menu_cursor;
extern u8 arena_menu_scroll;

extern s32 arena_unwon_title_text(s32);
extern s32 text_get(s32);
extern void gui_element_set_text(s32, void *);
extern void gui_element_set_colour(s32, s32);

/* Adds the challenges set in mask to the menu list in the given color, writing those inside the
   five-row window and recording the one under the cursor. row is the running row count. */
void arena_menu_add_rows(ArenaMenuListMoby *moby, s32 mask, s32 *row, s32 color) {
    u8 *vars = moby->p68;
    s32 i;

    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            u32 visible_row = (u32)(*row - arena_menu_scroll);
            if (visible_row < 5) {
                s32 text_id = arena_unwon_title_text(i);
                if (text_id == -1) {
                    gui_element_set_text(visible_row + 0x470024,
                                      (void *)text_get(((ArenaTitleRow *)arena_challenge_menu_table)[i].f14));
                } else {
                    gui_element_set_text(visible_row + 0x470024, (void *)text_get(text_id));
                }
                gui_element_set_colour(visible_row + 0x470024, color);
                if (*row == arena_menu_cursor) {
                    vars[0x38] = i;
                }
            }
            *row += 1;
        }
    }
}
/* localdecomp:end func_L07_003C19C8 */

/* localdecomp:start func_L07_003C1AF8 */
extern s32 challenge_mode_active(void);
extern u8 annihilation_alt_scale_flag[];
/* Returns the arena difficulty mode: 0 or 1 by the progress byte `annihilation_alt_scale_flag`, plus 2 in challenge
   mode. */
s32 arena_get_mode(void) {
    if (challenge_mode_active() == 0) {
        return annihilation_alt_scale_flag[0] != 0;
    }
    return annihilation_alt_scale_flag[0] == 0 ? 2 : 3;
}
/* localdecomp:end func_L07_003C1AF8 */

/* localdecomp:start func_L07_003C1B40 */
/* Returns the health and damage multiplier for an arena mode: 2 for modes 1 and 3, 1 otherwise. */
f32 annihilation_mode_scale(u8 mode) {
    switch (mode) {
    case 1: case 3: return 2.0f;
    case 0: case 2: default: return 1.0f;
    }
}
/* localdecomp:end func_L07_003C1B40 */

/* localdecomp:start func_L07_003C1B88 */
extern u8 story_flags[];

/* Returns the replacement title text for one of the first four challenges while it has never
   been won, or -1 to use the table's title. */
s32 arena_unwon_title_text(s32 challenge) {
    if (story_flags[challenge + 0x8E] == 0) {
        switch (challenge) {
        case 0: return 0x1505;
        case 1: return 0xC32;
        case 2: return 0x1298;
        case 3: return 0x1299;
        }
    }
    return -1;
}
/* localdecomp:end func_L07_003C1B88 */

/* localdecomp:start func_L07_003C1C08 */
extern u8 story_flags[];

/* Returns the replacement description text for one of the first four challenges while it has
   never been won, or -1 to use the table's description. */
s32 arena_unwon_desc_text(s32 challenge) {
    if (story_flags[challenge + 0x8E] == 0) {
        switch (challenge) {
        case 0:
            return 0x1504;
        case 1:
            return 0xC3B;
        case 2:
            return 0x129A;
        case 3:
            return 0x129B;
        }
    }
    return -1;
}
/* localdecomp:end func_L07_003C1C08 */

/* localdecomp:start func_L07_003C1C88 */
typedef struct {
    u8 pad0[0x68];
    u8 *p68;
} ArenaMenuMoby;

extern ArenaMenuMoby *arena_terminal_moby;

extern s32 arena_challenge_weapon(s32);

/* Returns the text id that goes with the item needed by the selected challenge
   (`arena_challenge_weapon`), or -1 if there is none. */
s32 arena_required_item_text(void) {
    typedef struct { u8 pad0[2]; s16 h2; u8 pad4[0x20]; } E_003C1C88b;
    E_003C1C88b *entries = (E_003C1C88b *)arena_challenge_menu_table;

    switch (arena_challenge_weapon(entries[arena_terminal_moby->p68[0x38]].h2)) {
    case 0x7F:
        return 0x129C;
    case 0x47:
        return 0x129D;
    case 0x87:
        return 0x129E;
    case 0x4F:
        return 0x129F;
    case 0x5F:
        return 0x12A1;
    case 0x8F:
        return 0x12A0;
    default:
        return -1;
    }
}
/* localdecomp:end func_L07_003C1C88 */

/* localdecomp:start func_L07_003C1D58 */
extern u8 hero[];
extern f32 dist2_xy(u8 *, u8 *);

/* Returns 1 when the hero is within 5 units of the moby (ignoring height) and two hero fields,
   at 0x25E4 and 0x288C, are zero. */
s32 hero_near_and_free(u8 *moby) {
    s32 near = 0;

    if (hero[0x25E4] == 0) {
        if (*(s16 *)&hero[0x288C] == 0) {
            if (dist2_xy(hero + 0x80, moby + 0x10) < 25.0f) {
                near = 1;
            }
        }
    }
    return near;
}
/* localdecomp:end func_L07_003C1D58 */

/* localdecomp:start func_L07_003C1DC8 */
void hud_bolts_dismiss(s32);
void hud_health_dismiss(void);
void hud_weapon_dismiss(void);
void camera_scripted_set(s32, void *, void *, s32, s32, s32);
void camera_scripted_set_position(s32, void *);
void camera_scripted_set_angles(s32, void *);

extern u8 annihilation_camera[];
extern s32 arena_enter_camera_position;
extern s32 arena_enter_camera_angles;

/* Begins entering the arena menu: stops the running sounds and effects, sets the scripted camera
   and switches the terminal to state 3. */
void arena_menu_enter(s32 moby) {
    hud_bolts_dismiss(moby);
    hud_health_dismiss();
    hud_weapon_dismiss();
    camera_scripted_set(0, annihilation_camera, annihilation_camera + 0x10, 2, 0xA7, 0);
    camera_scripted_set_position(0, &arena_enter_camera_position);
    camera_scripted_set_angles(0, &arena_enter_camera_angles);
    moby_set_state(moby, 3, -1);
}
/* localdecomp:end func_L07_003C1DC8 */

/* localdecomp:start func_L07_003C1E48 */
__asm__(".extern D_L07_001DF41C, 16");
extern char *annihilation_moby_base;
extern void moby_set_triggered(char *, int);

/* Triggers the reward moby stored at offset 0xC of the terminal's private data. */
void arena_reward_trigger_a(char *moby) {
    moby_set_triggered(annihilation_moby_base + (*(int *)(*(char **)(moby + 0x68) + 0xC) << 8), 1);
}
/* localdecomp:end func_L07_003C1E48 */

/* localdecomp:start func_L07_003C1E80 */
__asm__(".extern D_L07_001DF41C, 16");
extern char *annihilation_moby_base;
extern void moby_set_triggered(char *, int);

/* Triggers the reward moby stored at offset 0x10 of the terminal's private data. */
void arena_reward_trigger_b(char *moby)
{
    moby_set_triggered(annihilation_moby_base + (*(int *)(*(int *)(moby + 0x68) + 0x10) << 8), 1);
}
/* localdecomp:end func_L07_003C1E80 */

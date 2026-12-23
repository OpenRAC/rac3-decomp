#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/ui/arena_menu_input.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* declared by functions of L07_003C0710.c, which this file was cut from */
extern u8 *arena_terminal_moby;
extern void arena_menu_refresh(void *);
extern void arena_start_selected_challenge(u8 *);
typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 pad4[0x20];
} ArenaChallengeKindRow;
extern ArenaChallengeKindRow arena_challenge_menu_table_003C0F40[];
extern u8 arena_menu_cursor;
extern u8 arena_menu_scroll;

/* localdecomp:start func_L07_003C1528 */
/* from rac3-decomp's `challenge_menu_update` */
extern u8 *hero_pad;
extern u8 item_owned[];
__asm__(".extern D_001DE550_sda, 4");
__asm__(".extern D_L07_001DE554, 1");
__asm__(".extern D_L07_001DE555, 1");
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void level_sound_play(s32, s32, s32);
extern void pad_reset_input(void *);
extern void gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 gui_element_set_colour(s32, s32);

/* Handles one frame of the arena menu: up and down move the cursor in a five-row window, back
   closes the menu and confirm starts the selection. Returns 0 while browsing, 1 on closing, 2 if
   a needed item is missing, 3 on starting. */
s32 arena_menu_input(void) {
    u8 *moby;
    u8 *vars;
    s32 result;
    u32 buttons;
    s32 row_element;
    f32 phase;
    f32 blend;
    f32 next_phase;
    f32 row_pos[2];

    moby = arena_terminal_moby;
    vars = *(u8 **)(moby + 0x68);
    result = 0;
    message_slot_show(0, 5, 0, 1, 0, 0, 0);
    buttons = *(u32 *)(hero_pad + 0x1C4);
    if (buttons & 0x1000) {
        if (arena_menu_cursor != 0) {
            level_sound_play(3, 0, 0);
            arena_menu_cursor = arena_menu_cursor - 1;
            if (arena_menu_cursor < arena_menu_scroll) {
                arena_menu_scroll = arena_menu_scroll - 1;
            }
            arena_menu_refresh(moby);
        }
        pad_reset_input(hero_pad);
    } else if (buttons & 0x4000) {
        if (arena_menu_cursor < vars[0x39] + vars[0x3A] - 1) {
            level_sound_play(3, 0, 0);
            arena_menu_cursor = arena_menu_cursor + 1;
            if (arena_menu_cursor - arena_menu_scroll >= 5) {
                arena_menu_scroll = arena_menu_scroll + 1;
            }
            arena_menu_refresh(moby);
        }
        pad_reset_input(hero_pad);
    } else if (buttons & 0x10) {
        result = 1;
        arena_menu_close((s32)moby);
        pad_reset_input(hero_pad);
    } else if (buttons & 0x40) {
        ArenaChallengeKindRow *entry = &arena_challenge_menu_table_003C0F40[vars[0x38]];
        if (entry->b0 == 0) {
            s32 item = arena_challenge_weapon(entry->h2);
            if (item != -1 && item_owned[item] == 0) {
                level_sound_play(5, 0, 0);
                return 2;
            }
        }
        level_sound_play(4, 0, 0);
        arena_start_selected_challenge(moby);
        pad_reset_input(hero_pad);
        result = 3;
    }
    next_phase = *(f32 *)(vars + 0x28) + 0.060000002f;
    *(f32 *)(vars + 0x28) = next_phase;
    if (2.0f < next_phase) {
        *(f32 *)(vars + 0x28) = next_phase - 2.0f;
    }
    row_element = 0x470024 + (arena_menu_cursor - arena_menu_scroll);
    gui_element_get_position(row_element, &row_pos[0], &row_pos[1]);
    gui_element_set_position(0x470023, row_pos[0], row_pos[1]);
    phase = *(f32 *)(vars + 0x28);
    blend = (phase <= 1.0f) ? phase : 2.0f - phase;
    gui_element_set_colour(row_element, colour_lerp(0x66D6EEFA, 0x80FFFFFF, blend));
    return result;
}
/* localdecomp:end func_L07_003C1528 */

/* localdecomp:start func_L07_003C17C0 */
typedef struct { u8 kind; u8 pad; s16 id; u8 pad4[0x10]; s32 name, desc; u8 tail[8]; } ArenaChallengeEntry;
typedef struct { u8 pad[0x68]; u8 *state; } ArenaMenuObject;
extern ArenaChallengeEntry arena_challenge_menu_table_003C17C0[];
extern u8 story_flags[];
typedef struct { u8 pad[0x20]; s32 f20; s32 f24; u8 pad28[0x10]; u8 b38; } ArenaMenuState;
extern u8 arena_menu_number_format[];
extern u8 arena_menu_win_count_text[] __attribute__((section(".sdata")));
extern u8 arena_menu_prize_text[] __attribute__((section(".sdata")));
extern void arena_menu_add_rows();
extern s32 arena_unwon_title_text(s32);
extern s32 arena_unwon_desc_text(s32);
extern s32 text_get(s32);
extern void gui_element_set_text(s32, void *);
extern s32 libc_sprintf(void *, void *, ...);
extern s32 arena_prize_bolts(s32);
extern void arena_challenge_rule_icons(s32, s32 *, s32 *, s32 *);
extern void gui_element_set_flags(s32, s32, s32);
extern void gui_element_set_sprite(s32, s32);
/* Redraws the arena menu: lists the open then the completed challenges, and shows the selected
   one's name, description, win count, prize, up to three icons and number. */
void arena_menu_refresh(void *moby_ptr) {
    u8 *moby = moby_ptr;
    s32 icons[3];
    s32 count;
    ArenaMenuState *vars;
    ArenaChallengeEntry *entry;
    s32 text_id;
    s32 i;
    s32 icon_element;
    count = 0;
    vars = (ArenaMenuState *)((ArenaMenuObject *)moby)->state;
    arena_menu_add_rows(moby, vars->f24, &count, 0x8066CCFF);
    arena_menu_add_rows(moby, vars->f20, &count, 0x80808080);
    entry = &arena_challenge_menu_table_003C17C0[vars->b38];
    text_id = arena_unwon_title_text(vars->b38);
    if (text_id == -1) {
        gui_element_set_text(0x47000F, (void *)text_get(entry->name));
    } else {
        gui_element_set_text(0x47000F, (void *)text_get(text_id));
    }
    text_id = arena_unwon_desc_text(vars->b38);
    if (text_id == -1) {
        gui_element_set_text(0x470012, (void *)text_get(entry->desc));
    } else {
        gui_element_set_text(0x470012, (void *)text_get(text_id));
    }
    libc_sprintf(arena_menu_win_count_text, arena_menu_number_format, story_flags[vars->b38 + 0x8E]);
    text_id = arena_prize_bolts(vars->b38);
    libc_sprintf(arena_menu_prize_text, arena_menu_number_format, text_id);
    if (entry->kind == 0) {
        arena_challenge_rule_icons(entry->id, &icons[0], &icons[1], &icons[2]);
    } else {
        icons[2] = 0;
        icons[1] = 0;
        icons[0] = 0;
    }
    icon_element = 0x470014;
    for (i = 0; i < 3; i++) {
        if (icons[i] == 0) {
            gui_element_set_flags(icon_element, 1, 0);
        } else {
            gui_element_set_flags(icon_element, 1, 1);
            gui_element_set_sprite(icon_element, icons[i]);
        }
        icon_element++;
    }
    gui_element_set_sprite(0x47001C, vars->b38 + 10);
}
/* localdecomp:end func_L07_003C17C0 */

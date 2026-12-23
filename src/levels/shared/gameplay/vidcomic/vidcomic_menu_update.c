#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_menu_update.h"

/* localdecomp:start func_L01_00495A98 */
typedef struct {
    u8 b[5];
} VidcomicMenuIssueItems;
typedef struct {
    void (*f0)(s32);
    s32 (*f1)(s32);
    void (*f2)(s32);
} VidcomicMenuMethods;
extern s32 hero_pad;
extern s32 vidcomic_menu_selection;
extern s32 vidcomic_menu_popup_state;
extern u8 D_L01_001D90D4;
extern s32 vidcomic_menu_issue_text_ids[2];
extern char vidcomic_menu_token_text[8];
extern char vidcomic_menu_time_text[8];
extern u8 vidcomic_menu_issue_items[];
extern u8 story_flags[];
extern u8 D_001BBB18[];
extern u16 vidcomic_best_times[4];
extern char D_L01_001D9150[];
extern char vidcomic_menu_token_format[];
extern char vidcomic_menu_time_format_pad_seconds[];
extern char vidcomic_menu_time_format[];
__asm__(".extern D_L01_001D9028, 4");
__asm__(".extern D_L01_001D9140, 4");
__asm__(".extern D_L01_001D90D4, 4");
__asm__(".extern D_L01_001D90C0, 4");
__asm__(".extern D_L01_001E0B30, 8");
__asm__(".extern D_L01_001E0B40, 8");
extern VidcomicMenuMethods *class_vtable_get_kind0(s32, s32);
extern char *text_get(s32);
extern s32 popup_open(s32, s32, s32, char *, s32);
extern s32 popup_update_input(void);
extern s32 popup_answer_get(void);
extern void objectives_refresh_all(void);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_text(s32, char *);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_sprite(s32, s32);
extern void level_sound_play(s32, s32, s32);
extern s32 color_pulse_blend(u32, u32, s32, s32, s32, s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 challenge_mode_active(void);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* Per-frame update of the five-entry selection screen (probably the vid-comic menu). Up and down
   move to the next selectable entry, the details show its counts and best time or why it is
   locked, and cross starts it, asking through a popup first in challenge mode. */
void vidcomic_menu_update(s32 screen) {
    VidcomicMenuMethods *methods = class_vtable_get_kind0(0x18E2, 0xC);
    VidcomicMenuIssueItems entry_items = *(VidcomicMenuIssueItems *)vidcomic_menu_issue_items;
    s32 state;
    s32 item_bit;
    s32 has_bit;
    s32 selectable;
    s32 old_selection;
    s32 value;
    s32 buttons;
    s32 pressed;

    state = vidcomic_menu_popup_state;
    switch (state) {
    case 1:
        popup_open(0, text_get(0x8E2), text_get(0x177), D_L01_001D9150, 0);
        vidcomic_menu_popup_state = 2;
        return;
    case 2:
        if (popup_update_input() != 0) {
            return;
        }
        vidcomic_menu_popup_state = 0;
        if (popup_answer_get() == state) {
            methods->f0(vidcomic_menu_selection);
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(screen);
            return;
        }
        if ((u8)(entry_items.b[vidcomic_menu_selection] - 0x1E) < 8) {
            story_flags[0x54] |= 1 << (entry_items.b[vidcomic_menu_selection] - 0x1E);
        }
        objectives_refresh_all();
        methods->f2(entry_items.b[vidcomic_menu_selection]);
        if (entry_items.b[vidcomic_menu_selection] == 0x1F) {
            story_flags[0xB] = 1;
            objectives_refresh_all();
        }
        return;
    case 0:
    default:
        buttons = *(s32 *)(hero_pad + 0x1C4);
        old_selection = vidcomic_menu_selection;
        if (buttons & 0x1000) {
            level_sound_play(3, 0, 0);
            color_pulse_blend(0x332299DE, 0x8066CCFF, 0x28, 0, 1, 1);
            gui_element_set_colour(vidcomic_menu_selection + 0x11000C, 0x332299DE);
            do {
                vidcomic_menu_selection = vidcomic_menu_selection - 1;
                if (vidcomic_menu_selection < 0) {
                    vidcomic_menu_selection = 5;
                }
            } while (methods->f1(vidcomic_menu_selection) == 0 && vidcomic_menu_selection != old_selection);
            gui_element_set_sprite(0x110022, vidcomic_menu_selection + 1);
        } else if (buttons & 0x4000) {
            level_sound_play(3, 0, 0);
            color_pulse_blend(0x332299DE, 0x8066CCFF, 0x28, 0, 1, 1);
            gui_element_set_colour(vidcomic_menu_selection + 0x11000C, 0x332299DE);
            do {
                vidcomic_menu_selection = vidcomic_menu_selection + 1;
                if (vidcomic_menu_selection >= 6) {
                    vidcomic_menu_selection = 0;
                }
            } while (methods->f1(vidcomic_menu_selection) == 0 && vidcomic_menu_selection != old_selection);
            gui_element_set_sprite(0x110022, vidcomic_menu_selection + 1);
        }
        value = color_pulse_blend(0x332299DE, 0x8066CCFF, 0x28, 0, 0, 1);
        selectable = 1;
        gui_element_set_colour(vidcomic_menu_selection + 0x11000C, value);
        gui_element_set_text(0x110023, text_get(vidcomic_menu_issue_text_ids[vidcomic_menu_selection]));
        item_bit = entry_items.b[vidcomic_menu_selection] - 0x1E;
        if (entry_items.b[vidcomic_menu_selection] != 0x1F
            && ((u8)(entry_items.b[vidcomic_menu_selection - 1] - 0x1E) >= 8 || (((story_flags[0x54] >> (entry_items.b[vidcomic_menu_selection - 1] - 0x1E)) ^ 1) & 1))) {
            selectable = 0;
            gui_element_set_text(0x11002C, text_get(0x1873));
            gui_element_set_size(0x11002C, 0.8f, 1.0f);
            gui_element_set_visible(0x11002C, 1);
            gui_element_set_visible(0x110024, 0);
            gui_element_set_visible(0x110025, 0);
            gui_element_set_visible(0x110026, 0);
            gui_element_set_visible(0x110027, 0);
            gui_element_set_visible(0x110028, 0);
            gui_element_set_visible(0x110029, 0);
            gui_element_set_visible(0x11002A, 0);
            gui_element_set_visible(0x11002B, 0);
        } else {
            has_bit = (u32)item_bit < 8;
            if (has_bit && ((story_flags[0x54] >> item_bit) & 1)) {
                if (D_001BBB18[entry_items.b[vidcomic_menu_selection] - 5] != 0) {
                    gui_element_set_text(0x11002B, text_get(0x14F0));
                } else {
                    gui_element_set_text(0x11002B, text_get(0x14F1));
                }
                if (has_bit && ((story_flags[0x51] >> item_bit) & 1)) {
                    gui_element_set_text(0x110029, text_get(0x14F0));
                } else {
                    gui_element_set_text(0x110029, text_get(0x14F1));
                }
                libc_sprintf(vidcomic_menu_token_text, vidcomic_menu_token_format, story_flags[0x4A + item_bit]);
                gui_element_set_text(0x110027, vidcomic_menu_token_text);
                /* Best time in 50ths of a second, printed as minutes, seconds and tenths. */
                value = vidcomic_best_times[item_bit];
                if (value / 50 % 60 < 10) {
                    libc_sprintf(vidcomic_menu_time_text, vidcomic_menu_time_format_pad_seconds, value / 3000 % 60, value / 50 % 60, value / 5 % 10);
                } else {
                    libc_sprintf(vidcomic_menu_time_text, vidcomic_menu_time_format, value / 3000 % 60, value / 50 % 60, value / 5 % 10);
                }
                gui_element_set_text(0x110025, vidcomic_menu_time_text);
                gui_element_set_visible(0x11002C, 0);
                gui_element_set_visible(0x110024, 1);
                gui_element_set_visible(0x110025, 1);
                gui_element_set_visible(0x110026, 1);
                gui_element_set_visible(0x110027, 1);
                gui_element_set_visible(0x110028, 1);
                gui_element_set_visible(0x110029, 1);
                gui_element_set_visible(0x11002A, 1);
                gui_element_set_visible(0x11002B, 1);
            } else {
                gui_element_set_text(0x11002C, text_get(0x14F7));
                gui_element_set_size(0x11002C, 1.0f, 1.0f);
                gui_element_set_visible(0x11002C, 1);
                gui_element_set_visible(0x110024, 0);
                gui_element_set_visible(0x110025, 0);
                gui_element_set_visible(0x110026, 0);
                gui_element_set_visible(0x110027, 0);
                gui_element_set_visible(0x110028, 0);
                gui_element_set_visible(0x110029, 0);
                gui_element_set_visible(0x11002A, 0);
                gui_element_set_visible(0x11002B, 0);
            }
        }
        if (*(s32 *)(hero_pad + 0x1C4) & 0x80) {
            D_L01_001D90D4 = 1;
            level_sound_play(4, 0, 0);
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(screen);
        }
        pressed = *(s32 *)(hero_pad + 0x1C4);
        if (pressed & 0x10) {
            level_sound_play(4, 0, 0);
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(screen);
            return;
        }
        if (selectable != 0 && (pressed & 0x40)) {
            level_sound_play(4, 0, 0);
            if (challenge_mode_active() != 0) {
                vidcomic_menu_popup_state = 1;
                return;
            }
            methods->f0(vidcomic_menu_selection);
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(screen);
            return;
        }
        gui_element_set_visible(0x11002D, 1);
        break;
    }
}
/* localdecomp:end func_L01_00495A98 */

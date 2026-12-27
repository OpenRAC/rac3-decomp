#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L03_003A3838 */
extern s32 D_001D67C8;
extern struct Pad *hero_pad;
extern u8 code_entry_accepted[16];
extern s32 D_L03_001DD638;
__asm__(".extern D_L03_001DE3F8, 4");
__asm__(".extern D_L03_001DE3FC, 4");
__asm__(".extern D_L03_001DE400, 4");
__asm__(".extern D_L03_001DE404, 4");
__asm__(".extern D_L03_001DE408, 4");
__asm__(".extern D_L03_001DE40C, 4");
__asm__(".extern D_L03_001DE410, 4");
__asm__(".extern D_L03_001DE414, 4");
__asm__(".extern D_L03_001DE418, 4");
__asm__(".extern D_L03_001DE41C, 4");
__asm__(".extern D_L03_001DE420, 4");
__asm__(".extern D_L03_001DE424, 4");
__asm__(".extern D_L03_001DE428, 4");
__asm__(".extern D_L03_001DE42C, 4");
__asm__(".extern D_L03_001DE430, 4");
extern s32 code_entry_letter_texts[];
extern f32 code_entry_left_x;
extern f32 code_entry_right_x;
extern f32 code_entry_top_y;
extern f32 code_entry_bottom_y;
extern f32 code_entry_title_x;
extern f32 code_entry_title_y;
extern f32 code_entry_underline_x;
extern f32 code_entry_underline_y;
extern f32 code_entry_slot_spacing;
extern f32 code_entry_underline_scale;
extern f32 code_entry_letter_y;
extern f32 code_entry_letter_scale_x;
extern f32 code_entry_letter_scale_y;
extern f32 code_entry_letter_x;
extern f32 D_L03_001DE430;
__asm__(".extern D_001D67C8, 16");
__asm__(".extern D_001D52FC, 16");

extern void moby_sounds_stop(void *, s32);
extern s32 func_L01_004D8928(void);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_L03_00503EB8(s32);
extern void gui_container_create(s32);
extern void gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 text_get(s32);
extern s32 gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_container_add_seven(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 hero_change_state(s32, s32);
extern s32 gui_slot_release(s32);
extern void request_level_change(s32, s32);
extern void entity_slots_flag_clear(void);
extern void *pause_menu_vidcomic_screen(void);
extern void gui_screen_set_next(s32);

/* Updates the museum's code-entry screen: builds it on first use, lets the pad move between
   eight letter slots and cycle each through blank and A to Z, and on Start checks the entry. The
   right word unlocks a change to level 24; Triangle closes the screen. */
void code_entry_screen_update(struct Moby *moby) {
    struct CodeEntryScreenVars *screen;
    s32 state;
    s32 i;

    moby->collision = 0;
    screen = moby->pvar;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    if (func_L01_004D8928() != 0) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
    }
    if (moby->state == 0 && D_001D67C8 != 0 && func_L01_004D8928() != 0) {
        func_L03_00503EB8(0);
        gui_container_create(0xB0000);
        gui_container_create(0xB0001);
        gui_container_create(0xB0002);
        gui_container_create(0xB0003);
        gui_model_create(0xB0004, 0xC, 0x332299DE, code_entry_left_x, code_entry_top_y, -1.0f, 1.0f, D_L03_001DE430);
        gui_model_create(0xB0005, 0xC, 0x332299DE, code_entry_right_x, code_entry_top_y, 1.0f, 1.0f, D_L03_001DE430);
        gui_model_create(0xB0006, 0xD, 0x332299DE, code_entry_right_x, code_entry_top_y, 1.0f, 1.0f, D_L03_001DE430);
        gui_model_create(0xB0008, 0xD, 0x332299DE, code_entry_left_x, code_entry_top_y, -1.0f, 1.0f, D_L03_001DE430);
        gui_model_create(0xB0009, 0xD, 0x332299DE, code_entry_right_x, code_entry_bottom_y, 1.0f, -1.0f, D_L03_001DE430);
        gui_model_create(0xB000A, 0xD, 0x332299DE, code_entry_left_x, code_entry_bottom_y, -1.0f, -1.0f, D_L03_001DE430);
        gui_sprite_create(0xB0021, 0x331465B7, 0, 0.5f, 0.4655f, 0.36f, 0.23f);
        for (i = 7; i >= 0; i--) {
            ((s32 *)screen)[4 + i] = 0;
        }
        gui_text_create_shadowed(0xB000E, text_get(0x18C2), 0x7075D5FF, code_entry_title_x, code_entry_title_y, 0.95f, 0.95f, 0.005f, 0.005f);
        gui_text_create_shadowed(0xB000F, text_get(0x177B), 0x7075D5FF, code_entry_underline_x + code_entry_slot_spacing, code_entry_underline_y, code_entry_underline_scale, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed(0xB0010, text_get(0x177B), 0x7075D5FF, code_entry_underline_x + code_entry_slot_spacing * 2.0f, code_entry_underline_y, code_entry_underline_scale, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed(0xB0011, text_get(0x177B), 0x7075D5FF, code_entry_underline_x + code_entry_slot_spacing * 3.0f, code_entry_underline_y, code_entry_underline_scale, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed(0xB0012, text_get(0x177B), 0x7075D5FF, code_entry_underline_x + code_entry_slot_spacing * 4.0f, code_entry_underline_y, code_entry_underline_scale, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed(0xB0013, text_get(0x177B), 0x7075D5FF, code_entry_underline_x + code_entry_slot_spacing * 5.0f, code_entry_underline_y, code_entry_underline_scale, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed(0xB0014, text_get(0x177B), 0x7075D5FF, code_entry_underline_x + code_entry_slot_spacing * 6.0f, code_entry_underline_y, code_entry_underline_scale, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed(0xB0015, text_get(0x177B), 0x7075D5FF, code_entry_underline_x + code_entry_slot_spacing * 7.0f, code_entry_underline_y, code_entry_underline_scale, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed(0xB0016, text_get(0x177B), 0x7075D5FF, code_entry_underline_x + code_entry_slot_spacing * 8.0f, code_entry_underline_y, code_entry_underline_scale, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed(0xB0017, code_entry_letter_texts[screen->letters], 0x7075D5FF, code_entry_letter_x + code_entry_slot_spacing, code_entry_letter_y, code_entry_letter_scale_x, code_entry_letter_scale_y, 0.005f, 0.005f);
        gui_text_create_shadowed(0xB0018, code_entry_letter_texts[screen->unk_14], 0x7075D5FF, code_entry_letter_x + code_entry_slot_spacing * 2.0f, code_entry_letter_y, code_entry_letter_scale_x, code_entry_letter_scale_y, 0.005f, 0.005f);
        gui_text_create_shadowed(0xB0019, code_entry_letter_texts[screen->unk_18], 0x7075D5FF, code_entry_letter_x + code_entry_slot_spacing * 3.0f, code_entry_letter_y, code_entry_letter_scale_x, code_entry_letter_scale_y, 0.005f, 0.005f);
        gui_text_create_shadowed(0xB001A, code_entry_letter_texts[screen->unk_1C], 0x7075D5FF, code_entry_letter_x + code_entry_slot_spacing * 4.0f, code_entry_letter_y, code_entry_letter_scale_x, code_entry_letter_scale_y, 0.005f, 0.005f);
        gui_text_create_shadowed(0xB001B, code_entry_letter_texts[screen->unk_20], 0x7075D5FF, code_entry_letter_x + code_entry_slot_spacing * 5.0f, code_entry_letter_y, code_entry_letter_scale_x, code_entry_letter_scale_y, 0.005f, 0.005f);
        gui_text_create_shadowed(0xB001C, code_entry_letter_texts[screen->unk_24], 0x7075D5FF, code_entry_letter_x + code_entry_slot_spacing * 6.0f, code_entry_letter_y, code_entry_letter_scale_x, code_entry_letter_scale_y, 0.005f, 0.005f);
        gui_text_create_shadowed(0xB001D, code_entry_letter_texts[screen->unk_28], 0x7075D5FF, code_entry_letter_x + code_entry_slot_spacing * 7.0f, code_entry_letter_y, code_entry_letter_scale_x, code_entry_letter_scale_y, 0.005f, 0.005f);
        gui_text_create_shadowed(0xB001E, code_entry_letter_texts[screen->unk_2C], 0x7075D5FF, code_entry_letter_x + code_entry_slot_spacing * 8.0f, code_entry_letter_y, code_entry_letter_scale_x, code_entry_letter_scale_y, 0.005f, 0.005f);
        gui_element_set_colour(0xB0021, 0x60804040);
        gui_container_add_seven(0xB0000, 0xB0021, 0xB0004, 0xB0005, 0xB0006, 0xB0008, 0xB0009, 0xB000A);
        gui_slot_assign(0, 0xB0000);
        gui_container_add_seven(0xB0001, 0xB000E, 0xB000F, 0xB0010, 0xB0011, 0xB0012, 0xB0013, 0xB0014);
        gui_slot_assign(1, 0xB0001);
        gui_container_add_six(0xB0002, 0xB0015, 0xB0016, 0xB0017, 0xB0018, 0xB0019, 0xB001A);
        gui_slot_assign(2, 0xB0002);
        gui_container_add_six(0xB0003, 0xB001D, 0xB001E, 0xB001F, 0xB0020, 0xB001B, 0xB001C);
        gui_slot_assign(3, 0xB0003);
        moby->state = 1;
        hero_change_state(0x74, 1);
        screen->letter_index = 0;
        screen->element_id_0 = 0xB000F;
        screen->element_id_4 = 0xB0017;
        func_L03_00503EB8(0);
    }
    state = moby->state;
    if (state == 1) {
        s32 pressed;
        gui_element_set_colour(screen->element_id_0, 0x70FFFFFF);
        gui_element_set_colour(screen->element_id_4, 0x70FFFFFF);
        gui_element_set_text(0xB0017, code_entry_letter_texts[screen->letters]);
        gui_element_set_text(0xB0018, code_entry_letter_texts[screen->unk_14]);
        gui_element_set_text(0xB0019, code_entry_letter_texts[screen->unk_18]);
        gui_element_set_text(0xB001A, code_entry_letter_texts[screen->unk_1C]);
        gui_element_set_text(0xB001B, code_entry_letter_texts[screen->unk_20]);
        gui_element_set_text(0xB001C, code_entry_letter_texts[screen->unk_24]);
        gui_element_set_text(0xB001D, code_entry_letter_texts[screen->unk_28]);
        gui_element_set_text(0xB001E, code_entry_letter_texts[screen->unk_2C]);
        pressed = hero_pad->pressed;
        if (pressed & 0x2000) {
            if (screen->element_id_0 <= 0xB0015) {
                gui_element_set_colour(screen->element_id_0, 0x7075D5FF);
                gui_element_set_colour(screen->element_id_4, 0x7075D5FF);
                screen->element_id_0 = screen->element_id_0 + 1;
                screen->element_id_4 = screen->element_id_4 + 1;
                screen->letter_index = screen->letter_index + 1;
            }
        } else if (pressed & 0x8000) {
            if (screen->element_id_0 > 0xB000F) {
                gui_element_set_colour(screen->element_id_0, 0x7075D5FF);
                gui_element_set_colour(screen->element_id_4, 0x7075D5FF);
                screen->element_id_0 = screen->element_id_0 - 1;
                screen->element_id_4 = screen->element_id_4 - 1;
                screen->letter_index = screen->letter_index - 1;
            }
        } else if (pressed & 0x1000) {
            s32 *letters = &screen->letters;
            s32 *letter = &letters[screen->letter_index];
            if (*letter < 0x1A) {
                *letter = *letter + 1;
            } else if (*letter == 0x1A) {
                *letter = 0;
            }
        } else if (pressed & 0x4000) {
            s32 *letters = &screen->letters;
            s32 *letter = &letters[screen->letter_index];
            if (*letter > 0) {
                *letter = *letter - 1;
            } else if (*letter == 0) {
                *letter = 0x1A;
            }
        } else if (pressed & 0x800) {
            /* The accepted entry, with 0 blank and 1 = A: MEGHAN between two blanks. */
            if (screen->letters == 0 && screen->unk_14 == 0xD && screen->unk_18 == 5 && screen->unk_1C == 7 && screen->unk_20 == 8 && screen->unk_24 == state && screen->unk_28 == 0xE && screen->unk_2C == 0) {
                gui_slot_release(0);
                gui_slot_release(1);
                gui_slot_release(2);
                gui_slot_release(3);
                code_entry_accepted[0] = state;
                moby->state = 2;
                request_level_change(0x18, 1);
            }
            if (screen->letters == 0x19 && screen->unk_14 == 9 && screen->unk_18 == 0xE && screen->unk_1C == 7 && screen->unk_20 == 0 && screen->unk_24 == 0x14) {
state = 0;
 i = 0;
            }
        } else if (pressed & 0x10) {
            hero_change_state(0, 1);
            gui_slot_release(0);
            gui_slot_release(1);
            gui_slot_release(2);
            gui_slot_release(3);
            entity_slots_flag_clear();
            gui_screen_set_next((s32)pause_menu_vidcomic_screen());
            moby->state = 0;
            moby->class_byte = 0;
        }
    } else if (state == 2 || code_entry_accepted[0] != 0) {
        if (hero_pad->pressed & 0x800) {
            D_L03_001DD638 = 0;
        }
    }
}
/* localdecomp:end func_L03_003A3838 */

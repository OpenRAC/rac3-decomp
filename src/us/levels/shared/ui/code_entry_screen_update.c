#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L03_003A1EE8 */
extern s32 D_L03_001D67C8;
extern struct Pad *hero_pad_us;
extern u8 code_entry_accepted_us[16];
extern s32 D_L03_001DD678;
__asm__(".extern D_L03_001DE438, 4");
__asm__(".extern D_L03_001DE43C, 4");
__asm__(".extern D_L03_001DE440, 4");
__asm__(".extern D_L03_001DE444, 4");
__asm__(".extern D_L03_001DE448, 4");
__asm__(".extern D_L03_001DE44C, 4");
__asm__(".extern D_L03_001DE450, 4");
__asm__(".extern D_L03_001DE454, 4");
__asm__(".extern D_L03_001DE458, 4");
__asm__(".extern D_L03_001DE45C, 4");
__asm__(".extern D_L03_001DE460, 4");
__asm__(".extern D_L03_001DE464, 4");
__asm__(".extern D_L03_001DE468, 4");
__asm__(".extern D_L03_001DE46C, 4");
__asm__(".extern D_L03_001DE470, 4");
extern s32 D_L03_002BA380[];
extern f32 D_L03_001DE438;
extern f32 D_L03_001DE43C;
extern f32 D_L03_001DE440;
extern f32 D_L03_001DE444;
extern f32 D_L03_001DE448;
extern f32 D_L03_001DE44C;
extern f32 D_L03_001DE450;
extern f32 D_L03_001DE454;
extern f32 D_L03_001DE458;
extern f32 D_L03_001DE45C;
extern f32 D_L03_001DE460;
extern f32 D_L03_001DE464;
extern f32 D_L03_001DE468;
extern f32 D_L03_001DE46C;
extern f32 D_L03_001DE470;
__asm__(".extern D_L03_001D67C8, 16");
__asm__(".extern D_001D52FC, 16");

extern void moby_sounds_stop(struct Moby *, s32);
extern u8 func_L01_004D4C50(void);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_L03_004FFAE0(s32);
extern s32 movie_play_us(s32);
extern s32 gui_model_create_us(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 text_get_us(s32);
extern s32 gui_text_create_shadowed_us(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_container_add_seven_us(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_six_us(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_slot_assign_us(s32, s32);
extern s32 hero_change_state_us(s32, s32);
extern s32 gui_slot_release(s32);
extern void request_level_change_us(s32, s32);
extern void entity_slots_flag_clear(void);
extern s32 pause_menu_vidcomic_screen(void);
extern s32 gui_screen_set_next(s32);

/* Updates the museum's code-entry screen: builds it on first use, lets the pad move between eight
   letter slots and cycle each through blank and A to Z, and on Start checks the entry. The right
   word unlocks a change to level 24; Triangle closes the screen. */
void code_entry_screen_update_us(struct Moby *a0) {
    struct CodeEntryScreenVars *s1;
    s32 s2;
    s32 i;

    a0->collision = 0;
    s1 = a0->pvar;
    a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(a0, 1);
    if (func_L01_004D4C50() != 0) {
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
    }
    if (a0->state == 0 && D_L03_001D67C8 != 0 && func_L01_004D4C50() != 0) {
        func_L03_004FFAE0(0);
        movie_play_us(0xB0000);
        movie_play_us(0xB0001);
        movie_play_us(0xB0002);
        movie_play_us(0xB0003);
        gui_model_create_us(0xB0004, 0xC, 0x332299DE, D_L03_001DE438, D_L03_001DE440, -1.0f, 1.0f, D_L03_001DE470);
        gui_model_create_us(0xB0005, 0xC, 0x332299DE, D_L03_001DE43C, D_L03_001DE440, 1.0f, 1.0f, D_L03_001DE470);
        gui_model_create_us(0xB0006, 0xD, 0x332299DE, D_L03_001DE43C, D_L03_001DE440, 1.0f, 1.0f, D_L03_001DE470);
        gui_model_create_us(0xB0008, 0xD, 0x332299DE, D_L03_001DE438, D_L03_001DE440, -1.0f, 1.0f, D_L03_001DE470);
        gui_model_create_us(0xB0009, 0xD, 0x332299DE, D_L03_001DE43C, D_L03_001DE444, 1.0f, -1.0f, D_L03_001DE470);
        gui_model_create_us(0xB000A, 0xD, 0x332299DE, D_L03_001DE438, D_L03_001DE444, -1.0f, -1.0f, D_L03_001DE470);
        gui_sprite_create_us(0xB0021, 0x331465B7, 0, 0.5f, 0.4655f, 0.36f, 0.23f);
        for (i = 7; i >= 0; i--) {
            ((s32 *)s1)[4 + i] = 0;
        }
        gui_text_create_shadowed_us(0xB000E, text_get_us(0x18C2), 0x7075D5FF, D_L03_001DE448, D_L03_001DE44C, 0.95f, 0.95f, 0.005f, 0.005f);
        gui_text_create_shadowed_us(0xB000F, text_get_us(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed_us(0xB0010, text_get_us(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 2.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed_us(0xB0011, text_get_us(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 3.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed_us(0xB0012, text_get_us(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 4.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed_us(0xB0013, text_get_us(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 5.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed_us(0xB0014, text_get_us(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 6.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed_us(0xB0015, text_get_us(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 7.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed_us(0xB0016, text_get_us(0x177B), 0x7075D5FF, D_L03_001DE450 + D_L03_001DE458 * 8.0f, D_L03_001DE454, D_L03_001DE45C, 1.0f, 0.003f, 0.003f);
        gui_text_create_shadowed_us(0xB0017, D_L03_002BA380[s1->letters], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_text_create_shadowed_us(0xB0018, D_L03_002BA380[s1->unk_14], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 2.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_text_create_shadowed_us(0xB0019, D_L03_002BA380[s1->unk_18], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 3.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_text_create_shadowed_us(0xB001A, D_L03_002BA380[s1->unk_1C], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 4.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_text_create_shadowed_us(0xB001B, D_L03_002BA380[s1->unk_20], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 5.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_text_create_shadowed_us(0xB001C, D_L03_002BA380[s1->unk_24], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 6.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_text_create_shadowed_us(0xB001D, D_L03_002BA380[s1->unk_28], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 7.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_text_create_shadowed_us(0xB001E, D_L03_002BA380[s1->unk_2C], 0x7075D5FF, D_L03_001DE46C + D_L03_001DE458 * 8.0f, D_L03_001DE460, D_L03_001DE464, D_L03_001DE468, 0.005f, 0.005f);
        gui_element_set_colour(0xB0021, 0x60804040);
        gui_container_add_seven_us(0xB0000, 0xB0021, 0xB0004, 0xB0005, 0xB0006, 0xB0008, 0xB0009, 0xB000A);
        gui_slot_assign_us(0, 0xB0000);
        gui_container_add_seven_us(0xB0001, 0xB000E, 0xB000F, 0xB0010, 0xB0011, 0xB0012, 0xB0013, 0xB0014);
        gui_slot_assign_us(1, 0xB0001);
        gui_container_add_six_us(0xB0002, 0xB0015, 0xB0016, 0xB0017, 0xB0018, 0xB0019, 0xB001A);
        gui_slot_assign_us(2, 0xB0002);
        gui_container_add_six_us(0xB0003, 0xB001D, 0xB001E, 0xB001F, 0xB0020, 0xB001B, 0xB001C);
        gui_slot_assign_us(3, 0xB0003);
        a0->state = 1;
        hero_change_state_us(0x74, 1);
        s1->letter_index = 0;
        s1->element_id_0 = 0xB000F;
        s1->element_id_4 = 0xB0017;
        func_L03_004FFAE0(0);
    }
    s2 = a0->state;
    if (s2 == 1) {
        s32 fl;
        gui_element_set_colour(s1->element_id_0, 0x70FFFFFF);
        gui_element_set_colour(s1->element_id_4, 0x70FFFFFF);
        gui_element_set_text(0xB0017, D_L03_002BA380[s1->letters]);
        gui_element_set_text(0xB0018, D_L03_002BA380[s1->unk_14]);
        gui_element_set_text(0xB0019, D_L03_002BA380[s1->unk_18]);
        gui_element_set_text(0xB001A, D_L03_002BA380[s1->unk_1C]);
        gui_element_set_text(0xB001B, D_L03_002BA380[s1->unk_20]);
        gui_element_set_text(0xB001C, D_L03_002BA380[s1->unk_24]);
        gui_element_set_text(0xB001D, D_L03_002BA380[s1->unk_28]);
        gui_element_set_text(0xB001E, D_L03_002BA380[s1->unk_2C]);
        fl = hero_pad_us->pressed;
        if (fl & 0x2000) {
            if (s1->element_id_0 <= 0xB0015) {
                gui_element_set_colour(s1->element_id_0, 0x7075D5FF);
                gui_element_set_colour(s1->element_id_4, 0x7075D5FF);
                s1->element_id_0 = s1->element_id_0 + 1;
                s1->element_id_4 = s1->element_id_4 + 1;
                s1->letter_index = s1->letter_index + 1;
            }
        } else if (fl & 0x8000) {
            if (s1->element_id_0 > 0xB000F) {
                gui_element_set_colour(s1->element_id_0, 0x7075D5FF);
                gui_element_set_colour(s1->element_id_4, 0x7075D5FF);
                s1->element_id_0 = s1->element_id_0 - 1;
                s1->element_id_4 = s1->element_id_4 - 1;
                s1->letter_index = s1->letter_index - 1;
            }
        } else if (fl & 0x1000) {
            s32 *b4 = &s1->letters;
            s32 *e = &b4[s1->letter_index];
            if (*e < 0x1A) {
                *e = *e + 1;
            } else if (*e == 0x1A) {
                *e = 0;
            }
        } else if (fl & 0x4000) {
            s32 *b4 = &s1->letters;
            s32 *e = &b4[s1->letter_index];
            if (*e > 0) {
                *e = *e - 1;
            } else if (*e == 0) {
                *e = 0x1A;
            }
        } else if (fl & 0x800) {
            if (s1->letters == 0 && s1->unk_14 == 0xD && s1->unk_18 == 5 && s1->unk_1C == 7 && s1->unk_20 == 8 && s1->unk_24 == s2 && s1->unk_28 == 0xE && s1->unk_2C == 0) {
                gui_slot_release(0);
                gui_slot_release(1);
                gui_slot_release(2);
                gui_slot_release(3);
                code_entry_accepted_us[0] = s2;
                a0->state = 2;
                request_level_change_us(0x18, 1);
            }
            if (s1->letters == 0x19 && s1->unk_14 == 9 && s1->unk_18 == 0xE && s1->unk_1C == 7 &&
                s1->unk_20 == 0 && s1->unk_24 == 0x14 && s1->unk_28 == 0x1A && s1->unk_2C == 0x15) {
                gui_slot_release(0);
                gui_slot_release(1);
                gui_slot_release(2);
                gui_slot_release(3);
                code_entry_accepted_us[0] = 2;
                a0->state = 2;
                request_level_change_us(0x18, 1);
            }
        } else if (fl & 0x10) {
            hero_change_state_us(0, 1);
            gui_slot_release(0);
            gui_slot_release(1);
            gui_slot_release(2);
            gui_slot_release(3);
            entity_slots_flag_clear();
            gui_screen_set_next(pause_menu_vidcomic_screen());
            a0->state = 0;
            a0->class_byte = 0;
        }
    } else if (s2 == 2 || code_entry_accepted_us[0] != 0) {
        if (hero_pad_us->pressed & 0x800) {
            D_L03_001DD678 = 0;
        }
    }
}
/* localdecomp:end func_L03_003A1EE8 */

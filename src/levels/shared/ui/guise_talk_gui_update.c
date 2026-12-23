#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"

typedef struct {
    u8 p0[4];
    s32 buttons[16];
    s32 starts[16];
    s32 durations[16];
    u8 p1[0x188 - 0xC4];
} Rec188;

/* localdecomp:start func_L22_003B8100 */
/* PAL port of the NTSC-U match src/us/levels/func_L22_003B6840.c */
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 text_get(s32);
extern void text_wrap_to_buffer(s32);

/* Shows and hides the conversation GUI elements to suit the creature's current state and puts
   that state's text into the wrapped text buffer. */
void guise_talk_gui_update(u8 *moby) {
    u8 *pvars;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0x14 || moby[0x20] == 0x12 || moby[0x20] == 0x13) {
        gui_element_set_flags(0x120094, 1, 0);
        text_wrap_to_buffer(text_get(0x15F3));
    } else if (moby[0x20] == 0x15) {
        gui_element_set_flags(0x12008E, 1, 0);
        gui_element_set_flags(0x12008D, 1, 0);
        for (i = 0; i < 0x10; i++) {
            gui_element_set_flags(0x120044 + i, 1, 0);
            gui_element_set_flags(0x120055 + i, 1, 0);
            gui_element_set_flags(0x120066 + i, 1, 0);
            gui_element_set_flags(0x120077 + i, 1, 0);
            gui_element_set_flags(0x120000 + i, 1, 0);
            gui_element_set_flags(0x120011 + i, 1, 0);
            gui_element_set_flags(0x120022 + i, 1, 0);
            gui_element_set_flags(0x120033 + i, 1, 0);
        }
        gui_element_set_flags(0x120094, 1, 1);
    } else if (moby[0x20] == 0x17 || moby[0x20] == 0x1A) {
        gui_element_set_flags(0x12008E, 1, 1);
        gui_element_set_flags(0x12008D, 1, 0);
        text_wrap_to_buffer(text_get(*(s32 *)(pvars + 0x4AC)));
    } else if (moby[0x20] == 0x16) {
        gui_element_set_flags(0x12008E, 1, 0);
        gui_element_set_flags(0x12008D, 1, 1);
        if (*(u16 *)(moby + 0x96) >= 26) {
            gui_element_set_flags(0x120094, 1, 0);
        }
        text_wrap_to_buffer(text_get(*(s32 *)(pvars + 0x4AC)));
    } else if (moby[0x20] == 0x18 || moby[0x20] == 0x19) {
        gui_element_set_flags(0x120094, 1, 0);
        text_wrap_to_buffer(text_get(*(s32 *)(pvars + 0x4AC)));
    }
}
/* localdecomp:end func_L22_003B8100 */

/* localdecomp:start func_L22_003B83A0 */
/* PAL port of the NTSC-U match src/us/levels/func_L22_003B6AE0.c */


extern void hud_label_show(void *, s32, s32);
extern void int_approach(void *, s32, s32);
extern void guise_talk_note_draw(s32, s32, s32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern u8 guise_talk_text_buffer[];
extern Rec188 guise_talk_phrases[];
extern s32 guise_talk_input_last;
__asm__(".extern D_L22_001E1FB8, 16");
extern s32 guise_talk_input_starts[2];
__asm__(".extern D_L22_001E1FC0, 64");
extern s32 guise_talk_input_ends[2];
__asm__(".extern D_L22_001E2000, 64");
extern s32 guise_talk_input_buttons[2];
__asm__(".extern D_L22_001E2040, 64");
extern s32 guise_talk_held_button;
__asm__(".extern D_L22_001E2080, 16");
extern s32 guise_talk_mistake_note;
__asm__(".extern D_L22_001E2084, 16");
extern f32 guise_talk_player_note_y;
__asm__(".extern D_L22_001DE4F0, 4");
extern f32 guise_talk_pattern_note_y;
__asm__(".extern D_L22_001DE4F4, 4");

/* Per-frame drawing of the conversation: prints the current text and, during the phrase states,
   places the pattern notes and the player's notes on the time-line (225 frames span the screen).
   For notes without a duration, the player's recorded start and end are nudged towards the
   pattern's start. */
void guise_talk_gui_draw(u8 *moby) {
    u8 *pvars;
    Rec188 *phrase;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0x16 || moby[0x20] == 0x17 || moby[0x20] == 0x1A || moby[0x20] == 0x14 || moby[0x20] == 0x19) {
        hud_label_show(guise_talk_text_buffer, 2, 0);
    }
    if (moby[0x20] == 0x18 && *(u16 *)(moby + 0x96) >= 100) {
        hud_label_show(guise_talk_text_buffer, 2, 0);
    }
    if (moby[0x20] == 0x15 || moby[0x20] == 0x16 || moby[0x20] == 0x1A || moby[0x20] == 0x17) {
        phrase = &guise_talk_phrases[*(s32 *)(pvars + (*(s32 *)(pvars + 0x498) << 2) + 0x4C0)];
        for (i = 0; phrase->buttons[i] > 0; i++) {
            if (phrase->durations[i] == 0 && guise_talk_mistake_note < 0 && guise_talk_input_last >= i && (guise_talk_held_button == 0 || i < guise_talk_input_last)) {
                int_approach(&guise_talk_input_starts[i], phrase->starts[i], 1);
                int_approach(&guise_talk_input_ends[i], phrase->starts[i], 1);
            }
            guise_talk_note_draw(i + 0x120044, phrase->buttons[i], i == guise_talk_mistake_note,
                              (f32)(phrase->starts[i] - *(s32 *)(pvars + 0x49C)) / 225.0f + 0.5f,
                              (f32)(phrase->starts[i] + phrase->durations[i] - *(s32 *)(pvars + 0x49C)) / 225.0f + 0.5f, guise_talk_pattern_note_y);
            if (guise_talk_input_last >= i) {
                guise_talk_note_draw(i + 0x120000, guise_talk_input_buttons[i], i == guise_talk_mistake_note,
                                  (f32)(guise_talk_input_starts[i] - *(s32 *)(pvars + 0x49C)) / 225.0f + 0.5f,
                                  (f32)(guise_talk_input_ends[i] - *(s32 *)(pvars + 0x49C)) / 225.0f + 0.5f, guise_talk_player_note_y);
            } else {
                gui_element_set_flags(i + 0x120000, 1, 0);
                gui_element_set_flags(i + 0x120011, 1, 0);
                gui_element_set_flags(i + 0x120022, 1, 0);
                gui_element_set_flags(i + 0x120033, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L22_003B83A0 */

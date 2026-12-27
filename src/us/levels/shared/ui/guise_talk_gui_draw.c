#include "common.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L22_003B6AE0 */

extern void hud_label_show(void *, s32, s32);
extern void int_approach(void *, s32, s32);
extern void guise_talk_note_draw(s32, s32, s32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern u8 guise_talk_text_buffer_us[];
extern struct GuiseTalkPhrases guise_talk_phrases_us[];
extern s32 guise_talk_input_last_us;
__asm__(".extern D_L22_001E1FB8, 16");
extern s32 guise_talk_input_starts_us[2];
__asm__(".extern D_L22_001E1FC0, 64");
extern s32 guise_talk_input_ends_us[2];
__asm__(".extern D_L22_001E2000, 64");
extern s32 guise_talk_input_buttons_us[2];
__asm__(".extern D_L22_001E2040, 64");
extern s32 guise_talk_held_button_us;
__asm__(".extern D_L22_001E2080, 16");
extern s32 guise_talk_mistake_note_us;
__asm__(".extern D_L22_001E2084, 16");
extern f32 guise_talk_player_note_y_us;
__asm__(".extern D_L22_001DE530, 4");
extern f32 guise_talk_pattern_note_y_us;

typedef struct {
    /* 0x000 */ u8 pad_00[0x4C0];
    /* 0x4C0 */ s32 unk_4C0;
} GuiseTalkGuiDrawData;

__asm__(".extern D_L22_001DE534, 4");

/* Drives a list display while the moby is in one of several states: refreshes a prompt through
 * `hud_label_show`, and draws or clears rows of entries, scaling bar positions by 270 and easing
 * values with int_approach. */
void guise_talk_gui_draw_us(struct Moby *obj) {
    struct GuiseTalkGuiVars *p;
    struct GuiseTalkPhrases *rec;
    s32 i;

    p = obj->pvar;
    if (obj->state == 0x16 || obj->state == 0x17 || obj->state == 0x1A || obj->state == 0x14 || obj->state == 0x19) {
        hud_label_show(guise_talk_text_buffer_us, 2, 0);
    }
    if (obj->state == 0x18 && obj->state_time >= 0x78) {
        hud_label_show(guise_talk_text_buffer_us, 2, 0);
    }
    if (obj->state == 0x15 || obj->state == 0x16 || obj->state == 0x1A || obj->state == 0x17) {
        rec = &guise_talk_phrases_us[((GuiseTalkGuiDrawData *)((u8 *)p + (p->unk_498 << 2)))->unk_4C0];
        for (i = 0; rec->buttons[i] > 0; i++) {
            if (rec->durations[i] == 0 && guise_talk_mistake_note_us < 0 && guise_talk_input_last_us >= i && (guise_talk_held_button_us == 0 || i < guise_talk_input_last_us)) {
                int_approach(&guise_talk_input_starts_us[i], rec->starts[i], 1);
                int_approach(&guise_talk_input_ends_us[i], rec->starts[i], 1);
            }
            guise_talk_note_draw(i + 0x120044, rec->buttons[i], i == guise_talk_mistake_note_us,
                              (f32)(rec->starts[i] - p->unk_49C) / 270.0f + 0.5f,
                              (f32)(rec->starts[i] + rec->durations[i] - p->unk_49C) / 270.0f + 0.5f, guise_talk_pattern_note_y_us);
            if (guise_talk_input_last_us >= i) {
                guise_talk_note_draw(i + 0x120000, guise_talk_input_buttons_us[i], i == guise_talk_mistake_note_us,
                                  (f32)(guise_talk_input_starts_us[i] - p->unk_49C) / 270.0f + 0.5f,
                                  (f32)(guise_talk_input_ends_us[i] - p->unk_49C) / 270.0f + 0.5f, guise_talk_player_note_y_us);
            } else {
                gui_element_set_flags(i + 0x120000, 1, 0);
                gui_element_set_flags(i + 0x120011, 1, 0);
                gui_element_set_flags(i + 0x120022, 1, 0);
                gui_element_set_flags(i + 0x120033, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L22_003B6AE0 */

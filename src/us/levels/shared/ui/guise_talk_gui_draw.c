#include "common.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L22_003B6AE0 */
typedef struct {
    u8 p0[4];
    s32 n[16];
    s32 b[16];
    s32 a[16];
    u8 p1[0x188 - 0xC4];
} Rec188;

extern void hud_label_show(void *, s32, s32);
extern void int_approach(void *, s32, s32);
extern void guise_talk_note_draw(s32, s32, s32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern u8 guise_talk_text_buffer_us[];
extern Rec188 guise_talk_phrases_us[];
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
__asm__(".extern D_L22_001DE534, 4");

/* Drives a list display while the moby is in one of several states: refreshes a prompt through
 * `hud_label_show`, and draws or clears rows of entries, scaling bar positions by 270 and easing
 * values with int_approach. */
void guise_talk_gui_draw(u8 *obj) {
    u8 *p;
    Rec188 *rec;
    s32 i;

    p = *(u8 **)(obj + 0x68);
    if (obj[0x20] == 0x16 || obj[0x20] == 0x17 || obj[0x20] == 0x1A || obj[0x20] == 0x14 || obj[0x20] == 0x19) {
        hud_label_show(guise_talk_text_buffer_us, 2, 0);
    }
    if (obj[0x20] == 0x18 && *(u16 *)(obj + 0x96) >= 0x78) {
        hud_label_show(guise_talk_text_buffer_us, 2, 0);
    }
    if (obj[0x20] == 0x15 || obj[0x20] == 0x16 || obj[0x20] == 0x1A || obj[0x20] == 0x17) {
        rec = &guise_talk_phrases_us[*(s32 *)(p + (*(s32 *)(p + 0x498) << 2) + 0x4C0)];
        for (i = 0; rec->n[i] > 0; i++) {
            if (rec->a[i] == 0 && guise_talk_mistake_note_us < 0 && guise_talk_input_last_us >= i && (guise_talk_held_button_us == 0 || i < guise_talk_input_last_us)) {
                int_approach(&guise_talk_input_starts_us[i], rec->b[i], 1);
                int_approach(&guise_talk_input_ends_us[i], rec->b[i], 1);
            }
            guise_talk_note_draw(i + 0x120044, rec->n[i], i == guise_talk_mistake_note_us,
                              (f32)(rec->b[i] - *(s32 *)(p + 0x49C)) / 270.0f + 0.5f,
                              (f32)(rec->b[i] + rec->a[i] - *(s32 *)(p + 0x49C)) / 270.0f + 0.5f, guise_talk_pattern_note_y_us);
            if (guise_talk_input_last_us >= i) {
                guise_talk_note_draw(i + 0x120000, guise_talk_input_buttons_us[i], i == guise_talk_mistake_note_us,
                                  (f32)(guise_talk_input_starts_us[i] - *(s32 *)(p + 0x49C)) / 270.0f + 0.5f,
                                  (f32)(guise_talk_input_ends_us[i] - *(s32 *)(p + 0x49C)) / 270.0f + 0.5f, guise_talk_player_note_y_us);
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

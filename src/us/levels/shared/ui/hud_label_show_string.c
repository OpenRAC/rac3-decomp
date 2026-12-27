#include "common.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `hud_label_show_string` in src/levels/shared/ui/hud_label_show_text_id.c:
 * default colour 0xB4 for 0x96.
 */
/* localdecomp:start func_L01_004CAA98 */
extern char *str_copy_n_us(char *, char *, s32);
extern void hud_label_show_lines_us(void *, s32, s32, f32, f32);

/* copies a string into a label's text buffer (label + 0x88, 0xFE bytes) */
static __inline__ void setText_004CAA98(u8 *label, char *src) {
    str_copy_n_us((char *)label + 0x88, src, 0xFE);
}

/* Shows HUD text label i with a copy of the given string, for color frames (180 when -1). */
void hud_label_show_string_us(u8 *p, s32 i, char *text, s32 color) {
    if (color == -1) {
        color = 0xB4;
    }
    setText_004CAA98(p + (i * 0x230 + 0x4610), text);
    hud_label_show_lines_us(p + (i * 0x230 + 0x4610), 1, color, 255.0f, 135.0f);
}
/* localdecomp:end func_L01_004CAA98 */

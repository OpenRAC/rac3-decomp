#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* NTSC-U version of `hud_label_show_text_id`. Constants changed from PAL to NTSC-U: 100 -> 120. */
/* localdecomp:start func_L01_004CA9B0 */
extern s32 text_get_us(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern void hud_l01_label_show_us(u8 *, s32, s32, f32, f32);

/* prints a localised format string into a label's text buffer (label + 0x88) */
static __inline__ void setTextf_004CE670(u8 *label, s32 id, s32 arg) {
    libc_sprintf((char *)label + 0x88, (char *)text_get_us(id), arg);
}

/* Shows HUD text label i with localized string id formatted with arg, for color frames (120 when
   -1). */
void hud_label_show_text_id_us(u8 *p, s32 i, s32 id, s32 arg, s32 color) {
    if (color == -1) {
        color = 0x78;
    }
    setTextf_004CE670(p + (i * 0x230 + 0x4610), id, arg);
    hud_l01_label_show_us(p + (i * 0x230 + 0x4610), 1, color, 255.0f, 135.0f);
}
/* localdecomp:end func_L01_004CA9B0 */

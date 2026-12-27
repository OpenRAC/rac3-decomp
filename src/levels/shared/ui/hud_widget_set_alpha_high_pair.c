#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ u32 *colors;
} HudWidgetSetAlphaHighPairWidget;


/* localdecomp:start func_L01_004CCE00 */
/* Sets the alpha byte of the first two of a widget's four colors (the array). */
void hud_widget_set_alpha_low_pair(HudWidgetSetAlphaHighPairWidget *widget, s32 alpha_0, s32 alpha_1) {
    u32 *colors = widget->colors;
    colors[0] = (colors[0] & 0xFFFFFF) | (alpha_0 << 24);
    (widget->colors)[1] = ((widget->colors)[1] & 0xFFFFFF) | (alpha_1 << 24);
}
/* localdecomp:end func_L01_004CCE00 */

/* localdecomp:start func_L01_004CCE40 */
/* Sets the alpha byte of the third and fourth of a widget's four colors (the array). */
void hud_widget_set_alpha_high_pair(HudWidgetSetAlphaHighPairWidget *widget, s32 alpha_2, s32 alpha_3) {
    u32 *colors = widget->colors;
    colors[2] = (colors[2] & 0xFFFFFF) | (alpha_2 << 24);
    (widget->colors)[3] = ((widget->colors)[3] & 0xFFFFFF) | (alpha_3 << 24);
}
/* localdecomp:end func_L01_004CCE40 */

#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004CCE00 */
/* Sets the alpha byte of the first two of a widget's four colors (the array at +0xC). */
void hud_widget_set_alpha_low_pair(u8 *widget, s32 alpha_0, s32 alpha_1) {
    u32 *colors = *(u32 **)(widget + 12);
    colors[0] = (colors[0] & 0xFFFFFF) | (alpha_0 << 24);
    (*(u32 **)(widget + 12))[1] = ((*(u32 **)(widget + 12))[1] & 0xFFFFFF) | (alpha_1 << 24);
}
/* localdecomp:end func_L01_004CCE00 */

/* localdecomp:start func_L01_004CCE40 */
/* Sets the alpha byte of the third and fourth of a widget's four colors (the array at +0xC). */
void hud_widget_set_alpha_high_pair(u8 *widget, s32 alpha_2, s32 alpha_3) {
    u32 *colors = *(u32 **)(widget + 12);
    colors[2] = (colors[2] & 0xFFFFFF) | (alpha_2 << 24);
    (*(u32 **)(widget + 12))[3] = ((*(u32 **)(widget + 12))[3] & 0xFFFFFF) | (alpha_3 << 24);
}
/* localdecomp:end func_L01_004CCE40 */

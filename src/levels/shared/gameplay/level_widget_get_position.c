#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004CC740 */
extern s32 level_gui_aspect_mode;
/* Returns the global word `level_gui_aspect_mode`. */
s32 level_gui_get_aspect_mode(void) {
    return level_gui_aspect_mode;
}
/* localdecomp:end func_L01_004CC740 */

/* localdecomp:start func_L01_004CC748 */
extern s32 level_widget_get_position();

/* Returns a widget's first field, the pointer to its position (x, y). */
s32 level_widget_get_position(void *widget) {
    return *(s32 *)((u8 *)widget + 0x0);
}
/* localdecomp:end func_L01_004CC748 */

/* localdecomp:start func_L01_004CC750 */
/* Returns the word at +4 of a widget, probably the pointer to its scale or opacity. */
s32 level_widget_get_size(void *widget) {
    return *(s32 *)((u8 *)widget + 0x4);
}
/* localdecomp:end func_L01_004CC750 */

/* localdecomp:start func_L01_004CC758 */
/* Returns the word at +0xC of a widget, the pointer to its color. */
s32 level_widget_get_color(void *widget) {
    return *(s32 *)((u8 *)widget + 0xC);
}
/* localdecomp:end func_L01_004CC758 */

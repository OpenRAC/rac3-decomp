#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_004CC740 */
extern s32 level_gui_aspect_mode;
/* Returns the global word `level_gui_aspect_mode`. */
s32 level_gui_get_aspect_mode(void) {
    return level_gui_aspect_mode;
}
/* localdecomp:end func_L01_004CC740 */

/* localdecomp:start func_L01_004CC748 */
extern s32 level_widget_get_position();

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} LevelWidgetGetPositionWidget;


/* Returns a widget's first field, the pointer to its position (x, y). */
s32 level_widget_get_position(struct GuiScreenRecord3 *widget) {
    return widget->widget;
}
/* localdecomp:end func_L01_004CC748 */

/* localdecomp:start func_L01_004CC750 */
/* Returns the word at +4 of a widget, probably the pointer to its scale or opacity. */
s32 level_widget_get_size(struct GuiScreenRecord3 *widget) {
    return widget->unk_04;
}
/* localdecomp:end func_L01_004CC750 */

/* localdecomp:start func_L01_004CC758 */
/* Returns the word of a widget, the pointer to its color. */
s32 level_widget_get_color(LevelWidgetGetPositionWidget *widget) {
    return widget->unk_0C;
}
/* localdecomp:end func_L01_004CC758 */

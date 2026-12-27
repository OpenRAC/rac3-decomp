#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006010D0 */
extern s32 widget_get_position_mp();

/* Returns the first word of a widget. */
s32 widget_get_position_mp(struct WidgetGetColorObj *obj) {
    return obj->unk_00;
}
/* localdecomp:end func_L39_006010D0 */

/* localdecomp:start func_L39_006010D8 */
/* Returns the word at +4 of the object obj. */
s32 widget_get_size_mp(struct WidgetGetColorObj *obj) {
    return (obj->unk_04);
}
/* localdecomp:end func_L39_006010D8 */

/* localdecomp:start func_L39_006010E0 */
/* Returns the word of the object obj. */
s32 widget_get_color_mp(struct WidgetGetColorObj *obj) {
    return (obj->unk_0C);
}
/* localdecomp:end func_L39_006010E0 */

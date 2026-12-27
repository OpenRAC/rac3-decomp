#include "common.h"
#include "names/levels/level_39.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_00699668 */


typedef struct {
    char _p0[0x110];
    struct MpWidget *text_widget;
} MpMessageBoxScreen;

/* From rac4-decomp's func_L00_0071AB38 It is how mp_menu_message_box passes the message text. */
void mp_message_box_set_text(MpMessageBoxScreen *menu, void *text) {
    struct MpWidget *text_widget = menu->text_widget;
    text_widget->vtable->set_text(text_widget, text);
}
/* localdecomp:end func_L39_00699668 */

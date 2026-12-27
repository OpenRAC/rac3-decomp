#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_0069EAA8 */
typedef struct V_0069EAA8 V_0069EAA8;
typedef struct TwoChoiceWidget {
    u8 pad[0x60];
    struct { u8 pad[0x24]; void (*setText)(struct TwoChoiceWidget *, s32); } *methods;
} TwoChoiceWidget;

/* Install both labels and choose whether to close when the memory card stops being ready. */
void mp_two_choice_configure(struct MpScreen2 *screen, s32 firstText, s32 secondText, s32 monitorCard)
{
    TwoChoiceWidget *widget;
    widget = screen->widget_110;
    widget->methods->setText(widget, firstText);
    widget = screen->widget_114;
    widget->methods->setText(widget, secondText);
    screen->monitor_card = monitorCard;
}
/* localdecomp:end func_L39_0069EAA8 */

LINKER_REMNANT("asm/levels", func_L39_0069EB08);

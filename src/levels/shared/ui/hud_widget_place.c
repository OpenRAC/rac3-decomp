#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_widget_place.h"

typedef struct HudWidget HudWidget;
typedef struct {
    u8 pad[8];
    void (*fn8)(HudWidget *);
} HudWidgetMethods;
struct HudWidget {
    u8 pad[36];
    HudWidgetMethods *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D2110 */
/* Does nothing; any arguments callers pass are ignored. */
void func_L01_004D2110(void) {

}
/* localdecomp:end func_L01_004D2110 */

/* localdecomp:start func_L01_004D2118 */

extern f32 *level_widget_get_position(HudWidget *);
extern void hud_widget_set_alpha_low_pair(HudWidget *, s32, s32);
extern void hud_widget_set_alpha_high_pair(HudWidget *, s32, s32);
extern void hud_widget_set_tint(HudWidget *, s32);

/* Places widget `index` of row `row` (26 widgets a row): sets its position to (x, y) and its
   corner and tint alpha to `alpha`, then calls the method at +8 of its vtable (probably draw). */
void hud_widget_place(HudWidget (*widgets)[26], s32 row, s32 index, s32 x, s32 y, s32 alpha) {
    HudWidget *widget = &widgets[row][index];

    level_widget_get_position(widget)[0] = x;
    level_widget_get_position(widget)[1] = y;
    hud_widget_set_alpha_low_pair(widget, alpha, alpha);
    hud_widget_set_alpha_high_pair(widget, alpha, alpha);
    hud_widget_set_tint(widget, alpha << 24);
    widget->vt->fn8(widget);
}
/* localdecomp:end func_L01_004D2118 */

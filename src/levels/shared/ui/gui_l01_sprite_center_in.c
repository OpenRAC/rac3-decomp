#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"

/* localdecomp:start func_L01_0051EBA8 */
/* Sets the element's position to the center of a rectangle given as left, top, right, bottom. */
void gui_l01_sprite_center_in(struct GuiElement *element, f32 *rect) {
    element->x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    element->y = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_L01_0051EBA8 */

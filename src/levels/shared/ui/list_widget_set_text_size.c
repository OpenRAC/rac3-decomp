#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E8F98 */
extern s32 list_widget_text_id(void);
extern s32 gui_element_set_size(s32, f32, f32);
/* Sets the size of the text element of one list widget cell; the list, column and row pass
   straight through to the element lookup. */
void list_widget_set_text_size(f32 width, f32 height) {
    gui_element_set_size(list_widget_text_id(), width, height);
}
/* localdecomp:end func_L39_005E8F98 */

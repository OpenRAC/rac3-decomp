#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00499B20 */
extern void gui_title_fit_by_text_id();

extern s32 text_get(s32);
extern void gui_title_fit(s32, s32, s32);
/* Looks up string number a and fits it as a frame title, writing the text scale and frame angle. */
void gui_title_fit_by_text_id(s32 text_id, s32 scale_out, s32 angle_out) {
    gui_title_fit(text_get(text_id), scale_out, angle_out);
}
/* localdecomp:end func_L01_00499B20 */

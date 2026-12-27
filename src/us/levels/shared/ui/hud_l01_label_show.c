#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"

/* localdecomp:start func_L01_004C9EF8 */
extern s32 text_width_font1(void *, s32);
extern s32 func_L01_004100D8_004C9EF8(void *, s32);

/* Initialises a record: writes x and y through its first pointer, stores the value and mode, picks
 * a sub-object through a helper for modes 0 and 1, marks it active and writes 1.0 through its
 * second pointer. */
void hud_l01_label_show_us(struct HudLabelShowRecord *o, s32 mode, s32 v, f32 x, f32 y) {
    u8 *p = &o->unk_00[136];
    **(f32 **)o = x;
    *(*(f32 **)o + 1) = y;
    o->frames = v;
    o->unk_187 = 0;
    o->text = p;
    o->font = mode;
    switch (mode) {
    case 0:
        o->unk_1B4 = text_width_font1(p, -1);
        break;
    case 1:
        o->unk_1B4 = func_L01_004100D8_004C9EF8(p, -1);
        break;
    case 2:
    case 3:
        break;
    }
    o->unk_190 = 1;
    **(f32 **)&o->unk_00[4] = 1.0f;
}
/* localdecomp:end func_L01_004C9EF8 */

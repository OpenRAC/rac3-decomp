#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_widgets.h"
/* localdecomp:start func_L39_00688750 */
typedef struct {
    /* 0x000 */ u8 pad0[0x110];
    /* 0x110 */ struct MpWidget *items[1];
} L_0068B2F8;
extern void moby_empty_update_14(s32);

/* Moves the light from the old widget to the widget at `index`, and tells both. */
s32 mp_menu_select_item_us(L_0068B2F8 *self, s32 sel, s32 arg) {
    s32 old = self->items[96];
    struct MpWidget *e;

    if (old >= 0) {
        e = self->items[old];
        if (e->state >= 3) {
            e->vtable->on_state_change(e, 3, 0);
        }
    }
    self->items[96] = sel;
    if (sel >= 0) {
        e = self->items[sel];
        if (e->state >= 3) {
            e->vtable->on_state_change(e, 4, arg);
        } else {
            *(s32 *)&self->items[96] = -1;
        }
    }
    moby_empty_update_14(1);
    return old;
}
/* localdecomp:end func_L39_00688750 */

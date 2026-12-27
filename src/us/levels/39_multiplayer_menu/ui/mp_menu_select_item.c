#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L39_00688750 */
typedef struct MpMenuWidget MpMenuWidget;
typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*msg)(MpMenuWidget *, s32, s32);
} MpMenuWidgetVtable;
struct MpMenuWidget {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x58];
    /* 0x60 */ MpMenuWidgetVtable *vt;
};
typedef struct {
    /* 0x000 */ u8 pad0[0x110];
    /* 0x110 */ MpMenuWidget *items[1];
} L_0068B2F8;
extern void moby_empty_update_14(s32);

/* Moves the light from the old widget to the widget at `index`, and tells both. */
s32 mp_menu_select_item_us(L_0068B2F8 *self, s32 sel, s32 arg) {
    s32 old = self->items[96];
    MpMenuWidget *e;

    if (old >= 0) {
        e = self->items[old];
        if (e->unk_04 >= 3) {
            e->vt->msg(e, 3, 0);
        }
    }
    self->items[96] = sel;
    if (sel >= 0) {
        e = self->items[sel];
        if (e->unk_04 >= 3) {
            e->vt->msg(e, 4, arg);
        } else {
            *(s32 *)&self->items[96] = -1;
        }
    }
    moby_empty_update_14(1);
    return old;
}
/* localdecomp:end func_L39_00688750 */

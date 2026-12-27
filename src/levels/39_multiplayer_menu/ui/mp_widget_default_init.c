#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"

typedef struct S_0067EE40 {
    s32 id;
    u8 pad04[0x08];
    u8 changed;
    u8 pad0D[0x03];
    s32 parent;
    u8 pad14[0x4C];
    void *vtable;
} S_0067EE40;
typedef struct MpWidgetItem {
    s32 id;
    u8 pad04[0x34];
    f32 x;
    f32 y;
    f32 scale_x;
    f32 scale_y;
} MpWidgetItem;

/* localdecomp:start func_L39_0067EE00 */
extern u8 mp_widget_vtable[];

/* Initializes a widget with default values and a size of 1. Returns p. */
struct MpWidget *mp_widget_default_init(struct MpWidget *widget)
{
    widget->id = 0;
    widget->vtable = mp_widget_vtable;
    widget->name[0] = 0;
    widget->x = 0;
    widget->y = 0;
    widget->width = 1.0f;
    widget->height = 1.0f;
    widget->clipping = 0;
    widget->parent = 0;
    widget->changed = 0;
    return widget;
}
/* localdecomp:end func_L39_0067EE00 */

/* localdecomp:start func_L39_0067EE40 */
/*
 * Constructor from an item description: copies the id (+0), 0x33 bytes of name text from q+4 to
 * +0x14 (ended), and the four floats at q+0x38 to q+0x44 to +0x50 to +0x5C (position and scale),
 * and clears +0x48, +0x10 and +0xC.
 */
extern void mp_strncpy(s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 scale_x;
    /* 0x5C */ f32 scale_y;
} MpWidgetDefaultInitWidget;


/*
 * Fills in what all widgets have from the item: number, name, place and size. See
 * mp_widget_default_init.
 */
S_0067EE40 *mp_menu_widget_init(S_0067EE40 *widget, MpWidgetItem *item) {
    widget->vtable = mp_widget_vtable;
    widget->id = item->id;
    mp_strncpy((s32)((u8 *)widget + 0x14), (s32)((u8 *)item + 4), 0x33);
    widget->pad14[51] = 0;
    ((MpWidgetDefaultInitWidget *)widget)->unk_50 = item->x;
    ((MpWidgetDefaultInitWidget *)widget)->unk_54 = item->y;
    ((MpWidgetDefaultInitWidget *)widget)->scale_x = item->scale_x;
    ((MpWidgetDefaultInitWidget *)widget)->scale_y = item->scale_y;
    ((MpWidgetDefaultInitWidget *)widget)->unk_48 = 0;
    widget->parent = 0;
    widget->changed = 0;
    return widget;
}
/* localdecomp:end func_L39_0067EE40 */

/* localdecomp:start func_L39_0067EEC8 */
extern s32 vendor_upgrade_step_empty();

/* Destructor of the base widget class: puts the base vtable back and, if bit 0 of flags is set,
   frees the widget (`vendor_upgrade_step_empty`). */
void mp_widget_destroy(struct MpImageWidgetDestroyWidget *widget, s32 flags) {
    widget->unk_60 = mp_widget_vtable;
    if (flags & 1) vendor_upgrade_step_empty(widget);
}
/* localdecomp:end func_L39_0067EEC8 */

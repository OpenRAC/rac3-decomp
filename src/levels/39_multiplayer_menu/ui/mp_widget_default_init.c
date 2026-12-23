#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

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
/*
 * mp_widget_default_init: Default constructor of the menu widget base class (vtable
 * `mp_widget_vtable` at +0x60): sets the vtable and clears the state fields (+0, +0xC, +0x10,
 * +0x14, +0x48, +0x50, +0x54) and sets the scale at +0x58 and +0x5C to 1.0. Returns p.
 */
typedef struct MpWidget {
    s32 f00;
    u8 pad04[0x08];
    u8 f0C;
    u8 pad0D[0x03];
    s32 f10;
    u8 f14;
    u8 pad15[0x33];
    s32 f48;
    u8 pad4C[0x04];
    s32 f50;
    s32 f54;
    f32 f58;
    f32 f5C;
    void *f60;
} MpWidget;
extern u8 mp_widget_vtable[];

MpWidget *mp_widget_default_init(MpWidget *widget)
{
    widget->f00 = 0;
    widget->f60 = mp_widget_vtable;
    widget->f14 = 0;
    widget->f50 = 0;
    widget->f54 = 0;
    widget->f58 = 1.0f;
    widget->f5C = 1.0f;
    widget->f48 = 0;
    widget->f10 = 0;
    widget->f0C = 0;
    return widget;
}
/* localdecomp:end func_L39_0067EE00 */

/* localdecomp:start func_L39_0067EE40 */
/*
 * mp_menu_widget_init: Constructor from an item description: copies the id (+0), 0x33 bytes of name text from q+4 to
 * +0x14 (ended at +0x47), and the four floats at q+0x38 to q+0x44 to +0x50 to +0x5C (position
 * and scale), and clears +0x48, +0x10 and +0xC. See mp_widget_default_init.
 */
extern u8 mp_widget_vtable[];
extern void mp_strncpy(s32, s32, s32);


S_0067EE40 *mp_menu_widget_init(S_0067EE40 *widget, MpWidgetItem *item) {
    widget->vtable = mp_widget_vtable;
    widget->id = item->id;
    mp_strncpy((s32)((u8 *)widget + 0x14), (s32)((u8 *)item + 4), 0x33);
    *(u8 *)((u8 *)widget + 0x47) = 0;
    *(f32 *)((u8 *)widget + 0x50) = item->x;
    *(f32 *)((u8 *)widget + 0x54) = item->y;
    *(f32 *)((u8 *)widget + 0x58) = item->scale_x;
    *(f32 *)((u8 *)widget + 0x5C) = item->scale_y;
    *(s32 *)((u8 *)widget + 0x48) = 0;
    widget->parent = 0;
    widget->changed = 0;
    return widget;
}
/* localdecomp:end func_L39_0067EE40 */

/* localdecomp:start func_L39_0067EEC8 */
/*
 * mp_widget_destroy: Destructor of the base widget class: puts the base vtable back and, if bit 0 of f is set,
 * frees the object (`vendor_upgrade_step_empty`).
 */
extern s32 vendor_upgrade_step_empty();
extern u8 mp_widget_vtable[];

/* Destructor of the base widget class: puts the base vtable back and, if bit 0 of flags is set,
   frees the widget (`vendor_upgrade_step_empty`). */
void mp_widget_destroy(u8 *widget, s32 flags) {
    *(void **)(widget + 96) = mp_widget_vtable;
    if (flags & 1) vendor_upgrade_step_empty(widget);
}
/* localdecomp:end func_L39_0067EEC8 */

#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0069A170 (src/levels/39_multiplayer_menu/L39_0069A170.c) */
/* localdecomp:start func_L39_00697960 */
typedef struct CreateWidgetMethods {
    u8 pad0[0x24];
    void (*fn24)(void *, s32);
    u8 pad28[0x40 - 0x28];
    void (*fn40)(void *, s32);
    void (*fn44)(void *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    void (*fn4C)(void *, s32, s32);
    u8 pad50[0x60 - 0x50];
    void (*fn60)(void *, s32);
    u8 pad64[0xA8 - 0x64];
    void (*fnA8)(void *, s32);
    u8 padAC[0xB8 - 0xAC];
    void (*fnB8)(void *, void *);
} CreateWidgetMethods;
typedef struct CreateWidget {
    u8 pad0[0x60];
    CreateWidgetMethods *vt;
} CreateWidget;
typedef struct CreateEntriesRef {
    s32 v[16];
} CreateEntriesRef;
typedef struct CreateScreen {
    u8 pad0[0x110];
    CreateWidget *objs[14];
    u8 pad148[0x2A8 - 0x148];
    s32 f2A8;
    u8 pad2AC[0x2DC - 0x2AC];
    s32 f2DC;
    u8 pad2E0[0x304 - 0x2E0];
    u8 buf[1];
} CreateScreen;
extern CreateEntriesRef mp_default_passwords_us;
extern u8 mp_default_game_name_format_us[];
extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 func_0037DF98(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, f32, f32, u32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern void mp_menu_select_item_us(void *, s32, s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern s32 func_0037E368(s32, s32, s32, s32, s32, s32);
extern void mp_create_restore_us(void *);
extern void mp_create_update_map(void *);

/* Builds a multiplayer menu screen: sets its texts, panels, rows and layout with the
 * func_L39_006878xx helpers, sets a title string, picks a random entry from a 16-value table, and
 * sets the visibility and options of its 14 widgets. */
void mp_create_open_us(CreateScreen *arg0)
{
    CreateEntriesRef tbl;
    CreateWidget *o;
    s32 v;
    s32 i;

    mp_menu_slot_push(0x2D0000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(arg0, func_0037DF98(0xFE5));
    mp_menu_set_footer_left(arg0, func_0037DF98(0x124));
    mp_menu_footer_centre_set(arg0, func_0037DF98(0x132B), 1.0f, 1.0f, 0x706EC8FF);
    mp_menu_set_footer_right(arg0, func_0037DF98(0xCD5));
    mp_menu_scroll_arrow_set(arg0, 0, 0.293000013f, 0.5f, 0.409999996f, 0.725000024f, 0x332299DE);
    mp_menu_scroll_arrow_set(arg0, 1, 0.708000004f, 0.266000003f, 0.405000001f, 0.254999995f, 0x332299DE);
    mp_menu_scroll_arrow_set(arg0, 2, 0.708000004f, 0.630999982f, 0.405000001f, 0.460999995f, 0x332299DE);
    mp_menu_row_bars_set(arg0, 0, 10, 0.293000013f, 0.19685711f, 0.050357163f, 0.389999986f, 0x332299DE);
    mp_menu_row_bars_set(arg0, 1, 2, 0.293000013f, 0.700428605f, 0.050357163f, 0.389999986f, 0x332299DE);
    mp_menu_highlight_set(arg0, 0, 3, 3, 1.5f, 1.5f, 0.389999986f, 0.0350000001f, 0.0410000011f, 0.100000001f);
    mp_menu_enter(arg0);
    mp_menu_select_item_us(arg0, 0, 0);
    o = arg0->objs[7];
    o->vt->fnA8(o, arg0->f2DC);
    o = arg0->objs[8];
    o->vt->fn60(o, 0);
    func_00120048(arg0->buf, (u8 *)func_0037DF98(0x1423), 14, mp_default_game_name_format_us);
    o = arg0->objs[0];
    o->vt->fnB8(o, arg0->buf);
    tbl = mp_default_passwords_us;
    v = tbl.v[func_0037E368(0, 15, 16, 1, 0, 0)];
    if (arg0->f2A8 != 4) {
        o = arg0->objs[9];
        o->vt->fn24(o, v);
    }
    o = arg0->objs[9];
    o->vt->fn44(o, 1, 0.358900011f, 0.0f);
    o = arg0->objs[0];
    o->vt->fn44(o, 1, 1.0f, 0.0f);
    o = arg0->objs[1];
    o->vt->fn44(o, 1, 0.25f, 0.0f);
    o = arg0->objs[12];
    o->vt->fn4C(o, 0x8000, 1);
    o = arg0->objs[13];
    o->vt->fn4C(o, 0x8000, 1);
    for (i = 0; i < 12; i++) {
        o = arg0->objs[i];
        o->vt->fn40(o, 1);
        o = arg0->objs[i];
        o->vt->fn4C(o, 0x40, 1);
    }
    mp_create_restore_us(arg0);
    mp_create_update_map(arg0);
}
/* localdecomp:end func_L39_00697960 */

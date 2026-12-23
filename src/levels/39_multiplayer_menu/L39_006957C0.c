#include "common.h"

/* declared by functions of L39_00695328.c, which this file was cut from */
extern s32 *D_L39_0024D760;
extern s32 func_00381FF0(s32);
extern void func_L39_00689E58(void *, s32, u32, f32, f32);

/* localdecomp:start func_L39_006957C0 */
/*
 * mp_clan_join_screen_enter: Opens the CLAN screen (screen 8, vtable D_L39_0047CC68) (vtable
 * +0xEC): sets the title CLAN (text 0xFC8), the footers (0x124, 0xFCB, 0xCD5), a note (text
 * 0x100F or 0x1662), the panels and separators, opens the menu and clears the clan news flag.
 */
typedef struct VT_006957C0 {
    u8 pad0[0x1C];
    void (*fn1C)(void *, s32, s32);
    u8 pad20[0x40 - 0x20];
    void (*fn40)(void *, s32);
    u8 pad44[0x4C - 0x44];
    void (*fn4C)(void *, s32, s32);
    u8 pad50[0x6C - 0x50];
    void (*fn6C)(void *, s32, s32 *);
    u8 pad70[0x84 - 0x70];
    void (*fn84)(void *, s32);
    u8 pad88[0x90 - 0x88];
    void (*fn90)(void *, f32);
    u8 pad94[0xB8 - 0x94];
    void (*fnB8)(void *, s32);
} VT_006957C0;
typedef struct Obj_006957C0 {
    u8 pad0[0x60];
    VT_006957C0 *vt;
} Obj_006957C0;
extern void func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_0068A6D0(void *, s32, u32, f32, f32, f32, f32);
extern void func_L39_0068A4A8(void *, s32, s32, u32, f32, f32, f32, f32);
extern void func_L39_0068A7B8(void *, s32, u32, f32, f32, f32, f32);
extern void func_L39_0068AAB8(void *);
extern s32 func_L39_006CEA18(void *, s32);

s32 func_L39_006957C0(u8 *menu)
{
    s32 note_rows[1];
    s32 result;
    Obj_006957C0 *widget;
    VT_006957C0 *methods;

    func_L39_0067F100(0x290000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(menu, func_00381FF0(0xFC8));
    func_L39_00689D28(menu, func_00381FF0(0x124));
    func_L39_00689E58(menu, func_00381FF0(0xFCB), 0x706EC8FF, 1.0f, 1.0f);
    func_L39_00689DB8(menu, func_00381FF0(0xCD5));
    func_L39_0068A6D0(menu, 0, 0x332299DE, 0.274f, 0.418f, 0.365f, 0.554f);
    func_L39_0068A6D0(menu, 1, 0x332299DE, 0.688f, 0.418f, 0.445f, 0.554f);
    func_L39_0068A6D0(menu, 2, 0x332299DE, 0.501f, 0.783f, 0.82f, 0.155f);
    func_L39_0068A4A8(menu, 0, 1, 0x331465B7, 0.274f, 0.2528f, 0.053f, 0.32500002f);
    func_L39_0068A7B8(menu, 0, 0x332299DE, 0.274f, 0.2044f, 0.47060007f, 0.34500003f);
    func_L39_0068AAB8(menu);
    note_rows[0] = func_00381FF0(0x100F);
    widget = *(Obj_006957C0 **)(menu + 0x118);
    widget->vt->fn6C(widget, 1, note_rows);
    widget = *(Obj_006957C0 **)(menu + 0x118);
    widget->vt->fn1C(widget, 2, 0);
    widget = *(Obj_006957C0 **)(menu + 0x118);
    widget->vt->fn40(widget, 1);
    widget = *(Obj_006957C0 **)(menu + 0x118);
    widget->vt->fn90(widget, 0.053399995f);
    widget = *(Obj_006957C0 **)(menu + 0x118);
    widget->vt->fn84(widget, 1);
    widget = *(Obj_006957C0 **)(menu + 0x114);
    widget->vt->fn1C(widget, 1, 0);
    widget = *(Obj_006957C0 **)(menu + 0x114);
    widget->vt->fn4C(widget, 0x40, 1);
    widget = *(Obj_006957C0 **)(menu + 0x11C);
    widget->vt->fn1C(widget, 1, 0);
    methods = (*(Obj_006957C0 **)(menu + 0x11C))->vt;
    methods->fnB8(*(void **)(menu + 0x11C), func_00381FF0(0x1662));
    widget = *(Obj_006957C0 **)(menu + 0x11C);
    widget->vt->fn40(widget, 1);
    menu[0x2B4] = 0;
    result = func_L39_006CEA18((void *)D_L39_0024D760[0x38 / 4], 0);
    menu[0x2AC] = 1;
    return result;
}
/* localdecomp:end func_L39_006957C0 */

/* localdecomp:start func_L39_00695AE0 */
/* Counts frames on the CLAN screen (screen 8) at +0x2A8 and, after 750 of them, restarts the
   count and sets the flag (+0x2AC) that makes the invitation list be fetched again. */
void func_L39_00695AE0(void *menu)
{
    s32 frames;

    frames = *(s32 *)((u8 *)menu + 0x2A8) + 1;
    *(s32 *)((u8 *)menu + 0x2A8) = frames;
    if ((f32)frames > 750.0f) {
        *(s32 *)((u8 *)menu + 0x2A8) = 0;
        *(u8 *)((u8 *)menu + 0x2AC) = 1;
    }
}
/* localdecomp:end func_L39_00695AE0 */

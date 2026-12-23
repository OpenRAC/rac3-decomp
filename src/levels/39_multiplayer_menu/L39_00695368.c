#include "common.h"

/* localdecomp:start func_L39_00695368 */
/*
 * Refreshes the CLAN MESSAGE screen's text: shows the clan's message (text 0x101E, or 0xFD5 and
 * 0xFD6 for the two states) in the footer (func_L39_00689E58) and clears the clan data's change
 * flag (func_L39_006D0DD0).
 */
/* ptr is passed to vt->fnB8 as its 2nd arg: retail leaves it live in $a1 for the jalr */
typedef struct VT_00695368 {
    u8 pad0[0x1C];
    void (*fn1C)(void *, s32, s32);
    u8 pad20[0xB8 - 0x20];
    void (*fnB8)(void *, s32);
} VT_00695368;
typedef struct Obj_00695368 {
    u8 pad0[0x60];
    VT_00695368 *vt;
} Obj_00695368;
typedef struct Item_00695368 {
    u8 pad0[4];
    s32 f4;
    s32 **f8;
} Item_00695368;
typedef struct G_00695368 { u8 pad[0x38]; u8 *f38; } G_00695368;
typedef struct P_00695368 { u8 pad[0xC8]; u8 fC8; s32 fCC; s32 fD0; } P_00695368;
__asm__(".extern D_L39_0024D760, 16");
extern s32 *D_L39_0024D760;
extern s32 func_00381FF0(s32);
extern s32 func_L39_006D0DD0(void *);
extern void func_L39_00689E58(void *, s32, u32, f32, f32);

void func_L39_00695368(u8 *menu)
{
    u8 *clan;
    Item_00695368 *message_list;
    s32 change_count;
    s32 message_count;
    VT_00695368 *methods;
    P_00695368 *message;
    Obj_00695368 *widget;

    message_list = 0;
    clan = (u8 *)D_L39_0024D760[0x38 / 4];
    if (clan[0x3EC] != 0) {
        s32 idx = *(s32 *)(clan + 0x3F0);
        if (idx >= 0) {
            message_list = (Item_00695368 *)(clan + 0x404 + idx * 12);
        }
    }
    if (menu[0x2AC] != 0) {
        if (clan[0x3F4] == 0) {
            *(s32 *)(menu + 0x2A8) = *(s32 *)(clan + 0x3FC);
            func_L39_006D0DD0(clan);
            menu[0x2AC] = 0;
        }
        if (menu[0x2AC] != 0) {
            return;
        }
    }
    change_count = *(s32 *)(clan + 0x3FC);
    if (*(s32 *)(menu + 0x2A8) == change_count) {
        return;
    }
    *(s32 *)(menu + 0x2A8) = change_count;
    message_count = message_list->f4;
    *(s32 *)(menu + 0x2B0) = message_count;
    if (message_count == 0) {
        methods = (*(Obj_00695368 **)(menu + 0x114))->vt;
        methods->fnB8(*(void **)(menu + 0x114), func_00381FF0(0x101E));
        widget = *(Obj_00695368 **)(menu + 0x114);
        widget->vt->fn1C(widget, 2, 0);
        if (clan[0x34] != 0) {
            func_L39_00689E58(menu, func_00381FF0(0xFD5), 0x706EC8FF, 1.0f, 1.0f);
        }
    } else {
        message = *(P_00695368 **)message_list->f8;
        if (message->fC8 != 0) {
            *(s32 *)(menu + 0x2B4) = message->fCC;
            *(s32 *)(menu + 0x2B8) = message->fD0;
        } else {
            *(s32 *)(menu + 0x2B4) = -1;
        }
        widget = *(Obj_00695368 **)(menu + 0x114);
        widget->vt->fnB8(widget, (s32)message);
        widget = *(Obj_00695368 **)(menu + 0x114);
        widget->vt->fn1C(widget, 1, 0);
        if (clan[0x34] != 0) {
            func_L39_00689E58(menu, func_00381FF0(0xFD6), 0x706EC8FF, 1.0f, 1.0f);
        }
    }
}
/* localdecomp:end func_L39_00695368 */

LINKER_REMNANT("asm/levels", func_L39_00695520);

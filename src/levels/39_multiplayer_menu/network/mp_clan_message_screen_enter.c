#include "common.h"

/* localdecomp:start func_L39_00695028 */
/*
 * mp_clan_message_screen_enter: Opens the CLAN MESSAGE screen (screen 7, vtable D_L39_0047CB68)
 * (vtable +0xEC): sets the title CLAN MESSAGE (text 0xFCE), the footers (0xCD5 and 0x1010), the
 * panel and separators, opens the menu and clears the clan news flag (func_L39_006CEA18).
 */
typedef struct V_00695028 V_00695028;
typedef struct { u8 pad[0x60]; V_00695028 *vt; } O_00695028;
struct V_00695028 {
    u8 pad0[0x1C];
    void (*show)(O_00695028 *, s32, s32);
    u8 pad1[0x40 - 0x20];
    void (*setSel)(O_00695028 *, s32);
    u8 pad2[0xB8 - 0x44];
    void (*setText)(O_00695028 *, s32);
};
typedef struct {
    u8 pad0[0x114];
    O_00695028 *f114;
    u8 pad1[0x2A8 - 0x118];
    s32 shown_change_count;
    u8 refresh_pending;
    s32 message_count;
} S_00695028;
typedef struct { u8 pad[0x38]; void *f38; } G_00695028;
__asm__(".extern D_L39_0024D760, 16");
extern G_00695028 *D_L39_0024D760;
extern u8 D_L39_00247F60[];
s32 func_00381FF0(s32);
s32 func_L39_0067F100(s32);
void func_L39_00689BD8(void *, s32);
void func_L39_00689D28(void *, u8 *);
void func_L39_00689DB8(void *, s32);
void func_L39_0068A9B8(s32);
void func_L39_0068AAB8(void *);
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
s32 func_L39_006CEA18(void *, s32);

void func_L39_00695028(S_00695028 *menu)
{
    func_L39_0067F100(0x280000);
    func_L39_00689BD8(menu, func_00381FF0(0xFCE));
    func_L39_00689D28(menu, D_L39_00247F60);
    func_L39_00689DB8(menu, func_00381FF0(0xCD5));
    func_L39_0068A9B8(0);
    func_L39_0068A6D0(menu, 0, 0.5f, 0.27f, 0.82f, 0.27f, 0x332299DE);
    func_L39_0068A6D0(menu, 1, 0.5f, 0.635f, 0.82f, 0.45f, 0x332299DE);
    func_L39_0068AAB8(menu);
    menu->f114->vt->setText(menu->f114, func_00381FF0(0x1010));
    menu->f114->vt->show(menu->f114, 2, 0);
    menu->f114->vt->setSel(menu->f114, 1);
    menu->message_count = 0;
    menu->shown_change_count = 0;
    func_L39_006CEA18(D_L39_0024D760->f38, 0);
    menu->refresh_pending = 1;
}
/* localdecomp:end func_L39_00695028 */

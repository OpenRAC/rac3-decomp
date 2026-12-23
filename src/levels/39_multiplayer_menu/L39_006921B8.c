#include "common.h"

/* localdecomp:start func_L39_006921B8 */
/*
 * mp_challenges_screen_destroy: Destructor of the CHALLENGES screen (screen 5, vtable
 * D_L39_0047C968): sets its vtable and runs the menu base destructor.
 */
extern u8 D_L39_0047C968[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_006921B8(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = D_L39_0047C968;
    func_L39_00688400(menu, flags);
}
/* localdecomp:end func_L39_006921B8 */

/* localdecomp:start func_L39_006921E0 */
/*
 * mp_challenges_screen_enter: Opens the CHALLENGES screen (screen 5, vtable D_L39_0047C968)
 * (vtable +0xEC): sets the title CHALLENGES (text 0xFCF), the footers (0x124 and 0xCD5) and the
 * three heading texts (0x1011 to 0x1013), opens the menu and clears the clan news flag
 * (func_L39_006CEA18).
 */
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern s32 func_00381FF0(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_0068AAB8(void *);
extern s32 func_L39_006CEA18(void *, s32);

struct W_006921E0;
typedef struct {
    u8 pad0[0x1C];
    void (*show)(struct W_006921E0 *, s32, void *);
    u8 pad20[0x6C - 0x20];
    s32 (*set)(struct W_006921E0 *, s32, void *);
    u8 pad70[0xB4 - 0x70];
    void (*reset)(struct W_006921E0 *);
} VT_006921E0;
typedef struct W_006921E0 {
    u8 pad[0x60];
    VT_006921E0 *vt;
} W_006921E0;
typedef struct {
    s32 a;
    u8 b;
    u8 c;
    u8 pad2AE[2];
    s32 d;
    u8 rest[0x24C - 0xC];
} P_006921E0;
typedef struct {
    u8 pad0[0x110];
    W_006921E0 *widgets[5];
    u8 pad124[0x2A8 - 0x124];
    P_006921E0 p[3];
} S_006921E0;
typedef struct {
    u8 pad[0x34];
    u8 on;
} M_006921E0;
typedef struct {
    u8 pad[0x38];
    M_006921E0 *mgr;
} G_006921E0;
__asm__(".extern D_L39_0024D760, 16");
extern G_006921E0 *D_L39_0024D760;

void func_L39_006921E0(S_006921E0 *menu) {
    s32 headings[3];
    M_006921E0 *clan;

    func_L39_0067F100(0x260000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(menu, func_00381FF0(0xFCF));
    func_L39_00689D28(menu, func_00381FF0(0x124));
    func_L39_00689DB8(menu, func_00381FF0(0xCD5));
    func_L39_0068AAB8(menu);

    headings[0] = func_00381FF0(0x1011);
    menu->widgets[0]->vt->set(menu->widgets[0], 1, &headings[0]);
    menu->widgets[0]->vt->show(menu->widgets[0], 2, 0);
    headings[1] = func_00381FF0(0x1012);
    menu->widgets[1]->vt->set(menu->widgets[1], 1, &headings[1]);
    menu->widgets[1]->vt->show(menu->widgets[1], 2, 0);
    headings[2] = func_00381FF0(0x1013);
    menu->widgets[2]->vt->set(menu->widgets[2], 1, &headings[2]);
    menu->widgets[2]->vt->show(menu->widgets[2], 2, 0);

    menu->widgets[3]->vt->reset(menu->widgets[3]);
    menu->widgets[3]->vt->show(menu->widgets[3], 0, 0);
    menu->widgets[4]->vt->show(menu->widgets[4], 0, 0);

    menu->p[0].b = 0;
    menu->p[0].c = 0;
    menu->p[0].d = 0;
    menu->p[0].a = 0;
    menu->p[1].b = 0;
    menu->p[1].c = 0;
    menu->p[1].d = 0;
    menu->p[1].a = 0;
    menu->p[2].b = 0;
    menu->p[2].c = 0;
    menu->p[2].d = 0;
    menu->p[2].a = 0;

    clan = D_L39_0024D760->mgr;
    func_L39_006CEA18(clan, 0);
    if (clan->on) {
        menu->widgets[3]->vt->show(menu->widgets[3], 2, 0);
        menu->widgets[4]->vt->show(menu->widgets[4], 2, 0);
    }
    menu->p[0].b = 1;
    menu->p[1].b = 1;
    menu->p[2].b = 1;
}
/* localdecomp:end func_L39_006921E0 */

/* localdecomp:start func_L39_006923F0 */
/*
 * mp_challenges_screen_leave: Closes the CHALLENGES screen (screen 5, vtable D_L39_0047C968)
 * (vtable +0xF0): pops the menu slot and closes the menu.
 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006923F0(void *);

extern s32 func_L39_0067F168();
void func_L39_006923F0(void *menu) {
    func_L39_0067F168(menu);
    func_L39_0068ADC8(menu);
}
/* localdecomp:end func_L39_006923F0 */

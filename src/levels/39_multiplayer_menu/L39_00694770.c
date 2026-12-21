#include "common.h"

/* localdecomp:start func_L39_00694770 */
/*
 * Handles Left, Right, Up and Down for the CLAN MEMBERS and CLAN STATS screen (screen 6): Left
 * and Right (3, 4) switch the highlight between the member list (widget 1) and the buttons,
 * remembering where it came from (+0x3C8); Down (2) at the list's last row and Up (1) at its
 * first move the highlight out to the neighbouring widget. Returns 1 when used.
 */
typedef struct V_00694770 V_00694770;
typedef struct { V_00694770 *vt; } O_00694770;
struct V_00694770 {
    u8 pad[0x88];
    void (*set)(O_00694770 *, s32);
    s32 (*get)(O_00694770 *);
};
typedef struct {
    u8 pad[0x60];
    V_00694770 *vt;
} OB_00694770;
typedef struct {
    u8 pad0[0x114];
    OB_00694770 *f114;
    u8 pad1[0x290 - 0x118];
    s32 f290;
    u8 pad2[0x2C4 - 0x294];
    s32 f2c4;
    u8 pad3[0x3C8 - 0x2C8];
    s32 f3c8;
} S_00694770;
s32 func_L39_0068B2F8(s32, s32, s32);

s32 func_L39_00694770(S_00694770 *menu, s32 event)
{
    if (event == 3 || event == 4) {
        if (menu->f290 == 1) {
            func_L39_0068B2F8((s32)menu, menu->f3c8, 0);
            return 1;
        }
        menu->f3c8 = menu->f290;
        func_L39_0068B2F8((s32)menu, 1, 0);
        return 1;
    }
    if (event == 2) {
        if (menu->f290 == 1 && menu->f114->vt->get((O_00694770 *)menu->f114) == menu->f2c4 - 1) {
            menu->f114->vt->set((O_00694770 *)menu->f114, 0);
            return 1;
        }
        if (menu->f290 == 10) {
            func_L39_0068B2F8((s32)menu, 8, 0);
            return 1;
        }
    } else if (event == 1) {
        if (menu->f290 == 1 && menu->f114->vt->get((O_00694770 *)menu->f114) == 0) {
            menu->f114->vt->set((O_00694770 *)menu->f114, menu->f2c4 - 1);
            return 1;
        }
        if (menu->f290 == 8) {
            func_L39_0068B2F8((s32)menu, 10, 0);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00694770 */

/* localdecomp:start func_L39_006948A0 */
/*
 * Updates the status line of the CLAN MEMBERS and CLAN STATS screen (screen 6): shows the
 * clan's state text for the highlighted entry (clan name, member count and rank) in the widget
 * at +0x13C.
 */
typedef struct V_006948A0 V_006948A0;
typedef struct { u8 pad[0x60]; V_006948A0 *vt; } O_006948A0;
struct V_006948A0 {
    u8 pad0[0x1C];
    void (*show)(O_006948A0 *, s32, s32);
    u8 pad1[0xB8 - 0x20];
    void (*setText)(O_006948A0 *, void *);
};
typedef struct {
    u8 pad[0xC8];
    u8 fc8;
    s32 fcc;
    s32 fd0;
} R_006948A0;
typedef struct {
    s32 f0;
    s32 f4;
    R_006948A0 **f8;
} E_006948A0;
typedef struct {
    u8 pad0[0x3EC];
    u8 f3ec;
    s32 f3f0;
    u8 f3f4;
    u8 pad1[0x3FC - 0x3F5];
    s32 f3fc;
    u8 pad2[0x404 - 0x400];
    E_006948A0 entries[1];
} Q_006948A0;
typedef struct { u8 pad[0x38]; Q_006948A0 *f38; } G_006948A0;
typedef struct {
    u8 pad0[0x13C];
    O_006948A0 *f13c;
    u8 pad1[0x2A8 - 0x140];
    s32 f2a8;
    u8 f2ac;
    s32 f2b0;
    s32 f2b4;
    s32 f2b8;
} S_006948A0;
extern G_006948A0 *D_L39_0024D760 __attribute__((section(".data")));
extern void *func_00381FF0(s32);
extern s32 func_L39_006D0DD0(Q_006948A0 *);

void func_L39_006948A0(S_006948A0 *menu)
{
    Q_006948A0 *q = D_L39_0024D760->f38;
    E_006948A0 *e = 0;
    R_006948A0 *r;
    s32 v;
    s32 n;

    if (q->f3ec != 0 && q->f3f0 >= 0) {
        e = &q->entries[q->f3f0];
    }
    if (menu->f2ac != 0) {
        if (q->f3f4 == 0) {
            menu->f2a8 = q->f3fc;
            func_L39_006D0DD0(q);
            menu->f2ac = 0;
        }
        if (menu->f2ac != 0) {
            return;
        }
    }
    v = q->f3fc;
    if (menu->f2a8 == v) {
        return;
    }
    menu->f2a8 = v;
    n = e->f4;
    menu->f2b0 = n;
    if (n == 0) {
        menu->f13c->vt->setText(menu->f13c, func_00381FF0(0x101E));
        menu->f13c->vt->show(menu->f13c, 2, 0);
    } else {
        r = *e->f8;
        if (r->fc8 != 0) {
            menu->f2b4 = r->fcc;
            menu->f2b8 = r->fd0;
        } else {
            menu->f2b4 = -1;
        }
        menu->f13c->vt->setText(menu->f13c, r);
        menu->f13c->vt->show(menu->f13c, 1, 0);
    }
}
/* localdecomp:end func_L39_006948A0 */

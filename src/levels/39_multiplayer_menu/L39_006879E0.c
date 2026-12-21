#include "common.h"

typedef struct { u8 pad0[0xF4]; u8 *p; } O_A;

/* localdecomp:start func_L39_006879E0 */
/*
 * mp_menu_notice_handler: Global handler the manager runs before the current screen's own
 * handling of a pad event (arg1). It deals with the notice bar of the lobby. On some screens
 * (the id kinds 0, 2, 0x12, 0x14 to 0x16, 0x18, 0x1D, 0x21) it hides the bar. On the listed
 * lobby screens it shows the bar's three elements pulsing between gold and white and, when a
 * notice is waiting and the player presses Select (9), takes it from the queue
 * (mp_notice_queue_take) and acts on its first letter: 'C' asks in a PRIVATE MESSAGE box
 * whether to accept (text 0x1696 with the sender's name); on acceptance it opens the city lobby
 * (request 0x1F) for the sender, otherwise it sends a refusal reply ('M' plus text 0x1699). 'V'
 * asks whether to join the game of the sender (text 0x1331 with the game title and the player
 * name) and on acceptance opens screen 16 (GAME INFO) with the game's details. 'I' shows an
 * information box with the sender's name (text 0x1170). Anything else is a plain message shown
 * with its text; confirming it sends a reply. Returns 1 when it used the event.
 */
typedef struct S_006879E0_obj {
    u8 pad0[0xE0];
    s32 lobby_screen;
    u8 padE4[0x1C0 - 0xE4];
    s32 ids[44];
    s32 current;
    u8 pad274[0x284 - 0x274];
    s32 goto_id;
} S_006879E0_obj;

typedef struct S_006879E0_slot {
    u8 pad0[0xA4];
    u8 *fA4;
    u8 padA8[0x284 - 0xA8];
    s32 goto_id;
} S_006879E0_slot;

extern s32 D_L39_003D2880[];
__asm__(".extern D_L39_0024D760, 16");
extern s32 *D_L39_0024D760;
extern s32 D_L39_0024D770;
extern s32 D_001E2060_sda;
extern u8 *D_001E2050_sda;
__asm__(".extern D_001DC204_sda, 4");
extern S_006879E0_slot *D_001DC204_sda;
extern char D_L39_002479B0[];
extern char D_L39_002479B8[];
extern char D_L39_002479C0[];
extern void func_L01_00516AA0(int, int, int);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_003825F8(s32, s32, s32, s32, s32, s32);
extern s32 func_L39_0067F7B0(void);
extern void func_L39_0067F6E8(s32 *, u8 *);
extern s32 func_L39_006CEA18(void *, s32);
extern s32 func_00381FF0(s32);
extern s32 func_00120048();
extern s32 func_001200E0();
extern void func_00120D28(char *, char *, s32);
extern s32 func_00120884(s32);
extern void func_L39_006D2EF0(void *manager, s32 event, s32 arg2);
extern s32 func_L39_006DC228(s32, s32, s32, s32 *);
extern void func_L39_006BD408(s32, s32);
extern u8 *func_L39_006D4380(s32, s32);
extern u8 *func_L39_006DE380(s32, s32, s32);
extern void *func_L39_006CC120(void *object);
extern void func_L39_006CC4F8(void *, void *);
extern s32 func_L39_006CC350(s32 *a0, s32 a1);
extern void func_L39_006CC158(void *, s32);
extern s32 func_L39_006876A0(void *a0, s32 a1, void *a2, void *a3, void *a4);
extern void func_L39_006D9E68(s32, s32, char *, s32);


s32 func_L39_006879E0(S_006879E0_obj *manager, s32 event) {
    s32 notice_slot;
    s32 id;
    s32 v498;
    s32 v49C;
    s32 hide_bar;
    s32 show_bar;
    s32 used;
    s32 kind;
    s32 enabled;

    hide_bar = 0;
    used = 0;
    kind = manager->ids[manager->current];
    if (kind == 0 || kind == 2 || kind == 0x12 || kind == 0x14 || kind == 0x15 || kind == 0x16 || kind == 0x18 ||
        kind == 0x1D || kind == 0x21) {
        hide_bar = 1;
        func_L01_00516AA0(D_L39_003D2880[0x44 / 4], 1, 0);
        func_L01_00516AA0(D_L39_003D2880[0x4C / 4], 1, 0);
        func_L01_00516AA0(D_L39_003D2880[0x48 / 4], 1, 0);
    }
    if (hide_bar == 1) {
        func_L39_0067F7B0();
        enabled = D_L39_0024D770;
    } else {
        enabled = D_001E2060_sda;
    }
    if (enabled != 0) {
    show_bar = 0;
    kind = manager->ids[manager->current];
    if (kind == 3 || kind == 4 || kind == 0xC || kind == 5 || kind == 6 || kind == 7 || kind == 8 || kind == 9 ||
        kind == 0xA || kind == 0xF || kind == 0x10 || kind == 0x19 || kind == 0x1B || kind == 0x1E || kind == 0x1F ||
        kind == 0x20 || kind == 0x23) {
        show_bar = 1;
    }
    if (show_bar == 1) {
        u8 notice[0x70];
        char msg[0x70];
        s32 color;

        color = func_003825F8(0x8066CCFF, 0x80FFFFFF, 0x32, 0, 0, 0);
        func_L01_005170B8(D_L39_003D2880[0x44 / 4], color);
        func_L01_00516AA0(D_L39_003D2880[0x44 / 4], 1, 1);
        func_L01_00516AA0(D_L39_003D2880[0x4C / 4], 1, 1);
        func_L01_00516AA0(D_L39_003D2880[0x48 / 4], 1, 1);
        func_L01_00517538(D_L39_003D2880[0x34 / 4], 0.85f, 1.0f);
        func_L01_00517538(D_L39_003D2880[0x38 / 4], 0.85f, 1.0f);
        if (event == 9) {
        func_L39_0067F6E8(&notice_slot, notice);
        if (notice[0] == 'C') {
            {
                char name[0x100];
                u8 *o;
                s32 owner;

                o = (u8 *)D_L39_0024D760[0x38 / 4];
                func_L39_006CEA18(o, 0);
                func_001200E0(notice + 1, D_L39_002479B0, &id);
                owner = *(s32 *)o;
                func_00120048(name, func_00381FF0(0x1696), notice + 9);
                if (owner >= 0 && id >= 0) {
                    if (((s32 (*)(void *, s32, char *, s32, char *))func_L39_006876A0)(manager, func_00381FF0(0xFE0), name, 0x18, 0) == 8) {
                        if (o[0x34] != 0) {
                            func_L39_006D2EF0(o, id, notice_slot);
                        }
                        if (func_L39_006DC228(D_L39_0024D760[0x4C / 4], id, owner, &v498) != 0) {
                            if (manager->lobby_screen != 0) {
                                func_L39_006BD408(manager->lobby_screen, v498);
                                manager->goto_id = 0x1F;
                            }
                            return 1;
                        }
                    } else if (o[0x34] != 0) {
                        func_00120048(msg, D_L39_002479B8, 0x4D, func_00381FF0(0x1699));
                        func_L39_006D9E68(D_L39_0024D760[0x48 / 4], notice_slot, msg, 0);
                    }
                }
                used = 1;
            }
        } else if (notice[0] == 'V') {
            {
                u8 name[0x11];
                u8 title[0x21];
                char text[0xD0];
                s32 state[0x78];
                u8 *p;
                u8 *o;
                u8 *q;
                s32 t;
                s32 r;
                u8 *dst;

                func_001200E0(notice + 1, D_L39_002479B0, &v49C);
                func_00120D28(name, notice + 9, 0x10);
                name[0x10] = 0;
                func_00120D28(title, notice + 0x19, 0x20);
                title[0x20] = 0;
                for (p = &name[0x10]; p >= name && *p <= ' '; p--) {
                    *p = 0;
                }
                for (p = &title[0x20]; p >= title && *p <= ' '; p--) {
                    *p = 0;
                }
                func_00120048(text, func_00381FF0(0x1331), title);
                if (name[0] != 0) {
                    s32 n = func_00120884((s32)text);
                    text[n] = 1;
                    text[n + 1] = 1;
                    func_00120048(&text[n + 2], func_00381FF0(0x16DA), name);
                }
                if (((s32 (*)(void *, s32, char *, s32, char *))func_L39_006876A0)(manager, func_00381FF0(0xFE0), text, 0x18, 0) == 8) {
                    o = func_L39_006D4380(D_L39_0024D760[0x3C / 4], v49C);
                    if (o != 0) {
                        t = 0;
                        q = func_L39_006DE380(*(s32 *)(D_001E2050_sda + 0x54), 0, v49C);
                        if (q != 0) {
                            t = *(s32 *)(q + 0x24);
                        }
                        dst = D_001DC204_sda->fA4;
                        func_L39_006CC120(state);
                        func_L39_006CC4F8(state, o);
                        r = func_L39_006CC350(state, 2);
                        {
                            s32 a = *(s32 *)(o + 0x188);
                            s32 id = v49C;
                            S_006879E0_slot *s = D_001DC204_sda;
                            *(s32 *)(dst + 0x2A8) = id;
                            *(s32 *)(dst + 0x2AC) = t;
                            *(s32 *)(dst + 0x2B0) = r;
                            *(s32 *)(dst + 0x2B4) = a;
                            s->goto_id = 0x10;
                        }
                        func_L39_006CC158(state, 2);
                    }
                }
            }
        } else if (notice[0] == 'I') {
            {
                u8 name[0x21];
                char text[0x70];
                u8 *p;

                func_00120D28(name, notice + 1, 0x20);
                name[0x20] = 0;
                for (p = &name[0x20]; p >= name && *p <= ' '; p--) {
                    *p = 0;
                }
                func_00120048(text, D_L39_002479C0, name, func_00381FF0(0x1170));
                ((s32 (*)(void *, s32, char *, s32, char *))func_L39_006876A0)(manager, func_00381FF0(0xFE0), text, 5, 0);
            }
        } else {
            msg[1] = 0;
            msg[0] = 'M';
            if (((s32 (*)(void *, s32, char *, s32, char *))func_L39_006876A0)(manager, func_00381FF0(0xFE0), notice + 1, 5, msg + 1) == 4) {
                func_L39_006D9E68(D_L39_0024D760[0x48 / 4], notice_slot, msg, 0);
            }
        }
        used = 1;
        }
    } else {
    func_L01_00516AA0(D_L39_003D2880[0x44 / 4], 1, 0);
    func_L01_00516AA0(D_L39_003D2880[0x4C / 4], 1, 0);
    func_L01_00516AA0(D_L39_003D2880[0x48 / 4], 1, 0);
    func_L01_00517538(D_L39_003D2880[0x34 / 4], 1.0f, 1.0f);
    func_L01_00517538(D_L39_003D2880[0x38 / 4], 1.0f, 1.0f);
    }
    }
    return used;
}
/* localdecomp:end func_L39_006879E0 */

/* localdecomp:start func_L39_00688108 */
/*
 * mp_menu_disconnect: The Disconnect step (reached from the disconnect box and the login
 * failures). It remembers and sets the idle-disabled flag (+0x280), refreshes the lobby state
 * and the clan data, then waits, one frame at a time, re-sending the saved connection data
 * (arg1 and arg2 copied to a local buffer) until the connection reports state 5 or 30 seconds
 * (30000 ticks of func_L39_0067EBD0) pass. Screens other than a few lobby ones get their data
 * refreshed through func_L39_00689AC8 each round. At the end it asks for screen 24 (the main
 * page, +0x284 = 0x18), clears the idle counter (+0x27C) and restores the idle-disabled flag.
 */
typedef struct S_00688108_in {
    s32 w[14];
} S_00688108_in;

typedef struct S_00688108_buf {
    S_00688108_in in;
    s32 w38;
    s32 w3C;
} S_00688108_buf;

typedef struct S_00688108_obj {
    u8 pad0[0x110];
    s32 ids[44];
    s32 kinds[44];
    s32 f270;
    u8 pad274[0x27C - 0x274];
    s32 f27C;
} S_00688108_obj;

typedef struct S_00688108_slot {
    u8 pad0[0x64];
    u8 *f64;
    u8 pad68[0x27C - 0x68];
    s32 f27C;
    u8 f280;
    u8 pad281[3];
    s32 f284;
} S_00688108_slot;

__asm__(".extern D_001DC204_sda, 4");
__asm__(".extern D_L39_0024D760, 16");
extern s32 func_L39_006D40B0(s32);
extern s32 func_L01_003A4720(s32);
extern void func_L39_006DCAD0(s32, s32);
extern void func_L39_006D8E30(void *);
extern void func_198578(void);
extern void *func_1375B0(void *, void *, s32);
extern s32 func_L39_0067EB98(void);
extern void func_195410(void);
extern void func_L39_00689AC8(s32, void *);
extern int func_L39_0067EBD0(void);
extern void func_199050(void);
extern void func_198560(void);

void func_L39_00688108(S_00688108_obj *manager, S_00688108_in *conn_in, void *conn_buf) {
    S_00688108_buf saved;
    S_00688108_buf *b = &saved;
    s32 saved_flag;
    S_00688108_slot *state;
    s32 *g;
    u8 *p;
    s32 index;
    s32 v;
    s32 kind;

    state = (S_00688108_slot *)D_001DC204_sda;
    b->in = *conn_in;
    v = state->f280;
    g = D_L39_0024D760;
    state->f280 = 1;
    p = state->f64;
    saved_flag = v;
    v = func_L39_006D40B0(D_L39_0024D760[0x3C / 4]);
    if (p[0x2B9] != 0) {
        func_L01_003A4720(g[0x30 / 4]);
    }
    if (p[0x2B8] != 0) {
        func_L39_006DCAD0(g[0x50 / 4], 0);
    }
    func_L39_006D8E30(D_001E2050_sda);
    func_198578();
    func_1375B0(b, conn_buf, 0x40);
    if (b->in.w[0x30 / 4] != 5) {
        func_L39_0067EB98();
    }
    do {
        func_195410();
        func_1375B0(b, conn_buf, 0x40);
        index = manager->f270;
        kind = manager->kinds[index];
        if (kind != 0x23 && kind != 0x20 && kind != 0xA && kind != 4 && kind != 0x1F && kind != 0xF && kind != 0xC) {
            func_L39_00689AC8(manager->ids[index], conn_buf);
        }
        if (func_L39_0067EBD0() > 30000) {
            break;
        }
    } while (b->in.w[0x30 / 4] != 5);
    D_001DC204_sda->goto_id = 0x18;
    manager->f27C = 0;
    func_199050();
    func_198560();
    ((S_00688108_slot *)D_001DC204_sda)->f280 = saved_flag;
}
/* localdecomp:end func_L39_00688108 */

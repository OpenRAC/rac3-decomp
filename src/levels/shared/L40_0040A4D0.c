#include "common.h"
#include "vu0.h"

/* The Siege Ranger (Galactic Ranger), legs class 0x109F with its torso 0x109E: moby update,
   network create / think / update callbacks and its walking and fighting. A moby's pVar is at
   +0x68. */

/* The front end's vector helpers */
extern f32 func_0038CEA8(void *v);                 /* length of a vector */
extern f32 func_0038CF38(void *a, void *b);        /* distance between two points */
extern f32 func_0038D160(f32 x, f32 y);            /* the angle of (x, y) */
extern f32 func_0038DBA0(f32 a, f32 b);            /* the difference of two angles */

typedef struct {
    u8 pad0[0x18D];
    s8 f18D;
} S_0040A4D0;
typedef struct {
    u8 pad0[0x88];
    s32 f88[1];
} S_0040A4D0t;

typedef struct {
    u8 pad[0x88];
    s32 f88[1];
} Team_0040BCF0;

/* localdecomp:start func_L40_0040A4D0 */
__asm__(".extern D_L40_00247244, 4");
extern s32 D_L40_00247244;
extern S_0040A4D0 *D_00241640;
extern u8 *D_L40_0024845C;
extern u8 *D_L40_0035746C[];
extern s32 D_001A5DF8[];

extern void func_003C2880(void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern u8 *func_003C24B0(s32, s32);
extern void func_003C2F58(u8*m, s32 a1, void*pos);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L39_005F2FF8(void *, s32);
extern void func_L39_0061C1E0(void *, s32);
extern s32 func_L39_0066C280(s32 type, s32 uid, s32 time, s32 kind, u8*msg);
extern u8*func_L39_0066C2B8(void);
extern s32 func_00197498(s32);
extern s32 func_L40_0053D8C8(s32, void *, void *, void *);
extern s32 func_L40_0053F7F0(s32);
extern void func_L40_0040BCF0(u8 *m);
extern void func_L40_0040ABB8(u8*m);
extern u8*func_L40_0040AA08(s32 a0, s32 a1, u8*msg);

/* ranger_legs_update: Moby update of the Ranger legs (class 0x109F).
 * pVar +0x348 is the boot state: 0 new, 1 create message due, 2 running. It registers the class with net_class_register, spawns the torso (0x109E) when it is missing,
 * sends the create message (type 0, with the team in pVar +0x2B8) on the owning console and handles the respawn: in state 0x25 (dead) it counts up (+0x34C)
 * and, after the respawn delay (+0x3D8), restores the health from the base HP (+0x3D0) and sends a new create message. State 0x26 is the shut-down state used when the game is not online.
 * @param m the legs moby.
 */
void func_L40_0040A4D0(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s32 c;
    u8 *t;
    if (*(s32 *)(pvar + 0x2B8) == -1 && moby[0x20] == 0) {
        if (D_00241640->f18D == 0) {
            func_003C2880(moby);
            return;
        }
        func_L39_0061C1E0(moby, -1);
        func_L40_0053D8C8(0x109F, func_L40_0040BCF0, func_L40_0040ABB8, func_L40_0040AA08);
        moby[0x20] = 0x26;
        *(s32 *)(pvar + 0x348) = 2;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
        if (*(u8 **)(pvar + 0x270) != 0) {
            *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) |= 0x41;
            *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) &= 0xEFFF;
            *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = 0;
            func_L39_005F2FF8(*(u8 **)(pvar + 0x270), 1);
        }
        return;
    }
    if (*(s32 *)(pvar + 0x348) == 0) {
        if (D_00241640->f18D == 0) {
            func_003C2880(moby);
            return;
        }
        func_L39_0061C1E0(moby, -1);
        func_L40_0053D8C8(0x109F, func_L40_0040BCF0, func_L40_0040ABB8, func_L40_0040AA08);
        *(s32 *)(pvar + 0x348) = 1;
        moby[0x30] = 0xFF;
        c = *(s32 *)(pvar + 0x2F0);
        if ((u32)c >= 2) {
            c = D_L40_00247244;
        } else {
            c = ((S_0040A4D0t *)D_L40_0035746C[0])->f88[*(s32 *)(pvar + 0x2B8)];
        }
        t = *(u8 **)(pvar + 0x270);
        if (t == 0 || t[0x20] == 0xFE || t[0x20] == 0xFD) {
            u8 *n = func_003C24B0(0x109E, 0);
            *(u8 **)(pvar + 0x270) = n;
            if (n != 0) {
                func_L01_00456160(n, moby);
            }
        }
        *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF8) = *(f32 *)(moby + 0xF8);
        func_003C2F58(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
        moby[0x7E] = ((moby[0x7E] | 0x80) & 0x8F) | (c << 4);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
        if (*(u8 **)(pvar + 0x270) != 0) {
            *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) |= 0x41;
            *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) &= 0xEFFF;
            *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = 0;
            func_L39_005F2FF8(*(u8 **)(pvar + 0x270), 1);
        }
    } else if (func_L40_0053F7F0((moby - D_L40_0024845C) >> 8) != 0) {
        if (*(s32 *)(pvar + 0x348) == 1) {
            u8 *msg;
            u8 *q;

            msg = (u8 *)func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            q = msg + func_L39_0066C280(0, func_00197498(2), D_001A5DF8[0] + 0x1F4, 0x109F, msg);
            *(s32 *)q = (moby - D_L40_0024845C) >> 8;
            q += 4;
            *(s32 *)q = *(s32 *)(pvar + 0x2B8);
            q += 4;
            *(s32 *)msg = q - msg;
            *(s32 *)(pvar + 0x348) = 2;
            func_L40_0053D8C8(0x109F, func_L40_0040BCF0, func_L40_0040ABB8, func_L40_0040AA08);
        }
    } else if (*(s32 *)(pvar + 0x348) == 1) {
        *(s32 *)(pvar + 0x348) = 2;
        func_L40_0053D8C8(0x109F, func_L40_0040BCF0, func_L40_0040ABB8, func_L40_0040AA08);
    }

    if (moby[0x20] == 0x25) {
        *(s32 *)(pvar + 0x2CC) = 0;
        if ((*(s32 *)(pvar + 0x3D8) * 5 + 2) / 6 < ++*(s32 *)(pvar + 0x34C)) {
            s32 idx;
            s32 r = func_003D4D00(moby + 0x10, 1, 0, 0, 2.0f);
            *(s32 *)(pvar + 0x3D8) += 0x1F4;
            if (r == 0) {
                moby[0x20] = 0;
                *(s32 *)(pvar + 0x360) = 0;
                idx = (moby - D_L40_0024845C) >> 8;
                *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x3D0);
                *(s16 *)(pvar + 0x34) = *(f32 *)(pvar + 0x3D0);
                if (func_L40_0053F7F0(idx) != 0) {
                    u8 *msg;
                    u8 *q;

                    msg = (u8 *)func_L39_0066C2B8();
                    if (msg == 0) {
                        return;
                    }
                    q = msg + func_L39_0066C280(0, func_00197498(2), D_001A5DF8[0] + 0x1388, 0x109F, msg);
                    *(s32 *)q = (moby - D_L40_0024845C) >> 8;
                    q += 4;
                    *(s32 *)q = *(s32 *)(pvar + 0x2B8);
                    q += 4;
                    *(s32 *)msg = q - msg;
                }
            }
        }
    }
    if (moby[0x20] == 0x27) {
        u8 *msg;
        u8 *q;

        *(s32 *)(pvar + 0x2CC) = 0;
        *(s32 *)(pvar + 0x34C) += 1;
        moby[0x20] = 0;
        *(s32 *)(pvar + 0x360) = 0;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x3D0);
        *(s16 *)(pvar + 0x34) = *(f32 *)(pvar + 0x3D0);
        msg = (u8 *)func_L39_0066C2B8();
        if (msg == 0) {
            return;
        }
        q = msg + func_L39_0066C280(0, func_00197498(2), D_001A5DF8[0] + 0x1388, 0x109F, msg);
        *(s32 *)q = (moby - D_L40_0024845C) >> 8;
        q += 4;
        *(s32 *)q = *(s32 *)(pvar + 0x2B8);
        q += 4;
        *(s32 *)msg = q - msg;
    }
}
/* localdecomp:end func_L40_0040A4D0 */

/* localdecomp:start func_L40_0040AA08 */
/* The frame counter where code reads it through $gp (func_L40_0040D678's near miss says why) */
__asm__(".extern D_L40_0024112C_b, 4");
extern s32 D_L40_0024112C_b;
extern s32 func_L40_0053F2D8(u8 *msg);
extern u8 *func_L40_0053F570(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void func_L39_005F3488(s32 a0, s32 a1, u8 *m, s32 cls);
extern f32 func_003C3D30(void *pos, s32 a1, s32 a2, f32 f);
extern s32 func_L40_0053DAE8(s32 a0, s32 team);
extern void func_003C2F58(u8 *m, s32 a1, void *pos);
extern void func_003C7C38(u8 *m);
extern void func_L40_003D3D80(u8 *m, s32 cls);
extern void func_L40_00413158(u8 *m, s32 cls);

/* The Ranger class's network create callback: take (or spawn) the moby the message names, fill
   its pVar's pointer table, health and team, and add it to the target registry. */
/* ranger_net_create: Create callback of the Ranger class: takes or spawns the moby the message names (moby_guber_attach), sets its pointer table (+0x00, +0x0C, +0x10, +0x1C),
 * health, team (+0x2B8 from the message, +0x2F0 the registry code, 6 for team 2 and up) and adds it to the target registry.
 * @param a0 the new guber's UID.
 * @param a1 not used.
 * @param msg the create message (+0x18 the moby index, +0x1C the team).
 * @return the Ranger legs moby, or 0.
 */
u8 *func_L40_0040AA08(s32 uid, s32 a1, u8 *msg) {
    s32 index = *(s32 *)(msg + 0x18);
    u8 *moby;
    u8 *pvar;
    s32 team;
    s32 *h = (s32 *)(msg + 8);

    moby = func_L40_0053F570(0x109F, h[1], *(s32 *)(msg + 4), func_L40_0053F2D8(msg), index);
    if (moby != 0) {
        if (D_L40_0024112C_b >= 61) {
            func_L39_005F3488(1, 0, moby, 0x109F);
        }
        *(u8 *)(moby + 0x30) = 0x7F;
        *(u16 *)(moby + 0x34) |= 0x20;
        *(u16 *)(moby + 0x32) = 0x7F;
        *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        pvar = *(u8 **)(moby + 0x68);
        *(u8 **)(pvar + 0x1C) = pvar + 0x70;
        *(u8 **)(pvar + 0xC) = pvar + 0x220;
        *(u8 **)(pvar + 0x0) = pvar + 0x30;
        *(u8 **)(pvar + 0x10) = pvar + 0x160;
        *(s32 *)(pvar + 0x370) = -1;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvar + 0x360) = 0;
        *(s32 *)(pvar + 0x34C) = 0;
        *(f32 *)(pvar + 0x30) = *(f32 *)(pvar + 0x3D0);
        *(s16 *)(pvar + 0x34) = *(f32 *)(pvar + 0x3D0);
        *(s32 *)(pvar + 0x2CC) = 0;
        team = *(s32 *)(msg + 0x1C);
        *(s32 *)(pvar + 0x2B8) = team;
        *(u8 *)(pvar + 0x3E) = 1;
        *(s32 *)(pvar + 0x36C) = 0;
        *(s32 *)(pvar + 0x290) = 0;
        if (team != -1) {
            *(s32 *)(pvar + 0x2F0) = team;
            if (team >= 2) {
                *(s32 *)(pvar + 0x2F0) = 6;
            }
        }
        if (*(s32 *)(pvar + 0x2F0) != -1) {
            func_L40_0053DAE8(uid, *(s32 *)(pvar + 0x2F0));
        }
        if (*(u8 **)(pvar + 0x270) != 0) {
            func_003C2F58(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
        }
        func_003C7C38(moby);
        if (*(u8 **)(pvar + 0x270) != 0) {
            func_003C7C38(*(u8 **)(pvar + 0x270));
        }
        func_L40_003D3D80(moby, 0x109F);
        func_L40_00413158(moby, 0x109F);
    }
    return moby;
}
/* localdecomp:end func_L40_0040AA08 */

/* localdecomp:start func_L40_0040ABB8 */
/* The game mode where state 1 reads it, through $gp (the other read, through lui, is the
   plain name; func_L40_0040D678's near miss says why there are two). */
__asm__(".extern D_L40_002412DC_b, 4");
extern s32 D_L40_002412DC_b;
extern s32 D_L40_002412DC[] __attribute__((section(".sdata")));
extern s32 *D_L40_0028FD80[]; /* the map's paths: a count, then 16-byte points from +0x10 */
extern s32 D_001A5DF8[];
extern s32 func_L40_0053E1A8(u8 *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern u8 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_L40_0053E760(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
extern s32 func_L39_005B4398(s32 n);
extern s32 func_L39_005B43C8(s32 lo, s32 hi);

/* The Ranger class's network think callback: find a target (state 1) or keep it (state 2), and
   step along the path, telling the other consoles. */
/* ranger_net_think: Think callback of the Ranger class. State 1 looks for a target (target_find) and, when none is near, walks along its path by sending path messages (argument 3);
 * state 2 keeps the target (a message with argument 0 when it changes) and steps to the path point nearest to the target (argument 2).
 * Messages go out 500 frames ahead (random delay of 0 to 300 more for argument 2).
 * @param m the legs moby.
 */
void func_L40_0040ABB8(u8 *moby) {
    u8 *pvar;
    s32 uid;
    vu0_v4 pos;

    if (moby == 0) {
        return;
    }
    pvar = *(u8 **)(moby + 0x68);
    uid = **(s32 **)(moby + 0x90);
    if (*(s32 *)(pvar + 0x360) == 0) {
        *(s32 *)(pvar + 0x360) = 1;
    }
    switch (*(s32 *)(pvar + 0x360)) {
    case 1:
    {
        s32 t;
        s32 n;
        s32 i;
        s32 old;
        s32 *path;
        u8 *msg;
        u8 *p;
        f32 r;

        if (*(s32 *)(pvar + 0x2F0) == -1) {
            return;
        }
        r = -1.0f;
        if (D_L40_002412DC_b == 0x2D || D_L40_002412DC_b == 0x37) {
            r = 10.0f;
        }
        t = func_L40_0053E1A8(moby, *(s32 *)(pvar + 0x2F0), 0, *(f32 *)(pvar + 0x2C0), -1.0f, r, *(void **)(pvar + 0x2A0));
        if (t != -1) {
            u8 *msg1;
            u8 *p1;

            msg1 = func_L39_0066C2B8();
            if (msg1 == 0) {
                return;
            }
            p1 = msg1 + func_L39_0066C280(1, uid, D_001A5DF8[0] + 500, 0, msg1);
            *(s32 *)p1 = t;
            p1 += 4;
            *(s32 *)msg1 = p1 - msg1;
            *(s32 *)(pvar + 0x2B4) = t;
            *(s32 *)(pvar + 0x360) = 2;
            return;
        }
        if (*(s32 *)(pvar + 0x2C8) == -1) {
            return;
        }
        path = D_L40_0028FD80[*(s32 *)(pvar + 0x2C8)];
        if (*(s32 *)(pvar + 0x370) != -1 && !(func_0038CF38(moby + 0x10, (u8 *)path + 0x10 + *(s32 *)(pvar + 0x370) * 16) < 1.0f)) {
            return;
        }
        if (func_L39_005B4398(0x63)) {
            return;
        }
        if (*(s32 *)(pvar + 0x3DC) == 0) {
            *(s32 *)(pvar + 0x3DC) = 1;
        }
        n = path[0];
        i = *(s32 *)(pvar + 0x370) + *(s32 *)(pvar + 0x3DC);
        if (n - 1 < i) {
            *(s32 *)(pvar + 0x3DC) = -1;
            i = n - 2;
        }
        if (i < 0) {
            i = 0;
            *(s32 *)(pvar + 0x3DC) = 1;
        }
        old = *(s32 *)(pvar + 0x370);
        if (i == old) {
            return;
        }
        *(s32 *)(pvar + 0x370) = i;
        *(s32 *)(pvar + 0x36C) = i;
        msg = func_L39_0066C2B8();
        if (msg == 0) {
            return;
        }
        p = msg + func_L39_0066C280(1, uid, D_001A5DF8[0] + 500, 3, msg);
        *(s32 *)p = i;
        p += 4;
        *(s32 *)p = old;
        p += 4;
        *(s32 *)msg = p - msg;
        return;
    }
    case 2:
    {
        s32 t;
        s32 i;
        s32 old;
        s32 idx;
        s32 *path;
        u8 *msg;
        u8 *p;
        f32 r;
        f32 best;
        f32 d;
        s32 delay;

        path = 0;
        if (*(s32 *)(pvar + 0x2C8) != -1) {
            path = D_L40_0028FD80[*(s32 *)(pvar + 0x2C8)];
        }
        r = -1.0f;
        if (D_L40_002412DC[0] == 0x2D || D_L40_002412DC[0] == 0x37) {
            r = 10.0f;
        }
        t = func_L40_0053E1A8(moby, *(s32 *)(pvar + 0x2F0), 0, *(f32 *)(pvar + 0x2C0) + 7.0f, -1.0f, r, *(void **)(pvar + 0x2A0));
        if (*(s32 *)(pvar + 0x2B4) != t) {
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            p = msg + func_L39_0066C280(1, uid, D_001A5DF8[0] + 500, 0, msg);
            *(s32 *)p = t;
            p += 4;
            *(s32 *)msg = p - msg;
            *(s32 *)(pvar + 0x360) = 2;
            *(s32 *)(pvar + 0x2B4) = t;
        }
        if (t == -1) {
            *(s32 *)(pvar + 0x360) = 1;
            return;
        }
        idx = *(s32 *)(pvar + 0x36C);
        if (*(s32 *)(pvar + 0x2C8) != -1 && path != 0 && func_0038CF38(moby + 0x10, (u8 *)path + 0x10 + idx * 16) < 0.5f && !func_L39_005B4398(0x63)) {
            best = 99999.0f;
            if (!func_L40_0053E760(*(s32 *)(pvar + 0x2B4), &pos, -1, 1)) {
                return;
            }
            for (i = 0; i < path[0]; i++) {
                d = func_0038CF38(&pos, (u8 *)path + 0x10 + i * 16);
                if (d < best) {
                    best = d;
                    idx = i;
                }
            }
        }
        if (*(s32 *)(pvar + 0x2C8) == -1) {
            return;
        }
        old = *(s32 *)(pvar + 0x36C);
        if (idx == old) {
            return;
        }
        if (idx < old) {
            idx = old - 1;
        } else {
            idx = old + 1;
        }
        *(s32 *)(pvar + 0x36C) = idx;
        *(s32 *)(pvar + 0x370) = idx;
        msg = func_L39_0066C2B8();
        if (msg == 0) {
            return;
        }
        delay = func_L39_005B43C8(0, 300) + 500;
        p = msg + func_L39_0066C280(1, uid, D_001A5DF8[0] + delay, 2, msg);
        *(s32 *)p = idx;
        p += 4;
        *(s32 *)msg = p - msg;
        return;
    }
    }
}
/* localdecomp:end func_L40_0040ABB8 */

LINKER_REMNANT("asm/levels", func_L40_0040B050);

/* localdecomp:start func_L40_0040B058 */
__asm__(".extern D_L40_00247250, 4");
extern f32 D_L40_00247250;
extern s32 D_001A5DF8[];
extern void func_0038CE20(void *d, void *s, f32 k);
extern void func_L40_0040CEF8(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 func_L40_0040D310(u8 *m, void *target, s32 mode, f32 yaw);

/* ranger_hop_velocity: Sets the Ranger's velocity (pVar +0x110) to the flat vector to its destination (+0x300) divided by the frames left (from +0x2C4), plays the walk animation and steps towards it.
 * @param m the legs moby.
 */
void func_L40_0040B058(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 d;
    s32 n;
    f32 len;

    vec_sub_ba(&d, pvar + 0x300, moby + 0x10);
    n = (s32)((*(s32 *)(pvar + 0x2C4) + (s32)D_L40_00247250 - D_001A5DF8[0]) * 0.06f);
    if (n < 0) {
        n = 0;
    }
    func_0038CE20(pvar + 0x110, &d, 1.0f / (n + 1));
    len = func_0038CEA8(pvar + 0x110);
    if (len > 0.0f) {
        func_L40_0040CEF8(moby, 10, 0, 0x11);
        *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF8) = *(f32 *)(moby + 0xF8);
    }
    if (len == 0.0f) {
        *(s32 *)(pvar + 0x25C) -= 1;
    } else {
        func_L40_0040D310(moby, pvar + 0x300, 0, func_0038D160(*(f32 *)(pvar + 0x300) - *(f32 *)(moby + 0x10), *(f32 *)(pvar + 0x304) - *(f32 *)(moby + 0x14)));
        *(s32 *)(pvar + 0x25C) -= 1;
    }
}
/* localdecomp:end func_L40_0040B058 */

/* localdecomp:start func_L40_0040B1D0 */
#include "vu0.h"

extern s32 *D_L40_0028FD80[];
extern s32 D_L40_002412DC[] __attribute__((section(".sdata")));
extern s32 D_001A5DF8[];
extern u8 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32 type, s32 uid, s32 time, s32 kind, u8 *msg);
extern s32 func_L40_0053E760(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
__asm__(".extern D_L40_0024724C, 4");
__asm__(".extern D_L40_00247250, 4");
__asm__(".extern D_L40_00247254, 4");
__asm__(".extern D_L40_00247258, 4");
extern f32 D_L40_0024724C;
extern f32 D_L40_00247250;
extern f32 D_L40_00247254;
extern f32 D_L40_00247258;
typedef struct {
    f32 x, y, z, w;
} V4u_40B1D0; /* 4-aligned: copied with ldl/ldr */

extern s32 D_L40_0024112C[] __attribute__((section(".sdata")));
typedef struct { u8 pad[0x2C4]; s32 f2C4; } V_0040B1D0; /* the guber's pVar (a struct store: the f32 global load may pass it) */
typedef struct { u8 pad0[8]; s32 client; u8 padC[0x128 - 0xC]; s32 time; } G_0040B1D0; /* the net state: this console's client, the network time */
extern G_0040B1D0 D_001A5CD0;
extern u8 *D_L40_0024846C; /* the local hero's moby; no early .extern: ps2as expands lw into lui/lw on one register */
extern u8 *D_L40_0025B998[];
extern void func_L40_0040CD80(u8 *m);
extern void func_L40_0040CEF8(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void func_L40_0053F6E0();
extern void func_L39_0066C470(s32 uid);
extern void func_L01_0045BD78(u8 *m, f32 a, f32 b, f32 c, f32 d);
extern void func_L01_004450F0(u8 *m, s32 state, s32 a2);
extern f32 func_003C3D30(void *pos, s32 a1, s32 a2, f32 f);
extern u8 *func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *func_L39_0061BFB0(u32);
extern s32 func_L40_0053F018(u8 *m);
extern void func_L40_0053F038(u8 *m, s32 a1);
extern void func_L40_0053F068(u8 *m, s32 a1, s32 a2);
extern u8 *func_L39_0066C3C8(u8 *msg, void *list);
extern f32 func_L01_0040E548(void *a, void *b);
extern void func_0038CF68(void *d, void *s, f32 k);
extern s32 func_003D3CB0(void *a, void *b, s32 a2, u8 *m, s32 a4);

/* whether a message type belongs to an ownership hand-over (4 asks the owner, 5 names the new one) */
static __inline__ u8 handover_0040B1D0(s32 type) {
    return type == 4 || type == 5;
}

/* The guber's messages from the network: path, target and state (1), killed (2), and the
   ownership hand-over (4, 5); then the return of a Ranger that left the map (state 5), and in
   states 2 and 3 whether its target is in sight. */
/* ranger_net_messages: Handles the network messages of a Ranger and its sight check.
 * Type 1 updates by argument: 0 target (+0x368, -1 none), 1 a hop (position +0x300, direction +0x390, velocity +0x380, frame +0x2C4), 2 path point (+0x290, +0x340), 3 walk to a path point.
 * Type 2 destroys the Ranger with an explosion. Types 4 and 5 are the ownership claim and hand-over (handover_0040B1D0). In states 2 and 3 it then checks that the target is in view (line test),
 * sets +0x234 and clears the targeted player's +0x1A11.
 * @param uid the Ranger's guber UID.
 * @param m the legs moby.
 */
void func_L40_0040B1D0(s32 uid, u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *g = *(u8 **)(moby + 0x90);
    u8 *msg;
    s32 *h;
    s32 type;
    vu0_v4 a;
    vu0_v4 tg;
    vu0_v4 vel;
    vu0_v4 d;

    if (*(u8 *)(pvar + 0x3E) == 2) {
        func_L40_0040CD80(moby);
        func_L39_0066C470(uid);
        func_L40_0053F6E0(moby);
        return;
    }
    msg = *(u8 **)(g + 0x38);
    while (msg != 0) {
        h = (s32 *)(msg + 8);
        if (D_001A5CD0.time < h[2]) {
            msg = *(u8 **)(msg + 0x84);
            continue;
        }
        type = *(s32 *)(msg + 8);
        switch (type) {
        case 1:
            switch (h[3]) {
            case 3:
                *(s32 *)(pvar + 0x340) = *(s32 *)(msg + 0x18);
                *(s32 *)(pvar + 0x290) = *(s32 *)(msg + 0x18);
                func_L40_0040CEF8(moby, 9, 0, 0x11);
                func_L01_0045BD78(moby, D_L40_00247258 * 0.000400000019f, D_L40_00247254 * 0.0200000014f, 0.0100530973f, 0.50265485f);
                if (*(s32 *)(moby + 0x28) == 0 && moby != D_L40_0024846C && *(s32 *)(msg + 0x1C) != -1 && *(s32 *)(pvar + 0x2C8) != -1) {
                    f32 z = *(f32 *)(moby + 0x18);
                    f32 dz = 1.0f;

                    *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)((u8 *)D_L40_0028FD80[*(s32 *)(pvar + 0x2C8)] + 0x10 + *(s32 *)(msg + 0x1C) * 16);
                    if (D_L40_002412DC[0] == 0x2C || D_L40_002412DC[0] == 0x36 || D_L40_002412DC[0] == 0x28 || D_L40_002412DC[0] == 0x32) {
                        dz = 8.0f;
                    }
                    *(f32 *)(moby + 0x18) = z + dz;
                    *(f32 *)(moby + 0x18) = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
                }
                break;
            case 0:
                func_L01_0045BD78(moby, 0.00360000017f, 0.120000005f, 0.0139626348f, 0.69813174f);
                *(s32 *)(pvar + 0x368) = *(s32 *)(msg + 0x18);
                func_L01_004450F0(moby, 2, -1);
                if (*(s32 *)(pvar + 0x368) == -1) {
                    func_L01_0045BD78(moby, D_L40_00247258 * 0.000400000019f, D_L40_00247254 * 0.0200000014f, 0.0139626348f, 0.69813174f);
                    func_L01_004450F0(moby, 1, -1);
                }
                break;
            case 1: {
                s32 t;

                *(V4u_40B1D0 *)&a = *(V4u_40B1D0 *)(msg + 0x18);
                vec_sub_ab(&d, pvar + 0x300, &a);
                vel = d;
                tg = d;
                *(vu0_v4 *)(pvar + 0x300) = a;
                *(V4u_40B1D0 *)(pvar + 0x390) = *(V4u_40B1D0 *)(msg + 0x28);
                *(V4u_40B1D0 *)(pvar + 0x380) = *(V4u_40B1D0 *)(msg + 0x38);
                t = *(s32 *)(msg + 0x48);
                ((V_0040B1D0 *)pvar)->f2C4 = t;
                if (!(D_L40_0024724C < (f32)(D_001A5CD0.time - t))) {
                    *(u8 *)(moby + 0x20) = 5;
                }
                break;
            }
            case 2:
                *(s32 *)(pvar + 0x290) = *(s32 *)(msg + 0x18);
                *(s32 *)(pvar + 0x340) = *(s32 *)(msg + 0x18);
                break;
            }
            msg = func_L39_0066C3C8(msg, g + 0x38);
            continue;
        case 2: {
            u8 *fx;
            u8 *q;

            func_L40_0040CD80(moby);
            func_L40_0053F6E0(moby);
            fx = func_L01_003303B8(moby + 0x10, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                   0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (fx != 0) {
                *(u8 **)(fx + 0xB8) = moby;
            }
            if ((u32)*(s32 *)(pvar + 0x2AC) >> 28 == D_001A5CD0.client) {
                q = func_L39_0061BFB0(*(s32 *)(pvar + 0x2AC));
                if (q != 0) {
                    *(u8 *)(q + 0x1A11) = 0;
                }
            }
            return;
        }
        case 4:
            if (func_L40_0053F018(moby) && *(u8 *)(pvar + 0x2D0) == 0) {
                u8 *out;
                u8 *p;

                *(u8 *)(pvar + 0x2D0) = handover_0040B1D0(type);
                *(s32 *)(pvar + 0x378) = *(s32 *)(msg + 0x18);
                out = func_L39_0066C2B8();
                if (out == 0) {
                    return;
                }
                p = out + func_L39_0066C280(5, uid, D_001A5CD0.time + 500, h[3], out);
                *(s32 *)p = *(s32 *)(pvar + 0x378);
                p += 4;
                *(s32 *)out = p - out;
            }
            msg = func_L39_0066C3C8(msg, g + 0x38);
            continue;
        case 5:
            *(u8 *)(pvar + 0x2D0) = handover_0040B1D0(type);
            if (h[3] != D_001A5CD0.client) {
                func_L40_0053F068(moby, h[3], h[2]);
            } else {
                func_L40_0053F038(moby, h[2]);
            }
            msg = func_L39_0066C3C8(msg, g + 0x38);
            continue;
        }
        msg = func_L39_0066C3C8(msg, g + 0x38);
    }
    if (*(u8 *)(moby + 0x20) == 5 && (f32)(D_001A5DF8[0] - *(s32 *)(pvar + 0x2C4)) > D_L40_00247250) {
        func_L01_004450F0(moby, 6, -1);
        *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)(pvar + 0x300);
        *(vu0_v4 *)(moby + 0xF0) = *(vu0_v4 *)(pvar + 0x390);
        *(vu0_v4 *)(pvar + 0x110) = *(vu0_v4 *)(pvar + 0x380);
        *(s32 *)(pvar + 0x12C) = D_L40_0024112C[0] - 1;
    }
    if ((u32)(*(u8 *)(moby + 0x20) - 2) < 2) {
        u8 *q;
        s32 ok;

        if (*(s32 *)(pvar + 0x368) == 0) {
            return;
        }
        if ((u32)*(s32 *)(pvar + 0x2AC) >> 28 == D_001A5CD0.client) {
            u8 *hero = func_L39_0061BFB0(*(s32 *)(pvar + 0x2AC));

            if (hero != 0) {
                *(u8 *)(hero + 0x1A11) = 0;
            }
        }
        if (*(s32 *)(pvar + 0x368) == -1) {
            func_L01_004450F0(moby, 1, -1);
        }
        *(s16 *)(pvar + 0x234) = 0;
        *(s32 *)(pvar + 0x230) = func_L40_0053E760(*(s32 *)(pvar + 0x368), (vu0_v4 *)(pvar + 0x220), -1, 1);
        if (*(s32 *)(pvar + 0x230) == 0) {
            return;
        }
        ok = 1;
        a = *(vu0_v4 *)(moby + 0x10);
        a.z += 1.0f;
        tg = *(vu0_v4 *)(pvar + 0x220);
        tg.z += 0.699999988f;
        q = func_L39_0061BFB0(*(s32 *)(pvar + 0x368));
        if (q != 0 && *(s16 *)(q + 0x2D8) != 0) {
            vel = *(vu0_v4 *)(*(u8 **)(q + 0x2524) + 0xE0);
            func_0038CF68(&vel, &vel, 0.699999988f);
            tg.z -= 0.699999988f;
            vec_add_ab(&tg, &tg, &vel);
        }
        if (func_L01_0040E548(&a, &tg) < *(f32 *)(pvar + 0x2C0) * 4.0f * *(f32 *)(pvar + 0x2C0)) {
            *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = 0;
            if (func_003D3CB0(&a, &tg, 0x10, moby, 0) != 0) {
                if (D_L40_0025B998[0] == 0 || D_L40_0025B998[0] != *(u8 **)(pvar + 0x230)) {
                    ok = 0;
                }
            }
            *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvar + 0x270) + 0x24) + 0x10);
        } else {
            ok = 0;
        }
        if (ok == 1) {
            *(s16 *)(pvar + 0x234) = ok;
        }
    }
}
/* localdecomp:end func_L40_0040B1D0 */

/* localdecomp:start func_L40_0040B9C0 */
__asm__(".extern D_L40_00247268, 4");
__asm__(".extern D_L40_0024726C, 4");
__asm__(".extern D_L40_00247270, 4");
extern f32 D_L40_00247268; /* 2.2: a player this close stops the Ranger */
extern f32 D_L40_0024726C; /* 5.0: and one this close, */
extern f32 D_L40_00247270; /* 40.0: within this many degrees of its facing */
extern s32 D_L40_0024112C[] __attribute__((section(".sdata")));
extern u8 *D_L40_00249330[8] __attribute__((section(".sdata")));

/* 1 (and pVar+0x37C set) when a player stands in the Ranger's way. Checked on the frame that
   is this moby's turn (moby index mod 8); otherwise the last result stands. */
/* ranger_player_in_way: Tells whether a player stands in the Ranger's way: within 2.2, or within 5.0 and 40 degrees of its facing. Only tested on the moby's own turn (index modulo 8).
 * @param m the legs moby.
 * @return 1 and pVar +0x37C = 1 when a player is in the way, else 0.
 */
s32 func_L40_0040B9C0(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s32 i;
    f32 d;
    u8 *pm;

    if ((D_L40_0024112C[0] & 7) != (((s32)moby >> 8) & 7)) {
        return *(s32 *)(pvar + 0x37C);
    }
    for (i = 0; i < 8; i++) {
        if (D_L40_00249330[i] == 0) {
            continue;
        }
        d = func_0038CF38(*(u8 **)(D_L40_00249330[i] + 0x2524) + 0x10, moby + 0x10);
        if (d > D_L40_0024726C) {
            continue;
        }
        if (d <= D_L40_00247268) {
            *(s32 *)(pvar + 0x37C) = 1;
            return 1;
        }
        pm = *(u8 **)(D_L40_00249330[i] + 0x2524);
        if (func_0038DBA0(func_0038D160(*(f32 *)(pm + 0x10) - *(f32 *)(moby + 0x10), *(f32 *)(pm + 0x14) - *(f32 *)(moby + 0x14)), *(f32 *)(moby + 0xF8)) <= D_L40_00247270 * 0.017453292f) {
            *(s32 *)(pvar + 0x37C) = 1;
            return 1;
        }
    }
    *(s32 *)(pvar + 0x37C) = 0;
    return 0;
}
/* localdecomp:end func_L40_0040B9C0 */

/* localdecomp:start func_L40_0040BAF0 */
extern s32 func_L40_0040D678(u8 *m, void *target, f32 yaw);
extern void func_L01_00448890(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);

/* ranger_walk_towards: Walks the Ranger towards a target point: turns towards the yaw, takes one walk step (ranger_walk_step) with the stop-short flag set and turns the body spring.
 * @param m the legs moby.
 * @param target the point to walk to.
 * @param yaw the heading to it.
 */
void func_L40_0040BAF0(u8 *moby, void *target, f32 yaw) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *pos = moby + 0x10;
    u8 *mv = pvar + 0x70;
    vu0_v4 old = *(vu0_v4 *)pos;
    s32 flags;
    f32 dist;

    if (func_0038DBA0(*(f32 *)(pvar + 0x278), yaw) > 0.0872664601f) {
        *(f32 *)(pvar + 0x258) = yaw;
        *(s32 *)(pvar + 0x28C) += 1;
    }
    flags = *(s32 *)(pvar + 0xA8);
    *(s32 *)(pvar + 0xA8) = flags | 0x10;
    func_L40_0040D678(moby, target, yaw);
    *(s32 *)(pvar + 0x374) = 0;
    dist = func_0038CF38(pos, target);
    if (dist > *(f32 *)(pvar + 0xA4) + *(f32 *)(pvar + 0xA4)) {
        func_L01_00448890(moby + 0xF8, yaw, *(f32 *)(mv + 0x14), *(f32 *)(mv + 0x18), *(f32 *)(mv + 0x1C), pvar + 0x124, 0);
    }
    *(s32 *)(pvar + 0xA8) = flags;
}
/* localdecomp:end func_L40_0040BAF0 */

/* localdecomp:start func_L40_0040BC00 */
extern f32 func_L01_004482A0(void *a0, void *a1, f32 t, f32 a, f32 b, f32 c);

/* ranger_walk_animation_speed: Sets the walk animation blend of the Ranger from its speed (pVar +0x110 length over 0.12, clamped to 0.7 to 1.1) and, when the blend reaches 0, takes a step to the position at pVar +0x310.
 * @param m the legs moby.
 */
void func_L40_0040BC00(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    f32 t;

    t = func_0038CEA8(pvar + 0x110) / 0.120000005f;
    if (t > 1.1f) {
        t = 1.1f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    if (t < 0.7f) {
        t = 0.7f;
    }
    func_L01_004482A0(moby + 0x48, pvar + 0x254, t, 0.1f, 0.1f, 0.0f);
    if (*(f32 *)(moby + 0x48) == 0.0f) {
        func_0038CF38(moby + 0x10, pvar + 0x310);
    }
}
/* localdecomp:end func_L40_0040BC00 */

/* localdecomp:start func_L40_0040BCF0 */
__asm__(".extern D_L40_00247244, 4");
__asm__(".extern D_L40_00247248, 4");
__asm__(".extern D_L40_0024725C, 4");
__asm__(".extern D_L40_00247260, 4");
__asm__(".extern D_L40_00247264, 4");
__asm__(".extern D_L40_00247274, 4");
__asm__(".extern D_L40_00247278, 4");
__asm__(".extern D_L40_0024727C, 4");
__asm__(".extern D_L40_00247280, 4");
__asm__(".extern D_L40_00247284, 4");
__asm__(".extern D_L40_00247288, 4");
__asm__(".extern D_L40_0024728C, 4");
__asm__(".extern D_L40_00247290, 4");
__asm__(".extern D_L40_0024846C, 4");
extern s32 D_L40_00247244;
extern s32 D_L40_00247248;
extern f32 D_L40_0024725C;
extern f32 D_L40_00247260;
extern s32 D_L40_00247264;
extern s32 D_L40_00247274;
extern s32 D_L40_00247278;
extern s32 D_L40_0024727C;
extern s32 D_L40_00247280;
extern s32 D_L40_00247284;
extern s32 D_L40_00247288;
extern f32 D_L40_0024728C;
extern f32 D_L40_00247290;
extern u8 *D_L40_0024846C;

extern u8 D_L40_00242960[] __attribute__((section(".sdata")));

extern u32 D_001A5CD8[];
extern void func_L40_0053F6E0();
extern s32 func_L40_0053F018(u8 *m);
extern void func_003C2880(void *);
extern s32 func_L40_0040C6F0(u8 *m, s32 a1);
extern s32 func_L01_004561B8(u8 *m);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_L01_0045A748(u8 *, void *);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_L01_0044E1B8(u8 *, f32);
extern u8 *func_00382348(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_00565750(u8 *, void *, void *, s32, s32, f32, f32, f32);
extern void func_L40_0040CF68(void *);
extern void func_L40_0040CD80(u8 *m);
extern u8 *func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *func_L39_0061BFB0(u32);
extern void func_L39_0066C470(s32);
extern void func_L40_0040B058(u8 *m);
extern s32 func_L40_0040B9C0(u8 *m);
extern void func_L40_0040BAF0(u8 *m, void *target, f32 yaw);
extern void func_L40_0040BC00(u8 *m);

/* ranger_net_update: Guber update of the Ranger legs: after ranger_update_prelude it runs the state machine on the moby state. States 1 to 3 walk the path and fight the target
 * (aim, fire a projectile at the animation frame, melee range), state 4 dies, 5 is the return after leaving the map, 0x25 and 0x26 are dead.
 * @param m the legs moby.
 */
void func_L40_0040BCF0(u8 *moby) {
    s32 *ctx;
    u8 *pvar;
    s32 uid;
    s32 st;
    s32 c;
    s32 sh;
    s16 s;
    u8 b;
    vu0_v4 B;
    vu0_v4 A;
    vu0_v4 D;
    vu0_v4 C;

    if (moby == 0) {
        return;
    }
    ctx = *(s32 **)(moby + 0x90);
    pvar = *(u8 **)(moby + 0x68);
    uid = ctx[0];
    if ((u32)(*(u8 *)(moby + 0x20) - 0x25) < 2) {
        func_L40_0053F6E0();
        if (*(u8 **)(pvar + 0x270) != 0 && *(s16 *)(*(u8 **)(pvar + 0x270) + 0xAA) == 0x109E) {
            func_003C2880(*(u8 **)(pvar + 0x270));
        }
        *(s32 *)(pvar + 0x270) = 0;
        return;
    }
    if (func_L40_0040C6F0(moby, uid) != 0) {
        return;
    }
    st = *(u8 *)(moby + 0x20);
    if ((u8)st == 0xFD || (u8)st == 0xFE) {
        return;
    }
    if ((u8)st == 0x25) {
        return;
    }
    if ((u8)st == 0x26) {
        return;
    }
    if (*(s32 *)(pvar + 0x2B8) != -1) {
        s32 tv = ((Team_0040BCF0 *)D_L40_0035746C[0])->f88[*(s32 *)(pvar + 0x2B8)];
        *(s32 *)(pvar + 0x2F0) = tv;
        ctx[6] = tv;
    }
    c = *(s32 *)(pvar + 0x2F0);
    if ((u32)c >= 2) {
        c = D_L40_00247244;
    }
    *(u8 *)(moby + 0x7E) = (((*(u8 *)(moby + 0x7E)) | 0x80) & 0x8F) | (c << 4);
    if (*(u8 **)(pvar + 0x270) != 0) {
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0x7E) |= 0x80;
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0x7E) &= 0x8F;
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0x7E) |= c << 4;
    }
    if (*(s32 *)(moby + 0x28) == 0 && moby != D_L40_0024846C) {
        return;
    }
    if (func_L40_0053F018(moby) != 0) {
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s16 *)(*(u8 **)(pvar + 0x270) + 0x32) = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
    } else {
        *(u8 *)(moby + 0x30) = 0x46;
        *(s16 *)(*(u8 **)(pvar + 0x270) + 0x32) = 0x3C;
        *(s16 *)(moby + 0x32) = 0x3C;
    }
    if (*(u8 **)(pvar + 0x270) != 0) {
        *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = 0;
    }
    switch (*(u8 *)(moby + 0x20)) {
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            func_003C3A10(*(u8 **)(pvar + 0x270), 4, 0, 8);
        }
        if (*(s16 *)(pvar + 0x234) == 1) {
            if (*(s32 *)(pvar + 0x2C8) == -1) {
                u8 *p = pvar + 0x220;
                if (func_L01_0040E570(pvar + 0x240, p) < D_L40_00247260 && func_L40_0040B9C0(moby) == 0) {
                    func_L01_0045A748(moby, p);
                    func_L40_0040BC00(moby);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
            }
            {
                u8 *t = *(u8 **)(pvar + 0x270) + 0xF8;
                func_L01_00448728(t, func_0038D160(*(f32 *)(pvar + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvar + 0x224) - *(f32 *)(moby + 0x14)),
                                  pvar + 0x284, 0.0100530973f, 0.00083775812f, 0.50265485f, 0);
            }
            if (func_L01_0044E1B8(*(u8 **)(pvar + 0x270), D_L40_0024725C) != 0) {
                func_003C2F58(*(u8 **)(pvar + 0x270), D_L40_00247248, &A);
                B = *(vu0_v4 *)(pvar + 0x220);
                if (*(s32 *)(pvar + 0x230) != 0) {
                    u8 *r = func_00382348(*(void **)(pvar + 0x230));
                    if (r != 0) {
                        func_0038CF68(&C, D_L40_00242960, *(f32 *)(r + 0x10));
                        vec_add_ab(&B, &B, &C);
                    }
                }
                vec_sub_ab(&D, &B, &A);
                func_0038CF68(&D, &D, 0.8000001f);
                {
                    s32 a7 = D_L40_00247274;
                    s32 a8 = D_L40_00247280;
                    if (*(s32 *)(pvar + 0x2F0) == 0) {
                        a7 = D_L40_00247278;
                        a8 = D_L40_00247284;
                    } else if (*(s32 *)(pvar + 0x2F0) == 1) {
                        a7 = D_L40_0024727C;
                        a8 = D_L40_00247288;
                    }
                    func_L39_00565750(moby, &A, &D, a7, a8, *(f32 *)(pvar + 0x3D4), D_L40_0024728C, D_L40_00247290);
                }
            }
            if (*(s32 *)(pvar + 0x2C8) != -1) {
                u8 *path = (u8 *)D_L40_0028FD80[*(s32 *)(pvar + 0x2C8)];
                if (func_0038CF38(moby + 0x10, path + (*(s32 *)(pvar + 0x290) * 16 + 0x10)) > 0.2f && func_L40_0040B9C0(moby) == 0) {
                    if (*(u8 *)(moby + 0x43) != 10) {
                        func_003C3A10(moby, 10, 0, 8);
                    }
                    func_L01_0045A748(moby, path + (*(s32 *)(pvar + 0x290) * 16 + 0x10));
                } else if (*(u8 *)(moby + 0x43) != 4) {
                    func_003C3A10(moby, 4, 0, 8);
                }
            }
        } else {
            func_L40_0040CEF8(moby, 0, 0, 8);
            qzero(pvar + 0x110);
        }
        if (*(u16 *)(moby + 0x96) >= 0x33 || (*(u8 *)(moby + 0x60) & 2) != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        {
            u8 *t = *(u8 **)(pvar + 0x270);
            if ((*(u8 *)(t + 0x60) & 2) != 0) {
                if (*(u8 *)(t + 0x43) == 4) {
                    if (*(s16 *)(pvar + 0x234) == 1) {
                        func_003C3A10(t, 5, 0, 8);
                    } else {
                        func_003C3A10(t, 0, 0, 8);
                    }
                } else if (*(u8 *)(t + 0x43) == 5) {
                    func_L01_004450F0(moby, 2, -1);
                }
            }
        }
        {
            u8 *t = *(u8 **)(pvar + 0x270) + 0xF8;
            func_L01_00448728(t, func_0038D160(*(f32 *)(pvar + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvar + 0x224) - *(f32 *)(moby + 0x14)),
                              pvar + 0x284, 0.0100530973f, 0.00083775812f, 0.50265485f, 0);
        }
        if ((D_L40_00247264 * 5 + 2) / 6 < *(u16 *)(moby + 0x96)) {
            func_L01_004450F0(moby, 2, -1);
        }
        if (*(s32 *)(pvar + 0x2C8) != -1) {
            u8 *path = (u8 *)D_L40_0028FD80[*(s32 *)(pvar + 0x2C8)];
            if (func_0038CF38(moby + 0x10, path + (*(s32 *)(pvar + 0x290) * 16 + 0x10)) > 0.2f && func_L40_0040B9C0(moby) == 0) {
                if (*(u8 *)(moby + 0x43) != 10) {
                    func_003C3A10(moby, 10, 0, 8);
                }
                func_L01_0045A748(moby, path + (*(s32 *)(pvar + 0x290) * 16 + 0x10));
            } else {
                u8 *t = *(u8 **)(pvar + 0x270);
                if (*(u8 *)(moby + 0x43) != *(u8 *)(t + 0x43)) {
                    func_003C3A10(moby, *(u8 *)(t + 0x43), 0, 8);
                }
            }
        } else {
            if (*(u8 *)(moby + 0x43) != 9) {
                func_003C3A10(moby, 9, 0, 8);
            }
            if (*(s32 *)(pvar + 0x2EC) == 1) {
                s32 fl = *(s32 *)(pvar + 0xA8);
                *(s32 *)(pvar + 0xA8) = fl | 0x10;
                func_L40_0040BAF0(moby, pvar + 0x310, *(f32 *)(pvar + 0x2E4));
                func_L40_0040BC00(moby);
                *(f32 *)(moby + 0x48) = 1.0f;
                *(s32 *)(pvar + 0xA8) = fl;
            }
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            func_L40_0040CEF8(moby, 0, 0, 0x11);
            func_003C2F58(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
            *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF0) = *(f32 *)(moby + 0xF0);
            *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF4) = *(f32 *)(moby + 0xF4);
        }
        if (*(s32 *)(pvar + 0x2C8) != -1 && *(s32 *)(pvar + 0x340) != -1) {
            u8 *path = (u8 *)D_L40_0028FD80[*(s32 *)(pvar + 0x2C8)];
            if (func_0038CF38(moby + 0x10, path + (*(s32 *)(pvar + 0x340) * 16 + 0x10)) > 0.8f && func_L40_0040B9C0(moby) == 0) {
                if (*(u8 *)(moby + 0x43) != 9) {
                    func_003C3A10(moby, 9, 0, 8);
                }
                func_L01_0045A748(moby, path + (*(s32 *)(pvar + 0x340) * 16 + 0x10));
                *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF8) = *(f32 *)(moby + 0xF8);
                break;
            }
            if ((*(u8 *)(moby + 0x60) & 2) == 0) {
                if (*(u8 *)(moby + 0x43) != 9) {
                    break;
                }
            }
        } else if ((*(u8 *)(moby + 0x60) & 2) == 0) {
            break;
        }
        func_L40_0040CEF8(moby, func_L39_005B43C8(0, 1), 0, 8);
        break;
    case 4:
        if (*(f32 *)(pvar + 0x30) <= 0.0f && func_L40_0053F018(moby) != 0) {
            u8 *r;
            u8 *e;
            u32 w;
            func_L40_0040CD80(moby);
            func_L40_0053F6E0(moby);
            r = func_L01_003303B8(moby + 0x10, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (r != 0) {
                *(u8 **)(r + 0xB8) = moby;
            }
            w = *(u32 *)(pvar + 0x2AC);
            if ((w >> 28) == D_001A5CD8[0]) {
                e = func_L39_0061BFB0(w);
                if (e != 0) {
                    *(u8 *)(e + 0x1A11) = 0;
                }
            }
            return;
        }
        break;
    case 5:
        func_L40_0040B058(moby);
        break;
    }
    func_L40_0040CF68(moby);
    if (*(f32 *)(moby + 0x10) < 10.0f || *(f32 *)(moby + 0x14) < 10.0f || *(f32 *)(moby + 0x18) < 2.0f) {
        func_L39_0066C470(uid);
    }
    if (*(u8 **)(pvar + 0x270) != 0) {
        u8 *t = *(u8 **)(pvar + 0x270);
        *(s32 *)(t + 0x98) = *(s32 *)(*(u8 **)(t + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L40_0040BCF0 */

/* localdecomp:start func_L40_0040C6F0 */
extern u8 D_L40_00249FC0[];
extern s32 func_L40_0040CA88(u8 *m);
extern void func_003C6FB0(u8 *m, s32 *a, s32 *b, s32 *c);
extern f32 func_L01_0040E548(void *a, void *b);
extern void func_L01_004472C0(u8 *m);
extern void func_L01_0043B9E8(u8 *m, s32 a, s32 b, s32 c);
extern void func_003C2F58(u8 *m, s32 a1, void *pos);
extern void func_0038D308(void *matrix, void *rot);
extern s32 func_L40_0040CF88(u8 *m, u8 *mb, s32 uid, s32 a3, s32 torso_hits);
extern void func_L40_0040B1D0(s32 a0, u8 *m);

/* The guber's update: the state-0 init on the first frame, then the torso follows the legs. */
/* ranger_update_prelude: Start of the Ranger's guber update: the state-0 init on the first frame (ranger_state0_init, copies the home position to +0x350), then the torso follows the legs
 * (ground probe, position, heading, bounds), then ranger_take_damage and ranger_net_messages.
 * @param m the legs moby.
 * @param a1 the guber UID.
 * @return always 0.
 */
s32 func_L40_0040C6F0(u8 *moby, s32 a1) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s32 j0;
    s32 j1;
    s32 j2;

    if (*(u8 *)(moby + 0x20) == 0) {
        func_L40_0040CA88(moby);
        *(vu0_v4 *)(pvar + 0x350) = *(vu0_v4 *)(moby + 0x10);
    }
    func_003C6FB0(moby, &j0, &j1, &j2);
    if (pvar != 0 && *(u8 **)(pvar + 0x270) != 0) {
        if (*(u8 *)(moby + 0x31) != 0 && func_L01_0040E548(D_L40_00249FC0, moby + 0x10) < 256.0f) {
            func_L01_004472C0(moby);
            *(u8 *)(moby + 0x6F) = 0xF;
        }
        if (*(u8 *)(*(u8 **)(pvar + 0x270) + 0x31) != 0 && func_L01_0040E548(D_L40_00249FC0, *(u8 **)(pvar + 0x270) + 0x10) < 256.0f) {
            func_L01_004472C0(*(u8 **)(pvar + 0x270));
            *(u8 *)(*(u8 **)(pvar + 0x270) + 0x6F) = 0xF;
        }
        func_L01_0043B9E8(*(u8 **)(pvar + 0x270), j0, j1, j2);
        func_003C2F58(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
        *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF0) = *(f32 *)(moby + 0xF0);
        *(f32 *)(*(u8 **)(pvar + 0x270) + 0xF4) = *(f32 *)(moby + 0xF4);
        func_0038D308(*(u8 **)(pvar + 0x270) + 0xC0, *(u8 **)(pvar + 0x270) + 0xF0);
    }
    func_L40_0040CF88(moby, pvar + 0x160, a1, 0, 0);
    func_L40_0040B1D0(a1, moby);
    return 0;
}
/* localdecomp:end func_L40_0040C6F0 */

/* localdecomp:start func_L40_0040C878 */
extern s32 func_L39_005BE900(vu0_v4 *sphere, s32 a1, f32 dist);
extern s32 func_L39_005B4398(s32 n);
extern f32 func_L39_005B4410(f32 lo, f32 hi);
extern f32 func_L39_005B44C8(void);
extern f32 func_0038D098(f32 a);
extern f32 func_0038D0B0(f32 a);
extern void func_0038CE20(void *d, void *s, f32 k);
extern void func_L39_005CDE78(vu0_v4 *pos, vu0_v4 *vel, u32 colour, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f);

/* 60 sparks around `pos` (when it is in view). */
/* ranger_arrival_sparks: Emits 60 sparks (colour 0x8020C040) around a position, half drifting up and half down, when it is in view (sphere test, radius 48). The Ranger's arrival effect.
 * @param pos the position.
 */
void func_L40_0040C878(vu0_v4 *pos) {
    vu0_v4 p;
    vu0_v4 off;
    vu0_v4 vel;
    s32 i;
    s32 up;
    f32 r;
    f32 a;

    p = *pos;
    p.w = 1.5f;
    if (func_L39_005BE900(&p, 0, 48.0f) == -1) {
        return;
    }
    for (i = 0; i < 60; i++) {
        up = func_L39_005B4398(2);
        r = func_L39_005B4410(0.0f, 0.4f);
        a = func_L39_005B44C8();
        off.x = func_0038D098(a) * r;
        off.y = func_0038D0B0(a) * r;
        off.z = 0.0f;
        off.z += func_L39_005B4410(0.3f, -0.3f);
        vec_add_ba(&off, &off, pos);
        vel = (vu0_v4){ 0.0f, 0.0f, func_L39_005B4410(0.5f, 1.5f) * 0.0200000014f, 0.0f };
        vel.z += (0.4f - r) * 0.0600000024f / 0.4f;
        if (up) {
            off.z += 2.0f;
            func_0038CE20(&vel, &vel, -1.0f);
        }
        func_L39_005CDE78(&off, &vel, 0x8020C040, 0x32, func_L39_005B4398(0xFF) & 0xFF, 0, 0x40, 0, 1.0f);
    }
}
/* localdecomp:end func_L40_0040C878 */

/* localdecomp:start func_L40_0040CA88 */
__asm__(".extern D_L40_00241120, 16");
extern s32 *D_L40_00241120;
extern s32 func_L01_0044E7D8(u8 *m);
extern void func_L01_0045BD78(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern u8 *func_003C24B0(s32 cls, s32 a1);
extern void func_L01_00456160(u8 *torso, u8 *m);
extern void func_L01_004450F0(u8 *m, s32 a1, s32 a2);

/* The Ranger legs' state-0 init: home position, movement and turn settings, the torso (spawned
   again if it is gone), and the sparks of its arrival. */
/* ranger_state0_init: State-0 init of the Ranger legs: stores the home position (+0x240), sets the target variables (health 20 when 0, hit settings), the walker's speed and turn limits,
 * spawns or reattaches the torso (class 0x109E, follows the legs), shows both mobys and plays the arrival sparks.
 * @param m the legs moby.
 * @return always 0.
 */
s32 func_L40_0040CA88(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *t;

    *(vu0_v4 *)(pvar + 0x240) = *(vu0_v4 *)(moby + 0x10);
    *(f32 *)(pvar + 0x240) = *(f32 *)(moby + 0x10);
    *(f32 *)(pvar + 0x244) = *(f32 *)(moby + 0x14);
    *(f32 *)(pvar + 0x248) = *(f32 *)(moby + 0x18);
    *(s32 *)(pvar + 0x2A4) = 0;
    *(s32 *)(pvar + 0x2A8) = func_L01_0044E7D8(moby);
    *(u8 *)(pvar + 0x170) = 4;
    *(f32 *)(pvar + 0x19C) = 0.15f;
    *(u8 *)(pvar + 0x1A8) = 1;
    *(u8 *)(pvar + 0x1D7) = 1;
    *(u8 *)(pvar + 0x167) = 0x80;
    *(s16 *)(pvar + 0x16C) = 4;
    *(s16 *)(pvar + 0x16E) = 0xF;
    *(f32 *)(pvar + 0x190) = 0.5f;
    *(f32 *)(pvar + 0x194) = 0.5f;
    *(s32 *)(pvar + 0x1DC) = -1;
    *(u8 *)(pvar + 0x168) = 0;
    *(u8 *)(pvar + 0x169) = 0;
    if (*(s16 *)(pvar + 0x34) == 0) {
        *(s16 *)(pvar + 0x34) = 20;
        *(f32 *)(pvar + 0x30) = 20.0f;
    }
    *(f32 *)(pvar + 0x40) = 2.0f;
    *(f32 *)(pvar + 0x288) = *(f32 *)(moby + 0xF8);
    *(f32 *)(pvar + 0x70) = 0.7f;
    *(f32 *)(pvar + 0x74) = 0.5f;
    *(f32 *)(pvar + 0x78) = 1.0f;
    *(f32 *)(pvar + 0x7C) = 1.0f;
    *(f32 *)(pvar + 0x80) = 1.9f;
    *(f32 *)(pvar + 0xA0) = 0.34906584f;
    *(f32 *)(pvar + 0x9C) = 0.00392f;
    *(s32 *)(pvar + 0xAC) = -1;
    *(f32 *)(pvar + 0xA4) = 0.05f;
    func_L01_0045BD78(moby, 0.0024f, 0.120000005f, 0.0100530973f, 0.50265485f);
    *(u8 *)(moby + 0x30) = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    t = *(u8 **)(pvar + 0x270);
    if (t == 0 || *(s16 *)(t + 0xAA) != 0x109E || *(u8 *)(t + 0x20) == 0xFE || *(u8 *)(t + 0x20) == 0xFF) {
        *(u8 **)(pvar + 0x270) = func_003C24B0(0x109E, 0x80);
        func_L01_00456160(*(u8 **)(pvar + 0x270), moby);
    }
    func_003C2F58(moby, 0, *(u8 **)(pvar + 0x270) + 0x10);
    if (*D_L40_00241120 >= 2) {
        *(u8 *)(moby + 0x62) = 1;
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0x62) = 1;
    }
    *(u8 *)(*(u8 **)(pvar + 0x270) + 0x30) = 0xFF;
    *(s16 *)(*(u8 **)(pvar + 0x270) + 0x32) = 0xFF;
    *(s32 *)(pvar + 0x298) = 0;
    *(s32 *)(pvar + 0x294) = 0x10001;
    *(s32 *)(pvar + 0x340) = -1;
    func_L01_004450F0(moby, 1, 0);
    func_L40_0040CEF8(moby, 0, 0, 0);
    *(f32 *)(pvar + 0x278) = -10.0f;
    *(u16 *)(moby + 0x34) &= 0xFFBE;
    *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    if (*(u8 **)(pvar + 0x270) != 0) {
        *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) &= 0xFFBE;
        *(u16 *)(*(u8 **)(pvar + 0x270) + 0x34) |= *(u16 *)(*(u8 **)(*(u8 **)(pvar + 0x270) + 0x24) + 0x44) & 0x1000;
        *(s32 *)(*(u8 **)(pvar + 0x270) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvar + 0x270) + 0x24) + 0x10);
    }
    func_L40_0040C878((vu0_v4 *)(moby + 0x10));
    return 0;
}
/* localdecomp:end func_L40_0040CA88 */

/* localdecomp:start func_L40_0040CD80 */
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 D_L40_00242930[] __attribute__((section(".sdata")));
extern void func_003C2880(void *);
extern void func_L39_005F2FF8(void *, s32);
/* ranger_die_effects: Ends a Ranger's body: plays the class sound 3, spawns debris on the legs and torso, removes the torso (pVar +0x270 = 0), puts the legs in state 0x25 and hides them.
 * @param m the legs moby.
 */
void func_L40_0040CD80(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);

    func_L39_005F3488(3, 0, moby, 0x109E);
    func_L01_00451FE0(moby, 0xF, D_L40_00242930, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    func_L01_00451FE0(*(u8 **)(pvar + 0x270), 0xF, D_L40_00242930, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    func_003C2880(*(u8 **)(pvar + 0x270));
    *(s32 *)(pvar + 0x270) = 0;
    func_L01_004450F0(moby, 0x25, -1);
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    func_L39_005F2FF8(moby, 1);
}
/* localdecomp:end func_L40_0040CD80 */

/* localdecomp:start func_L40_0040CEF8 */
extern void func_003C3A10(u8 *, s32, s32, s32);

/* ranger_anim_blend_both: Blends the legs and the torso to animation a1 unless they already play it.
 * @param a0 the legs moby.
 * @param a1 the animation.
 * @param a2 passed to moby_anim_blend.
 * @param a3 passed to moby_anim_blend (the blend time).
 */
void func_L40_0040CEF8(u8 *moby, s32 anim, s32 a2, s32 a3) {
    u8 *pvar = *(u8 **)(moby + 104);
    if (moby[67] != anim) {
        func_003C3A10(moby, anim, a2, a3);
    }
    moby = *(u8 **)(pvar + 624);
    if (moby[67] != anim) {
        func_003C3A10(moby, anim, a2, a3);
    }
}
/* localdecomp:end func_L40_0040CEF8 */

/* localdecomp:start func_L40_0040CF68 */
/* ranger_state_age_tick: Adds one frame to the 16-bit counter at +0x96, the frames spent in the current state (saturating).
 * @param arg0 the moby.
 */
void func_L40_0040CF68(void *moby) {
    u16 age;

    age = *(u16 *)((u8 *)moby + 0x96);
    if (age <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (age + 1);
    }
}
/* localdecomp:end func_L40_0040CF68 */

/* localdecomp:start func_L40_0040CF88 */
__asm__(".extern D_L40_0024845C, 4");
extern u8 *D_L40_0024845C; /* the moby array */
extern void func_L01_0044ABD0(u8 *m);
extern void func_L39_0066C470(s32 uid);
extern u8 *func_L01_00447490(u8 *m, s32 kind, s32 a2);
extern u8 *func_L39_0061D7B0(u8 *m);
extern void func_0038CB00(void *p);
extern void func_003C4A40(u8 *m, void *mb);
extern f32 func_L01_004474E8(u8 *m, u8 *hit);
extern s32 func_L40_0053F018(u8 *m);
extern void func_L01_00455E18(u8 *m, u8 *x, u8 *tv);

typedef struct {
    u8 pad[0x1C];
    s32 (*same_team)(u8 *g, s32 team);
} GuberVt_40CF88;

/* The Ranger's damage: take the hit on the legs or the torso unless it is friendly fire,
   apply it to the health, die at 0 health or after 200 frames of it. */
/* ranger_take_damage: The Ranger's damage step: takes the queued hit on the legs or on the torso unless it is friendly fire, flashes, subtracts the health, dies at 0 health or after 200 frames of it
 * (ranger_die_effects, destroy message), and switches to the hurt state on a heavy hit.
 * @param m the legs moby.
 * @param mb its target variables (pVar +0x160).
 * @param uid the guber UID.
 * @param a3 not used.
 * @param torso_hits 1 to read the torso's hits instead.
 */
s32 func_L40_0040CF88(u8 *moby, u8 *mb, s32 uid, s32 a3, s32 torso_hits) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    u8 *tv;
    u8 *x;
    u8 *hit;
    u8 *src;
    u8 *g;
    f32 dmg;
    f32 hv;
    s32 k;

    *(u8 **)(pvar + 0x2A0) = 0;
    tv = *(u8 **)(pvar + 0x0);
    x = *(u8 **)(pvar + 0x20);
    func_L01_0044ABD0(moby);
    if (*(f32 *)(pvar + 0x30) <= 0.0f) {
        *(s32 *)(pvar + 0x2CC) += 1;
    }
    if (*(s32 *)(pvar + 0x2CC) > 200) {
        func_L39_0066C470(uid);
    }
    if (torso_hits) {
        hit = func_L01_00447490(moby, 1, 0);
    } else {
        hit = func_L01_00447490(moby, 0x10000, 0);
    }
    if (hit == 0) {
        if (torso_hits) {
            hit = func_L01_00447490(*(u8 **)(pvar + 0x270), 1, 0);
        } else {
            hit = func_L01_00447490(*(u8 **)(pvar + 0x270), 0x10000, 0);
        }
        if (hit == 0) {
            goto done;
        }
        *(u8 *)(*(u8 **)(pvar + 0x270) + 0xA8) = 0xFF;
    }
    if (*(u8 **)(hit + 0x20) != 0 && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1849 && *(u8 **)(*(u8 **)(hit + 0x20) + 0x68) != 0) {
        if (*(s32 *)(*(u8 **)(*(u8 **)(hit + 0x20) + 0x68) + 0x2C) == *(s32 *)(pvar + 0x2F0)) {
            hit = 0;
        }
    }
    if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
        src = *(u8 **)(hit + 0x20);
        while (*(u8 **)(src + 0xB8) != 0) {
            src = *(u8 **)(src + 0xB8);
        }
        g = func_L39_0061D7B0(src);
        if (g != 0 && (*(GuberVt_40CF88 **)(g + 0x14))->same_team(g, *(s32 *)(pvar + 0x2F0))) {
            hit = 0;
            *(u8 *)(moby + 0xA8) = 0xFF;
        }
        if (hit != 0) {
            *(u8 **)(pvar + 0x2A0) = src;
        }
    }
done:
    func_0038CB00(pvar + 0x36);
    if (hit != 0) {
        if (*(s16 *)(pvar + 0x36) != 0) {
            hit = 0;
            *(u8 *)(moby + 0xA8) = 0xFF;
        }
        if (hit != 0) {
            *(u8 *)(pvar + 0x167) = 0xC8;
            func_003C4A40(moby, pvar + 0x160);
            hv = *(f32 *)(hit + 0x2C);
            if (*(f32 *)(mb + 0xA8) != 0.0f && *(u8 **)(hit + 0x20) != 0 && *(s16 *)(moby + 0xAA) == *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA)) {
                *(f32 *)(hit + 0x2C) = hv * *(f32 *)(mb + 0xA8);
            }
            *(s16 *)(pvar + 0x36) = 8;
            if (*(u8 **)(hit + 0x20) != 0 && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x108F) {
                *(s16 *)(pvar + 0x36) = 0x32;
            }
        }
    }
    dmg = func_L01_004474E8(moby, hit);
    *(u8 *)(moby + 0xA8) = 0xFF;
    *(f32 *)tv -= dmg;
    if (*(f32 *)(pvar + 0x30) <= 0.0f && func_L40_0053F018(moby) != 0) {
        func_L01_004450F0(moby, *(u8 *)(mb + 0x10), *(u8 *)(mb + 0x48));
    }
    if (x != 0) {
        func_L01_00455E18(moby, x, tv);
    }
    if (dmg == 0.0f) {
        return 0;
    }
    *(s16 *)(mb + 0x70) = -1;
    if (hit != 0 && *(u8 **)(hit + 0x20) != 0) {
        *(s16 *)(mb + 0x70) = (*(u8 **)(hit + 0x20) - D_L40_0024845C) >> 8;
    }
    k = *(s16 *)(tv + 4) * *(f32 *)(mb + 0x58) <= 0.0f ? 90 : 300;
    if (*(u8 *)(mb + 0x77) == 0) {
        if ((k * 5 + 2) / 6 < abs_asm(D_L40_0024112C[0] - *(s32 *)(mb + 0x44))) {
            return 0;
        }
    } else {
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L40_0040CF88 */

/* localdecomp:start func_L40_0040D310 */
extern s32 D_L40_0024112C_0040D310;
extern u8 *func_L01_0045B958(u8 *m);
extern void func_L01_0045B908(u8 *m, u8 *w);
extern void func_L01_0045B6C8(u8 *m, u8 *w, f32 f);
extern void func_L01_0045B110(u8 *m, u8 *w, void *target);
extern void func_L01_0045BB60(u8 *m, u8 *w, f32 yaw);
extern void func_L01_0045C240(void);
extern void func_L40_0040D7D0(u8 *m, u8 *w, void *target, f32 yaw, vu0_v4 *a, vu0_v4 *b);
extern void func_L40_0040D4C0(u8 *m, u8 *w, vu0_v4 *a, void *b);

/* A walk step towards `target` that stops short of it (within the walker's +0x34). */
/* ranger_walk_step_stop_short: One walk step towards a point that stops short of it: returns 0 when closer than the walker's radius (+0x34); otherwise like ranger_walk_step (walker state once per frame, optional steering, move and collide).
 * @param m the moby.
 * @param target the point.
 * @param mode 1 to steer with ranger_walker_steer first.
 * @param yaw the heading.
 * @return the walker's result word (+0x94), or 8 when it has no walker.
 */
s32 func_L40_0040D310(u8 *moby, void *target, s32 mode, f32 yaw) {
    u8 *w;
    s32 flags;
    s32 last;
    vu0_v4 old;
    vu0_v4 a;
    vu0_v4 b;

    w = func_L01_0045B958(moby);
    if (func_0038CF38(moby + 0x10, target) < *(f32 *)(w + 0x34)) {
        return 0;
    }
    if (w == 0) {
        return 8;
    }
    if (D_L40_0024112C_0040D310 == *(s32 *)(w + 0xBC)) {
        return *(s32 *)(w + 0x94);
    }
    flags = *(s32 *)(w + 0x38);
    *(s32 *)(w + 0x38) = flags | 4;
    *(s32 *)(w + 0xA8) = 0;
    *(s32 *)(w + 0x98) = *(s32 *)(w + 0x94);
    *(s32 *)(w + 0x94) = 0;
    if (!((flags | 4) & 0x100)) {
        func_L01_0045B908(moby, w);
    }
    old = *(vu0_v4 *)(moby + 0x10);
    last = *(s32 *)(w + 0xBC);
    if (D_L40_0024112C_0040D310 - last >= 2 || last == 0) {
        func_L01_0045B6C8(moby, w, 0.0f);
        *(f32 *)(w + 0xB4) = 0.0f;
        *(u8 *)(w + 0xEA) = 0xFF;
        *(s32 *)(w + 0x9C) &= ~2;
        *(s32 *)(w + 0x80) = 0;
    }
    *(s32 *)(w + 0xBC) = D_L40_0024112C_0040D310;
    if (mode == 1) {
        func_L40_0040D7D0(moby, w, target, yaw, &a, &b);
    }
    func_L40_0040D4C0(moby, w, &old, &b);
    func_L01_0045B110(moby, w, target);
    func_L01_0045BB60(moby, w, yaw);
    func_L01_0045C240();
    *(s32 *)(w + 0x38) = flags;
    return *(s32 *)(w + 0x94);
}
/* localdecomp:end func_L40_0040D310 */

/* localdecomp:start func_L40_0040D4C0 */
extern s32 func_L01_0045B968(u8 *m, u8 *w);
extern s32 func_L01_0045BAC0(u8 *m, u8 *w);
extern f32 func_0038CED8(void *v);
extern void func_0038CFB8(void *d, void *s, f32 len);
extern void func_0038CAD0(void *p);

/* Move the moby by its walker's velocity (+0xA0), push it out of what it touches (up to 8 tries)
   and keep the velocity it really moved by, clamped to the walker's speed. */
/* ranger_walker_move_and_collide: Moves the moby by the walker's velocity (+0xA0), pushes it out of what it touches in up to 8 passes, keeps the velocity it really moved by (clamped to the speed budget at +0xB0),
 * lifts it over the ground limit and counts blocked frames (+0x80). Same routine as walker_move_and_collide.
 * @param m the moby.
 * @param w its walker variables.
 * @param prev the position at the start of the frame.
 * @param a3 not used.
 */
void func_L40_0040D4C0(u8 *moby, u8 *walker, vu0_v4 *prev, void *a3) {
    vu0_v4 start;
    s32 moved;
    s32 i;
    s32 r;
    f32 len;
    f32 z;

    if ((*(long *)(walker + 0x38) & 0x404) == 4) {
        *(s32 *)(walker + 0xA8) = 0;
    }
    vec_add_ab(moby + 0x10, moby + 0x10, walker + 0xA0);
    moved = 0;
    i = 0;
    start = *(vu0_v4 *)(moby + 0x10);
    *(s32 *)(walker + 0x84) = 0;
    qzero(walker + 0x60);
    for (; i < 8; i++) {
        r = func_L01_0045B968(moby, walker);
        r |= func_L01_0045BAC0(moby, walker);
        moved |= r;
        if (r == 0) {
            break;
        }
    }
    if (moved) {
        vec_sub_ab(walker + 0xA0, moby + 0x10, prev);
        len = func_0038CED8(walker + 0xA0);
        if (len > *(f32 *)(walker + 0xB0)) {
            func_0038CFB8(walker + 0xA0, walker + 0xA0, *(f32 *)(walker + 0xB0));
        } else {
            *(f32 *)(walker + 0xB0) = len;
        }
        z = *(f32 *)(moby + 0x18);
        if (z <= *(f32 *)(walker + 0x90)) {
            if (z < prev->z) {
                *(f32 *)(moby + 0x18) = prev->z;
            }
            if (*(f32 *)(walker + 0xA8) < 0.0f) {
                *(f32 *)(walker + 0xA8) = 0.0f;
            }
        }
        if (*(f32 *)(walker + 0xB0) < *(f32 *)(walker + 0x28) * 0.5f) {
            *(s32 *)(walker + 0x80) += 1;
        } else {
            func_0038CAD0(walker + 0x80);
        }
    } else {
        func_0038CAD0(walker + 0x80);
    }
    vec_sub_ab(walker + 0x70, moby + 0x10, &start);
}
/* localdecomp:end func_L40_0040D4C0 */

/* localdecomp:start func_L40_0040D678 */
#include "vu0.h"
extern s32 D_L40_0024112C_0040D678;
extern u8 *func_L01_0045B958(u8 *m);
extern void func_L01_0045B908(u8 *m, u8 *w);
extern void func_L01_0045B6C8(u8 *m, u8 *w, f32 f);
extern void func_L01_0045AF28(u8 *m, u8 *w);
extern void func_L01_0045B110(u8 *m, u8 *w, void *target);
extern void func_L01_0045BB60(u8 *m, u8 *w, f32 yaw);
extern void func_L01_0045C240(void);
extern void func_L40_0040D7D0(u8 *m, u8 *w, void *target, f32 yaw, vu0_v4 *a, vu0_v4 *b);

/* One walk step towards `target`: the moby's walker (once a frame), then the walk itself. */
/* ranger_walk_step: One walk step of a Ranger towards a target: updates the walker once per frame (flags +0x94 and +0x98, reset after a gap of 2 frames), steers (ranger_walker_steer) and moves it.
 * @param m the moby.
 * @param target the point to walk to.
 * @param yaw the heading.
 * @return the walker's result word (+0x94), or 8 when it has no walker.
 */
s32 func_L40_0040D678(u8 *moby, void *target, f32 yaw) {
    u8 *walker;
    s32 last;
    vu0_v4 old;
    vu0_v4 a;
    vu0_v4 b;

    walker = func_L01_0045B958(moby);
    if (walker == 0) {
        return 8;
    }
    if (D_L40_0024112C_0040D678 == *(s32 *)(walker + 0xBC)) {
        return *(s32 *)(walker + 0x94);
    }
    *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
    *(s32 *)(walker + 0x94) = 0;
    if (!(*(s32 *)(walker + 0x38) & 0x100)) {
        func_L01_0045B908(moby, walker);
    }
    old = *(vu0_v4 *)(moby + 0x10);
    last = *(s32 *)(walker + 0xBC);
    if (D_L40_0024112C_0040D678 - last >= 2 || last == 0) {
        func_L01_0045B6C8(moby, walker, 0.0f);
        *(f32 *)(walker + 0xB4) = 0.0f;
        *(u8 *)(walker + 0xEA) = 0xFF;
        *(s32 *)(walker + 0x9C) &= ~2;
        qzero(walker + 0xA0);
        *(s32 *)(walker + 0x80) = 0;
    }
    *(s32 *)(walker + 0xBC) = D_L40_0024112C_0040D678;
    func_L40_0040D7D0(moby, walker, target, yaw, &a, &b);
    func_L01_0045AF28(moby, walker);
    func_L01_0045B110(moby, walker, target);
    func_L01_0045BB60(moby, walker, yaw);
    func_L01_0045C240();
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L40_0040D678 */

/* localdecomp:start func_L40_0040D7D0 */
extern f32 func_0038CE68(void *a, void *b);
extern void func_003C4360(void *p, f32 target, f32 a, f32 b, f32 c);

/* Steer the walker towards `yaw` and the path (pVar+0x310), and keep it on the ground. */
/* ranger_walker_steer: Steers the walker towards yaw and the path position (pVar +0x310): turns the body, pulls the velocity (pVar +0x110) towards the next point with damping,
 * sets the speed budget (+0xB0) and handles gravity and the ground (+0xA8 vertical speed).
 * @param m the moby.
 * @param w its walker variables.
 * @param target the target point.
 * @param yaw the heading.
 * @param a scratch vector.
 * @param b scratch vector.
 */
void func_L40_0040D7D0(u8 *moby, u8 *walker, void *target, f32 yaw, vu0_v4 *a, vu0_v4 *b) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 z;
    vu0_v4 d;
    f32 diff;
    f32 dist;
    f32 h;

    if (!(*(s32 *)(walker + 0x38) & 0x10)) {
        func_L01_00448890(moby + 0xF8, yaw, *(f32 *)(walker + 0x14), *(f32 *)(walker + 0x18), *(f32 *)(walker + 0x1C), walker + 0xB4, 0);
    }
    diff = func_0038DBA0(*(f32 *)(moby + 0xF8), yaw);
    if (!(*(s32 *)(walker + 0x38) & 0x10) && diff > *(f32 *)(walker + 0x30)) {
        qzero(&z);
        if (diff - *(f32 *)(walker + 0x30) > *(f32 *)(walker + 0xB4) * 25.0f) {
            *(s32 *)(walker + 0x9C) |= 2;
        }
    }
    dist = func_0038CF38(moby + 0x10, pvar + 0x330);
    vec_sub_ba(&d, pvar + 0x310, moby + 0x10);
    *(s32 *)&d.z = 0;
    func_0038CE20(&d, &d, 0.0480000004f);
    vec_sub_ab(&d, &d, pvar + 0x110);
    if (dist > 1.29999995f) {
        func_0038CE20(&d, &d, 0.187199995f);
    } else {
        func_0038CE20(&d, &d, 0.360000014f);
    }
    d.z *= 0.879999995f;
    vec_add_ab(pvar + 0x110, pvar + 0x110, &d);
    if (*(s32 *)(walker + 0x38) & 0x400) {
        *(f32 *)(walker + 0xB0) = func_0038CEA8(walker + 0xA0);
    } else {
        *(f32 *)(walker + 0xB0) = func_0038CED8(walker + 0xA0);
    }
    if (*(s32 *)(walker + 0x38) & 4) {
        return;
    }
    if (*(f32 *)(walker + 0x90) < *(f32 *)(moby + 0x18)) {
        if (*(s16 *)(walker + 0xC2) < 2) {
            if (*(f32 *)(moby + 0x18) - *(f32 *)(walker + 0x90) < 0.150000006f) {
                if (func_0038D160(*(f32 *)(walker + 0x58), func_0038CED8(walker + 0x50)) > 0.0872664601f) {
                    if (-func_0038CE68(walker + 0xA0, walker + 0x50) < *(f32 *)(walker + 0xA8)) {
                        *(f32 *)(walker + 0xA8) = -func_0038CE68(walker + 0xA0, walker + 0x50);
                    }
                }
            }
        }
        *(f32 *)(walker + 0xA8) -= *(f32 *)(walker + 0x2C);
        if (*(s16 *)(walker + 0xC0) == 0) {
            *(s32 *)(walker + 0x94) |= 0x20;
        }
    } else {
        h = *(f32 *)(walker + 0x90) - *(f32 *)(moby + 0x18);
        if (h < *(f32 *)(walker + 0xA8)) {
            *(f32 *)(walker + 0xA8) = h;
        } else if (*(f32 *)(walker + 0xA8) < 0.0f) {
            *(f32 *)(walker + 0xA8) = 0.0f;
        }
        func_003C4360(walker + 0xA8, *(f32 *)(walker + 0x90) - *(f32 *)(moby + 0x18), 0.0160000008f, 0.0160000008f, 1.0f);
    }
}
/* localdecomp:end func_L40_0040D7D0 */

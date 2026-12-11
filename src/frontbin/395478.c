#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 394F48.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
extern void func_00393808(void *);
extern s32 func_00393620(S_38EDE8 *p, s32 *x, s32 *y);
extern void func_00393808(void *arg);

/* localdecomp:start func_00395478 */
typedef struct {
    u8 pad0[0x58];
    s32 f58;
    u8 pad5C[0x14];
    u8 f70;
    u8 f71;
    u8 pad72[2];
    s32 f74;
} Hud_00395478;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x14];
} Slot_00395478;

typedef struct {
    s32 c[4];
} Cols_00395478;

extern s16 D_001D9EB4;
extern s16 D_001D9EB6[4];
extern s32 D_001D5C78;
extern s32 D_001DA070;
extern f32 D_001DA074;
extern s32 D_001D9EE8;
extern Slot_00395478 **D_001D9EF0;
extern s32 D_001D5CAC;
extern u8 D_001D5DA8;
extern s32 D_001D5D88;
extern s32 D_001D5D8C;
extern s32 D_001D5D90;
extern s32 D_001D5D94;
extern Cols_00395478 D_001D5D98;
extern Cols_00395478 D_001D5DB0;
__asm__(".extern D_001D9EB4, 16");
__asm__(".extern D_001D9EB6, 16");
__asm__(".extern D_001D5C78, 16");
__asm__(".extern D_001DA070, 16");
__asm__(".extern D_001DA074, 16");
__asm__(".extern D_001D9EE8, 16");
__asm__(".extern D_001D9EF0, 16");
__asm__(".extern D_001D5D8C, 16");
__asm__(".extern D_001D5D94, 16");
__asm__(".extern D_001D5CAC, 4");
__asm__(".extern D_001D5DA8, 1");
__asm__(".extern D_001D5D88, 4");
__asm__(".extern D_001D5D90, 4");

/* Screen y in the HUD's scale, rounded; the video-mode test (D_001DA070 == 1) picks one of two
   offsets that are both zero, which leaves retail's li 1 / lw D_001DA070 before each rounding. */
static __inline__ s32 Round_00395478(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;

    return (s32)(v * D_001DA074 + 0.5f + (D_001DA070 == 1 ? z0 : z1));
}

extern void func_003A9CA8(u8);
extern s32 func_003ABDD8(u8 *, s32);
/* func_003AA320 under this caller's alias: its prototype here takes (tex, x, y, col, ...), the order
   src/frontbin/3AC638.c uses, so the RTL loads $f12 before $a1 as retail. */
extern void func_003AA320_00395478(s32, f32, f32, s32, f32, f32, f32);
extern s32 func_003825F8(s32, s32, s32, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00396968(s32, s32);
extern void func_00396E50(s32, s32, s32, s32, s32, s32 *);
extern s32 func_00381FF0(s32);
extern s32 func_0011B868(char *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_00390DB8(s32, s32, unsigned long, char *, s32);

/* The weapon-wheel HUD (rac2's radial weapon-select panel, src/pal/game/0028DC40-g8.c): frame
   sprites, the selected slot's sprite, one icon per slot on a circle with its type switch, the
   centre icon and the selected weapon's name. The plain and the unavailable colours share one
   store group (the goto), which retail's register priorities need. */
s32 func_00395478(Hud_00395478 *self) {
    s32 colors[4];
    s32 colors2[4];
    Cols_00395478 base;
    Cols_00395478 frame;
    f32 a;
    f32 b;
    f32 f;
    s32 sum;
    s32 found;
    s32 sel;
    s32 i;
    s32 idx;
    u8 *fade = &self->f70;

    a = fade[0] * 0.125f;
    sum = D_001D9EB6[1] + D_001D9EB6[3] + D_001D9EB6[2];
    if (1.0f < a) {
        a = 1.0f;
    } else if (a < 0.0f) {
        a = 0.0f;
    }
    b = fade[1] * 0.125f;
    if (1.0f < b) {
        b = 1.0f;
    } else if (b < 0.0f) {
        b = 0.0f;
    }
    func_003A9CA8(1);
    func_003AA320_00395478(func_003ABDD8((u8 *)(D_001D5C78 + 0x7090), 0x88), 129.0f, (f32)Round_00395478(208.0f), 0x41083471, 1.0f, 1.0f, 0.0f);
    func_003AA320_00395478(func_003ABDD8((u8 *)(D_001D5C78 + 0x7090), 0x88), 129.0f, (f32)Round_00395478(208.0f), 0x41083471, -1.0f, 1.0f, 0.0f);
    func_003AA320_00395478(func_003ABDD8((u8 *)(D_001D5C78 + 0x7090), 0x87), 129.0f, (f32)Round_00395478(208.0f), 0x462299DE, 1.0f, 1.0f, 0.0f);
    func_003AA320_00395478(func_003ABDD8((u8 *)(D_001D5C78 + 0x7090), 0x87), 129.0f, (f32)Round_00395478(208.0f), 0x462299DE, -1.0f, 1.0f, 0.0f);
    func_003AA320_00395478(func_003ABDD8((u8 *)(D_001D5C78 + 0x7090), 0x86), 129.0f, (f32)Round_00395478(208.0f), 0x462299DE, 1.0f, 1.0f, 0.0f);
    func_003AA320_00395478(func_003ABDD8((u8 *)(D_001D5C78 + 0x7090), 0x86), 129.0f, (f32)Round_00395478(208.0f), 0x462299DE, -1.0f, 1.0f, 0.0f);
    if (self->f74 >= 0) {
        colors[0] = func_003825F8(0x80442D00, 0x80FFDE8D, 0x19, 0, 0, 0);
        f = (f32)(self->f74 - 1);
        if (f < 0.0f) {
            f = 3.0f;
        }
        func_003AA320_00395478(func_003ABDD8((u8 *)(D_001D5C78 + 0x7090), 0x89), 129.0f, (f32)Round_00395478(208.0f), colors[0], 1.0f, 1.0f, f);
    }
    D_001D5DA8++;
    found = 0;
    base = D_001D5D98;
    sel = 0;
    i = 0;
    for (; i < D_001D9EE8; i++) {
        f32 ang;
        s32 x;
        s32 y;
        s32 type;
        s32 previous;
        s32 available;
        s32 col;

        ang = func_0038DAB8(((f32)i + (f32)i) * 3.1415927f / (f32)D_001D9EE8 - 3.1415927f + 0.0f, 1.5707964f);
        x = D_001D5D88 + (s32)((f32)D_001D5D90 * func_0038D098(ang));
        y = D_001D5D8C + (s32)((f32)D_001D5D94 * func_0038D0B0(ang));
        if (D_001D9EF0[D_001D5CAC][i].f0 == 0) {
            continue;
        }
        type = D_001D9EF0[D_001D5CAC][i].f4;
        previous = 0;
        if (type == 6 && D_001D9EB6[0] == 0) {
            type = 7;
        }
        available = 0;
        switch (type) {
        case 2:
            if (D_001D9EB4 != 0) {
                if (i == self->f74) found = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x6000FF00;
                available = 1; previous = 1;
            }
            break;
        case 3:
            if (D_001D9EB4 != 0) {
                if (i == self->f74) found = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x6029A1FF;
                previous = 1; available = 1;
            }
            break;
        case 0:
            if (D_001D9EB4 != 0 && sum < D_001D9EB4) {
                if (i == self->f74) found = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x600000FF;
                previous = 1; available = 1;
            }
            break;
        case 1:
            if (D_001D9EB4 != 0 && sum < D_001D9EB4) {
                if (i == self->f74) found = 1;
                colors[3] = colors[2] = colors[1] = colors[0] = 0x60FF0000;
                previous = 1; available = 1;
            }
            break;
        case 6: case 7:
            if (D_001D9EB6[1] != 0) { if (i == self->f74) found = 1; available = 1; }
            break;
        case 4:
            if (D_001D9EB6[2] != 0) { if (i == self->f74) found = 1; available = 1; }
            break;
        case 8:
            if (D_001D9EB6[3] != 0) { if (i == self->f74) found = 1; available = 1; }
            break;
        case 9:
            if (D_001D9EB4 != 0) { if (i == self->f74) found = 1; available = 1; }
            break;
        }
        if (previous) {
            func_00396E50(func_00396968(D_001D9EF0[D_001D5CAC][i].f0, 10), x + 2, Round_00395478((f32)(y + 2)), Round_00395478(28.0f), 0x1A, colors);
        }
        if (available) {
            if (self->f74 == i) {
                s32 c = (D_001D5DA8 & 0x10) ? 0x80FFFFFF : 0x706EC8FF;

                colors2[3] = colors2[2] = colors2[1] = colors2[0] = c;
                goto drawn;
            }
            col = 0x706EC8FF;
        } else {
            col = 0x40808080;
        }
        colors2[3] = colors2[2] = colors2[1] = colors2[0] = col;
    drawn:
        func_00396E50(func_00396968(D_001D9EF0[D_001D5CAC][i].f0, type), x + 2, Round_00395478((f32)(y + 2)), Round_00395478(30.0f), 0x1C, base.c);
        func_00396E50(func_00396968(D_001D9EF0[D_001D5CAC][i].f0, type), x, Round_00395478((f32)y), Round_00395478(30.0f), 0x1C, colors2);
        sel = available;
    }
    {
        s32 c = 0x7069C3F0;

        if (sel) {
            if (D_001D5DA8 & 0x10) {
                c = 0x80FFFFFF;
            }
        } else {
            c = 0x3869C3F0;
        }
        frame.c[3] = frame.c[2] = frame.c[1] = frame.c[0] = c;
    }
    func_00396E50(func_00396968(0xED47, 0), D_001D5D88 + 2, Round_00395478((f32)(D_001D5D8C + 2)), Round_00395478(30.0f), 0x1C, base.c);
    func_00396E50(func_00396968(0xED47, 0), D_001D5D88, Round_00395478((f32)D_001D5D8C), Round_00395478(30.0f), 0x1C, frame.c);
    idx = self->f74;
    if (found && idx >= 0 && idx < 4) {
        char *str;

        frame = D_001D5DB0;
        str = (char *)func_00381FF0(frame.c[idx]);
        if (str != 0 && func_0011B868(str) != 0) {
            s32 c1;
            s32 c2;

            f = b * a;
            c1 = func_0038DBD8(0x0066CCFF, 0x8066CCFF, f);
            c2 = func_0038DBD8(0, 0x80000000, f);
            func_00390DB8(0x83, Round_00395478(287.0f), c2, str, -1);
            func_00390DB8(0x81, Round_00395478(285.0f), c1, str, -1);
        }
    }
    /* FAKEMATCH: do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes
       make flow count self's last read at a deeper loop level, so global allocates self ($s4)
       before y + 2 ($s5), as retail. (rac2's own copy of this panel, src/pal/game/0028DC40-g8.c,
       has a do-while(0) group too.) A group anywhere else moves code: its LOOP_BEG aligns the next
       label, and only this block's next label (the epilogue's) is already 8-byte aligned. */
    do {
        return self->f58;
    } while (0);
}
/* localdecomp:end func_00395478 */

LINKER_REMNANT("asm/remnants", func_00396240);

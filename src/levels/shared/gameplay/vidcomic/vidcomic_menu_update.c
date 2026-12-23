#include "common.h"

/* localdecomp:start func_L01_00495A98 */
typedef struct {
    u8 b[5];
} Buf5_495A98;
typedef struct {
    void (*f0)(s32);
    s32 (*f1)(s32);
    void (*f2)(s32);
} Ops_495A98;
extern s32 D_001D52FC;
extern s32 D_L01_001D9028;
extern s32 D_L01_001D9140;
extern u8 D_L01_001D90D4;
extern s32 D_L01_001D90C0[2];
extern char D_L01_001E0B30[8];
extern char D_L01_001E0B40[8];
extern u8 D_L01_001D9148[];
extern u8 D_001426E0[];
extern u8 D_001BBB18[];
extern u16 D_001D55A0[4];
extern char D_L01_001D9150[];
extern char D_L01_001D9168[];
extern char D_L01_001D9170[];
extern char D_L01_001D9180[];
__asm__(".extern D_L01_001D9028, 4");
__asm__(".extern D_L01_001D9140, 4");
__asm__(".extern D_L01_001D90D4, 4");
__asm__(".extern D_L01_001D90C0, 4");
__asm__(".extern D_L01_001E0B30, 8");
__asm__(".extern D_L01_001E0B40, 8");
extern Ops_495A98 *func_L01_0043B548(s32, s32);
extern char *func_00381FF0(s32);
extern s32 func_003B9700(s32, s32, s32, char *, s32);
extern s32 func_003B97B0(void);
extern s32 func_L01_00498110_00495A98(void);
extern void func_0039EF28(void);
extern void func_L01_00516D60(s32, s32);
extern void func_L01_00516FD8(s32, char *);
extern s32 func_L01_005170B8(s32, s32);
extern void func_L01_00517538(s32, f32, f32);
extern void func_L01_00517190(s32, s32);
extern void func_003A5348(s32, s32, s32);
extern s32 func_003825F8(u32, u32, s32, s32, s32, s32);
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 func_L01_0041A4F0(void);
extern s32 func_L01_0047EBE0(void);
extern void func_L01_00517748(s32);
extern void func_L01_00516090_00495A98(s32);

/* Per-frame update of the five-entry selection screen (probably the vid-comic menu). Up and down
   move to the next selectable entry, the details show its counts and best time or why it is
   locked, and cross starts it, asking through a popup first in challenge mode. */
void func_L01_00495A98(s32 screen) {
    Ops_495A98 *methods = func_L01_0043B548(0x18E2, 0xC);
    Buf5_495A98 entry_items = *(Buf5_495A98 *)D_L01_001D9148;
    s32 state;
    s32 item_bit;
    s32 has_bit;
    s32 selectable;
    s32 old_selection;
    s32 value;
    s32 buttons;
    s32 pressed;

    state = D_L01_001D9140;
    switch (state) {
    case 1:
        func_003B9700(0, func_00381FF0(0x8E2), func_00381FF0(0x177), D_L01_001D9150, 0);
        D_L01_001D9140 = 2;
        return;
    case 2:
        if (func_003B97B0() != 0) {
            return;
        }
        D_L01_001D9140 = 0;
        if (func_L01_00498110_00495A98() == state) {
            methods->f0(D_L01_001D9028);
            func_L01_00517748(func_L01_0047EBE0());
            func_L01_00516090_00495A98(screen);
            return;
        }
        if ((u8)(entry_items.b[D_L01_001D9028] - 0x1E) < 8) {
            D_001426E0[0x54] |= 1 << (entry_items.b[D_L01_001D9028] - 0x1E);
        }
        func_0039EF28();
        methods->f2(entry_items.b[D_L01_001D9028]);
        if (entry_items.b[D_L01_001D9028] == 0x1F) {
            D_001426E0[0xB] = 1;
            func_0039EF28();
        }
        return;
    case 0:
    default:
        buttons = *(s32 *)(D_001D52FC + 0x1C4);
        old_selection = D_L01_001D9028;
        if (buttons & 0x1000) {
            func_003A5348(3, 0, 0);
            func_003825F8(0x332299DE, 0x8066CCFF, 0x28, 0, 1, 1);
            func_L01_005170B8(D_L01_001D9028 + 0x11000C, 0x332299DE);
            do {
                D_L01_001D9028 = D_L01_001D9028 - 1;
                if (D_L01_001D9028 < 0) {
                    D_L01_001D9028 = 5;
                }
            } while (methods->f1(D_L01_001D9028) == 0 && D_L01_001D9028 != old_selection);
            func_L01_00517190(0x110022, D_L01_001D9028 + 1);
        } else if (buttons & 0x4000) {
            func_003A5348(3, 0, 0);
            func_003825F8(0x332299DE, 0x8066CCFF, 0x28, 0, 1, 1);
            func_L01_005170B8(D_L01_001D9028 + 0x11000C, 0x332299DE);
            do {
                D_L01_001D9028 = D_L01_001D9028 + 1;
                if (D_L01_001D9028 >= 6) {
                    D_L01_001D9028 = 0;
                }
            } while (methods->f1(D_L01_001D9028) == 0 && D_L01_001D9028 != old_selection);
            func_L01_00517190(0x110022, D_L01_001D9028 + 1);
        }
        value = func_003825F8(0x332299DE, 0x8066CCFF, 0x28, 0, 0, 1);
        selectable = 1;
        func_L01_005170B8(D_L01_001D9028 + 0x11000C, value);
        func_L01_00516FD8(0x110023, func_00381FF0(D_L01_001D90C0[D_L01_001D9028]));
        item_bit = entry_items.b[D_L01_001D9028] - 0x1E;
        if (entry_items.b[D_L01_001D9028] != 0x1F
            && ((u8)(entry_items.b[D_L01_001D9028 - 1] - 0x1E) >= 8 || (((D_001426E0[0x54] >> (entry_items.b[D_L01_001D9028 - 1] - 0x1E)) ^ 1) & 1))) {
            selectable = 0;
            func_L01_00516FD8(0x11002C, func_00381FF0(0x1873));
            func_L01_00517538(0x11002C, 0.8f, 1.0f);
            func_L01_00516D60(0x11002C, 1);
            func_L01_00516D60(0x110024, 0);
            func_L01_00516D60(0x110025, 0);
            func_L01_00516D60(0x110026, 0);
            func_L01_00516D60(0x110027, 0);
            func_L01_00516D60(0x110028, 0);
            func_L01_00516D60(0x110029, 0);
            func_L01_00516D60(0x11002A, 0);
            func_L01_00516D60(0x11002B, 0);
        } else {
            has_bit = (u32)item_bit < 8;
            if (has_bit && ((D_001426E0[0x54] >> item_bit) & 1)) {
                if (D_001BBB18[entry_items.b[D_L01_001D9028] - 5] != 0) {
                    func_L01_00516FD8(0x11002B, func_00381FF0(0x14F0));
                } else {
                    func_L01_00516FD8(0x11002B, func_00381FF0(0x14F1));
                }
                if (has_bit && ((D_001426E0[0x51] >> item_bit) & 1)) {
                    func_L01_00516FD8(0x110029, func_00381FF0(0x14F0));
                } else {
                    func_L01_00516FD8(0x110029, func_00381FF0(0x14F1));
                }
                func_0011B2E8(D_L01_001E0B30, D_L01_001D9168, D_001426E0[0x4A + item_bit]);
                func_L01_00516FD8(0x110027, D_L01_001E0B30);
                /* Best time in 50ths of a second, printed as minutes, seconds and tenths. */
                value = D_001D55A0[item_bit];
                if (value / 50 % 60 < 10) {
                    func_0011B2E8(D_L01_001E0B40, D_L01_001D9170, value / 3000 % 60, value / 50 % 60, value / 5 % 10);
                } else {
                    func_0011B2E8(D_L01_001E0B40, D_L01_001D9180, value / 3000 % 60, value / 50 % 60, value / 5 % 10);
                }
                func_L01_00516FD8(0x110025, D_L01_001E0B40);
                func_L01_00516D60(0x11002C, 0);
                func_L01_00516D60(0x110024, 1);
                func_L01_00516D60(0x110025, 1);
                func_L01_00516D60(0x110026, 1);
                func_L01_00516D60(0x110027, 1);
                func_L01_00516D60(0x110028, 1);
                func_L01_00516D60(0x110029, 1);
                func_L01_00516D60(0x11002A, 1);
                func_L01_00516D60(0x11002B, 1);
            } else {
                func_L01_00516FD8(0x11002C, func_00381FF0(0x14F7));
                func_L01_00517538(0x11002C, 1.0f, 1.0f);
                func_L01_00516D60(0x11002C, 1);
                func_L01_00516D60(0x110024, 0);
                func_L01_00516D60(0x110025, 0);
                func_L01_00516D60(0x110026, 0);
                func_L01_00516D60(0x110027, 0);
                func_L01_00516D60(0x110028, 0);
                func_L01_00516D60(0x110029, 0);
                func_L01_00516D60(0x11002A, 0);
                func_L01_00516D60(0x11002B, 0);
            }
        }
        if (*(s32 *)(D_001D52FC + 0x1C4) & 0x80) {
            D_L01_001D90D4 = 1;
            func_003A5348(4, 0, 0);
            func_L01_00517748(func_L01_0047EBE0());
            func_L01_00516090_00495A98(screen);
        }
        pressed = *(s32 *)(D_001D52FC + 0x1C4);
        if (pressed & 0x10) {
            func_003A5348(4, 0, 0);
            func_L01_00517748(func_L01_0047EBE0());
            func_L01_00516090_00495A98(screen);
            return;
        }
        if (selectable != 0 && (pressed & 0x40)) {
            func_003A5348(4, 0, 0);
            if (func_L01_0041A4F0() != 0) {
                D_L01_001D9140 = 1;
                return;
            }
            methods->f0(D_L01_001D9028);
            func_L01_00517748(func_L01_0047EBE0());
            func_L01_00516090_00495A98(screen);
            return;
        }
        func_L01_00516D60(0x11002D, 1);
        break;
    }
}
/* localdecomp:end func_L01_00495A98 */

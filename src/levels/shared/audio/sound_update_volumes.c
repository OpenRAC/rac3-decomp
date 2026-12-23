#include "common.h"

/* localdecomp:start func_L39_005F1470 */
typedef struct { s32 volumes[8]; s32 previous[8]; u8 pad40[0x1B20 - 0x40]; s32 changed_mask; } S_005F1470;
extern u8 D_001FE020[];
extern s32 D_001A5810[];
extern void func_0038CD28(void *, void *, s32);

/* Recomputes the six channel master volumes from the player settings and flags in the change
   mask each one that differs from before. */
void func_L39_005F1470(void) {
    s32 i;
    func_0038CD28(((S_005F1470 *)D_001FE020)->previous, ((S_005F1470 *)D_001FE020)->volumes, 0x20);
    ((S_005F1470 *)D_001FE020)->volumes[0] = D_001A5810[4] * 7 / 10;
    ((S_005F1470 *)D_001FE020)->volumes[1] = D_001A5810[3];
    ((S_005F1470 *)D_001FE020)->volumes[2] = D_001A5810[4];
    ((S_005F1470 *)D_001FE020)->volumes[3] = D_001A5810[4] * 6 / 10;
    ((S_005F1470 *)D_001FE020)->volumes[4] = D_001A5810[4] * 6 / 10;
    ((S_005F1470 *)D_001FE020)->volumes[5] = D_001A5810[4] * 25 / 32;
    {
        s32 *previous = ((S_005F1470 *)D_001FE020)->previous;
        s32 *current = ((S_005F1470 *)D_001FE020)->volumes;
        for (i = 0; i < 6; i++) {
            s32 changed = 1;
            if (*previous++ == *current++) {
                changed = 0;
            }
            ((S_005F1470 *)D_001FE020)->changed_mask |= changed << i;
        }
    }
}
/* localdecomp:end func_L39_005F1470 */

/* localdecomp:start func_L39_005F1560 */
#include "vu0.h"
typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; } S_005F1560;
extern u8 D_001FE020[];
extern s32 D_001A5810[];
extern void func_00193368(s32);
extern void func_00193C60(s32);
extern void func_00193CE8(s32);
extern void func_00193CA8(s32, s32, s32);
extern void func_00193BB0(s32, s32);
extern void func_00193BE8(s32, S_005F1560 *);
extern void func_003A5620(void);
extern void func_L39_005F1470(void);

/* Initializes the sound state: clears the listener history and sound slots, sets the driver's
   playback mode and voice ranges, applies the master volumes and sets up reverb. */
void func_L39_005F1560(void) {
    s32 i;
    S_005F1560 effect;
    for (i = 0; i < 4; i++) {
        qzero(D_001FE020 + 0x50 + i * 16);
    }
    {
        u8 *state = D_001FE020;
        u8 *slot;
        *(s32 *)(state + 0x48) = 0;
        *(s32 *)(state + 0x4C) = 0;
        slot = state;
        for (i = 0; i < 52; i++) {
            *(s32 *)(slot + 0xC0) = 0;
            *(u8 *)(slot + 0xD0) = 0;
            slot += 0x80;
        }
    }
    func_00193368(2);
    func_00193C60(D_001A5810[2] == 0);
    func_00193CE8(1);
    func_00193CA8(1, 0x18, 0x2F);
    func_00193CA8(2, 0x18, 0x2F);
    func_00193CA8(4, 0x18, 0x2F);
    func_00193CA8(5, 0x18, 0x2F);
    func_00193CA8(6, 0x18, 0x2F);
    func_L39_005F1470();
    func_00193BB0(0, *(s32 *)D_001FE020);
    func_00193BB0(1, *(s32 *)(D_001FE020 + 4));
    func_00193BB0(2, *(s32 *)(D_001FE020 + 8));
    func_00193BB0(3, *(s32 *)(D_001FE020 + 0xC));
    func_00193BB0(4, *(s32 *)(D_001FE020 + 0x10));
    func_00193BB0(5, *(s32 *)(D_001FE020 + 0x14));
    func_00193BB0(6, *(s32 *)(D_001FE020 + 8));
    effect.a = 6;
    effect.b = 0x3B;
    effect.c = 0x6666;
    effect.d = 0x8000;
    effect.e = 0x8000;
    func_00193BE8(0, &effect);
    func_003A5620();
}
/* localdecomp:end func_L39_005F1560 */

/* localdecomp:start func_L39_005F16F0 */
void func_00194C08(s32, s32);
extern s32 D_001F83AC[];

/* Reserves reverb for core 2 using the menu sound parameter. */
void func_L39_005F16F0(void) {
    func_00194C08(2, D_001F83AC[0]);
}
/* localdecomp:end func_L39_005F16F0 */

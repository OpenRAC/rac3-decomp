#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L14_0035C810 */
extern void func_L14_0035C9C0(u8 *, u8 *);
extern int func_L14_0035CA20(int, int *);
extern s32 func_L14_0035CA60(u8 *, u8 *);
extern s32 func_L14_0035CBA0(s32, u8 *);
extern void func_L14_0035CC40(void *, u8 *);
extern void func_L14_0035CD38(void *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_0038CAD0(void *);
__asm__(".extern D_L14_001DD6D0, 4");
__asm__(".extern D_L14_001DD6C0, 4");
extern s32 D_L14_001DD6D0;
extern f32 D_L14_001DD6C0;
/* Per-frame update of a moving carrier. Once the hero is in its trigger cuboid it waits, slides
   out, shows the mobys of its group, optionally drives a second moby's height, and after another
   wait slides home. */
void func_L14_0035C810(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        func_L14_0035C9C0(moby, pvars);
    }
    switch (moby[0x20]) {
    case 1:
        if (func_L14_0035CA20((int)moby, (int *)pvars)) {
            *(s32 *)pvars = -1;
            func_L01_004450F0(moby, 2, -1);
            *(s32 *)(pvars + 0x18) = D_L14_001DD6D0;
        }
        break;
    case 2:
        if (func_0038CAD0(pvars + 0x18)) {
            func_L01_004450F0(moby, 3, -1);
            *(f32 *)(pvars + 0x10) = D_L14_001DD6C0;
            func_L14_0035CC40(moby, pvars);
        }
        break;
    case 3:
        if (func_L14_0035CA60(moby, pvars)) {
            func_L01_004450F0(moby, 4, -1);
            if (*(s32 *)(pvars + 0x1C) == -1 || *(s32 *)(pvars + 0x20) == 0) {
                func_L14_0035CD38(moby, pvars);
            }
            *(s32 *)(pvars + 0x18) = *(s32 *)(pvars + 8);
        }
        break;
    case 4:
        if (*(s32 *)(pvars + 0x1C) != -1) {
            if (func_L14_0035CBA0((s32)moby, pvars)) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    func_L14_0035CD38(moby, pvars);
                }
                *(s32 *)(pvars + 0x1C) = -1;
            }
        }
        if (func_0038CAD0(pvars + 0x18)) {
            func_L01_004450F0(moby, 5, -1);
            *(s32 *)(pvars + 0x10) = 0;
        }
        break;
    case 5:
        if (func_L14_0035CA60(moby, pvars)) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L14_0035C810 */

/* localdecomp:start func_L14_0035C9C0 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *D_L14_001DF71C;
__asm__(".extern D_L14_001DF71C, 16");
extern void func_L01_004450F0(u8 *, s32, s32);
/* Initializes the carrier: saves its home position, zeroes its speed and travel, records the
   second moby's rest height if it has one, and enters state 1. */
void func_L14_0035C9C0(u8 *moby, u8 *pvars) {
    s32 lift_index;
    *(u128_t *)(pvars + 0x30) = *(u128_t *)(moby + 0x10);
    *(s32 *)(pvars + 0x14) = 0;
    *(s32 *)(pvars + 0xC) = 0;
    lift_index = *(s32 *)(pvars + 0x1C);
    if (lift_index != -1) {
        *(f32 *)(pvars + 0x24) = *(f32 *)(D_L14_001DF71C + (lift_index << 8) + 0x18);
        *(s32 *)(pvars + 0x28) = 0;
        *(s32 *)(pvars + 0x2C) = 0;
    }
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L14_0035C9C0 */

/* localdecomp:start func_L14_0035CA20 */
extern char D_001A4C60[];
extern int func_00382380(char *, int, int);

/* Returns 1 when the hero is inside the trigger cuboid whose index is in the first pvar word; -1
   means none. */
int func_L14_0035CA20(int moby, int *pvars)
{
    int cuboid = *pvars;
    if (cuboid == -1)
        return 0;
    return func_00382380(D_001A4C60, cuboid, 0) != 0;
}
/* localdecomp:end func_L14_0035CA20 */

#include "common.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
extern u8 D_1A4C60[];

/* localdecomp:start func_L32_003A3E70 */
void func_L32_003A3038(void *);
void func_L32_003A3888(void *, s32);
extern s32 D_L32_001DE6E0;
extern s32 D_L32_001DE6E4;

/* Draw callback of the ring boss: draws the beam ribbons once D_L32_001DE6E4 minus pvars +0x78
   is below D_L32_001DE6E0, then the strike effects. */
void func_L32_003A3E70(void *moby) {
    if ((D_L32_001DE6E4 - (*(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x78))) < D_L32_001DE6E0) {
        func_L32_003A3888(moby, D_L32_001DE6E0);
    }
    func_L32_003A3038(moby);
}
/* localdecomp:end func_L32_003A3E70 */

/* localdecomp:start func_L32_003A3EC8 */
extern u8 D_00142732[];
extern void func_L32_003A4F18(void);
extern void func_L32_003A52A8(void *, s32);
extern void func_L32_003A45D8(void *);
extern void func_L32_003A5720(void *);
extern void func_L32_003A5B20(void *, s32);
extern void func_L32_003A5BC0(void *);
extern void func_L32_003A5C78(void *);
extern void func_L32_003A5CF8(u8 *);
extern void func_L32_003A5E48(void *);
extern void func_L32_003A6168(void *);
extern void func_L32_003A6308(void *);
extern void func_L32_003A63E0(void *);
extern void func_L32_003A6608(void *);
extern void func_L32_003A66B0(void *);
extern void func_L32_003A6920(void *);
extern void func_L32_003A6D70(void *);
extern void func_L32_003A70A0(u8 *);
extern void func_L32_003A7210(void *);
extern void func_L32_003A77D8(u8 *);
extern void func_L32_003A7948(void *);
extern void func_L32_003A7C88(u8 *);
extern void func_L32_003A7E18(void *);

/* Update of the level's other boss, the one with a health bar and many attacks. On its first
   frame it initializes and waits in state 0x13; every frame it runs the shared hit and hero
   handling, then the current state. */
void func_L32_003A3EC8(u8 *moby) {
    if (moby[0x20] == 0) {
        func_L32_003A4F18();
        func_L32_003A52A8(moby, 0x13);
    }
    func_L32_003A45D8(moby);
    func_L32_003A5720(moby);
    switch (moby[0x20]) {
    case 0x42:
        D_00142732[0] = 1;
        break;
    case 1:
        func_L32_003A5BC0(moby);
        break;
    case 2:
        func_L32_003A5C78(moby);
        break;
    case 3:
        func_L32_003A5CF8(moby);
        break;
    case 4:
        func_L32_003A5E48(moby);
        break;
    case 5:
        func_L32_003A6168(moby);
        break;
    case 6:
        func_L32_003A6308(moby);
        break;
    case 7:
        func_L32_003A63E0(moby);
        break;
    case 8:
        func_L32_003A6608(moby);
        break;
    case 9:
        func_L32_003A66B0(moby);
        break;
    case 10:
        func_L32_003A5B20(moby, 0xB);
        break;
    case 11:
        func_L32_003A6920(moby);
        break;
    case 12:
        func_L32_003A5B20(moby, 0x11);
        break;
    case 13:
        func_L32_003A6D70(moby);
        break;
    case 14:
        func_L32_003A70A0(moby);
        break;
    case 15:
    case 16:
        func_L32_003A7210(moby);
        break;
    case 17:
        func_L32_003A77D8(moby);
        break;
    case 18:
        func_L32_003A7948(moby);
        break;
    case 19:
        func_L32_003A7C88(moby);
        break;
    case 20:
        func_L32_003A5B20(moby, 0x15);
        break;
    case 21:
        func_L32_003A7E18(moby);
        break;
    case 22:
        func_L32_003A5B20(moby, 6);
        break;
    }
}
/* localdecomp:end func_L32_003A3EC8 */

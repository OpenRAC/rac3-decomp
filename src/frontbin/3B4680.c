#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void func_003A0760(u8 *, u32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
void func_003A0760(u8 *, u32);

/* localdecomp:start func_003B4680 */
/* Returns 1. */
s32 func_003B4680(void) {
    return 1;
}
/* localdecomp:end func_003B4680 */

/* localdecomp:start func_003B4688 */
/* Decompresses the unpacker's source into its destination buffer and marks it ready (state 2);
   without a source it goes back to state 1. Returns 1. */
s32 func_003B4688(s32 *unpacker) {
    s32 state = 1;
    if (unpacker[3] != 0) {
        if (unpacker[4] != 0) {
            func_003A0760((u8 *)unpacker[3], unpacker[4]);
        }
        state = 2;
    }
    unpacker[0] = state;
    return 1;
}
/* localdecomp:end func_003B4688 */

/* localdecomp:start func_003B46D8 */
/* Returns the unpacker's image data: the destination buffer if it has one, else the source. */
s32 func_003B46D8(s32 *unpacker) {
    if (unpacker[4] != 0) {
        return unpacker[4];
    }
    return unpacker[3];
}
/* localdecomp:end func_003B46D8 */

/* localdecomp:start func_003B46F8 */
/* Returns 1. */
s32 func_003B46F8(void) {
    return 1;
}
/* localdecomp:end func_003B46F8 */

/* localdecomp:start func_003B4700 */
/* Returns 2. */
s32 func_003B4700(void) {
    return 2;
}
/* localdecomp:end func_003B4700 */

/* localdecomp:start func_003B4708 */
/* Returns 0. */
s32 func_003B4708(void) {
    return 0;
}
/* localdecomp:end func_003B4708 */

/* localdecomp:start func_003B4710 */
/* Returns 1. */
s32 func_003B4710(void) {
    return 1;
}
/* localdecomp:end func_003B4710 */

LINKER_REMNANT("asm/remnants", func_003B4718);

/* localdecomp:start func_003B4720 */
/* Returns 0. */
s32 func_003B4720(void) {
    return 0;
}
/* localdecomp:end func_003B4720 */

/* localdecomp:start func_003B4728 */
/* Returns 1. */
s32 func_003B4728(void) {
    return 1;
}
/* localdecomp:end func_003B4728 */

/* localdecomp:start func_003B4730 */
/* Returns 0. */
s32 func_003B4730(void) {
    return 0;
}
/* localdecomp:end func_003B4730 */

/* localdecomp:start func_003B4738 */
/* Returns 0. */
s32 func_003B4738(void) {
    return 0;
}
/* localdecomp:end func_003B4738 */

/* localdecomp:start func_003B4740 */
/* Returns 0. */
s32 func_003B4740(void) {
    return 0;
}
/* localdecomp:end func_003B4740 */

/* localdecomp:start func_003B4748 */
/* Returns 1. */
s32 func_003B4748(void) {
    return 1;
}
/* localdecomp:end func_003B4748 */

/* localdecomp:start func_003B4750 */
extern void func_00397D48(s32, s32);
 
/* Main menu action that calls func_00397D48, which probably launches another program. */
void func_003B4750(void) {
    func_00397D48(0, 0);
}
/* localdecomp:end func_003B4750 */

/* localdecomp:start func_003B4770 */
extern void func_003BB7B0(s32);
extern void func_003B3228(void *);
extern void func_003B6508(s32);
extern s32 func_003B7F80(void);
extern s32 func_003E83C8();
extern void *func_003B4FD0();
extern void func_003E6FF8(void *p);
extern u8 D_00240AF0[];
/* Main menu action for a new game: opens the save slot screen in mode 2, with D_00240AF0 as the
   card buffer. */
void func_003B4770(void) {
    func_003BB7B0(1);
    func_003B3228(D_00240AF0);
    func_003B6508(2);
    func_003E83C8(func_003B7F80());
    func_003E6FF8(func_003B4FD0());
}
/* localdecomp:end func_003B4770 */

/* localdecomp:start func_003B47C0 */
extern void func_003BB7B0(s32);
extern void func_003B6508(s32);
extern s32 func_003B7F80(void);
extern s32 func_003E83C8();
extern void *func_003B4FD0();
extern void func_003E6FF8(void *p);
/* Main menu action for loading: opens the save slot screen in load mode. */
void func_003B47C0(void) {
    func_003B6508(1);
    func_003BB7B0(1);
    func_003E83C8(func_003B7F80());
    func_003E6FF8(func_003B4FD0());
}
/* localdecomp:end func_003B47C0 */

/* localdecomp:start func_003B4808 */
extern s32 func_003B51C8(void);
extern s32 func_003E83C8();
extern void *func_003B4FD0();   /* no prototype: func_003B5028 passes an arg */
extern void func_003E6FF8(void *p);
 
/* Main menu action that switches to the options screen. */
void func_003B4808(void) {
    func_003E83C8(func_003B51C8());
    func_003E6FF8(func_003B4FD0());
}
/* localdecomp:end func_003B4808 */

/* localdecomp:start func_003B4840 */
extern u8 D_00227400[];
extern s32 func_00392B20();
extern s32 func_00392C78(void *);
/* Main menu action that queues entry 0x2B and asks for the game mode that plays it (probably a
   movie). */
void func_003B4840(void) {
    func_00392B20(D_00227400, 0x2B);
    func_00392C78(D_00227400);
}
/* localdecomp:end func_003B4840 */

#include "common.h"

/* localdecomp:start func_L24_0035AB58 */
s32 func_0038CB00(void *);
void func_L24_0035A908(void *, s32);
s32 func_L24_0035AA48(void *);
void func_L24_0035ABD0(void *, u8);

/* When a different behavior is wanted, the delay timer has run out and the animation allows it,
   ends any charge and switches to the wanted behavior. */
void func_L24_0035AB58(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if (((*(u8 *)((u8 *)moby + 0x95)) != (*(u8 *)((u8 *)pvars + 0x198))) && (func_0038CB00(pvars + 0x194) != 0) && (func_L24_0035AA48(moby) != 0)) {
        func_L24_0035A908(moby, 0);
        func_L24_0035ABD0(moby, (*(u8 *)((u8 *)pvars + 0x198)));
    }
}
/* localdecomp:end func_L24_0035AB58 */

/* localdecomp:start func_L24_0035ABD0 */
/* m2c3 */
s32 func_L24_0035A438(void *);                      /* extern */
s32 func_L24_0035ACB0(void *, s32, s32);            /* extern */
s32 func_L24_0035B0D0(void *);                          /* extern */
s32 func_00382498(s32, s32);                /* extern */

void func_L24_0035ABD0_0035ABD0(void *arg0, s32 arg1) __asm__("func_L24_0035ABD0");
/* Picks the opening state for a new behavior (random for behaviors 1 and 2) and enters it,
   unless the enemy is in mode 5. */
void func_L24_0035ABD0_0035ABD0(void *moby, s32 mode) {
    s32 state;

    state = -1;
    switch (mode) {                                 /* irregular */
    case 1:
        if ((*(u8 *)((u8 *)(moby) + 0x95)) != mode) {
            func_L24_0035A438(moby);
        }
        state = func_00382498(1, 3);
        break;
    case 3:
        state = 7;
        break;
    case 2:
        state = func_00382498(4, 6);
        if (state == 6) {
            state = (func_L24_0035B0D0(moby) == 0) ? 4 : state;
        }
        break;
    }
    if ((*(u8 *)((u8 *)(moby) + 0x95)) != 5) {
        func_L24_0035ACB0(moby, state, mode);
    }
}
/* localdecomp:end func_L24_0035ABD0 */

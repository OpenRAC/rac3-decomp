#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef void (*Fn_33CA98)(u8 *);

/* localdecomp:start func_L01_0033D0E8 */
extern void moby_sounds_stop(u8 *, s32);
extern void nanotech_holder_dismiss(u8 *);

/* Takes a moby out of play without removing it: clears its collision, changes its mode flags,
   stops its sounds and sets state 6. The moby linked at vars+0x12C is unlinked, and torn down
   first if it is class 806. */
void crate_deactivate(u8 *moby) {
    u8 *vars;
    u8 *linked;

    *(s32 *)(moby + 152) = 0;
    vars = *(u8 **)(moby + 104);
    *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    moby[32] = 6;
    vars[248] = 1;
    vars[249] = 255;
    linked = *(u8 **)(vars + 300);
    if (linked != 0) {
        if (*(s16 *)(linked + 170) == 806) {
            nanotech_holder_dismiss(linked);
        }
        *(u8 **)(vars + 300) = 0;
    }
}
/* localdecomp:end func_L01_0033D0E8 */

LINKER_REMNANT("asm/levels", func_L01_0033D170);

/* localdecomp:start func_L01_0033D178 */
/* Returns 1 if the moby is in state 6 or 7. */
s32 crate_is_deactivated(u8 *moby) {
    return (u32)(moby[32] - 6) < 2;
}
/* localdecomp:end func_L01_0033D178 */

/* localdecomp:start func_L01_0033D188 */

extern Fn_33CA98 *class_vtable_get_kind0(s32, s32);
extern void nanotech_holder_dismiss(u8 *);
extern void moby_remove(u8 *);

/* Removes a crate, or, if vars+0xB0 is nonzero, resets it through its class functions so it can
   be used again. With flag clear the linked class-806 moby is torn down too; with flag set the
   second class function also runs unless vars+0xB0 is -2. */
void func_L01_0033D188(u8 *moby, s32 flag) {
    u8 *vars = *(u8 **)(moby + 104);
    Fn_33CA98 *class_funcs;
    u8 *linked;

    if (*(s32 *)(vars + 176) != 0) {
        class_funcs = class_vtable_get_kind0(6625, 108);
        linked = *(u8 **)(vars + 300);
        if (linked != 0) {
            if (flag == 0) {
                if (*(s16 *)(linked + 170) == 806) {
                    nanotech_holder_dismiss(linked);
                }
            } else if (*(s32 *)(vars + 176) == -2) {
                *(u8 **)(linked + 184) = linked;
            }
        }
        *(u8 **)(vars + 300) = 0;
        *(f32 *)(vars + 224) = 1.0f;
        *(s32 *)(vars + 208) = 0;
        *(s32 *)(vars + 212) = 0;
        *(s32 *)(vars + 220) = 0;
        *(s32 *)(vars + 228) = 0;
        vars[249] = 0;
        vars[250] = 0;
        *(s32 *)(vars + 288) = 0;
        *(s32 *)(vars + 292) = 0;
        *(s32 *)(vars + 304) = 0;
        class_funcs[0](moby);
        if (flag != 0 && *(s32 *)(vars + 176) != -2) {
            class_funcs[1](moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_0033D188 */

/* localdecomp:start func_L01_0033D290 */
/* Does nothing. */
void func_L01_0033D290(void) {

}
/* localdecomp:end func_L01_0033D290 */

/* localdecomp:start func_L01_0033D298 */
extern void func_L01_0033D188_0033D298(u8 *m, s32 flag);
extern void crate_remove_with_holder(void *p);
extern void crate_remove_with_holder(void *);

 
/* Calls the crate removal func_L01_0033D188 with its flag clear. */
void crate_remove_with_holder(void *moby) {
    ((void (*)(void *, s32))func_L01_0033D188_0033D298)(moby, 0);
}
/* localdecomp:end func_L01_0033D298 */

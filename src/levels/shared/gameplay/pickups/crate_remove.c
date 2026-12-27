#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/crate_remove.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

typedef void (*Fn_33CA98)(u8 *);

/* localdecomp:start func_L01_0033D0E8 */
extern void moby_sounds_stop(struct Moby *, s32);
extern void nanotech_holder_dismiss(struct Moby *);

/* Takes a moby out of play without removing it: clears its collision, changes its mode flags,
   stops its sounds and sets state 6. The moby linked at vars+0x12C is unlinked, and torn down
   first if it is class 806. */
void crate_deactivate(struct Moby *moby) {
    struct CrateDeactivateVars *vars;
    struct Moby *linked;

    moby->collision = 0;
    vars = moby->pvar;
    moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
    moby_sounds_stop(moby, 1);
    moby->state = 6;
    vars->unk_F8 = 1;
    vars->unk_F9 = 255;
    linked = &vars->linked->bsphere;
    if (linked != 0) {
        if (linked->oclass == 806) {
            nanotech_holder_dismiss(linked);
        }
        vars->linked = 0;
    }
}
/* localdecomp:end func_L01_0033D0E8 */

LINKER_REMNANT("asm/levels", func_L01_0033D170);

/* localdecomp:start func_L01_0033D178 */
/* Returns 1 if the moby is in state 6 or 7. */
s32 crate_is_deactivated(struct Moby *moby) {
    return (u32)(moby->state - 6) < 2;
}
/* localdecomp:end func_L01_0033D178 */

/* localdecomp:start func_L01_0033D188 */

extern Fn_33CA98 *class_vtable_get_kind0(s32, s32);
extern void moby_remove(struct Moby *);

/* Removes a crate, or, if vars+0xB0 is nonzero, resets it through its class functions so it can
   be used again. With flag clear the linked class-806 moby is torn down too; with flag set the
   second class function also runs unless vars+0xB0 is -2. */
void crate_remove(struct Moby *moby, s32 flag) {
    struct CrateVars *vars = moby->pvar;
    Fn_33CA98 *class_funcs;
    struct Moby *linked;

    if (vars->unk_B0 != 0) {
        class_funcs = class_vtable_get_kind0(6625, 108);
        linked = &vars->linked->bsphere;
        if (linked != 0) {
            if (flag == 0) {
                if (linked->oclass == 806) {
                    nanotech_holder_dismiss(linked);
                }
            } else if (vars->unk_B0 == -2) {
                linked->parent = linked;
            }
        }
        vars->linked = 0;
        vars->unk_E0 = 1.0f;
        vars->moby = 0;
        vars->member = 0;
        vars->unk_DC = 0;
        vars->unk_E4 = 0;
        vars->unk_F9 = 0;
        vars->counter = 0;
        vars->unk_120 = 0;
        vars->unk_124 = 0;
        vars->counter2 = 0;
        class_funcs[0](moby);
        if (flag != 0 && vars->unk_B0 != -2) {
            class_funcs[1](moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_0033D188 */

/* localdecomp:start func_L01_0033D290 */
/* Does nothing. */
void moby_empty_update_4(void) {

}
/* localdecomp:end func_L01_0033D290 */

/* localdecomp:start func_L01_0033D298 */
extern void crate_remove_0033D298(u8 *m, s32 flag);
extern void crate_remove_with_holder(void *p);
extern void crate_remove_with_holder(void *);

 
/* Calls the crate removal `crate_remove` with its flag clear. */
void crate_remove_with_holder(void *moby) {
    ((void (*)(void *, s32))crate_remove_0033D298)(moby, 0);
}
/* localdecomp:end func_L01_0033D298 */

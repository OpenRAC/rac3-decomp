#include "common.h"


/* localdecomp:start func_L01_0032F718 */
/* m2c3 */
void func_L01_0032F800(void *, void *);              /* extern */
f32 func_L01_004451A8(f32);                             /* extern */
void func_L01_0044C280(void *, void *, void *, s32, f32); /* extern */

/* Turns the upgraded turret's barrel one step from its old direction towards the new one, with
   an ease-out curve. Flags it as locked past 0.9 of the way and as finished at the end. */
void func_L01_0032F718(void *moby) {
    void *facing;
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0x68));
    facing = vars + 0x30;
    func_L01_0044C280(facing, vars + 0x10, vars + 0x20, 0, func_L01_004451A8((*(f32 *)((u8 *)(vars) + 0x54))));
    (*(f32 *)((u8 *)(vars) + 0x54)) = (f32) ((*(f32 *)((u8 *)(vars) + 0x54)) + (*(f32 *)((u8 *)(vars) + 0x58)));
    func_L01_0032F800(moby, facing);
    if ((*(f32 *)((u8 *)(vars) + 0x54)) > 0.9f) {
        (*(s32 *)((u8 *)(vars) + 0x50)) = 1;
    } else {
        (*(s32 *)((u8 *)(vars) + 0x50)) = 0;
    }
    if ((*(f32 *)((u8 *)(vars) + 0x54)) >= 1.0f) {
        (*(f32 *)((u8 *)(vars) + 0x54)) = 1.0f;
        (*(s16 *)((u8 *)(vars) + 0x4C)) = 1;
    }
}
/* localdecomp:end func_L01_0032F718 */

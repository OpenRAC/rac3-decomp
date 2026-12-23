#include "common.h"

/* localdecomp:start func_L05_0032B880 */
typedef int u128_0032B880 __attribute__((mode(TI)));

extern u8 *func_003C24B0(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C7C38(void *);

/* Spawns a class 0x184D projectile at pos with velocity vel and a random orientation and returns
   it (0 if no moby slot is free). owner, if nonzero, goes to moby +0xB8; the float goes to pvars
   +0x20 (probably the damage). */
u8 *func_L05_0032B880(void *pos, void *vel, s32 owner, f32 damage) {
    u8 *projectile;
    u8 *pvars;

    projectile = func_003C24B0(0x184D, 0x80);
    if (projectile != 0) {
        projectile[0x30] = 0xFF;
        *(s16 *)(projectile + 0x32) = 0x1FF;
        projectile[0x23] = 0x60;
        projectile[0x31] = 1;
        pvars = *(u8 **)(projectile + 0x68);
        projectile[0x20] = 0;
        if (owner != 0) {
            *(s32 *)(projectile + 0xB8) = owner;
        }
        *(u128_0032B880 *)(projectile + 0x10) = *(u128_0032B880 *)pos;
        *(u128_0032B880 *)pvars = *(u128_0032B880 *)vel;
        *(f32 *)(pvars + 0x20) = damage;
        *(s32 *)(pvars + 0x10) = 25;
        *(s32 *)(pvars + 0x18) = 250;
        *(s32 *)(pvars + 0x14) = 0;
        *(f32 *)(projectile + 0xF0) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(projectile + 0xF4) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(projectile + 0xF8) = func_003824E0(-3.1415927f, 3.1415927f);
        *(s32 *)(projectile + 0xFC) = 0;
        func_003C7C38(projectile);
    }
    return projectile;
}
/* localdecomp:end func_L05_0032B880 */

#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_0034E0F0 */
typedef int u128_34D450 __attribute__((mode(TI)));
typedef struct { u8 pad[0x14]; s32 x14; s32 x18; s32 x1C; u8 pad20[4]; s32 x24; } VidcomicWeaponPickupVars;
typedef struct { u8 pad[0x10]; u128_34D450 pos; u8 x20; u8 pad21[0x30 - 0x21]; u8 x30; u8 pad31; s16 x32; u8 pad34[0x68 - 0x34]; VidcomicWeaponPickupVars *x68; } VidcomicWeaponPickupMoby;
extern VidcomicWeaponPickupMoby *moby_spawn(s32, s32);
extern s32 class_sound_play(s32, s32, VidcomicWeaponPickupMoby *, s32);
/* Spawns a class 0x1677 moby at the given position, stores the four settings in its pvars and
   plays its first sound. Returns the moby, or 0 if none could be spawned. */
VidcomicWeaponPickupMoby *vidcomic_weapon_pickup_spawn(u128_34D450 *position, s32 kind, s32 setting_18, s32 setting_1c, s32 setting_24) {
    VidcomicWeaponPickupMoby *moby = moby_spawn(5751, 48);
    if (moby == 0) {
        return 0;
    } else {
        VidcomicWeaponPickupVars *vars;
        moby->x30 = 255;
        moby->x32 = 64;
        vars = moby->x68;
        moby->pos = *position;
        vars->x14 = kind;
        vars->x18 = setting_18;
        vars->x1C = setting_1c;
        vars->x24 = setting_24;
        moby->x20 = 0;
        class_sound_play(1, 0, moby, 5751);
    }
    return moby;
}
/* localdecomp:end func_L31_0034E0F0 */

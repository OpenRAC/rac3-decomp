#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x60]; u8 x60; } TurretShieldVars;
typedef struct { u8 pad[0x68]; TurretShieldVars *x68; } TurretShieldMoby;
typedef struct { u8 pad[0x70]; u8 x70[0x100]; s32 x170; u8 pad174[0x18C - 0x174]; TurretShieldMoby *x18C; } TurretHitVars;
typedef struct { u8 pad[0xA8]; u8 xA8; } HitTurretMoby;

typedef struct { s32 x0; f32 x4; s32 x8; f32 xC; u8 pad10[0x20 - 0x10]; s32 x20; s32 x24; u8 pad28[0x3C - 0x28]; s32 x3C; u8 pad40[0x54 - 0x40]; s32 x54; } TurretSpawnSettings;
typedef struct { u8 pad[0x68]; TurretSpawnSettings *x68; } TurretSpawnSourceMoby;
typedef struct { u8 pad[0x160]; f32 x160; s32 x164; f32 x168; s32 x16C; s32 x170; s32 x174; u8 pad178[0x180 - 0x178]; s32 x180; s32 x184; } TurretSightVars;
typedef struct { u8 pad[0x68]; TurretSightVars *x68; } TurretSpawnTargetMoby;

/* localdecomp:start func_L12_003D9000 */
extern void moby_anim_cut(void *a0, s32 a1, s32 a2);

/* Copies the turret's settings (zones, ranges, team, cuboid and side) from the pvars of source
   into those of moby, probably when a spawner creates it, and restarts animation 1. */
void turret_copy_spawn_settings(TurretSpawnTargetMoby *moby, TurretSpawnSourceMoby *source) {
    TurretSightVars *pvars = moby->x68;
    TurretSpawnSettings *settings = source->x68;
    pvars->x164 = settings->x0;
    if (0.0f < settings->x4) {
        pvars->x160 = settings->x4;
    }
    pvars->x16C = settings->x8;
    if (0.0f < settings->xC) {
        pvars->x168 = settings->xC;
    }
    pvars->x170 = settings->x3C;
    pvars->x174 = settings->x54;
    pvars->x180 = settings->x20;
    pvars->x184 = settings->x24;
    moby_anim_cut(moby, 1, 0);
}
/* localdecomp:end func_L12_003D9000 */

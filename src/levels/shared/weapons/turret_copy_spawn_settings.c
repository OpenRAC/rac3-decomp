#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"


typedef struct {
    /* 0x00 */ s32 zone;
    /* 0x04 */ f32 scale;
    /* 0x08 */ s32 zone2;
    /* 0x0C */ f32 scale2;
    /* 0x10 */ u8 pad10[0x20 - 0x10];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad28[0x3C - 0x28];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad40[0x54 - 0x40];
    /* 0x54 */ s32 unk_54;
} TurretSpawnSettings;

/* localdecomp:start func_L12_003D9000 */
extern void moby_anim_cut(void *a0, s32 a1, s32 a2);

/* Copies the turret's settings (zones, ranges, team, cuboid and side) from the pvars of source
   into those of moby, probably when a spawner creates it, and restarts animation 1. */
void turret_copy_spawn_settings(struct Moby *moby, struct Moby *source) {
    TurretSightVars *pvars = moby->pvar;
    TurretSpawnSettings *settings = source->pvar;
    pvars->zone = settings->zone;
    if (0.0f < settings->scale) {
        pvars->scale = settings->scale;
    }
    pvars->zone2 = settings->zone2;
    if (0.0f < settings->scale2) {
        pvars->scale2 = settings->scale2;
    }
    pvars->unk_170 = settings->unk_3C;
    pvars->unk_174 = settings->unk_54;
    pvars->unk_180 = settings->unk_20;
    pvars->unk_184 = settings->unk_24;
    moby_anim_cut(moby, 1, 0);
}
/* localdecomp:end func_L12_003D9000 */

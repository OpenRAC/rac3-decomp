#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A5958 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A5958;
typedef struct {
    char _p0[0x24];
    f32 f24;
} VidcomicEnemy1A9AClass;
typedef struct {
    f32 health;
    s16 max_health;
    char _p6[0x14 - 6];
    u8 damage;
    char _p15[0x4C - 0x15];
    s16 s4C;
    s16 s4E;
    char _p50[0x170 - 0x50];
    s32 i170;
    char _p174[0x180 - 0x174];
    V4_3A5958 v180;
    char _p190[0x1B0 - 0x190];
    s32 i1B0;
    char _p1B4[4];
    s32 cuboid;
    char _p1BC[4];
    s32 i1C0;
    char _p1C4[4];
    s32 i1C8;
    char _p1CC[0x1D4 - 0x1CC];
    s32 i1D4;
} VidcomicEnemy1A9AVars;
typedef struct {
    char _p0[0x10];
    V4_3A5958 v10;
    char _p20[4];
    VidcomicEnemy1A9AClass *f24;
    char _p28[4];
    f32 f2C;
    u8 f30;
    char _p31;
    s16 s32;
    char _p34[0x68 - 0x34];
    VidcomicEnemy1A9AVars *f68;
} VidcomicEnemy1A9AMoby;

extern VidcomicEnemy1A9AMoby *moby_spawn(s32, s32);
extern void vidcomic_enemy_enter_state(VidcomicEnemy1A9AMoby *, s32);

/* Spawns a vid-comic enemy of class 0x1A9A at pos with cuboid a1, filling in default health and
   damage, and returns it, or 0 if no moby slot is free. */
VidcomicEnemy1A9AMoby *vidcomic_enemy_1a9a_spawn(V4_3A5958 *pos, s32 cuboid) {
    VidcomicEnemy1A9AMoby *moby;
    VidcomicEnemy1A9AVars *pvars;

    moby = moby_spawn(0x1A9A, 0x1E0);
    if (moby == 0) {
        return 0;
    }
    moby->f30 = 0xFF;
    moby->s32 = 0x40;
    moby->v10 = *pos;
    pvars = moby->f68;
    moby->f2C = moby->f24->f24 * 1.4f;
    if ((f32)pvars->max_health <= 0.0f) {
        pvars->max_health = 3;
    }
    pvars->health = pvars->max_health;
    if ((f32)pvars->damage <= 0.0f) {
        pvars->damage = 10;
    }
    pvars->i1D4 = 1;
    pvars->s4C = 4;
    qzero(&pvars->v180);
    pvars->s4E = 0xF;
    pvars->i170 = 3;
    pvars->cuboid = cuboid;
    pvars->i1B0 = -1;
    pvars->i1C8 = 0;
    pvars->i1C0 = 0;
    vidcomic_enemy_enter_state(moby, 0);
    return moby;
}
/* localdecomp:end func_L31_003A5958 */

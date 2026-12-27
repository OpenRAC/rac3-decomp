#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_003A5958 */

typedef struct {
    char _p0[0x24];
    f32 unk_24;
} VidcomicEnemy1A9AClass;
typedef struct {
    f32 health;
    s16 max_health;
    char _p6[0x14 - 6];
    u8 damage;
    char _p15[0x4C - 0x15];
    s16 unk_4C;
    s16 unk_4E;
    char _p50[0x170 - 0x50];
    s32 unk_170;
    char _p174[0x180 - 0x174];
    vu0_v4 unk_180;
    char _p190[0x1B0 - 0x190];
    s32 unk_1B0;
    char _p1B4[4];
    s32 cuboid;
    char _p1BC[4];
    s32 unk_1C0;
    char _p1C4[4];
    s32 unk_1C8;
    char _p1CC[0x1D4 - 0x1CC];
    s32 unk_1D4;
} VidcomicEnemy1A9AVars;

extern struct Moby *moby_spawn(s32, s32);
extern void vidcomic_enemy_enter_state(struct Moby *, s32);

/* Spawns a vid-comic enemy of class 0x1A9A at pos with cuboid a1, filling in default health and
   damage, and returns it, or 0 if no moby slot is free. */
struct Moby *vidcomic_enemy_1a9a_spawn(vu0_v4 *pos, s32 cuboid) {
    struct Moby *moby;
    VidcomicEnemy1A9AVars *pvars;

    moby = moby_spawn(0x1A9A, 0x1E0);
    if (moby == 0) {
        return 0;
    }
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x40;
    moby->position = *pos;
    pvars = moby->pvar;
    moby->scale = ((VidcomicEnemy1A9AClass *)moby->pclass)->unk_24 * 1.4f;
    if ((f32)pvars->max_health <= 0.0f) {
        pvars->max_health = 3;
    }
    pvars->health = pvars->max_health;
    if ((f32)pvars->damage <= 0.0f) {
        pvars->damage = 10;
    }
    pvars->unk_1D4 = 1;
    pvars->unk_4C = 4;
    qzero(&pvars->unk_180);
    pvars->unk_4E = 0xF;
    pvars->unk_170 = 3;
    pvars->cuboid = cuboid;
    pvars->unk_1B0 = -1;
    pvars->unk_1C8 = 0;
    pvars->unk_1C0 = 0;
    vidcomic_enemy_enter_state(moby, 0);
    return moby;
}
/* localdecomp:end func_L31_003A5958 */

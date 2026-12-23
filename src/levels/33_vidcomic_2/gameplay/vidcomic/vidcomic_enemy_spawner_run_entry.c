#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_0034B2B0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0034B2B0;
typedef struct {
    s16 id;
    u8 pad2[6];
    s32 f8;
    u8 padC[4];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[8];
    s32 f28;
    s32 f2C;
} VidcomicSpawnerAction;
typedef struct {
    VidcomicSpawnerAction ent[1];
} VidcomicSpawnerActionTable;
extern u8 *moby_table_base_vidcomic;
extern f32 vidcomic_spitter_glob_radius;
extern f32 vidcomic_spitter_glob_spin;
extern f32 vidcomic_spitter_glob_start_size;
__asm__(".extern D_L33_001DD788, 16");
__asm__(".extern D_L33_001DD78C, 16");
__asm__(".extern D_L33_001DD794, 16");
extern void moby_set_triggered(u8 *, s32);
extern f32 rand_range(f32, f32);
extern void *vidcomic_glob_spawn(void *, V_0034B2B0 *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void *vidcomic_blob_spawn(void *, V_0034B2B0 *, s32, s32, s32, s32, s32);

/* Carries out entry i of the moby's table of 0x30-byte actions, chosen by class id: 0x174A marks
   another moby as triggered, 0x174B spawns something with a fixed velocity, and 0x175F to 0x1761
   spawn one of three variants with a random velocity. */
void vidcomic_enemy_spawner_run_entry(u8 *moby, s32 i, void *spawn_pos) {
    VidcomicSpawnerActionTable *table = *(VidcomicSpawnerActionTable **)(moby + 0x68);
    V_0034B2B0 velocity;
    s32 variant;

    switch (table->ent[i].id) {
    case 0x174A:
        if (table->ent[i].f8 != -1) {
            moby_set_triggered(moby_table_base_vidcomic + (table->ent[i].f8 << 8), 1);
        }
        break;
    case 0x174B:
        qzero(&velocity);
        velocity.x = table->ent[i].f10;
        velocity.z = table->ent[i].f14;
        vidcomic_glob_spawn(spawn_pos, &velocity, 0, 1, 0, 1.0f, 0.0f, vidcomic_spitter_glob_radius, vidcomic_spitter_glob_start_size, vidcomic_spitter_glob_spin);
        break;
    case 0x175F:
    case 0x1760:
    case 0x1761:
        if (table->ent[i].id == 0x175F) {
            variant = 2;
        } else if (table->ent[i].id == 0x1760) {
            variant = 1;
        } else if (table->ent[i].id == 0x1761) {
            variant = 0;
        }
        qzero(&velocity);
        velocity.x = rand_range(table->ent[i].f10, table->ent[i].f14);
        velocity.z = rand_range(table->ent[i].f18, table->ent[i].f1C);
        vidcomic_blob_spawn(spawn_pos, &velocity, variant, table->ent[i].f28, table->ent[i].f2C, table->ent[i].f8, 0);
        break;
    }
}
/* localdecomp:end func_L33_0034B2B0 */

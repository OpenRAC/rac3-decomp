#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L33_0034B2B0 */
#include "vu0.h"
typedef struct {
    s16 state;
    u8 pad2[6];
    s32 trigger_moby_index;
    u8 padC[4];
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 pad20[8];
    s32 wake_cuboid;
    s32 jump_cuboid;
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
extern void *vidcomic_glob_spawn(void *, vu0_v4 *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void *vidcomic_blob_spawn(void *, vu0_v4 *, s32, s32, s32, s32, s32);

/* Carries out entry i of the moby's table of 0x30-byte actions, chosen by class id: 0x174A marks
   another moby as triggered, 0x174B spawns something with a fixed velocity, and 0x175F to 0x1761
   spawn one of three variants with a random velocity. */
void vidcomic_enemy_spawner_run_entry(struct Moby *moby, s32 i, void *spawn_pos) {
    VidcomicSpawnerActionTable *table = moby->pvar;
    vu0_v4 velocity;
    s32 variant;

    switch (table->ent[i].state) {
    case 0x174A:
        if (table->ent[i].trigger_moby_index != -1) {
            moby_set_triggered(moby_table_base_vidcomic + (table->ent[i].trigger_moby_index << 8), 1);
        }
        break;
    case 0x174B:
        qzero(&velocity);
        velocity.x = table->ent[i].unk_10;
        velocity.z = table->ent[i].unk_14;
        vidcomic_glob_spawn(spawn_pos, &velocity, 0, 1, 0, 1.0f, 0.0f, vidcomic_spitter_glob_radius, vidcomic_spitter_glob_start_size, vidcomic_spitter_glob_spin);
        break;
    case 0x175F:
    case 0x1760:
    case 0x1761:
        if (table->ent[i].state == 0x175F) {
            variant = 2;
        } else if (table->ent[i].state == 0x1760) {
            variant = 1;
        } else if (table->ent[i].state == 0x1761) {
            variant = 0;
        }
        qzero(&velocity);
        velocity.x = rand_range(table->ent[i].unk_10, table->ent[i].unk_14);
        velocity.z = rand_range(table->ent[i].unk_18, table->ent[i].unk_1C);
        vidcomic_blob_spawn(spawn_pos, &velocity, variant, table->ent[i].wake_cuboid, table->ent[i].jump_cuboid, table->ent[i].trigger_moby_index, 0);
        break;
    }
}
/* localdecomp:end func_L33_0034B2B0 */

#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_00345398 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_345398;
typedef struct {
    s16 class_id;
    char _p2[6];
    s32 owner_index;
    char _pC[4];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    char _p20[0x30 - 0x20];
} VidcomicSpawnEntry;
typedef struct { VidcomicSpawnEntry e[8]; } VidcomicSpawnEntries;
typedef struct {
    char _p0[0x68];
    VidcomicSpawnEntries *f68;
} VidcomicSpawnerSpawnMoby;

extern char *vidcomic_moby_array;
extern void vidcomic_enemy_spawn(f32 *, s32);
extern void *vidcomic_l31_shot_spawn(void *, V4_345398 *, f32 *, V4_345398 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_set_triggered(void *, s32);
extern void *vidcomic_enemy_1a9a_spawn(f32 *, s32);

/* Spawns what spawner entry idx describes at pos, by class: an enemy (0x1644), a shot (0x18C5)
   with the entry's velocity and acceleration, fired on behalf of the spawner or a named moby, or
   a class 0x1A9A enemy. */
void vidcomic_spawner_spawn_entry(VidcomicSpawnerSpawnMoby *moby, s32 idx, f32 *pos) {
    void *owner;
    V4_345398 velocity;
    V4_345398 accel;
    VidcomicSpawnEntries *entries = moby->f68;

    switch (entries->e[idx].class_id) {
    case 0x1644:
        pos[2] += entries->e[idx].f10;
        vidcomic_enemy_spawn(pos, -1);
        break;
    case 0x18C5:
        if (entries->e[idx].owner_index == -1) {
            owner = moby;
        } else {
            owner = vidcomic_moby_array + (entries->e[idx].owner_index << 8);
        }
        qzero(&velocity);
        velocity.x = entries->e[idx].f10;
        velocity.z = entries->e[idx].f14;
        qzero(&accel);
        accel.x = entries->e[idx].f18;
        accel.z = entries->e[idx].f1C;
        moby_set_triggered(vidcomic_l31_shot_spawn(owner, &velocity, pos, &accel, 0x222222, 0x333366, 0x1650, 0x3080, 1, 20.0f, 0.05f, 0.5f), 1);
        break;
    case 0x1A9A:
        vidcomic_enemy_1a9a_spawn(pos, -1);
        break;
    }
}
/* localdecomp:end func_L31_00345398 */

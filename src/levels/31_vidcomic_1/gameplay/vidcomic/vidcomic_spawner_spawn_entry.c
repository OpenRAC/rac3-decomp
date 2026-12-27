#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00345398 */
#include "vu0.h"
typedef struct {
    s16 class_id;
    char _p2[6];
    s32 owner_index;
    char _pC[4];
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    char _p20[0x30 - 0x20];
} VidcomicSpawnEntry;
typedef struct {
    /* 0x000 */ VidcomicSpawnEntry e[8];
} VidcomicSpawnEntries;

extern char *vidcomic_moby_array;
extern void vidcomic_enemy_spawn(f32 *, s32);
extern void *vidcomic_l31_shot_spawn(void *, vu0_v4 *, f32 *, vu0_v4 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_set_triggered(void *, s32);
extern void *vidcomic_enemy_1a9a_spawn(f32 *, s32);

/* Spawns what spawner entry idx describes at pos, by class: an enemy (0x1644), a shot (0x18C5)
   with the entry's velocity and acceleration, fired on behalf of the spawner or a named moby, or
   a class 0x1A9A enemy. */
void vidcomic_spawner_spawn_entry(struct Moby *moby, s32 idx, f32 *pos) {
    void *owner;
    vu0_v4 velocity;
    vu0_v4 accel;
    VidcomicSpawnEntries *entries = moby->pvar;

    switch (entries->e[idx].class_id) {
    case 0x1644:
        pos[2] += entries->e[idx].unk_10;
        vidcomic_enemy_spawn(pos, -1);
        break;
    case 0x18C5:
        if (entries->e[idx].owner_index == -1) {
            owner = moby;
        } else {
            owner = vidcomic_moby_array + (entries->e[idx].owner_index << 8);
        }
        qzero(&velocity);
        velocity.x = entries->e[idx].unk_10;
        velocity.z = entries->e[idx].unk_14;
        qzero(&accel);
        accel.x = entries->e[idx].unk_18;
        accel.z = entries->e[idx].unk_1C;
        moby_set_triggered(vidcomic_l31_shot_spawn(owner, &velocity, pos, &accel, 0x222222, 0x333366, 0x1650, 0x3080, 1, 20.0f, 0.05f, 0.5f), 1);
        break;
    case 0x1A9A:
        vidcomic_enemy_1a9a_spawn(pos, -1);
        break;
    }
}
/* localdecomp:end func_L31_00345398 */

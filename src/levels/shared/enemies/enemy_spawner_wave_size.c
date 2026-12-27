#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_wave_size.h"
#include "pvars/shared_enemies.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 enemy_spawner_wave_size(u8 *a0, struct EnemySpawner2Vars *a1);

/* localdecomp:start func_L01_003B7AA8 */
extern u8 progress_flags[];
extern s32 level_current;
extern s32 enemy_pool_free_count(s32, s32);

/* Returns how many enemies the spawner should spawn now, or 0: it checks its progress flags, the
   live limit, the wave size, free pool mobys and the remaining budget. */
s32 enemy_spawner_wave_size(u8 *self, struct EnemySpawner2Vars *spawner) {
    s32 max_alive;
    s32 alive;
    s32 count;
    s32 free_count;
    s32 wave_size;
    s32 remaining;
    if (spawner->unk_110 != -1 && !(progress_flags[spawner->unk_110 + level_current * 16] & 0x80)) {
        return 0;
    }
    if (spawner->unk_114 != -1 && (progress_flags[spawner->unk_114 + level_current * 16] & 0x80)) {
        return 0;
    }
    max_alive = spawner->max_alive;
    if (max_alive <= 0) {
        return 0;
    }
    if (spawner->unk_30 == 0) {
        return 0;
    }
    if (spawner->unk_88 != 0 && spawner->unk_8C >= spawner->unk_88) {
        return 0;
    }
    alive = spawner->unk_C0 - spawner->unk_C4;
    if (alive >= max_alive) {
        return 0;
    }
    count = max_alive - alive;
    if (count < spawner->wave_size) {
        return 0;
    }
    free_count = enemy_pool_free_count(spawner->spawner, count);
    if (free_count < count) {
        count = free_count;
    }
    if (count == 0) {
        return 0;
    }
    wave_size = spawner->wave_size;
    if (wave_size < count) {
        count = wave_size;
    }
    if (spawner->unk_30 > 0) {
        remaining = spawner->unk_BC - spawner->unk_C0;
        if (remaining <= 0) {
            return 0;
        }
        if (remaining < count) {
            count = remaining;
        }
        if (count < wave_size) {
            return 0;
        }
    }
    return count;
}
/* localdecomp:end func_L01_003B7AA8 */

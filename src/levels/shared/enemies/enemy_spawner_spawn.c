#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_spawn.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void enemy_spawner_spawn(struct Moby *a0, struct EnemySpawner2Vars *s, s32 a2, f32 t);
extern Fn_003B52B0 *mission_class_interface_get(void);

/* localdecomp:start func_L01_003B78F8 */
extern s32 enemy_spawner_spawn_carrier(struct Moby *a0, struct EnemySpawner2Vars *a1);
extern void enemy_spawner_spawn_wave(struct Moby *a0, struct EnemySpawner2Vars *a1, s32 a2, s32 a3, s32 a4);
extern void enemy_spawner_fill_carrier(struct Moby *a0, struct EnemySpawner2Vars *a1, s32 a2);
extern void enemy_spawner_spawn_saucers(struct Moby *a0, struct EnemySpawner2Vars *a1, s32 a2);
extern void enemy_spawner_spawn_class_1ab4(struct Moby *a0, struct EnemySpawner2Vars *a1, s32 a2);
extern u8 *moby_array[];

/* Spawns a wave of count enemies the way the spawner is set up: through its carrier, as saucers,
   as class 0x1AB4, or directly. first_set_share is the share for the first spawn point set. */
void enemy_spawner_spawn(struct Moby *self, struct EnemySpawner2Vars *spawner, s32 count, f32 first_set_share) {
    Fn_003B52B0 *iface;
    if (spawner->unk_6C != -1) {
        if (spawner->spawner == 0x194C) {
            if (enemy_spawner_spawn_carrier(self, spawner) == 0) {
                spawner->timer = 1;
            } else {
                spawner->timer = spawner->timer22;
            }
            return;
        }
        if (first_set_share == 1.0f && spawner->unk_70 == 0) {
            enemy_spawner_spawn_wave(self, spawner, spawner->spawner, count, 1);
            return;
        }
        if (first_set_share == 0.0f && spawner->unk_74 == 0) {
            enemy_spawner_spawn_wave(self, spawner, spawner->spawner, count, 1);
            return;
        }
        iface = mission_class_interface_get();
        if (((s32 (*)(u8 *))iface[2])(moby_array[0] + (spawner->unk_6C << 8)) == 0) {
            spawner->timer = 1;
            return;
        }
        enemy_spawner_fill_carrier(self, spawner, count);
        enemy_spawner_reset_carrier(self, spawner);
        spawner->timer = spawner->timer22;
        self->class_byte = self->state;
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 4, -1);
    } else if (spawner->spawner == 0x18AD) {
        enemy_spawner_spawn_saucers(self, spawner, count);
    } else if (spawner->spawner == 0x1AB4) {
        enemy_spawner_spawn_class_1ab4(self, spawner, count);
    } else {
        enemy_spawner_spawn_wave(self, spawner, spawner->spawner, count, 1);
    }
}
/* localdecomp:end func_L01_003B78F8 */

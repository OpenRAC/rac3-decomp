#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_activate.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern void enemy_spawner_spawn(struct Moby *a0, struct EnemySpawnerActivateVars *s, s32 a2, f32 t);

/* localdecomp:start func_L01_003B5FD8 */
extern u8 progress_flags[];
extern s32 level_current;

/* Activates a spawner: clears its counters, enters state 2 and, if its progress flag conditions
   allow, spawns the initial batch. */
void enemy_spawner_activate(struct Moby *self) {
    struct EnemySpawnerActivateVars *spawner = self->pvar;
    s32 initial_count;
    spawner->unk_68 = 0xFF;
    spawner->unk_24 = 0;
    spawner->unk_60 = 0;
    spawner->unk_64 = 0;
    spawner->unk_4C = 0;
    spawner->unk_C0 = 0;
    spawner->unk_C4 = 0;
    spawner->unk_78 = 0;
    spawner->unk_7C = 0;
    spawner->unk_8C = 0;
    spawner->unk_11C = 0;
    if (self->state == 4) {
        self->class_byte = 2;
    } else {
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 2, -1);
    }
    self->mode_flags &= ~2;
    initial_count = spawner->initial_count;
    if (initial_count > 0) {
        if (spawner->unk_110 != -1 && !(progress_flags[spawner->unk_110 + level_current * 16] & 0x80)) {
            return;
        }
        if (spawner->unk_114 != -1 && (progress_flags[spawner->unk_114 + level_current * 16] & 0x80)) {
            return;
        }
        enemy_spawner_spawn(self, spawner, initial_count, spawner->first_set_share);
        if (spawner->unk_0C != spawner->first_set_share) {
            spawner->unk_60 = 0;
            spawner->unk_64 = 0;
        }
    }
}
/* localdecomp:end func_L01_003B5FD8 */

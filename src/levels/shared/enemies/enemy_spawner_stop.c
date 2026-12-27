#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_stop.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern Fn_003B52B0 *mission_class_interface_get(void);

/* localdecomp:start func_L01_003B6108 */
extern void challenge_track_member(s32 a0);

/* Shuts a spawner down: registers it in the mission's spawner list if it asks for that, then
   enters state 3 while spawned enemies are still alive, else state 1. */
void enemy_spawner_stop(struct Moby *self)
{
    struct ChallengeRoundEndVars *spawner = self->pvar;

    if (spawner->unk_50 != 0 && spawner->timer == 0) {
        ((void (*)(void))challenge_track_member)();
    }
    if (spawner->unk_C4 < spawner->unk_C0) {
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 3, -1);
    } else if (self->state == 4) {
        self->class_byte = 1;
    } else {
        ((void (*)(u8 *, s32, s32))moby_set_state)(self, 1, -1);
    }
}
/* localdecomp:end func_L01_003B6108 */

/* localdecomp:start func_L01_003B61A0 */
/* Retail reads this variable through lui/lw here, the file's sized `moby_array` through $gp: an unsized alias. */
extern u8 *moby_array_003B61A0[];
extern void moby_group_remove(s32, struct Moby *);
extern void enemy_spawner_set_mark(struct Moby *, struct Moby *, s32);

/*
 * Records the death of a moby belonging to the spawner: removes it from its group, clears its mark
 * and adds to the kill count if it has the spawned class. A report about the carrier itself only
 * increments the counter.
 */
void enemy_spawner_on_death(struct Moby *self, struct Moby *moby) {
    struct EnemySpawnerRecord2 *spawner = self->pvar;
    s32 carrier_index = spawner->carrier_index;

    if (carrier_index != -1 && moby == moby_array_003B61A0[0] + (carrier_index << 8)) {
        spawner->counter += 1;
        return;
    }
    if (moby->group != 0xFF) {
        moby_group_remove(moby->group, moby);
    }
    enemy_spawner_set_mark(self, moby, 0);
    if (moby->oclass == spawner->unk_00) {
        spawner->counter2 += 1;
    }
}
/* localdecomp:end func_L01_003B61A0 */

/* localdecomp:start func_L01_003B6250 */
extern s32 moby_is_triggered(struct Moby *);
extern void moby_set_triggered(struct Moby *, s32);
/*
 * Marks or unmarks a spawned moby of the spawner's class (according to on) and keeps the count of
 * marked mobys. Does nothing if the mark already matches.
 */
void enemy_spawner_set_mark(struct Moby *self, struct Moby *moby, s32 on) {
    struct EnemySpawnerRecord2 *spawner = self->pvar;
    s32 was_marked;
    u8 x, y;
    if (moby->oclass == spawner->unk_00) {
        was_marked = moby_is_triggered(moby);
        x = on != 0;
        y = was_marked == 0;
        x ^= y;
        if (!x) {
            if (was_marked != 0) {
                spawner->timer -= 1;
            } else {
                spawner->timer += 1;
            }
            moby_set_triggered(moby, on);
        }
    }
}
/* localdecomp:end func_L01_003B6250 */

/* localdecomp:start func_L01_003B62E0 */
extern u8 *moby_array_003B62E0[];

/* Takes a moby that left without being killed out of the spawner's accounting: removes it from
   its group and either counts it as killed (+0x84 set) or reduces the spawned count. The carrier
   is ignored. */
void enemy_spawner_forget_moby(struct Moby *self, struct Moby *moby) {
    struct EnemySpawnerForgetRecord *spawner = self->pvar;
    s16 class_id;

    if (moby != moby_array_003B62E0[0] + (spawner->unk_6C << 8)) {
        if (moby->group != 0xFF) {
            moby_group_remove(moby->group, moby);
        }
        class_id = moby->oclass;
        if (class_id == spawner->unk_00) {
            if (spawner->unk_84 != 0) {
                spawner->counter += 1;
            } else {
                spawner->timer -= 1;
            }
        }
    }
}
/* localdecomp:end func_L01_003B62E0 */

/* localdecomp:start func_L01_003B6370 */
extern Fn_003B52B0 *enemy_class_vtable_get(s32);
extern u8 *moby_array_003B6370[];

/* Despawns a moby belonging to the spawner: removes it from its group and fixes the counts and
   marks, then calls entry 3 of its class interface. The carrier is left alone. */
void enemy_spawner_despawn_moby(struct Moby *self, struct Moby *moby) {
    struct EnemySpawnerRecord2 *spawner = self->pvar;
    s32 carrier_index = spawner->carrier_index;
    Fn_003B52B0 *iface;
    if (carrier_index != -1 && moby == moby_array_003B6370[0] + (carrier_index << 8)) {
        return;
    }
    if (moby->group != 0xFF) {
        moby_group_remove(moby->group, moby);
    }
    if (moby->oclass == spawner->unk_00) {
        enemy_spawner_set_mark(self, moby, 0);
        if (spawner->carrier_index != -1 && spawner->unk_84 != 0) {
            spawner->counter2 += 1;
        } else {
            spawner->timer2 -= 1;
        }
        if (moby == spawner->unk_11C) {
            spawner->unk_11C = 0;
        }
    }
    iface = enemy_class_vtable_get(moby->oclass);
    ((void (*)(u8 *))iface[3])(moby);
}
/* localdecomp:end func_L01_003B6370 */

/* localdecomp:start func_L01_003B6458 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x6C];
    /* 0x6C */ s32 carrier_index;
} EnemySpawnerReleaseCarrierVars;


/* If the spawner has a carrier and entry 2 of the carrier's interface returns 0, calls entry 3
   on it (probably sending it away). */
void enemy_spawner_release_carrier(struct Moby *self) {
    s32 carrier_index = ((EnemySpawnerReleaseCarrierVars *)self->pvar)->carrier_index;
    u8 *carrier;
    Fn_003B52B0 *iface;
    if (carrier_index != -1) {
        carrier = moby_array + (carrier_index << 8);
        iface = mission_class_interface_get();
        if (((s32 (*)(u8 *))iface[2])(carrier) == 0) {
            ((void (*)(u8 *))iface[3])(carrier);
        }
    }
}
/* localdecomp:end func_L01_003B6458 */

/* localdecomp:start func_L01_003B64C0 */


/* Returns the number of enemies the spawner stands for: the initial count plus the
   reinforcements, or plus two waves when it is endless. */
s32 enemy_spawner_total_enemies(struct Moby *self) {
    s32 total = (*(EnemySpawnerCounts **)&self->pvar)->total * 0;
    EnemySpawnerCounts *spawner = *(EnemySpawnerCounts **)&self->pvar;
    total = spawner->total;
    if (spawner->unk_30 > 0) {
        total += spawner->unk_30;
    } else if (spawner->unk_30 < 0) {
        total += spawner->unk_1C * 2;
    }
    return total;
}
/* localdecomp:end func_L01_003B64C0 */

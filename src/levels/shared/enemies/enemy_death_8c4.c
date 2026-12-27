#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"


/* declared by functions of L08_003A16C8.c, which this file was cut from */
extern s32 two_post_enemy_init(struct Moby *);
extern void enemy_death_8c4(struct Moby *);

/* localdecomp:start func_L08_003A34C8 */
extern struct CheckpointSavedRecord checkpoint_saved_record;
extern u8 moby_kill_counts[];
extern s32 level_current;
extern u8 *moby_array;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_killed(void *, s32, s32);
extern void moby_remove(u8 *);

/* Sets up this enemy's damage record, walking limits and animation; one with a linked moby
   starts hidden. Returns 1 if it was already killed (after removing the linked mobys), else 0
   after saving its starting position. */
s32 two_post_enemy_init(struct Moby *self) {
    struct Moby *moby = (struct Moby *)self;
    TwoPostEnemyVars *pvars = (TwoPostEnemyVars *)moby->pvar;
    s32 id;
    s32 b;

    pvars->unk_170 = 10;
    pvars->unk_1A8 = 2;
    pvars->unk_171 = 7;
    pvars->unk_176 = 7;
    pvars->unk_19C = 0.15f;
    pvars->unk_1D7 = 1;
    pvars->unk_1DB = 0xFF;
    pvars->unk_190 = 0.5f;
    pvars->unk_194 = 0.5f;
    pvars->unk_1D8 = 0;
    pvars->unk_1D9 = 0;
    pvars->unk_1DA = 0;
    pvars->unk_218 = 1;
    moby->scale = *(f32 *)&((struct Moby *)moby->pclass)->pclass * 1.25f;
    pvars->unk_70 = 2.6f;
    pvars->unk_74 = 0.5f;
    pvars->unk_78 = 0.5f;
    pvars->unk_7C = 1.0f;
    pvars->unk_80 = 0.7853982f;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392f;
    walker_set_params(moby, 0.016f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->unk_58 = 0x14;
    pvars->unk_5A = 0xE;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 20;
        pvars->unk_30 = 20.0f;
    }
    pvars->unk_40 = 2.0f;
    pvars->unk_39 = 1;
    pvars->unk_3F = 0;
    pvars->unk_64 = 0;
    pvars->unk_3E = 1;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 8);
    if (pvars->unk_2E0 != -1 || pvars->unk_2F8 != -1) {
        moby_set_state(moby, 11, 3);
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    /* Killed earlier: either its UID is flagged as gone or its kill count for this level is
       above zero. */
    id = moby->uid;
    if (checkpoint_saved_record.arr[(s16)id] || (b = moby_kill_counts[((s16)id >> 1) + (level_current << 10)], (id & 1) ? (b >> 4) & 7 : b & 7)) {
        if (pvars->unk_2E0 != -1) {
            u8 *linked = moby_array + (pvars->unk_2E0 << 8);
            moby_killed(linked, 0, 3);
            moby_remove(linked);
        }
        if (pvars->unk_2F8 != -1) {
            u8 *linked = moby_array + (pvars->unk_2F8 << 8);
            moby_killed(linked, 0, 3);
            moby_remove(linked);
        }
        return 1;
    }
    pvars->pos = moby->position;
    pvars->unk_320 = 0;
    pvars->unk_324 = 0;
    return 0;
}
/* localdecomp:end func_L08_003A34C8 */

/* localdecomp:start func_L08_003A37A0 */
extern u8 spark_zero_velocity[8];
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void crate_debris_spawn(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32,
                              s32, s32, s32, s32, f32, f32, s32, s32);

/* Death routine of this enemy: the first time, spawns a moby of class 0x8C4 and adds to the
   UID's kill count; then breaks up and removes the two linked mobys and reports the kill. */
void enemy_death_8c4(struct Moby *self) {
    struct Moby *moby = self;
    struct EnemyDeath8c4Vars *pvars = moby->pvar;
    struct Moby *spawned;
    s32 uid;
    s32 uid_again;
    s32 kill_count;

    uid = moby->uid;
    if (checkpoint_saved_record.arr[(s16)uid] == 0) {
        kill_count = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
        if (uid & 1)
            kill_count = (kill_count >> 4) & 7;
        else
            kill_count = kill_count & 7;
        if (kill_count == 0) {
            spawned = moby_spawn(0x8C4, 0x80);
            moby_follow_parent(spawned, moby);
            spawned->position.z += 1.5f;
            spawned->scale = spawned->pclass->scale * 0.5f;
            uid_again = moby->uid;
            if (uid_again & 1) {
                if (((moby_kill_counts[((s16)uid_again >> 1) + (level_current << 10)] >> 4) & 7) != 7)
                    moby_kill_counts[((s16)uid_again >> 1) + (level_current << 10)] += 0x10;
            } else {
                if ((moby_kill_counts[((s16)uid_again >> 1) + (level_current << 10)] & 7) != 7)
                    moby_kill_counts[((s16)uid_again >> 1) + (level_current << 10)] += 1;
            }
        }
    }
    if (pvars->unk_2E0 != -1) {
        u8 *m = moby_array + (pvars->unk_2E0 << 8);
        crate_debris_spawn(m, 0x4FFF, spark_zero_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                          -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        crate_debris_spawn(m, 0x4FFF, spark_zero_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                          -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        moby_killed(m, 0, 3);
        moby_remove(m);
        pvars->unk_2E0 = -1;
    }
    if (pvars->unk_2F8 != -1) {
        u8 *m = moby_array + (pvars->unk_2F8 << 8);
        crate_debris_spawn(m, 0x4FFF, spark_zero_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                          -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        crate_debris_spawn(m, 0x4FFF, spark_zero_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                          -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        moby_killed(m, 0, 3);
        moby_remove(m);
        pvars->unk_2F8 = -1;
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L08_003A37A0 */

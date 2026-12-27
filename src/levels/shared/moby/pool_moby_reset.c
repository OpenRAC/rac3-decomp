#include "common.h"
#include "structs/enemy.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
} PoolMobyClass;
typedef struct {
    /* 0x00 */ u8 unk_00[0x81];
    /* 0x81 */ u8 unk_81;
    /* 0x82 */ u16 unk_82;
} PoolMobySourceVars;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 group;
    /* 0x22 */ u8 unk_22[2];
    /* 0x24 */ PoolMobyClass *moby_class;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u16 mode_flags;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ PoolMobySourceVars *source_vars;
    /* 0x6C */ u8 unk_6C[0x13];
    /* 0x7F */ u8 unk_7F;
    /* 0x80 */ u8 unk_80[0x15];
    /* 0x95 */ u8 behavior;
    /* 0x96 */ u8 unk_96[2];
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0x24];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ vu0_q rotation;
} PoolMoby;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *owner;
} PoolMobyOwnerLink;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 pclass;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);


/* localdecomp:start func_L01_003B6848 */
extern void mat3_from_euler_vu0(void *, void *);
extern PoolMobyOwnerLink *moby_pool_link(PoolMoby *);
extern void moby_anim_cut(PoolMoby *, s32, s32);
extern struct DamageRecord *moby_damage_record(PoolMoby *);
extern void enemy_pool_apply_stats(PoolMoby *, struct DamageRecord *);
extern struct HitReaction *moby_reaction_vars(PoolMoby *);
extern void moby_set_colour(PoolMoby *, s32, s32, s32);

/* Resets a pooled moby for reuse: copies the placement from source (if given), links it to its
   owner, restores visibility, collision class, animation, health and tint, and enters state 0. */
void pool_moby_reset(void *owner, struct Moby *moby, struct Moby *source) {
    PoolMobyClass *moby_class;
    struct DamageRecord *health_record;
    struct HitReaction *tint_record;
    moby->unk_7F = 0;
    if (owner != 0) {
        moby->group = 255;
    }
    if (source != 0) {
        PoolMobySourceVars *source_vars = source->pvar;
        moby->update_dist = source_vars->unk_81;
        moby->draw_dist = source_vars->unk_82;
        *(vu0_q *)&moby->position = *(vu0_q *)&source->position;
        *(vu0_q *)&moby->rotation = *(vu0_q *)&source->rotation;
        mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
    }
    moby_pool_link(moby)->owner = owner;
    moby->state = 0;
    moby->mode_flags &= ~2;
    moby_class = moby->pclass;
    moby->behavior = 0;
    if (moby_class != 0) {
        moby->mode_flags &= ~0x45;
        moby->mode_flags |= moby_class->unk_44 & 0x1000;
        moby->collision = moby_class->unk_10;
        moby->in_view = 1;
        moby_anim_cut(moby, 0, 0);
    }
    health_record = moby_damage_record(moby);
    if (health_record != 0) {
        if (source != 0) {
            enemy_pool_apply_stats(moby, health_record);
        }
        health_record->health = health_record->max_health;
    }
    tint_record = moby_reaction_vars(moby);
    if (tint_record != 0) {
        tint_record->mode = 0;
        tint_record->flags = 0;
        if (tint_record->pulse.timer != 0) {
            tint_record->pulse.timer = 0;
            moby_set_colour(moby, tint_record->pulse.from[0], tint_record->pulse.from[1], tint_record->pulse.from[2]);
            tint_record->pulse.fading_back = 1;
        }
    }
}
/* localdecomp:end func_L01_003B6848 */

/* localdecomp:start func_L01_003B69A0 */

extern void moby_update_bounds(UpdatableMoby *);

/* Runs a moby's update function once, then refreshes its bounds if it has a class. The first two
   arguments are unused. */
void moby_update_once(void *a, void *b, UpdatableMoby *moby) {
    moby->fn64(moby);
    if (moby->pclass) moby_update_bounds(moby);
}
/* localdecomp:end func_L01_003B69A0 */

/* localdecomp:start func_L01_003B69E0 */
extern s32 mission_group_slot_get(s32);
extern s32 moby_group_create(s32);
extern void mission_group_slot_set(s32, u8);
extern s32 moby_group_add(s32, s32);

/* Puts a spawned moby into a moby group and returns the group index, or 255 on failure. With a
   non-negative slot the group is shared through the controller's table; a group of 255 allocates
   a new one. */
s32 enemy_spawner_add_to_group(s32 self, s32 spawner, s32 moby, s32 group, s32 slot) {
    s32 no_slot = 0;
    if (slot < 0) no_slot = 1;
    if (no_slot == 0) {
        group = mission_group_slot_get(slot);
    }
    if (group == 255) {
        group = moby_group_create(moby);
        if (no_slot == 0) {
            mission_group_slot_set(slot, group);
        }
    } else if (moby_group_add(group, moby) == 0) {
        group = 255;
    }
    return group;
}
/* localdecomp:end func_L01_003B69E0 */

/* localdecomp:start func_L01_003B6A80 */
extern void materialize_fx_spawn_via_class(struct Moby *, char *, char *);
/*
 * When the spawner's flag is 1, calls class 7721's interface with the new moby, its position and
 * its angles (probably a spawn-in effect).
 */
void enemy_spawner_spawn_effect(void *self, struct EnemySpawnerRecord *spawner, struct Moby *moby) {
    if (spawner->unk_120 == 1) {
        materialize_fx_spawn_via_class(moby, &moby->position, &moby->rotation);
    }
}
/* localdecomp:end func_L01_003B6A80 */

/* localdecomp:start func_L01_003B6AB0 */
extern void pool_moby_reset(void *owner, struct Moby *m, struct Moby *src);

extern struct Moby *enemy_pool_take(s32);

/*
 * Takes a moby of the class from its pool, places it like the source moby and runs its class
 * setup. Counts it if it has the spawned class and remembers the first such moby. Returns 0 if the
 * pool is empty.
 */
struct Moby *enemy_spawner_create_moby(u8 *self, struct EnemySpawnerRecord *spawner, s32 source, s32 class_id, Fn_003B52B0 *iface) {
    struct Moby *moby;

    moby = enemy_pool_take(class_id);
    if (moby == 0) {
        return 0;
    }
    ((void (*)(u8 *, u8 *, s32))pool_moby_reset)(self, moby, source);
    (*iface)(moby, source);
    if (class_id == spawner->spawner) {
        spawner->counter++;
        if (spawner->moby == 0) {
            spawner->moby = moby;
        }
    }
    return moby;
}
/* localdecomp:end func_L01_003B6AB0 */

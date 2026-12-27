#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/aquatos_records.h"
#include "structs/moby.h"
#include "vu0.h"

/* types of `splitter_medium_init`, from upstream's L08_0039D188.c */

/* localdecomp:start func_L08_0039E430 */
extern s32 splitter_medium_init(struct Moby *self);
extern void splitter_medium_split(struct Moby *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern u8 moby_weapon_item(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_group_alert(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame upkeep of the medium splitting enemy: initialization, taking hits (which also alerts
   its group), infection and target search. Returns 1 when it has died and split. */
s32 splitter_medium_upkeep(struct Moby *moby) {
    struct SplitterMediumVars *pvars = moby->pvar;
    struct MobyHit *hit;

    if (moby->state == 0) {
        if (splitter_medium_init(moby) != 0) return 1;
    }
    if (pvars->damage.life_state == 2) {
        splitter_medium_split(moby);
        return 1;
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(&pvars->damage.hit_delay) == 0) hit = 0;
    if (hit != 0) {
        pvars->unk_1E0 = hit->momentum;
        pvars->damage.weapon = moby_weapon_item(hit->attacker);
        pvars->damage.health -= hit->damage;
        moby_set_state(moby, 0xC, 3);
        moby_group_alert(moby);
    }
    moby->hit = 0xFF;
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.swallowed != 0) {
        splitter_medium_split(moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_180, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_184, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_188, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_18C, 10.0f, 1.0f);
        }
    } else {
        if (moby->behavior == 2) enemy_roster_add(moby, 3);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_180, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_184, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_188, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_18C, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L08_0039E430 */

/* declarations `splitter_medium_init`'s C had before it in L08_0039D188.c */
extern void moby_sounds_stop(struct Moby *, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void walker_set_params(f32, f32, f32, f32, struct Moby *);
/* localdecomp:start func_L08_0039E658 */
#include "vu0.h"

extern void mat3_from_euler_vu0(void *, void *);
extern f32 rand_angle(void);
extern f32 raycast_down_height_front(void *, f32, s32, s32);

/* Initializes a splitting enemy's pvars for the medium size; also run on newly spawned children.
   It starts hidden when it waits for another moby, or sunk into the ground to emerge. Always
   returns 0. */
s32 splitter_medium_init(struct Moby *moby) {
    struct SplitterMediumVars *pvars;
    f32 random_angle;
    f32 ground_z;
    f32 moby_z;
    u8 *pos;

    pvars = moby->pvar;
    pos = &moby->position;
    *(vu0_q *)&pvars->unk_1A0 = *(vu0_q *)pos;
    if ((s16)moby->uid == 0) {
        pvars->moby_index = -1;
        pvars->moby_index2 = -1;
    }
    *(s32 *)&moby->rotation.x = 0;
    *(s32 *)&moby->rotation.y = 0;
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    random_angle = rand_angle();
    pvars->walker.radius = 0.5f;
    pvars->random_angle = random_angle;
    pvars->walker.clearance = 0.25f;
    pvars->walker.step_up = 1.25f;
    pvars->walker.step_down = 1.5f;
    pvars->walker.max_slope = 1.57079637f;
    pvars->walker.turn_limit = 0.34906584f;
    pvars->walker.gravity = 0.00392f;
    walker_set_params(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, moby);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 1;
        pvars->damage.health = 1.0f;
    }
    if (pvars->damage.damage == 0) {
        pvars->damage.damage = 5;
        pvars->damage.damage2 = 5;
        pvars->damage.damage3 = 5;
    }
    pvars->damage.aim_height = 0.5f;
    pvars->damage.suckable = 0;
    pvars->damage.hit_sound = 1;
    pvars->damage.riftable = 1;
    pvars->damage.life_state = 1;
    moby_set_state(moby, 3, 0);
    if (moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    if (pvars->moby_index != -1 || pvars->moby_index2 != -1) {
        moby_set_state(moby, 0xA, 4);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
    } else if (pvars->unk_1C4 == 1) {
        ground_z = raycast_down_height_front(pos, 0.5f, 0, 0);
        moby_z = moby->position.z;
        if (3.0f < moby_z - ground_z) {
            ground_z = moby_z;
        }
        moby->position.z = ground_z - 1.0f;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    }
    return 0;
}
/* localdecomp:end func_L08_0039E658 */

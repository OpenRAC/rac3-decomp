#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L03_003B5C78 */
#include "vu0.h"

typedef struct {
    vu0_v4 end;
    vu0_v4 start;
    f32 speed;
    s32 kind;
    f32 progress;
    void *ring;
    s32 joint;
} RingProjectileVars;


extern s32 moby_state_entered(void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 ring_game_fail(void *);
extern void moby_remove(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void ring_game_add_hit(void *);
extern void ring_projectile_draw(void *);
extern void ring_projectile_burst(void *, s32, s32, s32);

/* Update of a ring projectile (class 0x1C04): moves it from the inner joint toward its lane
   joint, failing the round if a hazard arrives, and bursting on arrival. In state 2 (collected)
   it counts a hit and is removed. */
void ring_projectile_update(struct Moby *moby) {
    RingProjectileVars *vars = moby->pvar;
    vu0_v4 path;
    vu0_v4 burst_pos;

    switch (moby->state) {
    case 0:
        {
            s32 j;
            vu0_v4 *v;
            /* BUG: both branches do the same. */
            if (moby_state_entered(moby)) {
                j = vars->joint;
                v = &vars->start;
            } else {
                j = vars->joint;
                v = &vars->start;
            }
            moby_point_position(vars->ring, j, v);
        }
        moby_point_position(vars->ring, vars->joint + 0x20, &vars->end);
        vars->progress += vars->speed;
        vec_sub_ba(&path, &vars->end, &vars->start);
        vec_set_length(&path, &path, vars->progress);
        vec_add_ba(&moby->position, &vars->start, &path);
        moby->rotation.x = angle_add(moby->rotation.x, 0.034906585f);
        moby->rotation.y = angle_add(moby->rotation.y, 0.034906585f);
        moby->rotation.z = angle_add(moby->rotation.z, 0.034906585f);
        mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation.x);
        if (vec_distance_xy(&moby->position, vars) <= vars->speed * 0.88f) {
            if (vars->kind == 0 && moby->parent != 0 && ((struct Moby *)moby->parent)->oclass == 0x1AE0) {
                ring_game_fail(moby->parent);
                vars->kind += 3;
                return;
            }
            burst_pos = moby->position;
            ring_projectile_burst(&burst_pos, 100, 0x88202020, 0x88208020);
            moby_remove(moby);
        } else if (damage_queue_get(moby, 0x10000, 0) != 0) {
            moby_remove(moby);
        } else {
            moby->hit = 0xFF;
            draw_callback2_add(ring_projectile_draw, moby);
        }
        break;
    case 1:
        moby->collision = 0;
        moby->rotation.x = angle_add(moby->rotation.x, 0.034906585f);
        moby->rotation.y = angle_add(moby->rotation.y, 0.034906585f);
        moby->rotation.z = angle_add(moby->rotation.z, 0.034906585f);
        draw_callback2_add(ring_projectile_draw, moby);
        break;
    case 4:
        moby_set_state(moby, 0, -1);
        break;
    case 2:
        if (moby->parent != 0 && ((struct Moby *)moby->parent)->oclass == 0x1AE0) {
            ring_game_add_hit(moby->parent);
        }
        moby_remove(moby);
        break;
    case 3:
        break;
    }
}
/* localdecomp:end func_L03_003B5C78 */

/* localdecomp:start func_L03_003B5EF8 */
#include "vu0.h"

extern struct ContainerCollLineResult container_coll_line_result[];
extern f32 ring_projectile_spawn_probe_length;
__asm__(".extern D_L03_001DEA08, 4");
extern f32 ring_projectile_model_scale;
__asm__(".extern D_L03_001DEA0C, 4");
extern s32 ring_projectile_particle_emitter;
extern f32 ring_projectile_pulse_start_target;
__asm__(".extern D_L03_001DE9FC, 4");
extern f32 ring_projectile_pulse_start_size;
__asm__(".extern D_L03_001DEA00, 4");
extern s32 ring_projectile_emitter_created;
__asm__(".extern D_L03_001DE9F8, 4");
extern void ring_projectile_particle_update(void);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern u8 *moby_spawn(s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 hit_kind;
} RingProjectileSpawnVarsView2;


/* Spawns a ring projectile (class 0x1C04) of the given kind on a lane, unless a blocker or
   hazard is still in the way near the start, and creates the shared particle emitter on first
   use. Kinds 0, 3 and 6 have no model. */
u8 *ring_projectile_spawn(struct Moby *source_moby, s32 joint, s32 kind, f32 speed) {
    vu0_v4 start, end, path, probe_end;
    u8 collision[0x30];
    struct RingProjectileVars *owner_vars = source_moby->pvar;
    RingProjectileSpawnMoby *projectile;
    RingProjectileSpawnVars *vars;

    moby_point_position(owner_vars->moby, joint, &start);
    moby_point_position(owner_vars->moby, joint + 0x20, &end);
    vec_sub_ba(&path, &end, &start);
    vec_set_length(&path, &path, ring_projectile_spawn_probe_length);
    vec_add_ab(&probe_end, &start, &path);
    damage_info_fill_unpushed(collision, source_moby, 0, 0.0f);
    ((struct FireballDamage *)collision)->oclass = source_moby->oclass;
    if (coll_line(&start, &probe_end, 0, source_moby, collision)) {
        if (container_coll_line_result->hit && ((struct Moby *)container_coll_line_result->hit)->oclass == 0x1C06)
            return 0;
        if (kind == 0 || kind == 3 || kind == 6) {
            struct Moby *hit = container_coll_line_result->hit;
            if (hit && hit->oclass == 0x1C04) {
                s32 hit_kind = ((RingProjectileSpawnVarsView2 *)hit->pvar)->hit_kind;
                if (hit_kind == 0 || hit_kind == 3 || hit_kind == 6) return 0;
            }
        }
    }
    projectile = (RingProjectileSpawnMoby *)moby_spawn(0x1C04, 0x80);
    if (projectile) {
        projectile->update_dist = 0xFF;
        projectile->in_view = 1;
        projectile->draw_dist = 0x40;
        projectile->scale *= ring_projectile_model_scale;
        projectile->owner = source_moby;
        vars = projectile->state;
        if (kind == 0 || kind == 3 || kind == 6) {
            projectile->in_view = 0;
            projectile->mode_flags |= 1;
        } else {
            projectile->in_view = 1;
            projectile->mode_flags &= 0xFFFE;
        }
        projectile->collision = ((RingProjectileSpawnMobyUnk24 *)projectile->pclass)->collision;
        vars->kind = kind;
        vars->speed = speed * 0.020000001f;
        vars->joint = joint;
        vars->unk_38 = ring_projectile_pulse_start_size;
        vars->unk_3C = ring_projectile_pulse_start_target;
        vars->unk_28 = 0;
        vars->unk_34 = 0;
        vars->start = start;
        vars->end = end;
        vars->moby = owner_vars->moby;
        projectile->pos = vars->start;
    }
    if (ring_projectile_emitter_created == 0) {
        ring_projectile_emitter_created = 1;
        particle_emitter_init((u8 *)&ring_projectile_particle_emitter, 0x19, 0x11, 2.1f, 2, ring_projectile_particle_update);
    }
    return (u8 *)projectile;
}
/* localdecomp:end func_L03_003B5EF8 */

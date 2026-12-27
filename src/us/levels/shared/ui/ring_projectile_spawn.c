#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L03_003B4310 */
#include "vu0.h"

extern struct ContainerCollLineResult container_coll_line_result_us[];
extern f32 D_L03_001DEA48_003B4310;
__asm__(".extern D_L03_001DEA48_003B4310, 4");
extern f32 D_L03_001DEA4C_003B4310;
__asm__(".extern D_L03_001DEA4C_003B4310, 4");
extern s32 ring_projectile_emitter_us;
extern f32 D_L03_001DEA3C_003B4310;
__asm__(".extern D_L03_001DEA3C_003B4310, 4");
extern f32 D_L03_001DEA40_003B4310;
__asm__(".extern D_L03_001DEA40_003B4310, 4");
extern s32 ring_projectile_emitter_ready_us;
__asm__(".extern D_L03_001DEA38, 4");
extern void ring_projectile_particle_update_us(void);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern u8 *moby_spawn_us(s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 hit_kind;
} RingProjectileSpawnVarsView;


/* Spawns a ring projectile (class 0x1C04) of the given kind on a lane, unless a blocker or hazard
   is still in the way near the start, and creates the shared particle emitter on first use. Kinds
   0, 3 and 6 have no model. */
u8 *ring_projectile_spawn_us(struct Moby *self, s32 joint, s32 kind, f32 speed) {
    vu0_v4 start, end, delta, point;
    u8 collision[0x30];
    struct RingProjectileVars *owner = self->pvar;
    RingProjectileSpawnMoby *object;
    RingProjectileSpawnVars *state;

    moby_point_position_us(owner->moby, joint, &start);
    moby_point_position_us(owner->moby, joint + 0x20, &end);
    vec_sub_ba(&delta, &end, &start);
    vec_set_length_us(&delta, &delta, D_L03_001DEA48_003B4310);
    vec_add_ab(&point, &start, &delta);
    damage_info_fill_unpushed(collision, self, 0, 0.0f);
    ((struct FireballDamage *)collision)->oclass = self->oclass;
    if (coll_line_us(&start, &point, 0, self, collision)) {
        if (container_coll_line_result_us->hit && ((struct Moby *)container_coll_line_result_us->hit)->oclass == 0x1C06)
            return 0;
        if (kind == 0 || kind == 3 || kind == 6) {
            struct Moby *hit = container_coll_line_result_us->hit;
            if (hit && hit->oclass == 0x1C04) {
                s32 hit_kind = ((RingProjectileSpawnVarsView *)hit->pvar)->hit_kind;
                if (hit_kind == 0 || hit_kind == 3 || hit_kind == 6) return 0;
            }
        }
    }
    object = (RingProjectileSpawnMoby *)moby_spawn_us(0x1C04, 0x80);
    if (object) {
        object->update_dist = 0xFF;
        object->in_view = 1;
        object->draw_dist = 0x40;
        object->scale *= D_L03_001DEA4C_003B4310;
        object->owner = self;
        state = object->state;
        if (kind == 0 || kind == 3 || kind == 6) {
            object->in_view = 0;
            object->mode_flags |= 1;
        } else {
            object->in_view = 1;
            object->mode_flags &= 0xFFFE;
        }
        object->collision = ((RingProjectileSpawnMobyUnk24 *)object->pclass)->collision;
        state->kind = kind;
        state->speed = speed * 0.016666668f;
        state->joint = joint;
        state->unk_38 = D_L03_001DEA40_003B4310;
        state->unk_3C = D_L03_001DEA3C_003B4310;
        state->unk_28 = 0;
        state->unk_34 = 0;
        state->start = start;
        state->end = end;
        state->moby = owner->moby;
        object->pos = state->start;
    }
    if (ring_projectile_emitter_ready_us == 0) {
        ring_projectile_emitter_ready_us = 1;
        particle_emitter_init((u8 *)&ring_projectile_emitter_us, 0x1E, 0x14, 2.1f, 2, ring_projectile_particle_update_us);
    }
    return (u8 *)object;
}
/* localdecomp:end func_L03_003B4310 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/enemies_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);

/* declared by functions of L01_003B2F80.c, which this file was cut from */

/* localdecomp:start func_L01_003B7BF8 */
extern void **class_vtable_get(s32 a0, s32 a1, s32 a2);

typedef struct {
    /* 0x000 */ u8 pad_00[0x11C];
    /* 0x11C */ s32 tracked;
} EnemySpawnerTrackedValueSpawner;

/*
 * Returns the value that the spawned class's kind-6 interface gives for the first spawned moby, or
 * 0 with none. Probably that moby's health for the HUD.
 */
f32 enemy_spawner_tracked_value(struct Moby *self) {
    EnemySpawnerTrackedValueSpawner *spawner = self->pvar;
    void **iface = class_vtable_get(*(s32 *)spawner, 6, 4);
    s32 tracked = spawner->tracked;
    if (tracked == 0) {
        return 0.0f;
    }
    return ((f32 (*)(s32))*iface)(tracked);
}
/* localdecomp:end func_L01_003B7BF8 */

/* localdecomp:start func_L01_003B7C48 */
extern void inactive_controller_start(s32 a0);
/* Update of an inactive controller moby: sets it up in state 0 and sets mode bit 1 while in
   state 1. */
void inactive_controller_update(struct Moby *self) {
    struct VarsRecord *vars = self->pvar;
    if (self->state == 0) {
        ((void (*)(struct Moby *self, u8 *a1))inactive_controller_start)(self, vars);
    }
    if (self->state == 1) {
        self->mode_flags |= 2;
    }
}
/* localdecomp:end func_L01_003B7C48 */

/* localdecomp:start func_L01_003B7C98 */
/* Setup for the controller above: enters state 1. */
void inactive_controller_start(s32 self) {
    moby_set_state(self, 1, -1);
}
/* localdecomp:end func_L01_003B7C98 */

/* localdecomp:start func_L01_003B7CB8 */
#include "vu0.h"
/* Another user of the projectile trail and impact record from `projectile_update_trail_impact`. */


extern f32 frame_load_ratio_l01;
extern f32 frame_load;
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 4");
extern u8 *coll_hit_moby[];
extern u8 zero_vector[] __attribute__((section(".sdata")));

/* Update of a lobbed shot in state 1: spins it, moves it by the velocity in its pvars and trails
   embers and sparks. When it hits something or its timer runs out it applies damage, throws
   blast pieces and removes itself. */
void lobbed_shot_update(struct Moby *self)
{
    extern f32 angle_add(f32, f32);
    extern f32 vec_length(void *);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern s32 random_next(void);
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void ball_damage(void *, s32, void *, void *, f32);
    extern s32 coll_sphere_push(f32, void *, s32, void *);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32,
                                f32, f32, f32, f32, f32);
    extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void blast_pieces_spawn(struct Moby *, void *, f32 *, f32, f32,
                                s32, s32, s32, f32, f32, f32, f32,
                                s32, f32, s32, s32, s32, u8, s32);
    struct {
        vu0_v4 predicted;
        EnemySpawnerTrackedValueView hit;
    } frame;
    struct Moby *moby;
    struct LobbedShot2Vars *velocity;
    f32 rotation;
    f32 load;
    f32 speed;
    s32 busy;
    s32 line_hit;

    velocity = self->pvar;
    if (self->state != 1) {
        return;
    }

    moby = self;
    rotation = angle_add(moby->rotation.x, 0.12566371f);
    load = frame_load_ratio_l01;
    moby->rotation.x = rotation;
    vec_add_ba(&frame.predicted, &self->position, velocity);
    busy = load > 0.9f || frame_load > 0.9f;
    if (busy == 0 || (frame_counter & 1) == 0) {
        speed = vec_length(velocity);
        *(vu0_q *)&frame.hit.unk_20.v = 0;
        frame.hit.unk_20.v.x = rand_range(-1.0f, 1.0f);
        frame.hit.unk_20.v.y = rand_range(-1.0f, 1.0f);
        frame.hit.unk_20.v.z = rand_range(-1.0f, 1.0f);
        frame.hit.unk_10.v = frame.hit.unk_20.v;
        vec_set_length(&frame.hit.unk_10.v, &frame.hit.unk_10.v,
                      rand_range(0.04f, 0.08f) * 0.020000001f);
        vec_scale(&frame.hit.pos, velocity, rand_range(0.2f, 0.99f));
        vec_add_ba(&frame.hit.unk_10.v, &frame.hit.unk_10.v, &frame.hit.pos);
        vec_set_length(&frame.hit.pos, velocity, rand_range(0.0f, 1.0f) * speed);
        vec_add_ab(&frame.hit.pos, &frame.hit.pos, &self->position);
        particle_spawn_ember(&self->position, &frame.hit.unk_10.v, 6, 0x7F,
                         0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        *(vu0_q *)&frame.hit.unk_20.v = 0;
        frame.hit.unk_20.v.z = 0.01f;
        vec_rotate_by_matrix(&frame.hit.unk_20.v, &frame.hit.unk_20.v, self->matrix);
        vec_rotate_axis(&frame.hit.unk_20.v, &frame.hit.unk_20.v, self->matrix,
                      rand_angle());
        if (random_next() & 1) {
            particle_spawn_trailing_spark(&frame.hit.pos, &frame.hit.unk_20.v,
                             0x4F007FFF, 0x1FFFFFFF, 0xB, 1, 25000.0f);
        }
    }

    damage_info_fill(&frame.hit.pos, self->parent, 0x10001,
                     velocity->damage, velocity);
    frame.hit.unk_10.record.class_id = self->oclass;
    vec_sub_ab(&frame.hit.pos, &self->position, &self->parent->position);
    frame.hit.pos.z = 0.0f;
    vec_set_length(&frame.hit.pos, &frame.hit.pos, 2.0000002f);
    frame.hit.pos.w = 5627.9248f;
    frame.hit.unk_10.record.type = 4;
    frame.hit.unk_20.record.flags |= 1;

    line_hit = coll_line(&self->position, &frame.predicted, 0,
                       self->parent, &frame.hit);
    if (line_hit != 0
        || coll_sphere_push(0.3f, &self->position, 1, self->parent) != 0
        || timer_tick(velocity->unk_10) != 0) {
        struct Moby *target = coll_hit_moby[0];

        if (target != 0) {
            if (target == self->parent) {
                self->position = frame.predicted;
                return;
            }
            if (target->oclass != 0x4E) {
                ball_damage(&self->position, 0, self->parent, &frame.hit, 0.5f);
            }
            blast_pieces_spawn(self, zero_vector, 0, 0.0f, 0.0f,
                             0, 2, 10, 0.0f, 0.0f, 9.0f, 0.666f,
                             -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_remove(self);
        } else {
            blast_pieces_spawn(self, zero_vector, 0, 0.0f, 0.0f,
                             0, 2, 8, 0.0f, 0.0f, 9.0f, 0.5f,
                             -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_remove(self);
        }
    } else {
        self->position = frame.predicted;
    }
}
/* localdecomp:end func_L01_003B7CB8 */

LINKER_REMNANT("asm/levels", func_L01_003B8188);

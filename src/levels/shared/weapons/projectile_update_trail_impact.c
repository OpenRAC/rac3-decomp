#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_003036D8 */
/* rac2's twin is projectile_update_trail_impact (OpenRAC/rac2-decomp, L09_002B7238-g8.c): the same one
   stack struct (predicted position, then the collision record), and the explosion vector declared in
   .sdata, so its address is one insn while the hit-object global stays split (this file is split mode). */

extern f32 frame_load_ratio_l01;
extern f32 frame_load;
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 4");
extern u8 *coll_hit_moby[];
extern u8 zero_vector[] __attribute__((section(".sdata")));

/* Update of a shot: moves it by its velocity, sheds sparks and embers (every other frame only
   when the load gauges are high), and on hitting something, or when its lifetime ends, damages
   what is there, throws blast pieces and removes itself. */
void projectile_update_trail_impact(struct Moby *self) {
    extern f32 angle_add(f32, f32);
    extern f32 vec_length(void *);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern s32 random_next(void);
    extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern s32 coll_sphere_push(f32, void *, s32, void *);
    extern s32 timer_tick(void *);
    extern void ball_damage(void *, s32, void *, void *, f32);
    extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
    extern s32 moby_play_sound(s32, s32, void *);
    struct {
        vu0_v4 p;
        ProjectileUpdateTrailImpactView q;
    } f;
    struct ProjectileUpdateTrailImpactVars *pvars;
    struct Moby *target;
    u8 *owner;
    vu0_v4 *next_position;
    s32 high_load;
    s32 hit_found;
    f32 speed;
    f32 roll;
    f32 load;

    pvars = self->pvar;
    if (self->state != 0) {
        return;
    }
    roll = angle_add(self->rotation.x, 0.12566371f);
    load = frame_load_ratio_l01;
    self->rotation.x = roll;
    vec_add_ba(&f.p, &self->position, pvars);
    high_load = load > 0.9f || frame_load > 0.9f;
    if (high_load == 0 || (frame_counter & 1) == 0) {
        speed = vec_length(pvars);
        *(vu0_q *)&f.q.unk_20.v = 0;
        f.q.unk_20.v.x = rand_range(-1.0f, 1.0f);
        f.q.unk_20.v.y = rand_range(-1.0f, 1.0f);
        f.q.unk_20.v.z = rand_range(-1.0f, 1.0f);
        f.q.unk_10.v = f.q.unk_20.v;
        vec_set_length(&f.q.unk_10.v, &f.q.unk_10.v, rand_range(0.04f, 0.08f) * 0.020000001f);
        vec_scale(&f.q.pos, pvars, rand_range(0.2f, 0.99f));
        vec_add_ba(&f.q.unk_10.v, &f.q.unk_10.v, &f.q.pos);
        vec_set_length(&f.q.pos, pvars, rand_range(0.0f, 1.0f) * speed);
        vec_add_ab(&f.q.pos, &f.q.pos, &self->position);
        particle_spawn_ember(&self->position, &f.q.unk_10.v, 6, 0x7F, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        *(vu0_q *)&f.q.unk_20.v = 0;
        f.q.unk_20.v.z = 0.01f;
        vec_rotate_by_matrix(&f.q.unk_20.v, &f.q.unk_20.v, self->matrix);
        vec_rotate_axis(&f.q.unk_20.v, &f.q.unk_20.v, self->matrix, rand_angle());
        if (random_next() & 1) {
            particle_spawn_trailing_spark(&f.q.pos, &f.q.unk_20.v, 0x4F007FFF, 0x1FFFFFFF, 0xB, 1, 25000.0f);
        }
    }
    damage_info_fill(&f.q.pos, pvars->owner, 0x10001, pvars->damage, pvars);
    f.q.unk_10.r.h1A = self->oclass;
    vec_sub_ab(&f.q.pos, &self->position, (u8 *)pvars->owner + 0x10);
    f.q.pos.z = 0.0f;
    vec_set_length(&f.q.pos, &f.q.pos, 2.0000002f);
    f.q.unk_10.r.b18 = 4;
    f.q.pos.w = 5627.9248f;
    f.q.unk_20.r.flags |= 1;
    owner = pvars->owner;
    next_position = &f.p;
    moby_list_coll_on();
    hit_found = coll_line(&self->position, next_position, 0, owner, &f.q);
    if (hit_found != 0) {
        target = coll_hit_moby[0];
        if (target != 0 && target->oclass == 0x186D && target->state != 2 && target->state != 5) {
            target->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit_found != 0 || coll_sphere_push(0.3f, &self->position, 1, pvars->owner) != 0
        || timer_tick(pvars->unk_38) != 0) {
        struct Moby *hit_moby = coll_hit_moby[0];

        if (hit_moby != 0) {
            if (hit_moby == pvars->owner) {
                self->position = f.p;
                return;
            }
            if (hit_moby->oclass != 0x4E) {
                ball_damage(&self->position, 0, pvars->owner, &f.q, 0.5f);
            }
            blast_pieces_spawn(self, zero_vector, 0, 0.0f, 0.0f, 0, 2, 0xA, 0.0f, 0.0f, 9.0f, 0.666f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_play_sound(0, 0, self);
            moby_remove(self);
        } else {
            blast_pieces_spawn(self, zero_vector, 0, 0.0f, 0.0f, 0, 2, 8, 0.0f, 0.0f, 9.0f, 0.5f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_play_sound(0, 0, self);
            moby_remove(self);
        }
    } else {
        self->position = f.p;
    }
}
/* localdecomp:end func_L01_003036D8 */

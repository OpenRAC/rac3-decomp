#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_003034C0 */
/* rac2's twin is projectile_update_trail_impact (OpenRAC/rac2-decomp, L09_002B7238-g8.c): the same one
   stack struct (predicted position, then the collision record), and the explosion vector declared in
   .sdata, so its address is one insn while the hit-object global stays split (this file is split mode). */

extern f32 frame_load_ratio_l01_us;
extern f32 frame_load_veldin_us;
extern s32 D_L01_001DFBC0_003034C0;
__asm__(".extern D_L01_001DFBC0_003034C0, 4");
extern u8 *coll_hit_moby_us[];
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));

/* Update of a shot: moves it by its velocity, sheds sparks and embers (every other frame only
   when the load gauges are high), and on hitting something, or when its lifetime ends, damages
   what is there, throws blast pieces and removes itself. */
void projectile_update_trail_impact_us(struct Moby *self) {
    extern f32 angle_add_us(f32, f32);
    extern f32 vec_length_us(void *);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern s32 random_next_us(void);
    extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern s32 coll_sphere_push(f32, void *, s32, void *);
    extern s32 timer_tick_us(void *);
    extern void ball_damage_us(void *, s32, void *, void *, f32);
    extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    struct {
        vu0_v4 p;
        ProjectileUpdateTrailImpactView q;
    } f;
    struct ProjectileUpdateTrailImpactVars *st;
    struct Moby *target;
    u8 *owner;
    vu0_v4 *pp;
    s32 flag;
    s32 hit;
    f32 len;
    f32 rot;
    f32 d;

    st = self->pvar;
    if (self->state != 0) {
        return;
    }
    rot = angle_add_us(self->rotation.x, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    d = frame_load_ratio_l01_us;
    self->rotation.x = rot;
    vec_add_ba(&f.p, &self->position, st);
    flag = d > 0.9f || frame_load_veldin_us > 0.9f;
    if (flag == 0 || (D_L01_001DFBC0_003034C0 & 1) == 0) {
        len = vec_length_us(st);
        *(vu0_q *)&f.q.unk_20.v = 0;
        f.q.unk_20.v.x = rand_range_us(-1.0f, 1.0f);
        f.q.unk_20.v.y = rand_range_us(-1.0f, 1.0f);
        f.q.unk_20.v.z = rand_range_us(-1.0f, 1.0f);
        f.q.unk_10.v = f.q.unk_20.v;
        vec_set_length_us(&f.q.unk_10.v, &f.q.unk_10.v, rand_range_us(0.04f, 0.08f) * NTSC_FRAME_TIME);
        vec_scale_us(&f.q.pos, st, rand_range_us(0.2f, 0.99f));
        vec_add_ba(&f.q.unk_10.v, &f.q.unk_10.v, &f.q.pos);
        vec_set_length_us(&f.q.pos, st, rand_range_us(0.0f, 1.0f) * len);
        vec_add_ab(&f.q.pos, &f.q.pos, &self->position);
        particle_spawn_ember_us(&self->position, &f.q.unk_10.v, 7, 0x7F, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
        *(vu0_q *)&f.q.unk_20.v = 0;
        f.q.unk_20.v.z = 0.01f;
        vec_rotate_by_matrix_us(&f.q.unk_20.v, &f.q.unk_20.v, self->matrix);
        vec_rotate_axis_us(&f.q.unk_20.v, &f.q.unk_20.v, self->matrix, rand_angle_us());
        if (random_next_us() & 1) {
            particle_spawn_trailing_spark(&f.q.pos, &f.q.unk_20.v, 0x4F007FFF, 0x1FFFFFFF, 0xD, 1, 25000.0f);
        }
    }
    damage_info_fill(&f.q.pos, st->owner, 0x10001, st->damage, st);
    f.q.unk_10.r.h1A = self->oclass;
    vec_sub_ab(&f.q.pos, &self->position, (u8 *)st->owner + 0x10);
    f.q.pos.z = 0.0f;
    vec_set_length_us(&f.q.pos, &f.q.pos, 1.66666675f);
    f.q.unk_10.r.b18 = 4;
    f.q.pos.w = 5627.9248f;
    f.q.unk_20.r.flags |= 1;
    owner = st->owner;
    pp = &f.p;
    moby_list_coll_on();
    hit = coll_line_us(&self->position, pp, 0, owner, &f.q);
    if (hit != 0) {
        target = coll_hit_moby_us[0];
        if (target != 0 && target->oclass == 0x186D && target->state != 2 && target->state != 5) {
            target->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0 || coll_sphere_push(0.3f, &self->position, 1, st->owner) != 0
        || timer_tick_us(st->unk_38) != 0) {
        struct Moby *mob = (struct Moby *)coll_hit_moby_us[0];

        if (mob != 0) {
            if ((u8 *)mob == st->owner) {
                self->position = f.p;
                return;
            }
            if (mob->oclass != 0x4E) {
                ball_damage_us(&self->position, 0, st->owner, &f.q, 0.5f);
            }
            blast_pieces_spawn_us(self, zero_vector_us_l01, 0, 0.0f, 0.0f, 0, 2, 0xA, 0.0f, 0.0f, 9.0f, 0.666f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_play_sound_us(0, 0, self);
            moby_remove_us(self);
        } else {
            blast_pieces_spawn_us(self, zero_vector_us_l01, 0, 0.0f, 0.0f, 0, 2, 8, 0.0f, 0.0f, 9.0f, 0.5f, -1, 0.0f, 0, 1, -1, 0, 0x1010001);
            moby_play_sound_us(0, 0, self);
            moby_remove_us(self);
        }
    } else {
        self->position = f.p;
    }
}
/* localdecomp:end func_L01_003034C0 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_particles_records.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"

extern float rand_angle_us(void);

/* localdecomp:start func_L16_003E6748 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x18];
    u8 *target;
    u8 pad1C[4];
    vu0_v4 position;
} KerwanBossShotHit;

extern s32 D_L16_001DF65C_003E6748;
extern f32 D_L16_001DF660_003E6748;
extern s32 D_L16_001DF664;
extern f32 D_L16_001DF668;
extern f32 kerwan_boss_shot_max_step_us;
extern f32 kerwan_boss_shot_hit_radius_us;
extern f32 D_L16_001DF674;
__asm__(".extern D_L16_001DF65C_003E6748, 4");
__asm__(".extern D_L16_001DF660_003E6748, 4");
__asm__(".extern D_L16_001DF664, 4");
__asm__(".extern D_L16_001DF668, 4");
__asm__(".extern D_L16_001DF66C, 4");
__asm__(".extern D_L16_001DF670, 4");
__asm__(".extern D_L16_001DF674, 4");
extern u8 *D_L16_001E98D8_003E6748[];
extern KerwanBossShotHit D_L16_001E98C0_003E6748;
extern u8 *D_L16_001ED940_003E6748[];
extern u8 *D_L16_00220734_003E6748[];
extern struct Hero hero_us;
extern u8 *hero_moby[];

extern f32 angle_add_us(f32, f32);
extern f32 vec_length_us(void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern f32 rand_range_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 rand_angle_us(void);
extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern s32 moby_moving_collision_us(u8 *);
extern s32 func_L01_0032FE90_003E6748(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void agent_end(struct Moby *);
extern void moby_remove_us(void *);

/* Update of a homing shot: steers towards a moving target point with a capped step, leaves ember
   and line particles, and explodes on a collision, on arrival or after a maximum age, damaging
   what it touches. */
void kerwan_boss_shot_update_us(struct Moby *self) {
    struct KerwanBossShotVars *d;
    vu0_v4 v90;
    vu0_v4 dir;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 rot;
    f32 half;
    f32 lim;
    f32 rad;
    s32 done;
    s32 target;
    s32 hit;
    struct Moby *o;
    struct Particle *part;
    struct HeroMobyRecord *cls;
    u8 **pp;
    vu0_q qpos, qvel;

    d = self->pvar;
    done = 0;
    target = 0;
    __asm__("lqc2 %0, %1" : "=j"(qpos) : "m"(self->position));
    __asm__("lqc2 %0, %1" : "=j"(qvel) : "m"(d->unk_10));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qpos) : "j"(qpos), "j"(qvel));
    __asm__("sqc2 %1, %0" : "=m"(self->position) : "j"(qpos));
    vec_add_ba(&((KerwanBossShotUpdateKerwanBossShotVars *)d)->unk_00, &((KerwanBossShotUpdateKerwanBossShotVars *)d)->unk_00, &d->unk_10);
    d->angle = angle_add_us(d->angle, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    {
        vu0_q qd;
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(d->unk_00));
        __asm__("lqc2 %0, %1" : "=j"(qpos) : "m"(self->position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qd), "j"(qpos));
        __asm__("sqc2 %1, %0" : "=m"(dir) : "j"(qd));
    }
    half = vec_length_us(&dir) * 0.5f;
    if (half < 0.2f) {
        done = 1;
    }
    lim = (f32)d->counter / 10.0f;
    /* MIN(`kerwan_boss_shot_max_step_us`, MIN(half, lim)), a min macro expanded: retail evaluates the inner one twice */
    lim = kerwan_boss_shot_max_step_us < (half < lim ? half : lim) ? kerwan_boss_shot_max_step_us : (half < lim ? half : lim);
    lim = lim * d->unk_28;
    qzero(&v90);
    v90.z = lim;
    vec_rotate_axis_us(&v90, &v90, &dir, d->angle);
    vec_add_ab(&v90, &v90, &((KerwanBossShotUpdateKerwanBossShotVars *)d)->unk_00);
    vec_sub_ba(&dir, &v90, &self->position);
    vec_set_length_us(&dir, &dir, D_L16_001DF660_003E6748);
    self->rotation.z = fast_atan2_us(dir.x, dir.y);
    self->rotation.y = -fast_atan2_us(vec_length_xy_us(&dir), dir.z);
    vec_add_ba(&self->position, &self->position, &dir);
    *(vu0_q *)&pos = 0;
    pos.x = rand_range_us(-1.0f, 1.0f);
    pos.y = rand_range_us(-1.0f, 1.0f);
    pos.z = rand_range_us(-1.0f, 1.0f);
    vel = pos;
    vec_set_length_us(&vel, &vel, rand_range_us(0.1f, 0.2f) * NTSC_FRAME_TIME);
    vec_set_length_us(&pos, &dir, -rand_range_us(0.0016666668f, NTSC_FRAME_TIME));
    vec_add_ba(&vel, &vel, &pos);
    vec_add_ab(&vel, &vel, &d->unk_10);
    vec_set_length_us(&pos, &dir, rand_range_us(0.0f, D_L16_001DF660_003E6748));
    vec_add_ab(&pos, &pos, &self->position);
    part = particle_spawn_ember_us(&pos, &vel, 0x3C, 0x7F, 0x606060, 3, 40000.0f, 1000.0f, 1.0f, -0.0002f, 0.0f);
    if (part != 0) {
        u8 c = D_L16_00220734_003E6748[0][0];
        part->blend = 0x44;
        part->texture = c;
    }
    particle_spawn_ember_us(&self->position, &vel, 6, 0x7F, 0xB0B0B0, 3, 40000.0f, 1000.0f, 1.0f, -0.0004f, 0.0f);
    *(vu0_q *)&rot = 0;
    rot.z = 0.02f;
    vec_rotate_by_matrix_us(&rot, &rot, self->matrix);
    vec_rotate_axis_us(&rot, &rot, self->matrix, rand_angle_us());
    particle_spawn_trailing_spark(&pos, &rot, 0x4F007FFF, 0x1FFFFFFF, 5, 1, 20000.0f);
    rad = kerwan_boss_shot_hit_radius_us;
    moby_list_coll_on();
    hit = coll_sphere_push(&self->position, 0, self, rad);
    if (hit != 0) {
        o = D_L16_001E98D8_003E6748[0];
        if (o != 0 && o->oclass == 0x186D && o->state != 2 && o->state != 5) {
            o->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        u8 *q = D_L16_001E98C0_003E6748.target;
        if (q == 0 || q != (u8 *)self->parent) {
            self->position = D_L16_001E98C0_003E6748.position;
            done = 1;
            if (D_L16_001E98C0_003E6748.target == (u8 *)hero_us.body_moby) {
                target = (s32)hero_us.ground_moby;
            } else if (moby_moving_collision_us(D_L16_001E98C0_003E6748.target) != 0) {
                target = (s32)D_L16_001E98C0_003E6748.target;
            }
        }
    }
    if (++d->counter >= D_L16_001DF65C_003E6748) {
        done = 1;
    }
    if (done) {
        func_L01_0032FE90_003E6748(&self->position, 0, 6, 6, 6, 10, 5, 0, D_L16_001DF674, 0.0f, d->damage, D_L16_001DF668,
                          0, 1, 0, 0, 0, 0, D_L16_001DF664, target, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        cls = hero_moby[0];
        moby_list_coll_on();
        hit = ball_damage_us(&self->position, 1, cls, 0, 2.0f);
        if (hit != 0) {
            o = D_L16_001E98D8_003E6748[0];
            if (o != 0 && o->oclass == 0x186D && o->state != 2 && o->state != 5) {
                o->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit > 0) {
            pp = D_L16_001ED940_003E6748;
            do {
                o = *pp;
                hit--;
                if (o != 0 && o->oclass == 0x1ADA) {
                    agent_end(o);
                }
                pp++;
            } while (hit != 0);
        }
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L16_003E6748 */

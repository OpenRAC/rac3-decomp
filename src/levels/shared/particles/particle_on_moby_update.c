#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_on_moby_update.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct {
    f32 unk00;
    f32 unk04;
    s32 unk08;
    f32 unk0C;
    f32 unk10;
    s32 unk14;
} S_467288_Sub;
typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    s32 unk04;
    u8 unk08;
    u8 unk09;
    s16 unk0A;
    f32 unk0C;
    Vec4 unk10;
    S_467288_Sub sub;
} S_467288;
typedef int s128_467510 __attribute__((mode(TI)));
typedef struct {
    s128_467510 q0;
    f32 f10;
    f32 f14;
    int f18;
} P_467510;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 pos[3];
    s32 unk0C;
    f32 off[3];
    s32 unk1C;
} S_468DC0_Sub;
typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    s32 unk04;
    u8 unk08;
    u8 unk09;
    s16 unk0A;
    f32 unk0C;
    Vec4 unk10;
    S_468DC0_Sub sub;
} DriftParticle;
typedef int u128_469BA0 __attribute__((mode(TI)));
typedef struct {
    f32 f0;
    f32 f4;
    s32 x8;
    f32 fC;
    f32 f10;
} DriftingPuffData;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_469BA0 v10;
    DriftingPuffData q;
} DriftingPuffParticle;
typedef struct {
    f32 v[3];
    s32 x0C;
    f32 x10;
    f32 x14;
    s16 x18;
    s16 x1A;
    s16 x1C;
} S_469D90_Q;
typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    s32 x4;
    u8 x8;
    u8 x9;
    s16 xA;
    f32 xC;
    s128 x10;
    S_469D90_Q q;
} OrbitTrailParticle;
typedef struct {
    f32 *p;
    f32 radius;
    f32 angle;
    f32 speed;
    f32 rise;
    u8 step;
} ParticleOrbit;
typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 pad9[3];
    f32 f12;
    f32 f16;
    f32 pad20;
    f32 f24;
    f32 pad28;
    ParticleOrbit o;
} OrbitingParticle;

extern S_467288 *particle_alloc(s32 size);

/* localdecomp:start func_L01_004702E0 */
typedef struct {
    u8 pad0[0x10];
    s128 pos;
    s8 state;
    u8 pad21[0xC0 - 0x21];
    s128 axis_x;
    s128 axis_y;
    s128 axis_z;
} OnMobyParticleOwner;
typedef struct {
    OnMobyParticleOwner *moby;
    s32 joint;
    f32 camera_pull;
    u8 face_mode;
    u8 spin;
    u8 view_roll;
    u8 scale_alpha;
    s128 offset;
} OnMobyParticleData;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 roll;
    u8 pad9;
    s16 timer;
    f32 size;
    s128 pos;
    OnMobyParticleData a;
} OnMobyParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern vu0_v4 camera_position;

/* Update of the sprite on a moby (particle type 0x59): keeps it at its offset from the moby or
   joint, fades it by how much the chosen axis faces the camera, applies its size rate and spin,
   and pulls it toward the camera. Frees it with the moby or when a non-negative timer runs out. */
void particle_on_moby_update(OnMobyParticle *particle)
{
    OnMobyParticleData *data = &particle->a;
    OnMobyParticleOwner *moby;
    vu0_v4 vecs[4];
    f32 facing;
    f32 max_alpha = 255.0f;

    if (particle->timer >= 0 && timer_tick_short(&particle->timer) != 0) {
        particle_free((Obj *)particle);
        return;
    }
    moby = data->moby;
    if (moby != 0) {
        if (moby->state < 0) {
            particle_free((Obj *)particle);
            return;
        }
        if (data->joint >= 0) {
            moby_joint_matrix(moby, data->joint, vecs);
            vec_rotate_by_matrix(&particle->pos, &data->offset, vecs);
            vec_add_ab(&particle->pos, &particle->pos, &vecs[3]);
            ((f32 *)&particle->pos)[3] = 0.0f;
        } else {
            particle->pos = moby->pos;
            vec_rotate_by_matrix(vecs, &data->offset, &moby->axis_x);
            vec_add_ab(&particle->pos, &particle->pos, vecs);
            if (data->view_roll) {
                vec_sub_ba(&vecs[1], &particle->pos, &camera_position);
                particle->roll = vec3_dot(&vecs[1], (u8 *)&camera_position + 0x20) * 6.0f;
            }
            if (data->face_mode) {
                switch (data->face_mode) {
                case 1:
                    vec_sub_ba(&vecs[2], &particle->pos, &moby->pos);
                    vec_set_length(&vecs[2], &vecs[2], 1.0f);
                    break;
                case 2:
                    *(s128 *)&vecs[2] = moby->axis_x;
                    break;
                case 3:
                    *(s128 *)&vecs[2] = moby->axis_x;
                    vec_neg(&vecs[2], &vecs[2]);
                    break;
                case 4:
                    *(s128 *)&vecs[2] = moby->axis_y;
                    break;
                case 5:
                    *(s128 *)&vecs[2] = moby->axis_y;
                    vec_neg(&vecs[2], &vecs[2]);
                    break;
                case 6:
                    *(s128 *)&vecs[2] = moby->axis_z;
                    break;
                case 7:
                    *(s128 *)&vecs[2] = moby->axis_z;
                    vec_neg(&vecs[2], &vecs[2]);
                    break;
                }
                vec_sub_ba(&vecs[1], &particle->pos, &camera_position);
                vec_set_length(&vecs[1], &vecs[1], 1.0f);
                facing = -vec3_dot(&vecs[1], &vecs[2]);
                facing = facing * 1.25f + 0.05f;
                if (facing < 0.0f) {
                    particle->color &= 0x5FFFFFF;
                } else {
                    if (facing > 1.0f) {
                        facing = 1.0f;
                    }
                    if (data->scale_alpha) {
                        s32 alpha = (f32)((particle->color & 0xFF000000) >> 24) * facing;
                        particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
                    } else {
                        s32 alpha = facing * max_alpha;
                        particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
                    }
                }
            }
        }
    } else {
        particle->pos = data->offset;
    }
    particle->size *= ((f32 *)&data->offset)[3];
    particle->roll += data->spin;
    vec_sub_ba(vecs, &camera_position, &particle->pos);
    vec_set_length(vecs, vecs, data->camera_pull);
    vec_add_ab(&particle->pos, &particle->pos, vecs);
}
/* localdecomp:end func_L01_004702E0 */

/* localdecomp:start func_L01_00470668 */
typedef int Quad_470668 __attribute__((mode(TI)));
typedef struct {
    u8 type;
    s8 flags;
    u8 texture;
    u8 render;
    s32 color;
    u8 fade_frames;
    u8 render2;
    s16 life;
    s32 tail_color;
    Quad_470668 pos;
    vu0_v4 tail_pos;
    Quad_470668 velocity;
} GlareParticle;

extern u8 *glare_textures[];
extern void vec_set_length(void *, void *, f32);

/* Spawns a glare (particle type 0x5A), a white two-ended streak flying with the given velocity;
   w is the gravity. It fades out over its last (life - 12) frames. Returns the particle, or 0. */
GlareParticle *particle_spawn_glare(Quad_470668 *pos, Quad_470668 *velocity, s32 life, f32 gravity)
{
    GlareParticle *particle = ((GlareParticle * (*)(s32))particle_alloc)(0x5A);
    vu0_v4 step;
    Quad_470668 *data_velocity;

    if (particle != 0) {
        particle->color = 0x7FFFFFFF;
        particle->tail_color = 0x7FFFFFFF;
        particle->render2 = 0x22;
        particle->render = 0x48;
        particle->flags = 3;
        data_velocity = &particle->velocity;
        particle->texture = *glare_textures[0];
        *data_velocity = *velocity;
        ((f32 *)data_velocity)[3] = gravity;
        particle->pos = *pos;
        vec_set_length(&step, data_velocity, 0.9f);
        vec_sub_ab(&particle->tail_pos, pos, &step);
        particle->life = life;
        ((f32 *)&particle->pos)[3] = 0.05f;
        ((f32 *)&particle->tail_pos)[3] = 2.0f;
        particle->fade_frames = (u8)particle->life - 12;
    }
    return particle;
}
/* localdecomp:end func_L01_00470668 */

/* localdecomp:start func_L01_00470770 */
#include "vu0.h"
/* vu0_s: a 128-bit struct with TImode, so its "m" operands are TImode MEMs (dependences tracked per offset). */
typedef struct { vu0_q q; } vu0_s;

/* Sets d's x, y and z to a + b. */
/* vec_add_ba4yv(): d = a + b as one statement: lqc2 b, lqc2 a, vadd into a's register, sqc2 (vu0_v4 operands) */
static __inline__ void vec_add_ba4yv(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %4\n\tlqc2 %2, %3\n\tvadd.xyz %2, %2, %1\n\tsqc2 %2, %0" : "=m"(*(vu0_v4 *)d), "=&j"(qb), "=&j"(qa) : "m"(*(vu0_v4 *)a), "m"(*(vu0_v4 *)b));
}

/* Sets d's x, y and z to a - b. */
/* vec_sub_ba4y(): d = a - b as one statement: lqc2 b, lqc2 a, vsub into a's register, sqc2 (vu0_s operands) */
static __inline__ void vec_sub_ba4y(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %4\n\tlqc2 %2, %3\n\tvsub.xyz %2, %2, %1\n\tsqc2 %2, %0" : "=m"(*(vu0_s *)d), "=&j"(qb), "=&j"(qa) : "m"(*(vu0_s *)a), "m"(*(vu0_s *)b));
}
extern s32 timer_tick_short(s16 *);
extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern u8 *glare_textures[];
typedef struct {
    u8 b0, b1, b2, b3;
    u32 color;
    u8 fade_frames, b9;
    s16 life;
    u32 tail_color;
    vu0_v4 pos;
    vu0_v4 tail_pos;
    vu0_v4 velocity;
} P_470770;
/* Update of the glare (particle type 0x5A): picks one of two textures, moves the head by the
   velocity under gravity, trails the tail 0.9 units behind and fades both ends near the end of
   its life. */
void particle_glare_update(P_470770 *particle) {
    vu0_v4 old_pos, trail, prev_pos;
    f32 *velocity = (f32 *)&particle->velocity;
    s32 alpha;
    if (timer_tick_short(&particle->life)) {
        particle_free((Obj *)particle);
        return;
    }
    particle->b2 = glare_textures[0][rand_below(2)];
    old_pos = particle->pos;
    vec_copy(&prev_pos, &old_pos);
    vec_add_ba4yv(&particle->pos, &particle->pos, &particle->velocity);
    vec_sub_ba4y(&trail, &particle->pos, &prev_pos);
    vec_set_length(&trail, &trail, 0.9f);
    vec_sub_ab(&particle->tail_pos, &particle->pos, &trail);
    particle->tail_pos.w = 2.0f;
    velocity[2] -= velocity[3];
    if (particle->life < particle->fade_frames) {
        alpha = (s32)((f32)particle->life / (f32)particle->fade_frames * 127.0f);
        particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
        particle->tail_color = (alpha << 24) | (particle->tail_color & 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_00470770 */

#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/camera_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_003E1B68 */
#include "vu0.h"
extern struct CollResult coll_result_us[1];
extern struct ParticleTypeTextures particle_type_textures_us[1];
extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern f32 sticking_beacon_spin_degrees_us;
extern u32 D_L01_001DF68C, D_L01_001DF690;


__asm__(".extern D_L01_001DF688, 4");
__asm__(".extern D_L01_001DF68C, 4");
__asm__(".extern D_L01_001DF690, 4");
/* Update of a thrown moby that sticks where it lands. In flight it falls, spins and collides (the
   hero excluded); hitting surface type 0, 1 or 11 (probably water) on the way down makes a splash
   and removes it. Once stuck it follows the moby it hit and draws a beam, and it emits sparkles
   throughout. */
void moby_sticking_beacon_update_us(struct Moby *m) {
    extern s32 timer_tick_us(void *);
    extern void moby_anim_cut_us(void *, s32, s32);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern f32 angle_add_us(f32, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 collision_hit_material_us(void);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern f32 rand_angle_us(void);
    extern f32 rand_range_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern void particle_spawn_falling_us(void *, void *, s32, s32);
    extern void fade_object_remove(void);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern void vec3_cross_us(f32 *, f32 *, f32 *);
    extern void matrix_to_angles_us(void *, void *);
    extern f32 rand_range_signed_us(f32, f32);
    extern void moby_point_position_us(void *, s32, void *);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern void draw_callback_add(void (*)(u8 *), void *);
    extern void moby_sticking_beacon_draw_beam(u8 *);
    vu0_v4 temp, vector, a, b, c, normal;
    struct MobyStickingBeaconVars *v = m->pvar;
    struct MobyStickingBeaconHero *hero; struct Particle *p;
    s32 state, i, j, life, angleStep, joint, next, size;
    f32 angle, speed;
    if (m->state == 0) {
        if (timer_tick_us(v->unk_20)) {
            fade_object_remove();
            return;
        }
        moby_anim_cut_us(m, 0, 0);
        temp = m->position;
        projectile_curve_update(v->unk_2C, v, 0);
        projectile_gravity(&m->position, v, 0.00305555575f);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(m->position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(v->velocity));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(m->position) : "j"(qa));
        }
        m->rotation.z = angle_add_us(m->rotation.z, sticking_beacon_spin_degrees_us * DEG_TO_RAD(1.0f));
        hero_us.body_moby->collision = 0;

        if (coll_sphere_push(&m->position, 0, m, 0.2f)) {
            struct MobyStickingBeaconRecord *h = (struct MobyStickingBeaconRecord *)hero_us.body_moby;
            h->unk_98 = ((MobyStickingBeaconRecordUnk24 *)h->unk_24)->unk_10;
            state = collision_hit_material_us();
            if (((u32)state < 2 || state == 11) && v->velocity.z < 0.0f) {
                qzero(&v->velocity);
                v->velocity.z = -0.0250000022f;
                vector.x = m->position.x;
                vector.y = m->position.y;
                vector.z = coll_result_us[0].pos.z;
                {
                    u8 *q = fx_ring_spawn_level(&vector, 3, 2.0f, 1.025f);
                    if (q != 0) q[0x23] = 0x70;
                }
                for (i = 0; i < 16; i++) {
                    angle = rand_angle_us();
                    speed = rand_range_us(0.0f, 0.0500000045f);
                    a.x = fast_cos_us(angle) * speed;
                    a.y = fast_sin_us(angle) * speed;
                    a.z = rand_range_us(0.0500000045f, 0.108333342f);
                    life = rand_int_us(90, 120);
                    particle_spawn_falling_us(&vector, &a, rand_below_us(2), life);
                }
                fade_object_remove();
                return;
            }
            if (coll_result_us[0].moby != 0) {
                v->owner = coll_result_us[0].moby;
                *(vu0_q *)&v->anchor = ((MobyStickingBeaconVarsOwner *)v->owner)->unk_10;
            }
            {
            f32 *pn = (f32 *)&normal;
            f32 *pb = (f32 *)&b;
            m->position = coll_result_us[0].pos;
            vec_scale_us(pn, (f32 *)&coll_result_us[0].normal, 0.0009765625f);
            vec_set_length_us(pn, pn, 1.0f);
            vec3_cross_us((f32 *)&c, &m->matrix[0].x, pn);
            vec_set_length_us((f32 *)&c, (f32 *)&c, 1.0f);
            vec3_cross_us(pb, pn, (f32 *)&c);
            matrix_to_angles_us(pb, &m->rotation);
            }
            m->state = 1;
        }
        hero = (struct MobyStickingBeaconHero *)hero_us.body_moby;
        hero->unk_98 = ((MobyStickingBeaconRatchetUnk24 *)hero->unk_24)->unk_10;
    }
    for (j = 0; j < 1; j++) {
        angleStep = rand_range_signed_us(2.0f, 5.0f);
        joint = rand_int_us(1, 3);
        next = joint + 1;
        if (joint == 3) next = 1;
        moby_point_position_us(m, joint, &a);
        moby_point_position_us(m, next, &b);
        vec3_lerp_us(&temp, &a, &b, rand_range_us(0.0f, 1.0f));
        c = temp;
        c.z += 1.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(&vector)) : "m"(*(vu0_v4 *)(&c)), "m"(*(vu0_v4 *)(&temp)) : "vf1", "vf2");
        vec_set_length_us((f32 *)&vector, (f32 *)&vector, rand_range_us(1.5f, 2.0f) * NTSC_FRAME_TIME);
        size = (rand_int_us(10, 15));
        particle_spawn_sprite_us(&temp, &vector, size, D_L01_001DF68C, angleStep, 0x7F, 0x7F, 46200.0f, 4200.0f, -0.000833333354f, 1);
        angleStep = -(angleStep * 2);
        size = (rand_int_us(10, 15));
        p = particle_spawn_sprite_us(&temp, &vector, size, D_L01_001DF690, angleStep, 0x30, 0x30, 184800.0f, 8400.0f, -0.000833333354f, 0);
        if (p != 0) p->texture = particle_type_textures_us[0].texture[0];
    }
    if (m->state == 1) {
        m->scale = m->pclass->scale * 1.6f;
        if (m->cur_seq != 0) moby_anim_blend_us(m, 0, 0, 10);
        if (m->anim_flags & 2) *(s32 *)&m->anim_speed = 0;
        if ((u8 *)(void *)v->owner != 0) {
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)(&temp)) : "m"(*(vu0_v4 *)&((MobyStickingBeaconVarsOwner *)v->owner)->unk_10), "m"(v->anchor) : "vf1", "vf2");
            *(vu0_q *)&v->anchor = ((MobyStickingBeaconVarsOwner *)v->owner)->unk_10;
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(m->position) : "m"(m->position), "m"(*(vu0_v4 *)(&temp)) : "vf1", "vf2");
        }
        draw_callback_add(moby_sticking_beacon_draw_beam, m);
    }
}
/* localdecomp:end func_L01_003E1B68 */

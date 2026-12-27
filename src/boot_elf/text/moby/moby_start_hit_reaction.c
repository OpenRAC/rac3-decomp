#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_start_hit_reaction.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/enemy.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3C4D90.c's earlier functions (tools/port_from_us.py) */
extern f32 vec_length(s32 a);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void matrix_transpose_rotation();
void matrix_transpose_rotation(MobySpaceMatrix *, void *);
void vec_rotate_by_matrix(void *, void *, MobySpaceMatrix *);
extern void vec_scale(f32 *, void *, f32);
extern void gravity_direction();
extern void vec_set_length(s32, s32, f32);

extern s32 gravity_is_local;
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern void steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
extern f32 vec_length_xy(f32 *);
extern f32 vec_moby_space_z(s32, s32, s32);
extern s32 moby_pick_reaction_sequence();
extern void moby_get_reaction_values();
extern f32 fast_atan2(f32, f32);
extern void angle_add(f32, f32);
extern void set_vector_length_xy(void);
/* localdecomp:start func_003C5A98 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);


/* Starts a moby's knockback reaction of the given kind: picks an animation and its speeds from
   the class data (or the fallbacks in knock), blends to it, and computes the launch velocity
   from the hit direction, under either gravity type. Returns 0 if no animation fits. */
s32 moby_start_hit_reaction(struct Moby *moby, struct HitReaction *knock, f32 *hit_dir, s32 kind, s32 seq) {
    u8 cc[2];
    f32 m30[4] __attribute__((aligned(16)));
    f32 m40[4] __attribute__((aligned(16)));
    f32 m50[4] __attribute__((aligned(16)));
    f32 speed;
    f32 up_speed;
    f32 c;
    f32 d;
    f32 ee;
    f32 f;
    f32 g;
    s32 picked_seq;
    s32 have_anim;
    f32 *t;

    t = ((KnockbackMobyData *)moby->pvar)->unk_1C;
    if (seq != -1) {
        picked_seq = seq;
    }
    c = knock->hit_acceleration;
    d = knock->hit_fall_acceleration;
    speed = knock->hit_speed;
    up_speed = knock->hit_up_speed;
    g = knock->damping;
    if (t != 0) {
        knock->probe_range = *t;
        knock->probe_offset = *t;
    }
    knock->idle_ticks = 0;
    have_anim = 1;
    switch (kind) {
    case 1:
    default:
        have_anim = 0;
        knock->pulse.to[0] = 0xFF;
        break;
    case 2:
        knock->pulse.to[0] = 0xFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->light_hit_key);
            moby_anim_blend(moby, seq, knock->light_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 0, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->light_hit_key)) {
            moby_anim_blend(moby, picked_seq, knock->light_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (!moby_pick_reaction_sequence(moby, 1, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->light_hit_key)) {
            if (knock->light_hit_sequence != 0xFF) {
                speed *= 0.5f;
                up_speed *= 0.5f;
                ee = knock->hit_frames[0];
                f = knock->hit_frames[1];
                moby_anim_blend(moby, knock->light_hit_sequence, knock->light_hit_key, 2);
                moby->anim_time = moby->anim_step;
            } else {
                have_anim = 0;
            }
        }
        break;
    case 3:
        knock->pulse.to[0] = 0xFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->heavy_hit_key);
            moby_anim_blend(moby, seq, knock->heavy_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 1, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->heavy_hit_key)) {
            moby_anim_blend(moby, picked_seq, knock->heavy_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 0, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->heavy_hit_key)) {
            moby_anim_blend(moby, picked_seq, knock->heavy_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (knock->heavy_hit_sequence != 0xFF) {
            speed *= 0.75f;
            up_speed *= 0.75f;
            ee = knock->hit_frames[2];
            f = knock->hit_frames[3];
            moby_anim_blend(moby, knock->heavy_hit_sequence, knock->heavy_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else {
            have_anim = 0;
        }
        break;
    case 6:
        knock->pulse.to[0] = 0xFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0]);
            moby_anim_blend(moby, picked_seq, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 5, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0])) {
            moby_anim_blend(moby, picked_seq, 0, 2);
            moby->anim_time = moby->anim_step;
        } else {
            have_anim = 0;
        }
        break;
    case 4:
        knock->pulse.to[0] = 0xFF;
        knock->flags |= 1;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->death_key);
            moby_anim_blend(moby, picked_seq, knock->death_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 3, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->death_key)) {
            moby_anim_blend(moby, picked_seq, knock->death_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (knock->death_sequence != 0xFF) {
            ee = knock->death_stop_frame;
            f = knock->death_end_frame;
            moby_anim_blend(moby, knock->death_sequence, knock->death_key, 2);
            moby->anim_time = moby->anim_step;
        } else {
            have_anim = 0;
        }
        break;
    case 5:
        knock->pulse.to[0] = 0xFF;
        knock->flags |= 2;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (seq != -1) {
            moby_get_reaction_values(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1]);
            moby_anim_blend(moby, picked_seq, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 4, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1])) {
            moby_anim_blend(moby, picked_seq, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (knock->launched_death_sequence != 0xFF) {
            speed *= 1.5f;
            up_speed *= 1.5f;
            ee = knock->death_stop_frame;
            f = knock->death_end_frame;
            moby_anim_blend(moby, knock->launched_death_sequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else {
            have_anim = 0;
        }
        knock->rotation.x = 0.125663713f;
        knock->rotation.y = 0.50265485f;
        break;
    }
    moby_hit_flash_start_front(moby, knock);
    if (have_anim) {
        if (kind != 1) {
            if (gravity_is_local != 0) {
                f32 s = vec_moby_space_z((s32)moby, (s32)hit_dir, 0);
                if (s < 1.0f) s = 1.0f;
                gravity_direction(&moby->position, m30, 0);
                vec_set_length((s32)m50, (s32)hit_dir, -1.0f);
                vec_pack_scaled_bytes(m50, &knock->turn_target);
                {
                    f32 t = vec3_dot(m30, hit_dir);
                    vec_set_length((s32)m40, (s32)m30, t);
                }
                {
                    vu0_q x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)hit_dir));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Vec4f *)m40));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)hit_dir) : "j"(x));
                }
                if (vec_length((s32)hit_dir) < 1.0f) {
                    vec_set_length((s32)hit_dir, (s32)hit_dir, 1.0f);
                }
                vec_scale(&knock->velocity, hit_dir, speed);
                vec_set_length((s32)m40, (s32)m30, -up_speed * s);
                {
                    vu0_q x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)&knock->velocity.x));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Vec4f *)m40));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)&knock->velocity.x) : "j"(x));
                }
            } else {
                steer_reaction_direction(moby, hit_dir, hit_dir, 5.0f, 0.7853982f, 4.0f);
                if (vec_length_xy(hit_dir) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))set_vector_length_xy)(hit_dir, hit_dir, 1.0f);
                }
                if (hit_dir[2] < 1.0f) {
                    hit_dir[2] = 1.0f;
                }
                knock->velocity.x = hit_dir[0] * speed;
                knock->velocity.y = hit_dir[1] * speed;
                knock->velocity.z = hit_dir[2] * up_speed;
                knock->turn_target = ((f32 (*)(f32, f32))angle_add)(fast_atan2(hit_dir[0], hit_dir[1]), 3.1415901f);
            }
            if (knock->keeps_speed != 0 && kind < 4) {
                knock->acceleration = 0.0f;
                knock->fall_acceleration = 0.0f;
                knock->stop_frame = -1.0f;
                knock->end_frame = -1.0f;
            } else {
                knock->stop_frame = ee;
                knock->end_frame = f;
                knock->acceleration = c;
                knock->fall_acceleration = d;
                knock->damping = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C5A98 */

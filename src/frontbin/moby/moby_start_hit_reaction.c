#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_start_hit_reaction.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/enemy.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern f32 vec_moby_space_z(s32 a, s32 b, s32 c);

extern s32 front_special_gravity;
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern void steer_reaction_direction(void *, f32 *, f32 *, f32, f32, f32);
extern f32 vec_length_xy(f32 *);
extern s32 moby_pick_reaction_sequence();
extern void moby_get_reaction_values();
extern f32 fast_atan2(f32, f32);
extern void set_vector_length_xy(void);
/* localdecomp:start func_003C56E0 */
/* the copy of `moby_start_hit_reaction` */
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vec_set_length(s32, s32, f32) __asm__("func_0038CF68");
extern f32 vec_length(s32) __asm__("func_0038CEA8");
extern void vec_scale(f32 *, void *, f32) __asm__("func_0038CE20");


/* Starts a moby's reaction to a hit of the given kind: picks an animation sequence (the one
   given, a random one of that kind, or the record's default), blends to it, and sets the
   knock-back velocity and facing from direction. Returns 1 if a reaction was started. Same code
   as `moby_start_hit_reaction`. */
s32 moby_start_hit_reaction(struct Moby *moby, struct HitReaction *reaction, f32 *direction, s32 kind, s32 sequence) {
    u8 cc[2];
    f32 down[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 reversed[4] __attribute__((aligned(16)));
    f32 speed;
    f32 up_speed;
    f32 c;
    f32 d;
    f32 ee;
    f32 f;
    f32 g;
    s32 chosen_sequence;
    s32 started;
    f32 *t;

    t = ((KnockbackMobyData *)moby->pvar)->unk_1C;
    if (sequence != -1) {
        chosen_sequence = sequence;
    }
    c = reaction->hit_acceleration;
    d = reaction->hit_fall_acceleration;
    speed = reaction->hit_speed;
    up_speed = reaction->hit_up_speed;
    g = reaction->damping;
    if (t != 0) {
        reaction->probe_range = *t;
        reaction->probe_offset = *t;
    }
    reaction->idle_ticks = 0;
    started = 1;
    switch (kind) {
    case 1:
    default:
        started = 0;
        reaction->pulse.to[0] = 0xFF;
        break;
    case 2:
        reaction->pulse.to[0] = 0xFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->light_hit_key);
            moby_anim_blend(moby, sequence, reaction->light_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 0, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->light_hit_key)) {
            moby_anim_blend(moby, chosen_sequence, reaction->light_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (!moby_pick_reaction_sequence(moby, 1, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->light_hit_key)) {
            if (reaction->light_hit_sequence != 0xFF) {
                speed *= 0.5f;
                up_speed *= 0.5f;
                ee = reaction->hit_frames[0];
                f = reaction->hit_frames[1];
                moby_anim_blend(moby, reaction->light_hit_sequence, reaction->light_hit_key, 2);
                moby->anim_time = moby->anim_step;
            } else {
                started = 0;
            }
        }
        break;
    case 3:
        reaction->pulse.to[0] = 0xFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->heavy_hit_key);
            moby_anim_blend(moby, sequence, reaction->heavy_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 1, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->heavy_hit_key)) {
            moby_anim_blend(moby, chosen_sequence, reaction->heavy_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 0, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->heavy_hit_key)) {
            moby_anim_blend(moby, chosen_sequence, reaction->heavy_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (reaction->heavy_hit_sequence != 0xFF) {
            speed *= 0.75f;
            up_speed *= 0.75f;
            ee = reaction->hit_frames[2];
            f = reaction->hit_frames[3];
            moby_anim_blend(moby, reaction->heavy_hit_sequence, reaction->heavy_hit_key, 2);
            moby->anim_time = moby->anim_step;
        } else {
            started = 0;
        }
        break;
    case 6:
        reaction->pulse.to[0] = 0xFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0]);
            moby_anim_blend(moby, chosen_sequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 5, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0])) {
            moby_anim_blend(moby, chosen_sequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else {
            started = 0;
        }
        break;
    case 4:
        reaction->pulse.to[0] = 0xFF;
        reaction->flags |= 1;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->death_key);
            moby_anim_blend(moby, chosen_sequence, reaction->death_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 3, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &reaction->death_key)) {
            moby_anim_blend(moby, chosen_sequence, reaction->death_key, 2);
            moby->anim_time = moby->anim_step;
        } else if (reaction->death_sequence != 0xFF) {
            ee = reaction->death_stop_frame;
            f = reaction->death_end_frame;
            moby_anim_blend(moby, reaction->death_sequence, reaction->death_key, 2);
            moby->anim_time = moby->anim_step;
        } else {
            started = 0;
        }
        break;
    case 5:
        reaction->pulse.to[0] = 0xFF;
        reaction->flags |= 2;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (sequence != -1) {
            moby_get_reaction_values(moby, sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1]);
            moby_anim_blend(moby, chosen_sequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (moby_pick_reaction_sequence(moby, 4, &chosen_sequence, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1])) {
            moby_anim_blend(moby, chosen_sequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else if (reaction->launched_death_sequence != 0xFF) {
            speed *= 1.5f;
            up_speed *= 1.5f;
            ee = reaction->death_stop_frame;
            f = reaction->death_end_frame;
            moby_anim_blend(moby, reaction->launched_death_sequence, 0, 2);
            moby->anim_time = moby->anim_step;
        } else {
            started = 0;
        }
        reaction->rotation.x = 0.125663713f;
        reaction->rotation.y = 0.50265485f;
        break;
    }
    moby_hit_flash_start_front(moby, reaction);
    if (started) {
        if (kind != 1) {
            if (front_special_gravity != 0) {
                f32 s = vec_moby_space_z((s32)moby, (s32)direction, 0);
                if (s < 1.0f) s = 1.0f;
                func_003C5180_003C56E0(&moby->position, down, 0);
                vec_set_length((s32)reversed, (s32)direction, -1.0f);
                vec_pack_scaled_bytes(reversed, &reaction->turn_target);
                {
                    f32 t = vec3_dot(down, direction);
                    vec_set_length((s32)offset, (s32)down, t);
                }
                {
                    vu0_q x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)direction));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Vec4f *)offset));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)direction) : "j"(x));
                }
                if (vec_length((s32)direction) < 1.0f) {
                    vec_set_length((s32)direction, (s32)direction, 1.0f);
                }
                vec_scale(&reaction->velocity.x, direction, speed);
                vec_set_length((s32)offset, (s32)down, -up_speed * s);
                {
                    vu0_q x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Vec4f *)&reaction->velocity.x));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Vec4f *)offset));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(Vec4f *)&reaction->velocity.x) : "j"(x));
                }
            } else {
                steer_reaction_direction(moby, direction, direction, 5.0f, 0.7853982f, 4.0f);
                if (vec_length_xy(direction) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))set_vector_length_xy)(direction, direction, 1.0f);
                }
                if (direction[2] < 1.0f) {
                    direction[2] = 1.0f;
                }
                reaction->velocity.x = direction[0] * speed;
                reaction->velocity.y = direction[1] * speed;
                reaction->velocity.z = direction[2] * up_speed;
                reaction->turn_target = angle_add(fast_atan2(direction[0], direction[1]), 3.1415901f);
            }
            if (reaction->keeps_speed != 0 && kind < 4) {
                reaction->acceleration = 0.0f;
                reaction->fall_acceleration = 0.0f;
                reaction->stop_frame = -1.0f;
                reaction->end_frame = -1.0f;
            } else {
                reaction->stop_frame = ee;
                reaction->end_frame = f;
                reaction->acceleration = c;
                reaction->fall_acceleration = d;
                reaction->damping = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C56E0 */

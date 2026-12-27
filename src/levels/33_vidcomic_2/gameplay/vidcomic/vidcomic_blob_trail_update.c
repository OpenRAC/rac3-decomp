#include "common.h"
#include "names/levels/data_33.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_2.h"
#include "structs/moby.h"
#include "structs/vidcomic_2_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L33_00353970 */
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 rand_color_between(s32, s32);
extern s32 vidcomic_point_in_view(void *, f32);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void color_unpack_floats(void *, s32);
extern void color_pack_dithered(void *, void *);
extern f32 moby_target_size(struct Moby *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern u8 vidcomic_glob_split_cross_axis[];
extern u8 vidcomic_spitter_coll_result[];
extern s32 frame_counter;
extern u8 *particle_texture_table __attribute__((section(".data")));
extern f32 vidcomic_blob_goo_burst_speed[2];
__asm__(".extern D_L33_001DDAE0, 8");
extern f32 vidcomic_blob_goo_burst_velocity_scale;
__asm__(".extern D_L33_001DD964, 4");
extern f32 vidcomic_blob_goo_spawn_radius;
__asm__(".extern D_L33_001DDC14, 4");
extern f32 vidcomic_blob_goo_hit_velocity_scale;
__asm__(".extern D_L33_001DDC18, 4");
extern s32 vidcomic_blob_goo_color_a;
__asm__(".extern D_L33_001DDC1C, 4");
extern s32 vidcomic_blob_goo_color_b;
__asm__(".extern D_L33_001DDC20, 4");
extern f32 vidcomic_blob_goo_size_max;
__asm__(".extern D_L33_001DDC28, 4");
extern f32 vidcomic_blob_goo_size_min;
__asm__(".extern D_L33_001DDC2C, 4");
extern f32 vidcomic_blob_goo_creep_speed;
__asm__(".extern D_L33_001DDC38, 4");
extern s32 vidcomic_blob_goo_stuck_texture;
__asm__(".extern D_L33_001DDC44, 4");
extern f32 vidcomic_blob_goo_gravity;
__asm__(".extern D_L33_001DDC50, 4");
extern s32 vidcomic_blob_goo_test_frame_mask;
__asm__(".extern D_L33_001DDC54, 4");
extern f32 vidcomic_blob_goo_collision_radius;
__asm__(".extern D_L33_001DDC58, 4");
extern f32 vidcomic_blob_goo_spread_angle;
__asm__(".extern D_L33_001DDC5C, 4");
extern f32 vidcomic_blob_goo_speed_variation;


__asm__(".extern D_L33_001DDC60, 4");

/* Particle update for goo thrown off a splitting blob: flies with gravity until it hits
   something, then sticks, shrinks and fades, follows the moby it stuck to and creeps towards a
   point above its origin. */
void vidcomic_blob_goo_particle_update(struct VidcomicBlobGooRecord2 *particle, struct VidcomicBlobGooRecord *data) {
    vu0_v4 color;
    vu0_v4 target;
    vu0_v4 step;
    struct Moby *owner;
    struct VidcomicBlobVars *pvars;
    struct Moby *stuck_to;
    s32 frames_left;
    s32 active;

    if (data == 0) return;
    owner = data->owner;
    pvars = owner->pvar;
    active = data->active;
    if (owner == 0) return;
    if (active == 0) return;

    if (data->unk_0A & 1) {
        f32 angle;
        f32 radius;
        u8 state;

        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        radius = vidcomic_blob_goo_spawn_radius * owner->bsphere.w * rand_range(0.0f, 1.0f) * 0.0009765625f;
        moby_point_position(owner, 2, &particle->color_10);
        color.x = fast_cos(angle) * radius;
        color.z = fast_sin(angle) * radius;
        color.y = 0.0f;
        vec_add_ab(&particle->color_10, &particle->color_10, &color);
        state = owner->state;
        if (state == 2 || state == 4) {
            qzero(&target);
            target.x = pvars->unk_60.x * vidcomic_blob_goo_hit_velocity_scale;
            target.z = pvars->unk_60.z * vidcomic_blob_goo_hit_velocity_scale;
            vec_scale(&target, &target, rand_range(1.0f - vidcomic_blob_goo_speed_variation, vidcomic_blob_goo_speed_variation + 1.0f));
            vec_rotate_axis(&target, &target, vidcomic_glob_split_cross_axis, rand_range(-vidcomic_blob_goo_spread_angle, vidcomic_blob_goo_spread_angle));
            data->position_x = target.x;
            data->position_z = target.z;
        } else if (state == 0x42) {
            f32 k;
            vec_set_length(&step, &color, vidcomic_blob_goo_burst_speed[0x1761 - owner->oclass]
                * rand_range(1.0f - vidcomic_blob_goo_speed_variation, vidcomic_blob_goo_speed_variation + 1.0f));
            k = vidcomic_blob_goo_burst_velocity_scale;
            data->position_x = step.x + k * pvars->unk_60.x;
            data->position_z = step.z + k * pvars->unk_60.z;
        }
        if (pvars->timer_A8 != 0) {
            particle->color_4 = 0x80000000;
        } else {
            particle->color_4 = rand_color_between(vidcomic_blob_goo_color_a, vidcomic_blob_goo_color_b);
        }
        particle->unk_0C = rand_range(vidcomic_blob_goo_size_min, vidcomic_blob_goo_size_max);
        data->unk_0C = 0;
    }

    /* The screen and collision tests are spread over frames by the particle's address. */
    if ((frame_counter & vidcomic_blob_goo_test_frame_mask) == (((s32)particle >> 8) & vidcomic_blob_goo_test_frame_mask)) {
        if (vidcomic_point_in_view(&particle->color_10, 1.1f) == 0) {
            particle->frames_left = 0;
        }
        color = particle->color_10;
        color.x += data->position_x;
        color.z += data->position_z;
        if (data->unk_0C == 0 && coll_sphere_push(&particle->color_10, 0, owner, vidcomic_blob_goo_collision_radius) != 0) {
            qzero(&step);
            step.x = data->position_x;
            step.z = data->position_z;
            vec_sub_ab(&target, vidcomic_spitter_coll_result + 0x20, &particle->color_10);
            if (0.0f < vec3_dot(&target, &step)) {
                struct Moby *hit_moby;
                data->unk_0C = 1;
                particle->unk_08 = data->unk_0E;
                particle->unk_02 = particle_texture_table[vidcomic_blob_goo_stuck_texture];
                hit_moby = ((struct VidcomicSpitterCollResult *)vidcomic_spitter_coll_result)->hit_moby;
                data->hit_moby = hit_moby;
                if (hit_moby != 0) {
                    data->position_x = hit_moby->position.x;
                    data->position_z = hit_moby->position.z;
                }
            }
        }
    }

    if (data->unk_0C == 0) {
        data->position_z += vidcomic_blob_goo_gravity;
        particle->color_10.x += data->position_x;
        particle->color_10.z += data->position_z;
        {
            f32 angle = fast_atan2(data->position_x, data->position_z);
            particle->frames_left += 1;
            particle->unk_08 = (1.0f - angle / 6.2831855f) * 256.0f;
        }
        return;
    }

    stuck_to = data->hit_moby;
    if ((particle->color_4 & 0xFFFFFF) == 0) {
        particle->frames_left = 0;
    }
    frames_left = particle->frames_left;
    particle->unk_0C *= (f32)frames_left / (f32)(frames_left + 1);
    color_unpack_floats(&color, particle->color_4);
    frames_left = particle->frames_left;
    vec_scale(&color, &color, (f32)frames_left / (f32)(frames_left + 1));
    color_pack_dithered(&particle->color_4, &color);
    if (stuck_to == 0) return;
    particle->color_10.x += stuck_to->position.x - data->position_x;
    data->position_x = stuck_to->position.x;
    particle->color_10.z += stuck_to->position.z - data->position_z;
    data->position_z = stuck_to->position.z;
    if (stuck_to->state >= 0xFD) {
        particle->frames_left = 0;
    }
    target = stuck_to->position;
    target.z += moby_target_size(stuck_to);
    vec_sub_ba(&step, &target, &particle->color_10);
    if (vec_length(&step) < vidcomic_blob_goo_creep_speed) {
        particle->color_10 = target;
        return;
    }
    vec_set_length(&step, &step, vidcomic_blob_goo_creep_speed);
    vec_add_ab(&particle->color_10, &particle->color_10, &step);
}
/* localdecomp:end func_L33_00353970 */

/* localdecomp:start func_L33_00353EF0 */
extern f32 vec_distance(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);


typedef struct {
    u8 pad0[3];
    u8 unk_03;
    s32 color;
    u8 pad8[2];
    s16 frames_left;
    s32 end_color;
    vu0_v4 tail;
    vu0_v4 head;
} VidcomicBlobTrailParticle;

typedef struct {
    u8 *moby;
    u8 pad4[4];
    u8 lifetime;
    u8 flags;
    u8 padA[2];
    f32 last_x;
} VidcomicBlobTrailData;

extern u8 vidcomic_blob_trail_emitter[] __attribute__((section(".sdata")));
extern f32 vidcomic_blob_trail_width[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDC98, 8");
extern s32 vidcomic_blob_trail_start_color;
__asm__(".extern D_L33_001DDC64, 4");
extern s32 vidcomic_blob_trail_end_color;
__asm__(".extern D_L33_001DDC68, 4");
extern f32 vidcomic_blob_trail_head_width;
__asm__(".extern D_L33_001DDC6C, 4");
extern f32 vidcomic_blob_trail_settled_head_width;
__asm__(".extern D_L33_001DDC70, 4");
extern f32 vidcomic_blob_trail_max_length_ratio;
__asm__(".extern D_L33_001DDC78, 4");
extern f32 vidcomic_blob_trail_y_offset_step;
__asm__(".extern D_L33_001DDC84, 4");
extern f32 vidcomic_blob_trail_settle_rate;
__asm__(".extern D_L33_001DDC88, 4");
extern f32 vidcomic_blob_trail_narrow_rate;
__asm__(".extern D_L33_001DDCA8, 4");
extern f32 vidcomic_blob_trail_hold_width;
__asm__(".extern D_L33_001DDCAC, 4");
extern u8 vidcomic_blob_trail_base_lifetime;
__asm__(".extern D_L33_001DDCB0, 1");

/* Particle update for the slime trail a moving splitting blob leaves (probably): a two-ended
   strip on the floor that stretches behind the blob until it is too long or the blob stops, then
   settles and narrows. */
void vidcomic_blob_trail_update(VidcomicBlobTrailParticle *trail, VidcomicBlobTrailData *data) {
    struct Moby *owner;
    u8 *emitter;
    s32 color;
    u8 state;

    if (data == 0) {
        return;
    }
    owner = data->moby;
    emitter = vidcomic_blob_trail_emitter;
    if (owner == 0) {
        return;
    }
    if (owner->oclass < 0x175F) {
        return;
    }
    if (owner->oclass >= 0x1762) {
        return;
    }
    if (emitter == 0) {
        return;
    }
    if (data->flags & 1) {
        f32 edge_x;
        f32 owner_scale;
        f32 start_x;
        f32 width;
        s32 lifetime;

        trail->tail = *(vu0_v4 *)&owner->position;
        owner_scale = owner->bsphere.w;
        edge_x = trail->tail.x;
        if (vidcomic_faces_left(owner)) {
            start_x = edge_x + owner_scale * 0.00024414062f;
        } else {
            start_x = edge_x + -owner_scale * 0.00024414062f;
        }
        trail->tail.x = start_x;
        *(vu0_q *)&trail->head = *(vu0_q *)&trail->tail;
        data->last_x = owner->position.x;
        width = vidcomic_blob_trail_width[0x1761 - owner->oclass];
        trail->tail.w = width;
        lifetime = width / vidcomic_blob_trail_narrow_rate;
        trail->tail.z += width * 0.5f;
        trail->head.z += width * 0.5f;
        data->lifetime = vidcomic_blob_trail_base_lifetime + lifetime / 4;
        trail->frames_left = data->lifetime * 4;
        trail->unk_03 = emitter[0x10];
    }
    color = colour_lerp(vidcomic_blob_trail_start_color, vidcomic_blob_trail_end_color, 1.0f - (trail->frames_left * 0.25f) / data->lifetime);
    trail->end_color = color;
    trail->color = color;
    trail->tail.y += vidcomic_blob_trail_y_offset_step;
    trail->head.y += vidcomic_blob_trail_y_offset_step;
    if (!(data->flags & 2)) {
        f32 length;

        f32 edge_x = owner->position.x;
        if (data->last_x < edge_x) {
            trail->head.x += edge_x - data->last_x;
        } else {
            trail->tail.x += edge_x - data->last_x;
        }
        data->last_x = owner->position.x;
        length = vec_distance(&trail->tail, &trail->head);
        if (vidcomic_blob_trail_max_length_ratio * trail->tail.w < length) {
            data->last_x = 0.0f;
            data->flags |= 2;
        } else {
            state = owner->state;
            if (state != 1 && state != 5 && state != 6 && state != 12 && state != 13 && state != 14) {
                data->last_x = 0.0f;
                data->flags |= 2;
            }
        }
        trail->head.w = vidcomic_blob_trail_head_width;
    } else {
        f32 age;

        f32 settle;
        age = data->last_x + vidcomic_blob_trail_settle_rate;
        if (1.0f < age) {
            settle = 1.0f;
        } else {
            settle = age;
        }
        data->last_x = settle;
        trail->head.w = lerp(vidcomic_blob_trail_head_width, vidcomic_blob_trail_settled_head_width, settle);
    }
    {
        f32 width;
        f32 narrowed;
        f32 new_width;

        if (trail->tail.w > vidcomic_blob_trail_hold_width || trail->frames_left * vidcomic_blob_trail_narrow_rate <= trail->tail.w) {
            narrowed = trail->tail.w - vidcomic_blob_trail_narrow_rate;
            if (narrowed < 0.0f) {
                new_width = 0.0f;
            } else {
                new_width = narrowed;
            }
            width = (trail->tail.w - new_width) * 0.5f;
            trail->tail.w = new_width;
            trail->tail.z -= width;
            trail->head.z -= width;
        }
    }
}
/* localdecomp:end func_L33_00353EF0 */

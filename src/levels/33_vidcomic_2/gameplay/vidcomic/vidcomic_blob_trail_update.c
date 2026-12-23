#include "common.h"
#include "names/levels/data_33.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "vu0.h"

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
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void color_unpack_floats(void *, s32);
extern void color_pack_dithered(void *, void *);
extern f32 moby_target_size(u8 *);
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
void vidcomic_blob_goo_particle_update(u8 *particle, u8 *data) {
    vu0_v4 color;
    vu0_v4 target;
    vu0_v4 step;
    u8 *owner;
    u8 *pvars;
    u8 *stuck_to;
    s32 frames_left;
    s32 active;

    if (data == 0) return;
    owner = *(u8 **)(data + 0);
    pvars = *(u8 **)(owner + 0x68);
    active = *(s32 *)(data + 4);
    if (owner == 0) return;
    if (active == 0) return;

    if (*(u16 *)(data + 0xA) & 1) {
        f32 angle;
        f32 radius;
        u8 state;

        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        radius = vidcomic_blob_goo_spawn_radius * *(f32 *)(owner + 0xC) * rand_range(0.0f, 1.0f) * 0.0009765625f;
        moby_point_position(owner, 2, particle + 0x10);
        color.x = fast_cos(angle) * radius;
        color.z = fast_sin(angle) * radius;
        color.y = 0.0f;
        vec_add_ab(particle + 0x10, particle + 0x10, &color);
        state = owner[0x20];
        if (state == 2 || state == 4) {
            qzero(&target);
            target.x = *(f32 *)(pvars + 0x60) * vidcomic_blob_goo_hit_velocity_scale;
            target.z = *(f32 *)(pvars + 0x68) * vidcomic_blob_goo_hit_velocity_scale;
            vec_scale(&target, &target, rand_range(1.0f - vidcomic_blob_goo_speed_variation, vidcomic_blob_goo_speed_variation + 1.0f));
            vec_rotate_axis(&target, &target, vidcomic_glob_split_cross_axis, rand_range(-vidcomic_blob_goo_spread_angle, vidcomic_blob_goo_spread_angle));
            *(f32 *)(data + 0x10) = target.x;
            *(f32 *)(data + 0x14) = target.z;
        } else if (state == 0x42) {
            f32 k;
            vec_set_length(&step, &color, vidcomic_blob_goo_burst_speed[0x1761 - *(s16 *)(owner + 0xAA)]
                * rand_range(1.0f - vidcomic_blob_goo_speed_variation, vidcomic_blob_goo_speed_variation + 1.0f));
            k = vidcomic_blob_goo_burst_velocity_scale;
            *(f32 *)(data + 0x10) = step.x + k * *(f32 *)(pvars + 0x60);
            *(f32 *)(data + 0x14) = step.z + k * *(f32 *)(pvars + 0x68);
        }
        if (*(s32 *)(pvars + 0xA8) != 0) {
            *(s32 *)(particle + 4) = 0x80000000;
        } else {
            *(s32 *)(particle + 4) = rand_color_between(vidcomic_blob_goo_color_a, vidcomic_blob_goo_color_b);
        }
        *(f32 *)(particle + 0xC) = rand_range(vidcomic_blob_goo_size_min, vidcomic_blob_goo_size_max);
        *(s16 *)(data + 0xC) = 0;
    }

    /* The screen and collision tests are spread over frames by the particle's address. */
    if ((frame_counter & vidcomic_blob_goo_test_frame_mask) == (((s32)particle >> 8) & vidcomic_blob_goo_test_frame_mask)) {
        if (vidcomic_point_in_view(particle + 0x10, 1.1f) == 0) {
            *(s16 *)(particle + 0xA) = 0;
        }
        color = *(vu0_v4 *)(particle + 0x10);
        color.x += *(f32 *)(data + 0x10);
        color.z += *(f32 *)(data + 0x14);
        if (*(s16 *)(data + 0xC) == 0 && coll_sphere_push(particle + 0x10, 0, owner, vidcomic_blob_goo_collision_radius) != 0) {
            qzero(&step);
            step.x = *(f32 *)(data + 0x10);
            step.z = *(f32 *)(data + 0x14);
            vec_sub_ab(&target, vidcomic_spitter_coll_result + 0x20, particle + 0x10);
            if (0.0f < vec3_dot(&target, &step)) {
                u8 *hit_moby;
                *(s16 *)(data + 0xC) = 1;
                particle[8] = data[0xE];
                particle[2] = particle_texture_table[vidcomic_blob_goo_stuck_texture];
                hit_moby = *(u8 **)(vidcomic_spitter_coll_result + 0x18);
                *(u8 **)(data + 0x1C) = hit_moby;
                if (hit_moby != 0) {
                    *(f32 *)(data + 0x10) = *(f32 *)(hit_moby + 0x10);
                    *(f32 *)(data + 0x14) = *(f32 *)(hit_moby + 0x18);
                }
            }
        }
    }

    if (*(s16 *)(data + 0xC) == 0) {
        *(f32 *)(data + 0x14) += vidcomic_blob_goo_gravity;
        *(f32 *)(particle + 0x10) += *(f32 *)(data + 0x10);
        *(f32 *)(particle + 0x18) += *(f32 *)(data + 0x14);
        {
            f32 angle = fast_atan2(*(f32 *)(data + 0x10), *(f32 *)(data + 0x14));
            *(u16 *)(particle + 0xA) += 1;
            particle[8] = (1.0f - angle / 6.2831855f) * 256.0f;
        }
        return;
    }

    stuck_to = *(u8 **)(data + 0x1C);
    if ((*(s32 *)(particle + 4) & 0xFFFFFF) == 0) {
        *(s16 *)(particle + 0xA) = 0;
    }
    frames_left = *(s16 *)(particle + 0xA);
    *(f32 *)(particle + 0xC) *= (f32)frames_left / (f32)(frames_left + 1);
    color_unpack_floats(&color, *(s32 *)(particle + 4));
    frames_left = *(s16 *)(particle + 0xA);
    vec_scale(&color, &color, (f32)frames_left / (f32)(frames_left + 1));
    color_pack_dithered(particle + 4, &color);
    if (stuck_to == 0) return;
    *(f32 *)(particle + 0x10) += *(f32 *)(stuck_to + 0x10) - *(f32 *)(data + 0x10);
    *(f32 *)(data + 0x10) = *(f32 *)(stuck_to + 0x10);
    *(f32 *)(particle + 0x18) += *(f32 *)(stuck_to + 0x18) - *(f32 *)(data + 0x14);
    *(f32 *)(data + 0x14) = *(f32 *)(stuck_to + 0x18);
    if (stuck_to[0x20] >= 0xFD) {
        *(s16 *)(particle + 0xA) = 0;
    }
    target = *(vu0_v4 *)(stuck_to + 0x10);
    target.z += moby_target_size(stuck_to);
    vec_sub_ba(&step, &target, particle + 0x10);
    if (vec_length(&step) < vidcomic_blob_goo_creep_speed) {
        *(vu0_v4 *)(particle + 0x10) = target;
        return;
    }
    vec_set_length(&step, &step, vidcomic_blob_goo_creep_speed);
    vec_add_ab(particle + 0x10, particle + 0x10, &step);
}
/* localdecomp:end func_L33_00353970 */

/* localdecomp:start func_L33_00353EF0 */
extern f32 vec_distance(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00353EF0;

typedef struct {
    u8 pad0[3];
    u8 f3;
    s32 color;
    u8 pad8[2];
    s16 frames_left;
    s32 end_color;
    V_00353EF0 tail;
    V_00353EF0 head;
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
    u8 *owner;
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
    if (*(s16 *)(owner + 0xAA) < 0x175F) {
        return;
    }
    if (*(s16 *)(owner + 0xAA) >= 0x1762) {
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

        trail->tail = *(V_00353EF0 *)(owner + 0x10);
        owner_scale = *(f32 *)(owner + 0xC);
        edge_x = trail->tail.x;
        if (vidcomic_faces_left(owner)) {
            start_x = edge_x + owner_scale * 0.00024414062f;
        } else {
            start_x = edge_x + -owner_scale * 0.00024414062f;
        }
        trail->tail.x = start_x;
        *(vu0_q *)&trail->head = *(vu0_q *)&trail->tail;
        data->last_x = *(f32 *)(owner + 0x10);
        width = vidcomic_blob_trail_width[0x1761 - *(s16 *)(owner + 0xAA)];
        trail->tail.w = width;
        lifetime = width / vidcomic_blob_trail_narrow_rate;
        trail->tail.z += width * 0.5f;
        trail->head.z += width * 0.5f;
        data->lifetime = vidcomic_blob_trail_base_lifetime + lifetime / 4;
        trail->frames_left = data->lifetime * 4;
        trail->f3 = emitter[0x10];
    }
    color = colour_lerp(vidcomic_blob_trail_start_color, vidcomic_blob_trail_end_color, 1.0f - (trail->frames_left * 0.25f) / data->lifetime);
    trail->end_color = color;
    trail->color = color;
    trail->tail.y += vidcomic_blob_trail_y_offset_step;
    trail->head.y += vidcomic_blob_trail_y_offset_step;
    if (!(data->flags & 2)) {
        f32 length;

        f32 edge_x = *(f32 *)(owner + 0x10);
        if (data->last_x < edge_x) {
            trail->head.x += edge_x - data->last_x;
        } else {
            trail->tail.x += edge_x - data->last_x;
        }
        data->last_x = *(f32 *)(owner + 0x10);
        length = vec_distance(&trail->tail, &trail->head);
        if (vidcomic_blob_trail_max_length_ratio * trail->tail.w < length) {
            data->last_x = 0.0f;
            data->flags |= 2;
        } else {
            state = owner[0x20];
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

#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L40_004839F0 */
#include "vu0.h"

extern void compute_moby_joint_matrices(void *, s32, s32);
extern void vec4_scale(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 rand_range_mp(f32, f32);
extern void divide_vector_xyz(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_angle_mp(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void func_0013D590(void *, void *, f32);

/* from rac2-decomp's func_002A99A0 */
/*
 * Picks random points inside the collision shapes (spheres, capsules and boxes, up to 20) of a
 * moby's class, weighted by their volume, for effects such as sparks. A copy of rac2's
 * func_002A99A0.
 * @param density points per unit of volume.
 * @param object the moby.
 * @param limit the most points to make.
 * @param output receives the points.
 * @param mask which shapes may be used (bit per shape).
 * @return how many points were made.
 */
s32 moby_random_points_in_shapes(f32 density, struct Moby *moby, s32 limit, vu0_v4 *output, s32 mask)
{
    f32 volumes[20];
    u8 *shapes[20];
    vu0_v4 center, random, delta, point, jitter;
    struct MobyRandomPointsInShapesData *shape;
    f32 total;
    s32 count, index, last, n, i, kind;
    f32 value;
    {
        struct MobyRandomPointsInShapesData *shape = (struct MobyRandomPointsInShapesData *)moby->pclass->collision;
        if (shape == 0) return 0;
        if (shape->unk_02)
            compute_moby_joint_matrices(moby, shape->unk_02, 0);
        if (shape->unk_04 <= 0) return 0;
        shape = (struct MobyRandomPointsInShapesData *)&shape->center;
        total = 0.0f;
        count = 0;
        index = 0;
        {
            struct MobyRandomPointsInShapesData *data = (struct MobyRandomPointsInShapesData *)&shape->unk_04;
            do {
                s32 kind;
                u32 flags = ((u32 *)data)[-1];
                u32 active;
                last = flags >> 31;
                kind = flags & 255;
                active = flags & 0x20000;
                if (!(((mask >> index) ^ 1) & 1) && active) {
                    shapes[count] = (u8 *)shape;
                    switch (kind) {
                    case 0: case 1: case 2: {
                        f32 radius;
                        if (kind < 2) {
                            center = shape->center;
                            vec4_scale(&center, &center, moby->scale * (1.0f / 1024.0f));
                            radius = center.w;
                        } else {
                            center = *(vu0_v4 *)(0x70000000 + (*(s32 *)(data) << 4));
                            random = shape->center;
                            vec_add_ab(&center, &center, &random);
                            vec_scale(&center, &center, moby->scale * (1.0f / 1024.0f));
                            radius = moby->scale;
                            radius = data->unk_08 * radius * (1.0f / 1024.0f);
                        }
                        volumes[count] = radius * 4.1887903f * radius * radius;
                        break;
                    }
                    case 3: {
                        f32 radius, height;
                        center = shape->center;
                        vec_scale(&center, &center, moby->scale);
                        radius = center.w * moby->scale * (1.0f / 1024.0f);
                        height = *(f32 *)(data);
                        height *= (1.0f / 1024.0f) * moby->scale;
                        volumes[count] = radius * 4.187743186950684f * radius * radius + radius * 1.5707964f * radius * height;
                        break;
                    }
                    case 4: {
                        f32 radius, height;
                        func_0013D590(&center, (void *)(0x70000000 + (*(s16 *)(data) << 4)), moby->scale * (1.0f / 1024.0f));
                        func_0013D590(&random, (void *)(0x70000000 + (data->unk_02 << 4)), moby->scale * (1.0f / 1024.0f));
                        vec_sub_ab(&delta, &center, &random);
                        radius = vec_length(&delta);
                        height = data->unk_08 * moby->scale * (1.0f / 1024.0f);
                        volumes[count] = height * 1.5707964f * height * radius;
                        break;
                    }
                    }
                    total += volumes[count++];
                }
                shape++;
                data++;
                index++;
            } while (!last);
        }
    }
    n = (s32)(density * total + 0.5f);
    if (limit < n) n = limit;
    for (i = 0; i < n; i++) {
        value = rand_range_mp(0.0f, total);
        {
            s32 selected;
            for (selected = 0; selected < count; selected++) {
                if (value < volumes[selected]) break;
                value -= volumes[selected];
            }
            shape = (struct MobyRandomPointsInShapesData *)shapes[selected];
        }
        kind = *(u8 *)shape;
        switch (kind) {
        case 0: case 1: case 2: {
            f32 radius, negative;
            if (kind < 2) {
                center = shape->center;
                vec_scale(&center, &center, moby->scale);
                radius = center.w * moby->scale;
            } else {
                center = *(vu0_v4 *)(0x70000000 + (shape->unk_04 << 4));
                random = shape->center;
                vec_add_ab(&center, &center, &random);
                vec_scale(&center, &center, moby->scale);
                radius = shape->unk_0C * moby->scale;
            }
            radius = radius * (1.0f / 1024.0f);
            negative = -radius;
            divide_vector_xyz(&center, &center, 1024.0f);
            for (;;) {
                random.x = rand_range_mp(negative, radius);
                random.y = rand_range_mp(negative, radius);
                random.z = rand_range_mp(negative, radius);
                if (vec_length(&random) <= radius) {
                    vec_add_ab(&random, &random, &center);
                    vec_rotate_by_matrix(&random, &random, &moby->matrix[0]);
                    vec_add_ba(&output[i], &random, &moby->position);
                    break;
                }
            }
            break;
        }
        case 3: {
            f32 radius, height, a, b, angle;
            center = shape->center;
            vec_scale(&center, &center, moby->scale);
            radius = center.w * moby->scale;
            height = *(f32 *)&shape->unk_04 * moby->scale;
            divide_vector_xyz(&center, &center, 1024.0f);
            radius *= 1.0f / 1024.0f;
            height *= 1.0f / 1024.0f;
            a = sqrt_asm(rand_range_mp(0.0f, radius * radius));
            b = rand_range_mp(0.0f, height);
            angle = rand_angle_mp();
            random.x = fast_cos(angle) * a;
            random.y = fast_sin(angle) * a;
            random.z = b;
            vec_add_ba(&random, &random, &moby->position);
            vec_add_ab(&output[i], &center, &random);
            break;
        }
        case 4: {
            f32 radius, negative;
            struct MobyRandomPointsInShapesData *data = (struct MobyRandomPointsInShapesData *)&shape->unk_04;
            func_0013D590(&center, (void *)(0x70000000 + (*(s16 *)(data) << 4)), moby->scale);
            func_0013D590(&random, (void *)(0x70000000 + (data->unk_02 << 4)), moby->scale);
            vec_sub_ab(&delta, &random, &center);
            vec_scale(&delta, &delta, rand_range_mp(0.0f, 1.0f));
            vec_add_ab(&point, &delta, &center);
            divide_vector_xyz(&point, &point, 1024.0f);
            radius = shape->unk_0C * moby->scale;
            radius *= 1.0f / 1024.0f;
            negative = -radius;
            for (;;) {
                jitter.x = rand_range_mp(negative, radius);
                jitter.y = rand_range_mp(negative, radius);
                jitter.z = rand_range_mp(negative, radius);
                if (vec_length(&jitter) <= radius) {
                    vec_add_ab(&jitter, &jitter, &point);
                    vec_rotate_by_matrix(&jitter, &jitter, &moby->matrix[0]);
                    vec_add_ba(&output[i], &jitter, &moby->position);
                    break;
                }
            }
            break;
        }
        }
    }
    return n;
}
/* localdecomp:end func_L40_004839F0 */

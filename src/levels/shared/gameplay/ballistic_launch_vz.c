#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_00447878 */
#include "vu0.h"
extern f32 vec_length_xy(void *);

/* Gives the vertical launch speed that carries a projectile from a to b's height under gravity
   e, traveling horizontally at speed d; the flight time goes into out if given. Returns 0 when
   the time is 0. */
f32 ballistic_launch_vz(f32 *from, f32 *to, f32 *time_out, f32 speed, f32 gravity) {
    vu0_v4 delta;
    f32 time;

    vec_sub_ab(&delta, to, from);
    time = vec_length_xy(&delta) / speed;
    if (time_out != 0) {
        *time_out = time;
    }
    if (time != 0.0f) {
        return -((from[2] - to[2]) + gravity * (time * time) * 0.5f) / time;
    }
    return 0.0f;
}
/* localdecomp:end func_L01_00447878 */

/* localdecomp:start func_L01_00447938 */
extern void compute_moby_joint_matrices(void *, s32, s32);
extern void vec4_scale(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 rand_range(f32, f32);
extern void divide_vector_xyz(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void func_0012FF10(void *, void *, f32);

/* Fills output with random points, in world space, inside the volumes listed by a moby's class
   (spheres, cylinders and capsules between joints). The number is density times their total
   volume, at most limit; mask selects which volumes count. Returns the number written. */
s32 moby_random_volume_points(f32 density, struct Moby *moby, s32 limit, vu0_v4 *points, s32 mask)
{
    f32 volumes[20];
    u8 *shapes[20];
    vu0_v4 center, random, delta, point, jitter;
    struct MobyRandomVolumePointsData *shape;
    f32 total_volume;
    s32 count, index, last, point_count, i, kind;
    f32 value;
    {
        struct MobyRandomVolumePointsData *shape = (struct MobyRandomVolumePointsData *)moby->pclass->collision;
        if (shape == 0) return 0;
        if (shape->unk_02)
            compute_moby_joint_matrices(moby, shape->unk_02, 0);
        if (shape->unk_04 <= 0) return 0;
        shape = (struct MobyRandomVolumePointsData *)&shape->center;
        total_volume = 0.0f;
        count = 0;
        index = 0;
        {
            struct MobyRandomVolumePointsData *data = (struct MobyRandomVolumePointsData *)&shape->unk_04;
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
                        func_0012FF10(&center, (void *)(0x70000000 + (*(s16 *)(data) << 4)), moby->scale * (1.0f / 1024.0f));
                        func_0012FF10(&random, (void *)(0x70000000 + (data->unk_02 << 4)), moby->scale * (1.0f / 1024.0f));
                        vec_sub_ab(&delta, &center, &random);
                        radius = vec_length(&delta);
                        height = data->unk_08 * moby->scale * (1.0f / 1024.0f);
                        volumes[count] = height * 1.5707964f * height * radius;
                        break;
                    }
                    }
                    total_volume += volumes[count++];
                }
                shape++;
                data++;
                index++;
            } while (!last);
        }
    }
    point_count = (s32)(density * total_volume + 0.5f);
    if (limit < point_count) point_count = limit;
    for (i = 0; i < point_count; i++) {
        value = rand_range(0.0f, total_volume);
        {
            s32 selected;
            for (selected = 0; selected < count; selected++) {
                if (value < volumes[selected]) break;
                value -= volumes[selected];
            }
            shape = (struct MobyRandomVolumePointsData *)shapes[selected];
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
                random.x = rand_range(negative, radius);
                random.y = rand_range(negative, radius);
                random.z = rand_range(negative, radius);
                if (vec_length(&random) <= radius) {
                    vec_add_ab(&random, &random, &center);
                    vec_rotate_by_matrix(&random, &random, &moby->matrix[0]);
                    vec_add_ba(&points[i], &random, &moby->position);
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
            a = sqrt_asm(rand_range(0.0f, radius * radius));
            b = rand_range(0.0f, height);
            angle = rand_angle();
            random.x = fast_cos(angle) * a;
            random.y = fast_sin(angle) * a;
            random.z = b;
            vec_add_ba(&random, &random, &moby->position);
            vec_add_ab(&points[i], &center, &random);
            break;
        }
        case 4: {
            f32 radius, negative;
            struct MobyRandomVolumePointsData *data = (struct MobyRandomVolumePointsData *)&shape->unk_04;
            func_0012FF10(&center, (void *)(0x70000000 + (*(s16 *)(data) << 4)), moby->scale);
            func_0012FF10(&random, (void *)(0x70000000 + (data->unk_02 << 4)), moby->scale);
            vec_sub_ab(&delta, &random, &center);
            vec_scale(&delta, &delta, rand_range(0.0f, 1.0f));
            vec_add_ab(&point, &delta, &center);
            divide_vector_xyz(&point, &point, 1024.0f);
            radius = shape->unk_0C * moby->scale;
            radius *= 1.0f / 1024.0f;
            negative = -radius;
            for (;;) {
                jitter.x = rand_range(negative, radius);
                jitter.y = rand_range(negative, radius);
                jitter.z = rand_range(negative, radius);
                if (vec_length(&jitter) <= radius) {
                    vec_add_ab(&jitter, &jitter, &point);
                    vec_rotate_by_matrix(&jitter, &jitter, &moby->matrix[0]);
                    vec_add_ba(&points[i], &jitter, &moby->position);
                    break;
                }
            }
            break;
        }
        }
    }
    return point_count;
}
/* localdecomp:end func_L01_00447938 */

LINKER_REMNANT("asm/levels", func_L01_00448060);

/* localdecomp:start func_L01_00448070 */
/* Interpolates between the integers a and b by t, truncating the step. */
int lerp_int(int from, int to, float t)
{
    return from + (int)((to - from) * t);
}
/* localdecomp:end func_L01_00448070 */

#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/math/vec_split_along.h"

typedef struct Ent_003BAFA0 {
    u8 pad0[0x24];
    f32 f24;
    u8 pad28[8];
    s32 type;
    u8 pad34[0xC];
} Ent_003BAFA0;
typedef struct Set_003BAFA0 {
    Ent_003BAFA0 e[64];
    s32 count;
    s32 id;
} Set_003BAFA0;
typedef struct Obj_003BAFA0 {
    u8 pad0[0x10];
    u8 v10[0x10];
    u8 pad20[0x8A];
    s16 id;
    u8 pad_AC[0x14];
    u8 vC0[0x10];
} Obj_003BAFA0;

/* localdecomp:start func_L02_003BA9F8 */
#include "vu0.h"
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);

/* Splits a vector into the part along the axis and the part across it. A zero-length axis puts
   the whole vector in the along part. */
void vec_split_along(void *vector, void *axis, void *along, void *across) {
    f32 dot;

    if (vec_length(axis) <= 0.0f) {
        *(vu0_q *)along = *(vu0_q *)vector;
        qzero(across);
    } else {
        dot = vec3_dot(axis, vector);
        vec_scale(along, axis, dot / vec3_dot(axis, axis));
        vec_sub_ab(across, vector, along);
    }
}
/* localdecomp:end func_L02_003BA9F8 */

/* localdecomp:start func_L02_003BAAB0 */
#include "vu0.h"

typedef struct {
    vu0_v4 end_a;    /* 0x00 */
    vu0_v4 end_b;    /* 0x10 */
    s32 shape_index; /* 0x20 */
    f32 weight;      /* 0x24 */
    f32 radius_a;    /* 0x28 */
    f32 radius_b;    /* 0x2C */
    s32 type;        /* 0x30 */
    u8 pad34[0xC];
} MobyVolumeShape;
typedef struct {
    MobyVolumeShape e[64];
    s32 count;      /* 0x1000 */
    s32 id;         /* 0x1004 */
} MobyVolumeTable;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;     /* 0x10 */
    u8 pad20[0x8A];
    s16 id;         /* 0xAA */
    u8 padAC[0x14];
    vu0_v4 mtx[3];  /* 0xC0 */
    vu0_v4 rot;     /* 0xF0 */
} O_003BAAB0;
typedef struct {
    vu0_v4 a;
    vu0_v4 b;
} CollisionCapsulePair;

extern void mat3_from_euler_vu0(void *, void *);
extern s32 func_003C2B88(void *, void *);
extern f32 vec_distance(void *, void *);

/* Builds a table of the moby's collision spheres and capsules (capsules as two end caps and a
   body) in its unrotated frame, each weighted by its share of the total volume, for picking
   random points on the moby. */
void moby_volume_table_build(void *obj, void *set) {
    O_003BAAB0 *moby = obj;
    MobyVolumeTable *table = set;
    CollisionCapsulePair *shape;
    vu0_v4 *rotation;
    vu0_v4 saved_rotation;
    f32 total_volume;
    s32 shape_count;
    s32 i;

    total_volume = 0.0f;
    shape = (CollisionCapsulePair *)0x70000000;      /* scratchpad */
    if (moby == 0) {
        return;
    }
    table->id = moby->id;
    table->count = 0;
    rotation = &moby->rot;
    saved_rotation = *rotation;
    qzero(rotation);
    mat3_from_euler_vu0(moby->mtx, rotation);
    shape_count = func_003C2B88(moby, 0);
    if (shape_count <= 0) {
        return;
    }
    for (i = 0; i < shape_count; i++, shape++) {
        if (shape->b.w == 0.0f) {
            vec_sub_ab(&table->e[table->count].end_a, &shape->a, &moby->pos);
            table->e[table->count].end_a.w = 1.0f;
            qzero(&table->e[table->count].end_b);
            table->e[table->count].shape_index = i;
            table->e[table->count].weight = shape->a.w * 4.1877432f * shape->a.w * shape->a.w;
            table->e[table->count].radius_a = shape->a.w;
            table->e[table->count].radius_b = 0.0f;
            table->e[table->count].type = 1;
            total_volume += table->e[table->count++].weight;
        } else {
            vec_sub_ab(&table->e[table->count].end_a, &shape->a, &moby->pos);
            table->e[table->count].end_a.w = 1.0f;
            vec_sub_ab(&table->e[table->count].end_b, &shape->b, &moby->pos);
            table->e[table->count].end_b.w = 1.0f;
            table->e[table->count].shape_index = i;
            table->e[table->count].weight = shape->a.w * 2.0944998f * shape->a.w * shape->a.w;
            table->e[table->count].radius_a = shape->a.w;
            table->e[table->count].radius_b = shape->b.w;
            table->e[table->count].type = 2;
            total_volume += table->e[table->count++].weight;

            vec_sub_ab(&table->e[table->count].end_a, &shape->b, &moby->pos);
            table->e[table->count].end_a.w = 1.0f;
            vec_sub_ab(&table->e[table->count].end_b, &shape->a, &moby->pos);
            table->e[table->count].end_b.w = 1.0f;
            table->e[table->count].shape_index = i;
            table->e[table->count].weight = shape->b.w * 2.0944998f * shape->b.w * shape->b.w;
            table->e[table->count].radius_a = shape->b.w;
            table->e[table->count].radius_b = shape->a.w;
            table->e[table->count].type = 2;
            total_volume += table->e[table->count++].weight;

            vec_sub_ab(&table->e[table->count].end_a, &shape->a, &moby->pos);
            table->e[table->count].end_a.w = 1.0f;
            vec_sub_ab(&table->e[table->count].end_b, &shape->b, &moby->pos);
            table->e[table->count].end_b.w = 1.0f;
            table->e[table->count].shape_index = i;
            table->e[table->count].weight = vec_distance(&table->e[table->count].end_a, &table->e[table->count].end_b) * 0.5f * (shape->a.w + shape->b.w);
            table->e[table->count].radius_a = shape->a.w;
            table->e[table->count].radius_b = shape->b.w;
            table->e[table->count].type = 3;
            total_volume += table->e[table->count++].weight;
        }
    }
    if (table->count == 0) {
        return;
    }
    if (total_volume == 0.0f) {
        return;
    }
    for (i = 0; i < table->count; i++) {
        table->e[i].weight = table->e[i].weight / total_volume;
    }
    moby->rot = saved_rotation;
    mat3_from_euler_vu0(moby->mtx, &moby->rot);
}
/* localdecomp:end func_L02_003BAAB0 */

/* localdecomp:start func_L02_003BAFA0 */
#include "vu0.h"


extern f32 rand_range(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void volume_sphere_random_point(void *, void *, f32, void *);
extern void volume_cap_random_point(void *, void *, f32, void *);
extern void volume_capsule_random_point(void *, void *, f32, void *);

/* Writes to out a random world point in the moby's volume table, choosing a shape by weight;
   inner (0 to 1) keeps the point at least that fraction of the radius out, and depth_out
   receives how far out it is. Gives zero if the table is not this moby's. */
void moby_random_volume_point(Obj_003BAFA0 *moby, f32 inner, Set_003BAFA0 *table, void *out, void *depth_out) {
    Ent_003BAFA0 *entry;
    f32 pick;
    s32 i;
    s32 found;

    found = 0;
    if (moby != 0 && moby->id == table->id && table->count != 0) {
        pick = rand_range(0.0f, 1.0f);
        for (i = 0; i < table->count && !found; i++) {
            entry = &table->e[i];
            if (pick <= entry->f24) {
                found = 1;
                if (entry->type == 1) volume_sphere_random_point(entry, out, inner, depth_out);
                if (entry->type == 2) volume_cap_random_point(entry, out, inner, depth_out);
                if (entry->type == 3) volume_capsule_random_point(entry, out, inner, depth_out);
            } else {
                pick -= entry->f24;
            }
        }
        if (found) {
            vec_rotate_by_matrix(out, out, moby->vC0);
            vec_add_ba(out, out, moby->v10);
            return;
        }
    }
    qzero(out);
}
/* localdecomp:end func_L02_003BAFA0 */

/* localdecomp:start func_L02_003BB140 */
extern void rand_direction(void *, f32, f32);
extern f32 vec_length(void *);

/* Picks a random point in a sphere entry, between inner times the radius and the radius from its
   center, and stores the distance as a fraction of the radius if asked. */
void volume_sphere_random_point(void *pa, void *pb, f32 inner, void *pout) {
    u8 *sphere = pa;
    u8 *point = pb;
    f32 *depth = pout;

    rand_direction(point, inner * *(f32 *)(sphere + 0x28), *(f32 *)(sphere + 0x28));
    if (depth != 0 && *(f32 *)(sphere + 0x28) > 0.0f) {
        *depth = vec_length(point) / *(f32 *)(sphere + 0x28);
    }
    vec_add_ba(point, point, sphere);
}
/* localdecomp:end func_L02_003BB140 */

/* localdecomp:start func_L02_003BB1D0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x28];
    f32 f28;
} VolumeCapEntry;
extern void rand_direction(void *, f32, f32);
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_split_along_003BB1D0(void *, void *, void *, void *);

/* Picks a random point in a capsule end cap: a sphere point, mirrored if needed so it lies on
   the side away from the capsule's other end. */
void volume_cap_random_point(void *entry, void *point, f32 inner, void *depth) {
    VolumeCapEntry *cap = entry;
    vu0_v4 d[3];

    vec_sub_ab(&d[0], (u8 *)cap + 0x10, cap);
    rand_direction(point, inner * cap->f28, cap->f28);
    if (depth != 0) {
        if (0.0f < cap->f28) {
            *(f32 *)depth = vec_length(point) / cap->f28;
        }
    }
    vec_split_along_003BB1D0(point, &d[0], &d[1], &d[2]);
    if (0.0f < vec3_dot(&d[0], &d[1])) {
        vec_sub_ab(point, &d[2], &d[1]);
    } else {
        vec_add_ab(point, &d[2], &d[1]);
    }
    vec_add_ba(point, point, cap);
}
/* localdecomp:end func_L02_003BB1D0 */

/* localdecomp:start func_L02_003BB2D8 */
typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    u8 pad20[8];
    f32 f28;
    f32 f2C;
} VolumeCapsuleEntry;

extern f32 rand_range(f32, f32);
extern f32 lerp(f32, f32, f32);
extern f32 angle_wrap_front(f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);

/* Picks a random point in the body of a tapered capsule: a random spot along its axis, then a
   random distance and angle out from the axis. */
void volume_capsule_random_point(void *pe, void *out, f32 inner, void *parg) {
    VolumeCapsuleEntry *entry = pe;
    f32 *depth = parg;
    vu0_v4 axis;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 offset;
    vu0_v4 p0;
    vu0_v4 p1;
    f32 along;
    f32 radius;
    f32 distance;
    f32 angle;

    along = rand_range(0.0f, 1.0f);
    radius = lerp(entry->f28, entry->f2C, along);
    distance = rand_range(inner * radius, radius);
    if (depth != 0 && radius != 0.0f) {
        *depth = distance / radius;
    }
    angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
    p0 = entry->v0;
    p1 = entry->v10;
    math_lerp_vec4(out, &p0, &p1, along);
    vec_sub_ba(&axis, &entry->v10, &entry->v0);
    side.x = -axis.y - axis.z;
    side.y = axis.x;
    side.z = axis.x;
    side.w = 1.0f;
    vec3_cross(&up, &side, &axis);
    offset.x = fast_cos(angle) * distance;
    offset.y = fast_sin(angle) * distance;
    offset.z = 0.0f;
    vec_set_length(&side, &side, offset.x);
    vec_set_length(&up, &up, offset.y);
    vec_add_ba(&offset, &side, &up);
    vec_add_ab(out, out, &offset);
}
/* localdecomp:end func_L02_003BB2D8 */

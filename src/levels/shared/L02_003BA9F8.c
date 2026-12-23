#include "common.h"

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
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);

/* Splits a vector into the part along the axis and the part across it. A zero-length axis puts
   the whole vector in the along part. */
void func_L02_003BA9F8(void *vector, void *axis, void *along, void *across) {
    f32 dot;

    if (func_0038CEA8(axis) <= 0.0f) {
        *(vu0_q *)along = *(vu0_q *)vector;
        qzero(across);
    } else {
        dot = func_0038CE68(axis, vector);
        func_0038CE20(along, axis, dot / func_0038CE68(axis, axis));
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
} E_003BAAB0;
typedef struct {
    E_003BAAB0 e[64];
    s32 count;      /* 0x1000 */
    s32 id;         /* 0x1004 */
} T_003BAAB0;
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
} C_003BAAB0;

extern void func_0038D308(void *, void *);
extern s32 func_003C2B88(void *, void *);
extern f32 func_0038CF00(void *, void *);

/* Builds a table of the moby's collision spheres and capsules (capsules as two end caps and a
   body) in its unrotated frame, each weighted by its share of the total volume, for picking
   random points on the moby. */
void func_L02_003BAAB0(void *obj, void *set) {
    O_003BAAB0 *moby = obj;
    T_003BAAB0 *table = set;
    C_003BAAB0 *shape;
    vu0_v4 *rotation;
    vu0_v4 saved_rotation;
    f32 total_volume;
    s32 shape_count;
    s32 i;

    total_volume = 0.0f;
    shape = (C_003BAAB0 *)0x70000000;      /* scratchpad */
    if (moby == 0) {
        return;
    }
    table->id = moby->id;
    table->count = 0;
    rotation = &moby->rot;
    saved_rotation = *rotation;
    qzero(rotation);
    func_0038D308(moby->mtx, rotation);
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
            table->e[table->count].weight = func_0038CF00(&table->e[table->count].end_a, &table->e[table->count].end_b) * 0.5f * (shape->a.w + shape->b.w);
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
    func_0038D308(moby->mtx, &moby->rot);
}
/* localdecomp:end func_L02_003BAAB0 */

/* localdecomp:start func_L02_003BAFA0 */
#include "vu0.h"


extern f32 func_003824E0(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_L02_003BB140(void *, void *, f32, void *);
extern void func_L02_003BB1D0(void *, void *, f32, void *);
extern void func_L02_003BB2D8(void *, void *, f32, void *);

/* Writes to out a random world point in the moby's volume table, choosing a shape by weight;
   inner (0 to 1) keeps the point at least that fraction of the radius out, and depth_out
   receives how far out it is. Gives zero if the table is not this moby's. */
void func_L02_003BAFA0(Obj_003BAFA0 *moby, f32 inner, Set_003BAFA0 *table, void *out, void *depth_out) {
    Ent_003BAFA0 *entry;
    f32 pick;
    s32 i;
    s32 found;

    found = 0;
    if (moby != 0 && moby->id == table->id && table->count != 0) {
        pick = func_003824E0(0.0f, 1.0f);
        for (i = 0; i < table->count && !found; i++) {
            entry = &table->e[i];
            if (pick <= entry->f24) {
                found = 1;
                if (entry->type == 1) func_L02_003BB140(entry, out, inner, depth_out);
                if (entry->type == 2) func_L02_003BB1D0(entry, out, inner, depth_out);
                if (entry->type == 3) func_L02_003BB2D8(entry, out, inner, depth_out);
            } else {
                pick -= entry->f24;
            }
        }
        if (found) {
            func_0038D000(out, out, moby->vC0);
            vec_add_ba(out, out, moby->v10);
            return;
        }
    }
    qzero(out);
}
/* localdecomp:end func_L02_003BAFA0 */

/* localdecomp:start func_L02_003BB140 */
extern void func_00382580(void *, f32, f32);
extern f32 func_0038CEA8(void *);

/* Picks a random point in a sphere entry, between inner times the radius and the radius from its
   center, and stores the distance as a fraction of the radius if asked. */
void func_L02_003BB140(void *pa, void *pb, f32 inner, void *pout) {
    u8 *sphere = pa;
    u8 *point = pb;
    f32 *depth = pout;

    func_00382580(point, inner * *(f32 *)(sphere + 0x28), *(f32 *)(sphere + 0x28));
    if (depth != 0 && *(f32 *)(sphere + 0x28) > 0.0f) {
        *depth = func_0038CEA8(point) / *(f32 *)(sphere + 0x28);
    }
    vec_add_ba(point, point, sphere);
}
/* localdecomp:end func_L02_003BB140 */

/* localdecomp:start func_L02_003BB1D0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x28];
    f32 f28;
} S_003BB1D0;
extern void func_00382580(void *, f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L02_003BA9F8_003BB1D0(void *, void *, void *, void *);

/* Picks a random point in a capsule end cap: a sphere point, mirrored if needed so it lies on
   the side away from the capsule's other end. */
void func_L02_003BB1D0(void *entry, void *point, f32 inner, void *depth) {
    S_003BB1D0 *cap = entry;
    vu0_v4 d[3];

    vec_sub_ab(&d[0], (u8 *)cap + 0x10, cap);
    func_00382580(point, inner * cap->f28, cap->f28);
    if (depth != 0) {
        if (0.0f < cap->f28) {
            *(f32 *)depth = func_0038CEA8(point) / cap->f28;
        }
    }
    func_L02_003BA9F8_003BB1D0(point, &d[0], &d[1], &d[2]);
    if (0.0f < func_0038CE68(&d[0], &d[1])) {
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
} E_003BB2D8;

extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_0038DB48(f32);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);

/* Picks a random point in the body of a tapered capsule: a random spot along its axis, then a
   random distance and angle out from the axis. */
void func_L02_003BB2D8(void *pe, void *out, f32 inner, void *parg) {
    E_003BB2D8 *entry = pe;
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

    along = func_003824E0(0.0f, 1.0f);
    radius = func_003C4088(entry->f28, entry->f2C, along);
    distance = func_003824E0(inner * radius, radius);
    if (depth != 0 && radius != 0.0f) {
        *depth = distance / radius;
    }
    angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
    p0 = entry->v0;
    p1 = entry->v10;
    func_003C4098(out, &p0, &p1, along);
    vec_sub_ba(&axis, &entry->v10, &entry->v0);
    side.x = -axis.y - axis.z;
    side.y = axis.x;
    side.z = axis.x;
    side.w = 1.0f;
    func_0038CE90(&up, &side, &axis);
    offset.x = func_0038D098(angle) * distance;
    offset.y = func_0038D0B0(angle) * distance;
    offset.z = 0.0f;
    func_0038CF68(&side, &side, offset.x);
    func_0038CF68(&up, &up, offset.y);
    vec_add_ba(&offset, &side, &up);
    vec_add_ab(out, out, &offset);
}
/* localdecomp:end func_L02_003BB2D8 */

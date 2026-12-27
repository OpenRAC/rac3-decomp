#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_anim_frame_number.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"

LINKER_REMNANT("asm/levels", func_L01_004395D0);

/* localdecomp:start func_L01_004395E0 */
typedef struct {
    u8 pad0[4];
    s16 unk_04;
} AnimKeyframeStamp;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
} MobyAnimFrameNumberDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
} MobyAnimFrameNumberFrom;


/* Returns the moby's current animation frame number, interpolating between the time stamps of
   its two keyframes by the blend fraction. */
f32 moby_anim_frame_number(struct Moby *moby) {
    AnimKeyframeStamp *from;
    f32 blend;

    if (moby->prev_seq != 255) {
        from = moby->prev_keyframe;
    } else {
        from = moby->cur_keyframe;
    }
    blend = moby->anim_time;
    if (blend == 0.0f) {
        return from->unk_04 * 0.0625f;
    }
    if (moby->prev_seq != moby->cur_seq || moby->prev_key > moby->cur_key) {
        return from->unk_04 * 0.0625f + blend;
    }
    return (from->unk_04 * (1.0f - blend) + ((AnimKeyframeStamp *)moby->cur_keyframe)->unk_04 * blend) * 0.0625f;
}
/* localdecomp:end func_L01_004395E0 */

/* localdecomp:start func_L01_004396C0 */
/* The same frame number for an animation layer. */
f32 moby_anim_layer_frame_number(struct HeroAnimLayersLayer *layer) {
    f32 blend = layer->blend;
    MobyAnimFrameNumberFrom *from = layer->from;
    MobyAnimFrameNumberDataView *to;
    if (blend == 0.0f) {
        return from->unk_04 * 0.0625f;
    }
    if (layer->unk_22 != layer->unk_23 || layer->unk_20 > layer->unk_21) {
        return from->unk_04 * 0.0625f + blend;
    }
    to = layer->unk_3C;
    return (from->unk_04 * (1.0f - blend) + to->unk_04 * blend) * 0.0625f;
}
/* localdecomp:end func_L01_004396C0 */

LINKER_REMNANT("asm/levels", func_L01_00439788);

/* localdecomp:start func_L01_00439790 */
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
/*
 * Writes entry `index` of the moby's block: converts world point `point` into the moby's local
 * frame in model units, with the two extra values scaled the same way.
 */
void moby_set_coll_entry(struct Moby *moby, s32 index, u8 *point, f32 value_a, f32 value_b) {
    u8 inverse[64] __attribute__((aligned(16)));
    vu0_v4 local;
    struct MobySetCollRecord *block;
    f32 to_local;
    block = (struct MobySetCollRecord *)moby->collision;
    if (index < (block->unk_04 >> 5)) {
        to_local = 1024.0f / moby->scale;
        block = (u8 *)block + (index * 32 + 16);
        matrix_transpose_rotation(inverse, moby->matrix);
        vec_sub_ba(&local, point, &moby->position);
        vec4_transform(&local, &local, inverse);
        vec_scale(&local, &local, to_local);
        block->local = local;
        *(f32 *)&block->unk_04 = value_b * to_local;
        block->local.w = value_a * to_local;
    }
}
/* localdecomp:end func_L01_00439790 */

/* localdecomp:start func_L01_00439880 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 mask;
} MobyAnimFrameNumberCls;

/* Gets the moby class's bangle mask and the number of bits it needs; both 0 when the class has
   no bangle table. */
void moby_class_bangles(struct Moby *moby, s32 *out_mask, s32 *out_count) {
    struct MobyClass *cls = moby->pclass;
    s32 table_offset = cls->bangle_qw;
    if (table_offset != 0) {
        s32 mask = ((MobyAnimFrameNumberCls *)((u8 *)cls + (table_offset << 4)))->mask;
        *out_mask = mask;
        *out_count = 30 - plzcw_asm(mask << 1);
    } else {
        *out_mask = 0;
        *out_count = 0;
    }
}
/* localdecomp:end func_L01_00439880 */

/* localdecomp:start func_L01_004398C8 */
extern void vec4_from_s16_004398C8(void *, long);
extern void compute_moby_joint_matrices(void *, s32, u32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_distance(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE];
    /* 0x0E */ s16 joint;
} MobyAnimFrameNumberEntry;


/* Writes to `out_sphere` a bounding sphere (center, radius in w) for entry `index` of the
   class's bangle table: its two end points are unpacked, posed by their joints and brought into
   the world. */
void moby_bangle_sphere(struct Moby *moby, s32 index, struct Moby *out_sphere) {
    struct {
        vu0_v4 v0, v1, t;
    } w;
    struct MobyClass *table;
    struct MobyBangleSphereEntry *entry;
    s32 joint;
    s32 joint2;
    vu0_q qa, qb, qr;

    table = moby->pclass;
    entry = (struct MobyBangleSphereEntry *)((u8 *)table + (table->bangle_qw << 4));
    entry = (struct MobyBangleSphereEntry *)((u8 *)entry + ((index << 4) + 0x40));
    joint = entry->joint;
    joint2 = ((MobyAnimFrameNumberEntry *)entry)->joint;
    if (joint < joint2) {
        joint = joint2;
    }
    if (joint >= 0) {
        compute_moby_joint_matrices(moby, joint + 1, 0x80000000);
    }
    vec4_from_s16_004398C8(&w.v0, *(long *)entry);
    vec4_from_s16_004398C8(&w.v1, entry->unk_08);
    w.v0.w = 1.0f;
    w.v1.w = 1.0f;
    if (joint >= 0) {
        vec4_transform(&w.v0, &w.v0, (u8 *)0x70000000 + entry->joint * 64);
        vec4_transform(&w.v1, &w.v1, (u8 *)0x70000000 + ((MobyAnimFrameNumberEntry *)entry)->joint * 64);
    }
    vec_scale(&w.v0, &w.v0, moby->scale * 0.0009765625f);
    vec_scale(&w.v1, &w.v1, moby->scale * 0.0009765625f);
    vec_rotate_by_matrix(&w.v0, &w.v0, moby->matrix);
    vec_rotate_by_matrix(&w.v1, &w.v1, moby->matrix);
    /* One VU0 sequence: the position is loaded once, copied to w.t and added to w.v0. The block
     * writes w.v0 and w.t, so the whole of w is its one output (a second output operand copies the
     * input vector into another SET and adds a count to the position pointer); the two "m" inputs
     * only print the offsets. */
    __asm__(
        "lqc2 $vf1, %1\n\t"
        "lqc2 $vf2, %3\n\t"
        "sqc2 $vf2, %2\n\t"
        "vadd.xyz $vf1, $vf1, $vf2\n\t"
        "sqc2 $vf1, %1"
        : "+m"(w) : "m"(w.v0), "m"(w.t), "m"(moby->position) : "vf1", "vf2");
    /* w.v1 += w.t: cc1 emits the lqc2/sqc2 of the "j" quantities itself (memory-unit insns) */
    qa = *(vu0_q *)&w.v1;
    qb = *(vu0_q *)&w.t;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    *(vu0_q *)&w.v1 = qr;
    vec_add_ab(out_sphere, &w.v0, &w.v1);
    vec_scale(out_sphere, out_sphere, 0.5f);
    out_sphere->bsphere.w = vec_distance(out_sphere, &w.v0);
}
/* localdecomp:end func_L01_004398C8 */

/* localdecomp:start func_L01_00439A68 */
/* Returns whether the class's point table (class +0x2E) has an entry for bangle `bangle`. */
s32 moby_has_bangle_points(struct Moby *moby, u8 *bangle) {
    struct MobyClass *cls = moby->pclass;
    s16 table_offset = cls->table_offset;
    u8 *slot;
    if (table_offset == 0) {
        return 0;
    }
    slot = bangle + ((u32)cls + (table_offset << 4));
    return slot[1] != 0xff;
}
/* localdecomp:end func_L01_00439A68 */

/* localdecomp:start func_L01_00439A98 */
#include "vu0.h"
extern void vec4_scale(void *, void *, f32);
extern void vec4_from_s16(void *, long);

typedef struct {
    /* 0x00 */ u8 pad_00[0x6];
    /* 0x06 */ s16 point_count;
} MobyAnimFrameNumberData;

/* Gets the center and points of bangle `bangle`: writes the center, in world space, to
   `out_center`, and if `out_points` is given the point list in model space scaled by the moby.
   Returns the point count, or 0 if the bangle has none. */
s32 moby_bangle_points(struct Moby *moby, vu0_v4 *out_center, vu0_v4 *out_points, s32 bangle) {
    struct MobyClass *cls = moby->pclass;
    s32 n = cls->table_offset;
    u8 *t;
    u8 *e;
    u8 *k;
    s32 point_count, i;
    vu0_v4 *p;
    if (n == 0) return 0;
    t = (u8 *)cls + (n << 4);
    e = (u8 *)(bangle + (s32)t);
    if (e[1] == 0xFF) return 0;
    k = t + (e[1] << 4);
    vec4_scale(out_center, k, moby->scale * (1.0f / 1024.0f));
    k += 0x10;
    vec_rotate_by_matrix(out_center, out_center, moby->matrix);
    vec_add_ab(out_center, out_center, &moby->position);
    point_count = ((MobyAnimFrameNumberData *)k)->point_count;
    if (out_points != 0 && point_count > 0) {
        p = out_points;
        i = point_count;
        do {
            i--;
            vec4_from_s16(p, *(long *)k);
            k += 8;
            vec_scale(p, p, moby->scale * (1.0f / 1024.0f));
            p->w = 1.0f;
            p++;
        } while (i);
    }
    return point_count;
}
/* localdecomp:end func_L01_00439A98 */

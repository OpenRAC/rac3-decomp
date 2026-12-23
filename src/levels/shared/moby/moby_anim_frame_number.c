#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_anim_frame_number.h"
#include "vu0.h"

LINKER_REMNANT("asm/levels", func_L01_004395D0);

/* localdecomp:start func_L01_004395E0 */
typedef struct {
    u8 pad0[4];
    s16 h4;
} AnimKeyframeStamp;

typedef struct {
    u8 pad0[0x40];
    u8 b40;
    u8 b41;
    u8 b42;
    u8 b43;
    f32 f44;
    u8 pad48[0x58 - 0x48];
    AnimKeyframeStamp *p58;
    AnimKeyframeStamp *p5C;
} AnimFrameMoby;

/* Returns the moby's current animation frame number, interpolating between the time stamps of
   its two keyframes by the blend fraction. */
f32 moby_anim_frame_number(AnimFrameMoby *moby) {
    AnimKeyframeStamp *from;
    f32 blend;

    if (moby->b42 != 255) {
        from = moby->p58;
    } else {
        from = moby->p5C;
    }
    blend = moby->f44;
    if (blend == 0.0f) {
        return from->h4 * 0.0625f;
    }
    if (moby->b42 != moby->b43 || moby->b40 > moby->b41) {
        return from->h4 * 0.0625f + blend;
    }
    return (from->h4 * (1.0f - blend) + moby->p5C->h4 * blend) * 0.0625f;
}
/* localdecomp:end func_L01_004395E0 */

/* localdecomp:start func_L01_004396C0 */
/* The same frame number for an animation layer. */
f32 moby_anim_layer_frame_number(u8 *layer) {
    f32 blend = *(f32 *)(layer + 36);
    u8 *from = *(u8 **)(layer + 56);
    u8 *to;
    if (blend == 0.0f) {
        return *(s16 *)(from + 4) * 0.0625f;
    }
    if (layer[34] != layer[35] || layer[32] > layer[33]) {
        return *(s16 *)(from + 4) * 0.0625f + blend;
    }
    to = *(u8 **)(layer + 60);
    return (*(s16 *)(from + 4) * (1.0f - blend) + *(s16 *)(to + 4) * blend) * 0.0625f;
}
/* localdecomp:end func_L01_004396C0 */

LINKER_REMNANT("asm/levels", func_L01_00439788);

/* localdecomp:start func_L01_00439790 */
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
/* Writes entry `index` of the moby's block at +0x98: converts world point `point` into the
   moby's local frame in model units, with the two extra values scaled the same way. */
void moby_set_coll_entry(u8 *moby, s32 index, u8 *point, f32 value_a, f32 value_b) {
    u8 inverse[64] __attribute__((aligned(16)));
    vu0_v4 local;
    u8 *block;
    f32 to_local;
    block = *(u8 **)(moby + 152);
    if (index < (*(s32 *)(block + 4) >> 5)) {
        to_local = 1024.0f / *(f32 *)(moby + 44);
        block = block + (index * 32 + 16);
        matrix_transpose_rotation(inverse, moby + 192);
        vec_sub_ba(&local, point, moby + 16);
        vec4_transform(&local, &local, inverse);
        vec_scale(&local, &local, to_local);
        *(vu0_q *)(block + 16) = *(vu0_q *)&local;
        *(f32 *)(block + 4) = value_b * to_local;
        *(f32 *)(block + 28) = value_a * to_local;
    }
}
/* localdecomp:end func_L01_00439790 */

/* localdecomp:start func_L01_00439880 */
#include "vu0.h"
/* Gets the moby class's bangle mask and the number of bits it needs; both 0 when the class has
   no bangle table. */
void moby_class_bangles(u8 *moby, s32 *out_mask, s32 *out_count) {
    u8 *cls = *(u8 **)(moby + 0x24);
    s32 table_offset = cls[0x2C];
    if (table_offset != 0) {
        s32 mask = *(s16 *)(cls + (table_offset << 4) + 2);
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
extern void vec4_transform(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_distance(void *, void *);

/* Writes to `out_sphere` a bounding sphere (center, radius in w) for entry `index` of the
   class's bangle table: its two end points are unpacked, posed by their joints and brought into
   the world. */
void moby_bangle_sphere(u8 *moby, s32 index, u8 *out_sphere) {
    struct {
        vu0_v4 v0, v1, t;
    } w;
    u8 *table;
    u8 *entry;
    s32 joint;
    s32 joint2;
    vu0_q qa, qb, qr;

    table = *(u8 **)(moby + 0x24);
    entry = table + (table[0x2C] << 4);
    entry += (index << 4) + 0x40;
    joint = *(s16 *)(entry + 6);
    joint2 = *(s16 *)(entry + 0xE);
    if (joint < joint2) {
        joint = joint2;
    }
    if (joint >= 0) {
        compute_moby_joint_matrices(moby, joint + 1, 0x80000000);
    }
    vec4_from_s16_004398C8(&w.v0, *(long *)entry);
    vec4_from_s16_004398C8(&w.v1, *(long *)(entry + 8));
    w.v0.w = 1.0f;
    w.v1.w = 1.0f;
    if (joint >= 0) {
        vec4_transform(&w.v0, &w.v0, (u8 *)0x70000000 + *(s16 *)(entry + 6) * 64);
        vec4_transform(&w.v1, &w.v1, (u8 *)0x70000000 + *(s16 *)(entry + 0xE) * 64);
    }
    vec_scale(&w.v0, &w.v0, *(f32 *)(moby + 0x2C) * 0.0009765625f);
    vec_scale(&w.v1, &w.v1, *(f32 *)(moby + 0x2C) * 0.0009765625f);
    vec_rotate_by_matrix(&w.v0, &w.v0, moby + 0xC0);
    vec_rotate_by_matrix(&w.v1, &w.v1, moby + 0xC0);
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
        : "+m"(w) : "m"(w.v0), "m"(w.t), "m"(*(vu0_v4 *)(moby + 0x10)) : "vf1", "vf2");
    /* w.v1 += w.t: cc1 emits the lqc2/sqc2 of the "j" quantities itself (memory-unit insns) */
    qa = *(vu0_q *)&w.v1;
    qb = *(vu0_q *)&w.t;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    *(vu0_q *)&w.v1 = qr;
    vec_add_ab(out_sphere, &w.v0, &w.v1);
    vec_scale(out_sphere, out_sphere, 0.5f);
    *(f32 *)(out_sphere + 0xC) = vec_distance(out_sphere, &w.v0);
}
/* localdecomp:end func_L01_004398C8 */

/* localdecomp:start func_L01_00439A68 */
/* Returns whether the class's point table (class +0x2E) has an entry for bangle `bangle`. */
s32 moby_has_bangle_points(u8 *moby, u8 *bangle) {
    u8 *cls = *(u8 **)(moby + 36);
    s16 table_offset = *(s16 *)(cls + 46);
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
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec4_from_s16(void *, long);
extern void vec_scale(void *, void *, f32);
/* Gets the center and points of bangle `bangle`: writes the center, in world space, to
   `out_center`, and if `out_points` is given the point list in model space scaled by the moby.
   Returns the point count, or 0 if the bangle has none. */
s32 moby_bangle_points(u8 *moby, vu0_v4 *out_center, vu0_v4 *out_points, s32 bangle) {
    u8 *cls = *(u8 **)(moby + 0x24);
    s32 n = *(s16 *)(cls + 0x2E);
    u8 *t;
    u8 *e;
    u8 *k;
    s32 point_count, i;
    vu0_v4 *p;
    if (n == 0) return 0;
    t = cls + (n << 4);
    e = (u8 *)(bangle + (s32)t);
    if (e[1] == 0xFF) return 0;
    k = t + (e[1] << 4);
    vec4_scale(out_center, k, *(f32 *)(moby + 0x2C) * (1.0f / 1024.0f));
    k += 0x10;
    vec_rotate_by_matrix(out_center, out_center, moby + 0xC0);
    vec_add_ab(out_center, out_center, moby + 0x10);
    point_count = *(s16 *)(k + 6);
    if (out_points != 0 && point_count > 0) {
        p = out_points;
        i = point_count;
        do {
            i--;
            vec4_from_s16(p, *(long *)k);
            k += 8;
            vec_scale(p, p, *(f32 *)(moby + 0x2C) * (1.0f / 1024.0f));
            p->w = 1.0f;
            p++;
        } while (i);
    }
    return point_count;
}
/* localdecomp:end func_L01_00439A98 */

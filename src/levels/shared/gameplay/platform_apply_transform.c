#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* declared by functions of L30_00343398.c, which this file was cut from */
extern void platform_set_fraction(u8 *, f32);

/* localdecomp:start func_L30_00343660 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00343660;
extern u8 hero[];
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void platform_box_get(void *, void *, f32 *, f32 *);
extern void fx_quad_set_corners_xz(void *, void *, f32, f32, f32, s32);
extern void refresh_moby_spatial_bounds_from_basis(void *);

/* Applies the platform's scale and position: scales its three matrix axes by the pvars factors,
   places the moby from the pvars point minus its box offset, shifts a hero standing on it by the
   change in x, and updates its bounds. */
void platform_apply_transform(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 old_x = *(f32 *)(moby + 0x10);
    V_00343660 buf[10];
    f32 a, b;
    u8 *ratchet;

    mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    vec_scale(moby + 0xC0, moby + 0xC0, *(f32 *)(pvars + 0x1A4));
    vec_scale(moby + 0xD0, moby + 0xD0, *(f32 *)(pvars + 0x1A8));
    vec_scale(moby + 0xE0, moby + 0xE0, *(f32 *)(pvars + 0x1AC));
    platform_box_get(moby, buf, &a, &b);
    vec_sub_ab(moby + 0x10, pvars + 0x130, &buf[0]);
    ratchet = hero;
    if (*(u8 **)(ratchet + 0x3C0) == moby && *(u8 **)(ratchet + 0x35C) == moby && *(s16 *)(ratchet + 0x36E) == 0 &&
        old_x != *(f32 *)(moby + 0x10)) {
        V_00343660 t;
        qzero(&t);
        t.x = old_x - *(f32 *)(moby + 0x10);
        vec_add_ab(ratchet + 0x370, ratchet + 0x370, &t);
    }
    fx_quad_set_corners_xz(&buf[1], pvars + 0x130, a + a, b + b, 0.0f, 0);
    refresh_moby_spatial_bounds_from_basis(moby);
    *(vu0_q *)(pvars + 0x70) = *(vu0_q *)(moby + 0x10);
}
/* localdecomp:end func_L30_00343660 */

/* localdecomp:start func_L30_00343798 */
/* Sets the platform's point to the fraction t of the way from the start point to the end point
   and moves the moby by the same displacement. */
void platform_set_fraction(u8 *moby, f32 t) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 previous_pos;
    vu0_v4 delta;

    *(vu0_q *)&previous_pos = *(vu0_q *)(pvars + 0x130);
    vec_scale(&a, pvars + 0x140, 1.0f - t);
    vec_scale(&b, pvars + 0x150, t);
    vec_add_ab(pvars + 0x130, &a, &b);
    vec_sub_ab(&delta, pvars + 0x130, &previous_pos);
    vec_add_ab(moby + 0x10, moby + 0x10, &delta);
}
/* localdecomp:end func_L30_00343798 */

/* localdecomp:start func_L30_00343830 */
#include "vu0.h"

extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* The vector library's XYZ add and subtract retain the center's W lane. */
static __inline__ void box_center_and_delta(vu0_v4 *center, vu0_v4 *delta, const vu0_v4 *origin,
                                            const vu0_v4 *offset, const vu0_v4 *target,
                                            vu0_v4 *saved_target, vu0_v4 *saved_offset) {
    vu0_q base;
    vu0_q point;

    __asm__("lqc2 %2, %3\n\t"
            "lqc2 %1, %4\n\t"
            "sqc2 %2, %0\n\t"
            "lqc2 %2, %5"
            : "=m"(*saved_offset), "=&j"(base), "=&j"(point)
            : "m"(*offset), "m"(*origin), "m"(*target));
    __asm__("sqc2 %1, %0" : "=m"(*saved_target) : "j"(point));
    __asm__("lqc2 %0, %1" : "=j"(point) : "m"(*saved_offset));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(base) : "j"(point));
    __asm__("sqc2 %1, %0" : "=m"(*center) : "j"(base));
    __asm__("lqc2 %0, %1" : "=j"(base) : "m"(*center));
    __asm__("lqc2 %0, %1" : "=j"(point) : "m"(*saved_target));
    __asm__("vsub.xyz %0, %1, %0" : "+j"(base) : "j"(point));
    __asm__("sqc2 %1, %0" : "=m"(*delta) : "j"(base));
}

/* Finds the point on the platform's box (in the x-z plane) lying towards target, and writes it
   to out. Returns 1 if target is inside the box or within margin of its edge, else 0. */
s32 platform_box_edge_point(u8 *moby, vu0_v4 *out, vu0_v4 *target, f32 margin) {
    vu0_v4 offset;
    vu0_v4 center;
    vu0_v4 to_target;
    f32 half_size[2];
    vu0_v4 tgt;
    vu0_v4 tmp;
    f32 len;

    platform_box_get(moby, &offset, &half_size[0], &half_size[1]);
    box_center_and_delta(&center, &to_target, (const vu0_v4 *)(moby + 0x10), &offset, target, &tgt, &tmp);

    if (to_target.x == 0.0f) {
        if (to_target.z == 0.0f) {
            *(vu0_q *)out = *(vu0_q *)&center;
            return 1;
        }
        len = vec_length(&to_target);
        if (half_size[1] + margin < len) {
            return 0;
        }
        *(vu0_q *)out = *(vu0_q *)&center;
        out->z += half_size[1] * fabs_asm(to_target.z) / to_target.z;
        return 1;
    }
    if (to_target.z == 0.0f) {
        len = vec_length(&to_target);
        if (half_size[1] + margin < len) {
            return 0;
        }
        *(vu0_q *)out = *(vu0_q *)&center;
        out->x += half_size[0] * fabs_asm(to_target.x) / to_target.x;
        return 1;
    }
    {
        f32 rz = fabs_asm(to_target.z / to_target.x);
        f32 rh = fabs_asm(half_size[1] / half_size[0]);
        if (rh < rz) {
            f32 az = fabs_asm(to_target.z);
            if (az < half_size[1]) {
                f32 distance = vec_length(&to_target);
                vec_set_length(out, &to_target, distance - margin);
                vec_add_ab(out, out, &center);
                return 1;
            }
            vec_scale(out, &to_target, half_size[1] / az);
        } else {
            f32 ax = fabs_asm(to_target.x);
            if (ax < half_size[0]) {
                f32 distance = vec_length(&to_target);
                vec_set_length(out, &to_target, distance - margin);
                vec_add_ab(out, out, &center);
                return 1;
            }
            vec_scale(out, &to_target, half_size[0] / ax);
        }
        len = vec_length(&to_target);
        if (margin + vec_distance(out, &center) < len) {
            return 0;
        }
    }
    vec_add_ab(out, out, &center);
    return 1;
}
/* localdecomp:end func_L30_00343830 */

/* localdecomp:start func_L30_00343AC8 */
__asm__(".extern D_L30_001DCE54, 4");
extern f32 platform_box_class_1745_half_height;
__asm__(".extern D_L30_001DCE58, 4");
extern f32 platform_box_class_1745_half_width;
__asm__(".extern D_L30_001DCE5C, 4");
extern f32 platform_box_class_19b7_half_height;
__asm__(".extern D_L30_001DCE60, 4");
extern f32 platform_box_class_19b7_half_width;
__asm__(".extern D_L30_001DCE64_00343AC8, 4");
extern f32 D_L30_001DCE64_00343AC8;
__asm__(".extern D_L30_001DCE68, 4");
extern f32 platform_box_class_19b9_half_height;
__asm__(".extern D_L30_001DCE6C, 4");
extern f32 platform_box_class_19b9_half_width;
__asm__(".extern D_L30_001DCE70_00343AC8, 4");
extern f32 D_L30_001DCE70_00343AC8;
__asm__(".extern D_L30_001DCE74, 4");
extern f32 platform_box_class_1a2a_half_width;
__asm__(".extern D_L30_001DCE78_00343AC8, 4");
extern f32 D_L30_001DCE78_00343AC8;
__asm__(".extern D_L30_001DCE7C, 4");
extern f32 platform_box_class_1aed_half_width;
__asm__(".extern D_L30_001DCE80, 4");
extern f32 platform_box_class_1aef_half_height;
__asm__(".extern D_L30_001DCE84, 4");
extern f32 platform_box_class_1aef_half_width;
__asm__(".extern D_L30_001DCE88_00343AC8, 4");
extern f32 D_L30_001DCE88_00343AC8;
__asm__(".extern D_L30_001DCE8C_00343AC8, 4");
extern f32 D_L30_001DCE8C_00343AC8;
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Gets the platform's box: half-width and half-height by class, scaled with the moby and turned
   by its matrix, and the offset of the box's center for that class. Any of the three outputs may
   be null. */
void platform_box_get(void *moby_arg, void *offset_arg, f32 *half_width_out, f32 *half_height_out) {
    u8 *moby = moby_arg;
    vu0_v4 *offset = offset_arg;
    vu0_v4 t;
    f32 half_width;
    f32 half_height;
    f32 scale;

    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1745:
        half_width = platform_box_class_1745_half_width;
        half_height = platform_box_class_1745_half_height;
        break;
    case 0x19B7:
        half_width = platform_box_class_19b7_half_width;
        half_height = platform_box_class_19b7_half_height;
        break;
    case 0x19B9:
        half_width = platform_box_class_19b9_half_width;
        half_height = platform_box_class_19b9_half_height;
        break;
    case 0x1A2A:
        half_width = platform_box_class_1a2a_half_width;
        half_height = D_L30_001DCE70_00343AC8;
        break;
    case 0x1AED:
        half_width = platform_box_class_1aed_half_width;
        half_height = D_L30_001DCE78_00343AC8;
        break;
    case 0x1AEF:
        half_width = platform_box_class_1aef_half_width;
        half_height = platform_box_class_1aef_half_height;
        break;
    case 0x1B16:
        half_width = D_L30_001DCE8C_00343AC8;
        half_height = D_L30_001DCE88_00343AC8;
        break;
    default:
        half_height = 1.0f;
        half_width = half_height;
        break;
    }
    scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    qzero(&t);
    half_width *= scale;
    half_height *= scale;
    t.x = half_width;
    t.z = half_height;
    vec_rotate_by_matrix(&t, &t, moby + 0xC0);
    half_width = t.x;
    half_height = t.z;
    if (offset != 0) {
        qzero(offset);
        if (*(s16 *)(moby + 0xAA) == 0x19B7 || *(s16 *)(moby + 0xAA) == 0x1AED || *(s16 *)(moby + 0xAA) == 0x1AEF) {
            offset->x += half_width;
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B7) {
            offset->z -= half_height;
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            offset->z += D_L30_001DCE64_00343AC8;
        }
        if (*(s16 *)(moby + 0xAA) == 0x1AED || *(s16 *)(moby + 0xAA) == 0x1AEF) {
            offset->z += half_height;
        }
    }
    if (half_width_out != 0) {
        *half_width_out = half_width;
    }
    if (half_height_out != 0) {
        *half_height_out = half_height;
    }
}
/* localdecomp:end func_L30_00343AC8 */

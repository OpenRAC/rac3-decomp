#include "common.h"

/* declared by functions of L30_00343398.c, which this file was cut from */
extern void func_L30_00343798(u8 *, f32);

/* localdecomp:start func_L30_00343660 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00343660;
extern u8 D_001A4BE0[];
extern void func_0038D308(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L30_00343AC8(void *, void *, f32 *, f32 *);
extern void func_L30_0034C540(void *, void *, f32, f32, f32, s32);
extern void func_003C7DD8(void *);

/* Applies the platform's scale and position: scales its three matrix axes by the pvars factors,
   places the moby from the pvars point minus its box offset, shifts a hero standing on it by the
   change in x, and updates its bounds. */
void func_L30_00343660(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 old_x = *(f32 *)(moby + 0x10);
    V_00343660 buf[10];
    f32 a, b;
    u8 *hero;

    func_0038D308(moby + 0xC0, moby + 0xF0);
    func_0038CE20(moby + 0xC0, moby + 0xC0, *(f32 *)(pvars + 0x1A4));
    func_0038CE20(moby + 0xD0, moby + 0xD0, *(f32 *)(pvars + 0x1A8));
    func_0038CE20(moby + 0xE0, moby + 0xE0, *(f32 *)(pvars + 0x1AC));
    func_L30_00343AC8(moby, buf, &a, &b);
    vec_sub_ab(moby + 0x10, pvars + 0x130, &buf[0]);
    hero = D_001A4BE0;
    if (*(u8 **)(hero + 0x3C0) == moby && *(u8 **)(hero + 0x35C) == moby && *(s16 *)(hero + 0x36E) == 0 &&
        old_x != *(f32 *)(moby + 0x10)) {
        V_00343660 t;
        qzero(&t);
        t.x = old_x - *(f32 *)(moby + 0x10);
        vec_add_ab(hero + 0x370, hero + 0x370, &t);
    }
    func_L30_0034C540(&buf[1], pvars + 0x130, a + a, b + b, 0.0f, 0);
    func_003C7DD8(moby);
    *(vu0_q *)(pvars + 0x70) = *(vu0_q *)(moby + 0x10);
}
/* localdecomp:end func_L30_00343660 */

/* localdecomp:start func_L30_00343798 */
/* Sets the platform's point to the fraction t of the way from the start point to the end point
   and moves the moby by the same displacement. */
void func_L30_00343798(u8 *moby, f32 t) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 previous_pos;
    vu0_v4 delta;

    *(vu0_q *)&previous_pos = *(vu0_q *)(pvars + 0x130);
    func_0038CE20(&a, pvars + 0x140, 1.0f - t);
    func_0038CE20(&b, pvars + 0x150, t);
    vec_add_ab(pvars + 0x130, &a, &b);
    vec_sub_ab(&delta, pvars + 0x130, &previous_pos);
    vec_add_ab(moby + 0x10, moby + 0x10, &delta);
}
/* localdecomp:end func_L30_00343798 */

/* localdecomp:start func_L30_00343830 */
#include "vu0.h"

extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);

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
s32 func_L30_00343830(u8 *moby, vu0_v4 *out, vu0_v4 *target, f32 margin) {
    vu0_v4 offset;
    vu0_v4 center;
    vu0_v4 to_target;
    f32 half_size[2];
    vu0_v4 tgt;
    vu0_v4 tmp;
    f32 len;

    func_L30_00343AC8(moby, &offset, &half_size[0], &half_size[1]);
    box_center_and_delta(&center, &to_target, (const vu0_v4 *)(moby + 0x10), &offset, target, &tgt, &tmp);

    if (to_target.x == 0.0f) {
        if (to_target.z == 0.0f) {
            *(vu0_q *)out = *(vu0_q *)&center;
            return 1;
        }
        len = func_0038CEA8(&to_target);
        if (half_size[1] + margin < len) {
            return 0;
        }
        *(vu0_q *)out = *(vu0_q *)&center;
        out->z += half_size[1] * fabs_asm(to_target.z) / to_target.z;
        return 1;
    }
    if (to_target.z == 0.0f) {
        len = func_0038CEA8(&to_target);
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
                f32 distance = func_0038CEA8(&to_target);
                func_0038CF68(out, &to_target, distance - margin);
                vec_add_ab(out, out, &center);
                return 1;
            }
            func_0038CE20(out, &to_target, half_size[1] / az);
        } else {
            f32 ax = fabs_asm(to_target.x);
            if (ax < half_size[0]) {
                f32 distance = func_0038CEA8(&to_target);
                func_0038CF68(out, &to_target, distance - margin);
                vec_add_ab(out, out, &center);
                return 1;
            }
            func_0038CE20(out, &to_target, half_size[0] / ax);
        }
        len = func_0038CEA8(&to_target);
        if (margin + func_0038CF00(out, &center) < len) {
            return 0;
        }
    }
    vec_add_ab(out, out, &center);
    return 1;
}
/* localdecomp:end func_L30_00343830 */

/* localdecomp:start func_L30_00343AC8 */
__asm__(".extern D_L30_001DCE54, 4");
extern f32 D_L30_001DCE54;
__asm__(".extern D_L30_001DCE58, 4");
extern f32 D_L30_001DCE58;
__asm__(".extern D_L30_001DCE5C, 4");
extern f32 D_L30_001DCE5C;
__asm__(".extern D_L30_001DCE60, 4");
extern f32 D_L30_001DCE60;
__asm__(".extern D_L30_001DCE64_00343AC8, 4");
extern f32 D_L30_001DCE64_00343AC8;
__asm__(".extern D_L30_001DCE68, 4");
extern f32 D_L30_001DCE68;
__asm__(".extern D_L30_001DCE6C, 4");
extern f32 D_L30_001DCE6C;
__asm__(".extern D_L30_001DCE70_00343AC8, 4");
extern f32 D_L30_001DCE70_00343AC8;
__asm__(".extern D_L30_001DCE74, 4");
extern f32 D_L30_001DCE74;
__asm__(".extern D_L30_001DCE78_00343AC8, 4");
extern f32 D_L30_001DCE78_00343AC8;
__asm__(".extern D_L30_001DCE7C, 4");
extern f32 D_L30_001DCE7C;
__asm__(".extern D_L30_001DCE80, 4");
extern f32 D_L30_001DCE80;
__asm__(".extern D_L30_001DCE84, 4");
extern f32 D_L30_001DCE84;
__asm__(".extern D_L30_001DCE88_00343AC8, 4");
extern f32 D_L30_001DCE88_00343AC8;
__asm__(".extern D_L30_001DCE8C_00343AC8, 4");
extern f32 D_L30_001DCE8C_00343AC8;
extern void func_0038D000(void *, void *, void *);

/* Gets the platform's box: half-width and half-height by class, scaled with the moby and turned
   by its matrix, and the offset of the box's center for that class. Any of the three outputs may
   be null. */
void func_L30_00343AC8(void *moby_arg, void *offset_arg, f32 *half_width_out, f32 *half_height_out) {
    u8 *moby = moby_arg;
    vu0_v4 *offset = offset_arg;
    vu0_v4 t;
    f32 half_width;
    f32 half_height;
    f32 scale;

    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1745:
        half_width = D_L30_001DCE58;
        half_height = D_L30_001DCE54;
        break;
    case 0x19B7:
        half_width = D_L30_001DCE60;
        half_height = D_L30_001DCE5C;
        break;
    case 0x19B9:
        half_width = D_L30_001DCE6C;
        half_height = D_L30_001DCE68;
        break;
    case 0x1A2A:
        half_width = D_L30_001DCE74;
        half_height = D_L30_001DCE70_00343AC8;
        break;
    case 0x1AED:
        half_width = D_L30_001DCE7C;
        half_height = D_L30_001DCE78_00343AC8;
        break;
    case 0x1AEF:
        half_width = D_L30_001DCE84;
        half_height = D_L30_001DCE80;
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
    func_0038D000(&t, &t, moby + 0xC0);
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

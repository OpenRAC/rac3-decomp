#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_gravity_collide_sphere.h"

/* localdecomp:start func_L01_0045CCD8 */
#include "vu0.h"
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern u8 coll_result_0045CCD8[];

/* One collision pass for a walker whose up axis follows the moby's matrix: tests its body
   sphere, and on a touch records the contact and pushes the moby out. Returns whether it did. */
s32 walker_gravity_collide_sphere(u8 *moby, u8 *walker) {
    f32 center[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 local_offset[4] __attribute__((aligned(16)));
    u8 *hit;

    *(vu0_q *)local_offset = 0;
    local_offset[2] = *(f32 *)(walker + 4) + *(f32 *)walker;
    *(vu0_q *)offset = *(vu0_q *)local_offset;
    vec_rotate_by_matrix(offset, offset, moby + 0xC0);
    vec_add_ba(center, moby + 0x10, offset);
    if (coll_sphere_push(center, *(s32 *)(walker + 0x38) & 2, moby, *(f32 *)walker) != 0) {
        hit = coll_result_0045CCD8;
        *(s32 *)(walker + 0x84) = *(s32 *)(hit + 0x18);
        *(vu0_q *)(walker + 0x60) = *(vu0_q *)(hit + 0x20);
        *(vu0_q *)center = *(vu0_q *)(hit + 0x30);
        vec_sub_ab(moby + 0x10, center, offset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045CCD8 */

/* localdecomp:start func_L01_0045CDA0 */
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(f32, void *, void *);
extern s32 coll_line(void *, void *, s32, u8 *, s32);
extern f32 gravity_height_at(void *);
extern u8 coll_result_0045CDA0[];

/* Probes the ground along the local up direction, from step-up above to step-down below the
   moby, and records its gravity height, moby and normal. */
void walker_gravity_probe_ground(u8 *moby, u8 *walker) {
    f32 up[4] __attribute__((aligned(16)));
    f32 top[4] __attribute__((aligned(16)));
    f32 bottom[4] __attribute__((aligned(16)));
    u8 *hit;

    gravity_direction(moby + 0x10, up, 1);
    vec_set_length(*(f32 *)(walker + 8) + 0.1f, top, up);
    vec_set_length(-*(f32 *)(walker + 0xC) - 0.1f, bottom, up);
    vec_add_ba(top, top, moby + 0x10);
    vec_add_ba(bottom, bottom, moby + 0x10);
    if (coll_line(top, bottom, 0, moby, 0) != 0) {
        *(f32 *)(walker + 0x90) = gravity_height_at(coll_result_0045CDA0 + 0x20);
        hit = coll_result_0045CDA0;
        *(s32 *)(walker + 0x88) = *(s32 *)(hit + 0x18);
        *(s32 *)(walker + 0x8C) = *(s32 *)(hit + 0x1C);
        *(s32 *)(walker + 0xD8) = -1;
        vec_set_length(1.0f, walker + 0x50, hit + 0x40);
    } else {
        *(s32 *)(walker + 0x90) = 0;
        *(s32 *)(walker + 0xD8) = -1;
        *(s32 *)(walker + 0x88) = 0;
        *(s32 *)(walker + 0x8C) = 0;
        qzero(walker + 0x50);
    }
}
/* localdecomp:end func_L01_0045CDA0 */

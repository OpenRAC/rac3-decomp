#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L40_00491568);

/* localdecomp:start func_L40_00491588 */
#include "vu0.h"
extern u8 *level_cuboids_l40[];
/* nav_box_contains: Tests whether a point is inside the unit box of a placed shape (shape rows of 128 bytes in `level_cuboids_l40`: position at +0x30, rotation at +0x40).
 * @param pos the point.
 * @param idx the shape index.
 * @return 1 when |x|, |y| and |z| of the local point are 1 or less.
 */
s32 nav_box_contains(void *pos, s32 idx) {
    extern void vec_rotate_by_matrix(void *, void *, void *);
    s32 tab=(s32)level_cuboids_l40[0];
    vu0_v4 local;
    s32 r;
    vec_sub_ab(&local,pos,(u8 *)((idx << 7)+tab)+0x30);
    vec_rotate_by_matrix(&local,&local,(u8 *)((idx << 7)+tab)+0x40);
    r=0;
    if (fabs_asm(local.x)<=1.0f && fabs_asm(local.y)<=1.0f && fabs_asm(local.z)<=1.0f) r=1;
    return r;
}
/* localdecomp:end func_L40_00491588 */

/* localdecomp:start func_L40_00491620 */
#include "vu0.h"

extern u8 *level_cylinders[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length_xy(void *);

/* nav_cylinder_contains: Tests whether a point is inside the unit cylinder of a placed shape (rows of 128 bytes in `level_cylinders`).
 * @param pos the point.
 * @param idx the shape index.
 * @return 1 when the local xy length and |z| are 1 or less.
 */
s32 nav_cylinder_contains(void *pos, s32 idx) {
    s32 tab = (s32)level_cylinders[0];
    vu0_v4 local;
    s32 r;

    vec_sub_ab(&local, pos, (u8 *)((idx << 7) + tab) + 0x30);
    r = 0;
    vec_rotate_by_matrix(&local, &local, (u8 *)((idx << 7) + tab) + 0x40);
    if (vec_length_xy(&local) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        r = 1;
    }
    return r;
}
/* localdecomp:end func_L40_00491620 */

/* localdecomp:start func_L40_004916B0 */
extern u8 *level_spheres[];
extern f32 vec_length(void *);

/* nav_sphere_contains: Tests whether a point is inside the unit sphere of a placed shape (rows of 128 bytes in `level_spheres`).
 * @param pos the point.
 * @param idx the shape index.
 * @return 1 when inside.
 */
s32 nav_sphere_contains(void *pos, s32 idx) {
    s32 tab = (s32)level_spheres[0];
    vu0_v4 local;

    vec_sub_ab(&local, pos, (u8 *)((idx << 7) + tab) + 0x30);
    vec_rotate_by_matrix(&local, &local, (u8 *)((idx << 7) + tab) + 0x40);
    return vec_length(&local) <= 1.0f;
}
/* localdecomp:end func_L40_004916B0 */

LINKER_REMNANT("asm/levels", func_L40_00491728);

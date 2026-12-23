#include "common.h"

/* localdecomp:start func_L01_003F7350 */
#include "vu0.h"

extern u8 *D_L01_001DF840;
extern f32 func_0038CED8(void *);
extern s32 func_L01_003F7490(vu0_v4 p, u8 *o, f32 r);

/* Looks up the point's cell in the 64 x 64 grid of level volumes (16 units to a cell) and
   returns the first volume record there that a sphere of the given radius at the point touches,
   or 0. */
u8 *func_L01_003F7350(vu0_v4 *point, f32 radius) {
    vu0_v4 center;
    vu0_v4 *center_ptr = &center;
    vu0_v4 offset;
    f32 volume_radius;
    s32 cell_x;
    s32 cell_y;
    u8 *grid;
    u8 *cell;
    u8 *volume;
    s32 i;

    center = *point;
    cell_x = (s32)(center.x * 0.0625f);
    cell_y = (s32)(center.y * 0.0625f);
    if (cell_x >= 0 && cell_y >= 0 && cell_x <= 64 && cell_y <= 64) {
        grid = D_L01_001DF840;
        cell = (u8 *)*(s32 *)(grid + (cell_y * 64 + cell_x) * 4);
        if (cell == 0) {
            return 0;
        }
        cell += (s32)grid;
        for (i = 0; i < *(s32 *)cell; i++) {
            volume = cell + 0x10 + i * 0x30;
            vec_sub_ab(&offset, volume, center_ptr);
            volume_radius = *(f32 *)(volume + 0xC);
            offset.w = 1.0f;
            if (func_0038CED8(&offset) < volume_radius + radius) {
                if (func_L01_003F7490(*center_ptr, volume, radius) != 0) {
                    return volume;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003F7350 */

/* localdecomp:start func_L01_003F7490 */
#include "vu0.h"

extern u8 *D_L01_001E0100_003F7490;
extern u8 *D_L01_001E012C_003F7490;
extern u8 *D_L01_001E0124_003F7490;
extern u8 *D_L01_001E011C_003F7490;
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);

/* Tests whether point p is inside the volume a grid record refers to (type 3 box, 5 sphere, 6
   cylinder, 7 pill); radius widens only the sphere. Returns 0 for other types. */
s32 func_L01_003F7490(vu0_v4 p, u8 *volume, f32 radius) {
    vu0_v4 cap;
    vu0_v4 offset;
    vu0_v4 local;

    switch (*(s32 *)(volume + 0x10)) {
    case 3: {
        u8 *shape = D_L01_001E0100_003F7490 + *(s32 *)(volume + 0x14) * 0x80;
        vec_sub_ab(&offset, &p, shape + 0x30);
        *(s32 *)&offset.w = 0;
        func_0038D000(&local, &offset, shape + 0x40);
        return local.x >= -1.0f && local.x <= 1.0f && local.y >= -1.0f && local.y <= 1.0f &&
               local.z >= -1.0f && local.z <= 1.0f;
    }
    case 6: {
        u8 *shape = D_L01_001E012C_003F7490 + *(s32 *)(volume + 0x14) * 0x80;
        s32 result = 0;
        vec_sub_ab(&offset, &p, shape + 0x30);
        *(s32 *)&offset.w = 0;
        func_0038D000(&local, &offset, shape + 0x40);
        if (func_0038CED8(&local) < 1.0f && local.z >= -1.0f && local.z <= 1.0f) {
            result = 1;
        }
        return result;
    }
    case 5: {
        u8 *shape = D_L01_001E0124_003F7490 + *(s32 *)(volume + 0x14) * 0x80;
        f32 s = func_0038CEA8(shape) + radius;
        return func_0038CF00(&p, shape + 0x30) < s;
    }
    case 7: {
        u8 *shape = D_L01_001E011C_003F7490 + *(s32 *)(volume + 0x14) * 0x90;
        vec_sub_ab(&offset, &p, shape + 0x30);
        *(s32 *)&offset.w = 0;
        func_0038D000(&local, &offset, shape + 0x40);
        if (func_0038CED8(&local) < 1.0f && local.z >= -1.0f && local.z <= 1.0f) {
            return 1;
        }
        /* a pill: the cylinder above plus a round cap at each end */
        cap.x = 0.0f;
        cap.y = 0.0f;
        cap.z = 1.0f;
        cap.w = 1.0f;
        func_0038D000(&local, &cap, shape);
        vec_add_ab(&local, &local, shape + 0x30);
        vec_sub_ab(&cap, &p, &local);
        if (func_0038CEA8(&cap) < *(f32 *)(shape + 0x80)) {
            return 1;
        }
        cap.x = 0.0f;
        cap.y = 0.0f;
        cap.w = 1.0f;
        cap.z = -1.0f;
        func_0038D000(&local, &cap, shape);
        vec_add_ab(&local, &local, shape + 0x30);
        vec_sub_ab(&cap, &p, &local);
        if (func_0038CEA8(&cap) < *(f32 *)(shape + 0x80)) {
            return 1;
        }
        return 0;
    }
    }
    return 0;
}
/* localdecomp:end func_L01_003F7490 */

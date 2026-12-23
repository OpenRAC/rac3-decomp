#include "common.h"

typedef struct Obj_003A2C98 {
    u8 pad00[0x10];
    s32 f10;
    s32 layer_count;
    u8 pad18[0xC];
    f32 scroll_speed;
    f32 swirl_radius;
    f32 swirl_rate;
    f32 swirl_angle;
    u8 pad34[0x20];
    f32 drift_x;
    f32 drift_y;
    u8 pad5C[4];
    f32 offsets[1];
} Obj_003A2C98;

/* localdecomp:start func_L02_003A2C98 */
extern f32 D_L02_001DC968[];
extern f32 D_L02_001DC988[];
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

extern f32 D_001D5324;
__asm__(".extern D_001D5324, 16");
/* Scrolls the texture offsets of each water layer by one frame: the layer's base speed, plus the
   drift and an optional swirl, wrapped to the fractional part. The first argument is not used. */
void func_L02_003A2C98(s32 moby_addr, Obj_003A2C98 *pvars) {
    f32 *speeds;
    f32 *offset;
    s32 layer;
    f32 zero;
    f32 fx;
    f32 fy;
    f32 a;

    if (pvars->f10 != 0) {
        s32 n = pvars->layer_count;
        speeds = D_L02_001DC988;
        if (n >= 3) {
            goto done;
        }
    }
    speeds = D_L02_001DC968;
done:
    for (layer = 0; layer < pvars->layer_count; layer++, speeds += 2) {
        offset = &pvars->offsets[layer * 2];
        a = D_001D5324 * pvars->scroll_speed;
        {
            f32 x = offset[0] + speeds[0] * a;
            f32 y = offset[1] + speeds[1] * a;
            fy = y - (f32)(s32)y;
            fx = x - (f32)(s32)x;
        }
        offset[1] = fy;
        offset[0] = fx;
        if (pvars->drift_x != 0.0f || pvars->drift_y != 0.0f) {
            f32 x = fx + pvars->drift_x;
            f32 y = fy + pvars->drift_y;
            offset[0] = x - (f32)(s32)x;
            offset[1] = y - (f32)(s32)y;
        }
        if (pvars->swirl_radius != 0.0f) {
            f32 x, y, s, nx, ny, t;
            t = func_0038DAB8(pvars->swirl_angle, pvars->swirl_rate);
            pvars->swirl_angle = t;
            a = t;
            if (layer & 1) {
                a = -a;
            }
            s = func_0038D098(a);
            x = speeds[0];
            x *= pvars->swirl_radius;
            x *= s;
            s = func_0038D0B0(a);
            y = speeds[1];
            y *= pvars->swirl_radius;
            y *= s;
            nx = offset[0] + x;
            ny = offset[1] + y;
            offset[0] = nx - (f32)(s32)nx;
            offset[1] = ny - (f32)(s32)ny;
        }
    }
}
/* localdecomp:end func_L02_003A2C98 */

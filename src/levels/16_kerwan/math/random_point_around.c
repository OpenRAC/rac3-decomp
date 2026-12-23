#include "common.h"

/* localdecomp:start func_L16_003E8D20 */
#include "vu0.h"
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);

/* Writes a random point on the horizontal plane around a base point, at a distance between the
   two bounds in a random direction. */
void func_L16_003E8D20(void *out_point, void *center, f32 min_dist, f32 max_dist)
{
    vu0_v4 offset;
    f32 yaw;

    qzero(&offset);
    yaw = func_00382538();
    offset.x = func_0038D098(yaw);
    offset.y = func_0038D0B0(yaw);
    func_0038CE20(&offset, &offset, func_003824E0(min_dist, max_dist));
    vec_add_ba(out_point, &offset, center);
}
/* localdecomp:end func_L16_003E8D20 */

/* localdecomp:start func_L16_003E8DC0 */
extern void func_L16_003E8D20(void *out, void *base, f32 lo, f32 hi);
extern void *func_003C24B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 D_L16_001DF638;
extern f32 D_L16_001DF63C;
__asm__(".extern D_L16_001DF638, 4");
__asm__(".extern D_L16_001DF63C, 4");

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad1[0x10];
    u8 a;
    u8 pad2;
    s16 b;
    u8 pad3[0x34];
    u8 *sub;
} L16Obj;

/* Spawns a burst of light beams (class 0x1D2C): stores the axis, tint, size, texture and beam
   length, then places four points, the first ones fixed near the position and the rest
   scattered, each with its own width and texture offset. Returns the moby or 0. */
void *func_L16_003E8DC0(void *position, u8 *offset, f32 *axis, u8 texture, s32 tint, f32 radius, f32 fu, f32 length)
{
    L16Obj *burst;
    u8 *pvars;
    s32 i;
    s32 first_scattered;

    burst = func_003C24B0(0x1D2C, 0x90);
    if (burst == 0) return 0;
    pvars = burst->sub;
    burst->b = 0xFF;
    burst->a = 0xFF;
    first_scattered = 1;
    vec_add_ba(&burst->pos, position, offset);
    *(vu0_q *)(pvars + 0x40) = *(vu0_q *)axis;
    pvars[0x6E] = 4;
    *(s32 *)(pvars + 0x68) = tint;
    *(f32 *)(pvars + 0x64) = length;
    pvars[0x6F] = texture;
    *(f32 *)(pvars + 0x60) = radius;
    i = 0;
    offset = pvars;
    axis = (f32 *)(pvars + 0x50);
    for (; i < 4 && i < pvars[0x6E]; i++, axis++, offset += 16) {
        if (i < (s32)(pvars[0x6E] * 0.5f)) {
            if (i == 0) {
                *(vu0_q *)pvars = *(vu0_q *)&burst->pos;
            } else {
                func_L16_003E8D20(offset, position, 1.5f, radius * 0.8f);
            }
            ((f32 *)offset)[3] = D_L16_001DF638 + func_003824E0(-0.5f, 3.0f);
            *axis = func_003824E0(-5.0f, 5.0f);
        } else {
            if (first_scattered) {
                first_scattered = 0;
                vec_sub_ab(pvars + 0x80, pvars + 0x10, pvars);
                func_0038CE20(pvars + 0x80, pvars + 0x80, 0.5f);
                vec_add_ab(pvars + 0x80, pvars + 0x80, pvars);
                func_L16_003E8D20(offset, pvars + 0x80, 0.2f, radius * 0.3f);
            } else {
                func_L16_003E8D20(offset, pvars + 0x70, 0.25f, 0.75f);
            }
            *(vu0_q *)(pvars + 0x70) = *(vu0_q *)offset;
            ((f32 *)offset)[3] = D_L16_001DF63C + func_003824E0(0.0f, 0.3f);
            *axis = *(f32 *)(pvars + 0x64) * func_003824E0(0.75f, 0.95f);
        }
    }
    func_L01_004450F0(burst, 0, -1);
    return burst;
}
/* localdecomp:end func_L16_003E8DC0 */

/* localdecomp:start func_L16_003E9068 */
extern vu0_v4 D_001E2B00;
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);

/* Draws one beam of the given length centered on a point along an axis, after moving the point
   towards the camera by a given distance. Each of the two colors has its alpha byte added into
   the top byte, twice over. */
void func_L16_003E9068(void *point, void *axis, f32 toward_camera, f32 beam_width, f32 f2, f32 length, f32 tex_offset,
                       s32 color0, s32 color1, u8 alpha0, u8 alpha1, s32 texture)
{
    vu0_v4 end_a;
    vu0_v4 end_b;
    vu0_v4 half;
    vu0_v4 center;

    vec_sub_ab(&center, &D_001E2B00, point);
    func_0038CF68(&center, &center, toward_camera);
    vec_add_ba(&center, &center, point);
    func_0038CE20(&half, axis, length * 0.5f);
    vec_add_ab(&end_b, &center, &half);
    color0 += alpha0 << 24;
    color1 += alpha1 << 24;
    color0 += alpha0 << 24;
    color1 += alpha1 << 24;
    vec_sub_ab(&end_a, &center, &half);
    func_L01_0040A8C0(&end_a, &end_b, texture, 1, color0, color0, color1, color1, beam_width, f2, tex_offset);
}
/* localdecomp:end func_L16_003E9068 */

#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L24_003A7AA8 */
typedef struct {
    u8 pad0[0x28];
    f32 f28;
    u8 pad2C[4];
} S_3A7AA8;
extern S_3A7AA8 D_L24_002B9460[];
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_L01_00446780(void *, void *, s32, s32, s32, s32, f32, f32, f32);

/* Deals the moby's melee damage: damage balls at four points along its forward axis, with a
   radius that grows with the power level. */
void func_L24_003A7AA8(u8 *moby, u8 *pvars) {
    f32 point[4] __attribute__((aligned(16)));
    f32 near_point[4] __attribute__((aligned(16)));
    f32 far_point[4] __attribute__((aligned(16)));
    f32 origin[4] __attribute__((aligned(16)));
    f32 back_offset[4] __attribute__((aligned(16)));
    f32 strength = 8.0f;
    f32 radius;
    f32 f20;
    if (*(s32 *)(pvars + 0x980) > 0) {
        strength = D_L24_002B9460[*(s32 *)(pvars + 0x980) - 1].f28 * strength;
    }
    *(vu0_q *)origin = *(vu0_q *)(moby + 0x10);
    func_0038CE20(back_offset, moby + 0xD0, -0.5f);
    vec_add_ba(origin, origin, back_offset);
    radius = 0.419999987f;
    origin[2] = origin[2] + *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 2.20000005f;
    func_0038CE20(near_point, moby + 0xC0, 2.0f);
    f20 = 1.0f;
    func_0038CE20(far_point, moby + 0xC0, 4.69999981f);
    vec_add_ba(near_point, near_point, origin);
    vec_add_ab(far_point, far_point, origin);
    func_L01_00446780(moby, near_point, 0x10000, 0, 1, 0, radius, strength, f20);
    func_003C4098(point, near_point, far_point, 0.25f);
    func_L01_00446780(moby, point, 0x10000, 0, 1, 0, radius, strength, f20);
    func_003C4098(point, near_point, far_point, 0.550000012f);
    func_L01_00446780(moby, point, 0x10000, 0, 1, 0, radius, strength, f20);
    func_003C4098(point, near_point, far_point, 0.850000024f);
    func_L01_00446780(moby, point, 0x10000, 0, 1, 0, radius, strength, f20);
}
/* localdecomp:end func_L24_003A7AA8 */

/* localdecomp:start func_L24_003A7CE8 */
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00466588(void *, void *, s32, s32, s32, s32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_00382468(s32);
extern void func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);

/* Per-frame particles of the controllable exhibit: one at joint 0, and at power level 1 or more
   three smoke puffs between points 2 and 1 with that level's colors. */
void func_L24_003A7CE8(void *moby, u8 *pvars) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 point2[4] __attribute__((aligned(16)));
    f32 point1[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    s32 level_index;
    s32 i;

    qzero(velocity);
    func_003C2EC0(moby, 0, matrix);
    *(vu0_q *)pos = *(vu0_q *)matrix;
    func_0038CF68(pos, pos, 0.3f);
    vec_add_ab(pos, pos, &matrix[12]);
    func_L01_00466588(pos, velocity, 0x70000FF, 0x10000FF, func_00382498(8, 0xC), 1, 50000.0f);
    if (*(s32 *)(pvars + 0x980) != 0) {
        level_index = *(s32 *)(pvars + 0x980) - 1;
        func_003C2F58(moby, 2, point2);
        func_003C2F58(moby, 1, point1);
        for (i = 0; i < 3; i++) {
            func_003C4098(pos, point1, point2, func_003824E0(0.4f, 1.0f));
            qzero(velocity);
            velocity[0] = func_003824E0(-0.02f, 0.02f);
            velocity[1] = func_003824E0(-0.02f, 0.02f);
            if (func_00382468(5) == 0) {
                func_0038CF68(velocity, velocity, 20.0f);
            }
            velocity[2] = func_003824E0(0.05f, 0.1f);
            pos[2] = pos[2] - 0.5f;
            func_L01_004637C8(pos, velocity, *(s32 *)&D_L24_002B9460[level_index].pad0[0], *(s32 *)&D_L24_002B9460[level_index].pad0[4], (*(s32 *)&D_L24_002B9460[level_index].pad0[16] * 5 + 2) / 6, *(s32 *)&D_L24_002B9460[level_index].pad0[8], *(s32 *)&D_L24_002B9460[level_index].pad0[12], 1);
        }
    }
}
/* localdecomp:end func_L24_003A7CE8 */

/* localdecomp:start func_L24_003A7F58 */
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);

/* Draw callback: a glow quad just in front of the moby's joint 0. */
void func_L24_003A7F58(void *moby) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    func_003C2EC0(moby, 0, matrix);
    *(vu0_q *)pos = *(vu0_q *)matrix;
    func_0038CF68(pos, pos, 0.1f);
    vec_add_ab(pos, pos, &matrix[12]);
    func_003D9508(pos, 0xB, 0x20000080, 1, 0.5f, 0.08f, 0.0f);
}
/* localdecomp:end func_L24_003A7F58 */

/* localdecomp:start func_L24_003A7FD8 */

extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L03_00433C70(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00466588(void *, void *, s32, s32, s32, s32, f32);

/* Sends a damaging line from just in front of joint 0, stronger with the charge in pvars+0x95C,
   and drops a particle at a random spot between its start and end. */
void func_L24_003A7FD8(void *moby, u8 *pvars) {
    f32 start[4] __attribute__((aligned(16)));
    f32 spark_pos[4] __attribute__((aligned(16)));
    f32 spark_vel[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    f32 zero = 0.0f;
    func_003C2EC0(moby, 0, matrix);
    *(vu0_q *)start = *(vu0_q *)matrix;
    func_0038CF68(start, start, 0.1f);
    vec_add_ab(start, start, &matrix[12]);
    func_L03_00433C70(moby, start, pvars + 0x970, 0x10000, 0, 1, 0, (f32)(*(s32 *)(pvars + 0x95C) + 4), zero);
    *(vu0_q *)end = *(vu0_q *)(pvars + 0x970);
    func_003C4098(spark_pos, start, end, func_003824E0(zero, 1.0f));
    *(vu0_q *)spark_vel = *(vu0_q *)matrix;
    func_0038CF68(spark_vel, spark_vel, 0.02f);
    func_L01_00466588(spark_pos, spark_vel, 0x40000FFF, 0x10000FF, func_00382498(5, 8), 1, 25000.0f);
}
/* localdecomp:end func_L24_003A7FD8 */

/* localdecomp:start func_L24_003A8118 */
extern vu0_q D_L24_001E8F60;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_0040A8C0(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
extern void *func_L01_00470668(void *, void *, s32, f32);

/* Draw callback for the charged beam: traces 10 units from joint 0 (stopping at collision),
   draws the beam with a glow at both ends and throws glares from the far end; all grow with the
   charge in pvars+0x95C. */
void func_L24_003A8118(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 start[4] __attribute__((aligned(16)));
    f32 spark_dir[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 end_copy[4] __attribute__((aligned(16)));
    u8 *end;
    f32 glow_size;
    s32 i;

    func_003C2EC0(moby, 0, matrix);
    *(vu0_q *)start = *(vu0_q *)matrix;
    func_0038CF68(start, start, 0.1f);
    end = pvars + 0x970;
    vec_add_ab(start, start, &matrix[12]);
    func_0038CF68(end, matrix, 10.0f);
    vec_add_ab(end, start, end);
    if (func_003D3CB0(start, end, 2, moby, 0) != 0) {
        *(vu0_q *)end = D_L24_001E8F60;
    }
    *(vu0_q *)end_copy = *(vu0_q *)end;
    func_L01_0040A8C0(start, end_copy, 0xE, 0, 0x8010104F, 0x8010104F, 0x8010104F, 0x8010104F, (f32)*(s32 *)(pvars + 0x95C) * 0.1f, 1.0f, 0.0f);
    glow_size = (f32)*(s32 *)(pvars + 0x95C) * 0.1f + (func_003824E0(0.0f, 0.1f) + 0.5f);
    func_003D9508(start, 0x31, 0x8010104F, 0, glow_size, 0.08f, func_00382538());
    glow_size = (f32)*(s32 *)(pvars + 0x95C) * 0.1f + (func_003824E0(0.0f, 0.2f) + 0.5f);
    func_003D9508(end, 0x31, 0x8010104F, 0, glow_size, 0.08f, func_00382538());
    glow_size = (f32)*(s32 *)(pvars + 0x95C) * 0.1f;
    for (i = 0; i < *(s32 *)(pvars + 0x95C) + 1; i++) {
        qzero(spark_dir);
        spark_dir[0] = func_003824E0(-3.0f - glow_size, glow_size + 3.0f) * 0.0200000014f;
        spark_dir[1] = func_003824E0(-3.0f - glow_size, glow_size + 3.0f) * 0.0200000014f;
        spark_dir[2] = (func_003824E0(0.0f, 1.0f) + 2.0f) * 0.0200000014f;
        func_L01_00470668(pvars + 0x970, spark_dir, ((*(s32 *)(pvars + 0x95C) * 2 + 15) * 5 + 2) / 6, 6.98131726e-06f);
    }
}
/* localdecomp:end func_L24_003A8118 */

/* localdecomp:start func_L24_003A8400 */
extern f32 func_0038D0B0(f32);
extern void func_0038D2D0(void *, f32);
extern f32 func_0038D098(f32);
extern void func_003D9740(void *, s32, s32, s32, s32, f32);

/* Draws one spinning, pulsing flattened ring at the moby; the angle in degrees sets its spin
   phase, size and alpha. */
void func_L24_003A8400(u8 *moby, s32 angle_deg, s32 colour, s32 texture, f32 height) {
    f32 matrix[16] __attribute__((aligned(16)));
    f32 pulse = func_0038D0B0((f32)(angle_deg - 0xB4) * 0.017453292f) * 0.1f;
    f32 alpha_wave;
    height = height * (3.0f - pulse);
    func_0038D2D0(matrix, pulse + 2.0f);
    matrix[10] = height;
    *(vu0_q *)&matrix[12] = *(vu0_q *)(moby + 0x10);
    alpha_wave = func_0038D098((f32)(angle_deg % 0x168) * 0.017453292f);
    func_003D9740(matrix, texture, ((s32)(alpha_wave * 16.0f + 32.0f) << 24) | colour, 5, 1, (f32)angle_deg / 360.0f);
}
/* localdecomp:end func_L24_003A8400 */

/* localdecomp:start func_L24_003A8530 */
extern void func_L24_003A8400(u8 *, s32, s32, s32, f32);

/* Draws three colored rings whose phases follow the moby's timer (+0x96), offset by 0, 40 and
   160 degrees. */
void func_L24_003A8530(u8 *moby, f32 height) {
    s32 angle;
    func_L24_003A8400(moby, *(u16 *)(moby + 0x96), 0x401080, 0x22, height);
    angle = *(u16 *)(moby + 0x96);
    angle += 0x28;
    func_L24_003A8400(moby, angle >= 0x168 ? angle - 0x168 : angle, 0x802040, 0x27, height);
    angle = *(u16 *)(moby + 0x96);
    angle += 0xA0;
    func_L24_003A8400(moby, angle >= 0x168 ? angle - 0x168 : angle, 0x40FF, 0x28, height);
}
/* localdecomp:end func_L24_003A8530 */

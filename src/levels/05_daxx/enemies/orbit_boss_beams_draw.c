#include "common.h"

/* localdecomp:start func_L05_003B21A8 */
#include "vu0.h"

extern vu0_q D_L05_001E1D70[] __attribute__((section(".sdata")));
extern void func_003A9440(s32, unsigned long);
extern s32 func_L05_003B1E80(s32, s32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C4C18(void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Returns the green byte of a random number from lo to hi, in place. */
static __inline__ u32 green_003B21A8(s32 lo, s32 hi) {
    u32 g = func_00382498(lo, hi) & 0xFF00;
    return g;
}

/* Returns the blue byte of a random number from lo to hi, in place. */
static __inline__ u32 blue_003B21A8(s32 lo, s32 hi) {
    u32 b = func_00382498(lo, hi) & 0xFF0000;
    return b;
}

/* Returns color c with random green and blue parts from the two ranges added. */
static __inline__ u32 colour_003B21A8(u32 base, s32 green_lo, s32 green_hi, s32 blue_lo, s32 blue_hi) {
    u32 result = base;
    result |= green_003B21A8(green_lo, green_hi);
    result |= blue_003B21A8(blue_lo, blue_hi);
    return result;
}

/* Draw callback: draws each switched-on boss beam from its joint to the stored end point, with
   flickering colors. */
void func_L05_003B21A8(u8 *moby) {
    u8 *pvars;
    s32 i;
    vu0_q joint_matrix[4];
    vu0_v4 from;
    vu0_v4 to;
    u32 core_color;
    u32 edge_color;
    s32 joint;
    vu0_q *p;

    pvars = *(u8 **)(moby + 0x68);
    func_003A9440(0x47, 0x53001);
    for (i = 0; i < 2; i++) {
        if ((pvars[0x2BB] >> i) & 1) {
            joint = func_L05_003B1E80(i, 1);
            func_003C2EC0(moby, joint, joint_matrix);
            p = &joint_matrix[3];
            *(vu0_q *)&from = *p;
            p = D_L05_001E1D70 + i;
            *(vu0_q *)&to = *p;
            func_003C4C18(&from, 0.035f);
            func_003C4C18(&to, 0.045f);
            core_color = colour_003B21A8(0x800000FF, 0x2000, 0xFF00, 0x200000, 0x600000);
            edge_color = colour_003B21A8(0x80000080, 0, 0x4000, 0, 0x200000);
            func_L01_0040A8C0(&from, &to, 0xE, 1, core_color, core_color, edge_color, edge_color, 0.1f, 1.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_L05_003B21A8 */

/* localdecomp:start func_L05_003B2348 */
#include "vu0.h"
extern int abs(int);
typedef struct {
    char pad0[0x10];
    vu0_v4 pos;
    char pad20[0xC];
    f32 f2C;
    char pad30[0x90];
    char mat[0x38];
    f32 fF8;
} S_3B2348;

__asm__(".extern D_L05_001DE7A0, 4");
extern s32 D_L05_001DE7A0;
extern s32 D_L05_001DE7C0[2];
extern f32 D_L05_001DE7D8[2];
extern f32 D_L05_001DE7E8[2];
extern f32 D_L05_001DE7F8[2];
extern f32 D_L05_001DE808[2];
extern s32 func_00382468(s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L05_003B24B8(u8 *, f32, f32);

/* Emits the boss's five thruster flames from offsets in its own frame, mirrored left to right.
   The number of thrusters set in D_L05_001DE7A0 only fire one frame in seven, which probably
   shows damage. */
void func_L05_003B2348(S_3B2348 *moby) {
    s32 i;
    vu0_v4 point;
    for (i = 0; i < 5; i++) {
        s32 slot;
        s32 mirrored;
        if (i < D_L05_001DE7A0 && func_00382468(7) != 0) {
            continue;
        }
        slot = D_L05_001DE7C0[i];
        *(vu0_q *)&point = 0;
        mirrored = 2 - abs(2 - slot);
        point.x = D_L05_001DE7D8[mirrored];
        point.y = D_L05_001DE7E8[mirrored];
        point.z = D_L05_001DE7F8[mirrored];
        if (slot >= 3) {
            point.y = -point.y;
        }
        func_0038CE20(&point, &point, moby->f2C);
        func_0038D000(&point, &point, moby->mat);
        vec_add_ab(&point, &moby->pos, &point);
        func_L05_003B24B8((u8 *)&point, func_0038DAB8(moby->fF8, 3.1415927f), D_L05_001DE808[mirrored]);
    }
}
/* localdecomp:end func_L05_003B2348 */

/* localdecomp:start func_L05_003B24B8 */
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns 4 to 8 flame particles at p, heading within 30 degrees of the given yaw and of level,
   with sizes multiplied by size_scale. */
void func_L05_003B24B8(u8 *position, f32 yaw, f32 size_scale) {
    f32 velocity[4];
    s32 left;
    s32 n2;
    s32 spin;
    f32 speed;
    f32 yaw_offset;
    f32 flame_yaw;
    f32 flame_pitch;
    f32 size;

    s32 count;
    count = func_00382498(4, 8);
    if (count > 0) {
        left = count;
        do {
            left--;
            speed = func_003824E0(15.0f, 20.0f) * 0.020000001f;
            yaw_offset = func_003824E0(-0.52359879f, 0.52359879f);
            flame_yaw = func_0038DAB8(yaw, yaw_offset);
            flame_pitch = func_003824E0(-0.52359879f, 0.52359879f);
            func_00382760(velocity, speed, flame_yaw, flame_pitch);
            size = func_003824E0(2.5f, 3.0f) * size_scale;
            n2 = func_00382498(4, 10);
            spin = func_00382468(2) != 0 ? 1 : -1;
            func_L01_0046FB40(position, velocity, n2, 0x204080, spin, 110, 32, 0, size * 210000.0f, size * 0.75f * 210000.0f, 0.0f);
        } while (left != 0);
    }
}
/* localdecomp:end func_L05_003B24B8 */

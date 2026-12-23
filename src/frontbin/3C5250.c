#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C5250(void *);
extern void func_003C5320(s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3C4B40.c's earlier functions */
extern f32 func_0038CEA8(s32 a);
extern void func_0038CF68(s32 a, s32 b, f32 x);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003C4E80(void *a, void *b);
extern f32 func_003C50E8(s32 a, s32 b, s32 c);

/* localdecomp:start func_003C5250 */
extern void func_003C5180(void *);
 
/* Calls func_003C5180 on the position (+0x10) of a moby; the output vector and flag pass
   straight through. */
void func_003C5250(void *moby) {
    func_003C5180((u8 *)moby + 0x10);
}
/* localdecomp:end func_003C5250 */

LINKER_REMNANT("asm/remnants", func_003C5270);

/* localdecomp:start func_003C5278 */
extern s32 D_001D5BEC[];
extern void func_003C5180_003C5278();
extern void func_0038CF68(s32, s32, f32);
/* Writes in moved distance units down the local gravity direction at pos to out. With ordinary
   gravity only out's z is written. */
void func_003C5278(void *pos, f32 *out, f32 *in, f32 distance) {
    f32 down[4];
    if (D_001D5BEC[0] == 0) {
        out[2] = in[2] - distance;
    } else {
        func_003C5180_003C5278(pos, down, 0);
        func_0038CF68((s32)down, (s32)down, distance);
        __asm__ __volatile__(
            "lqc2 $vf1, 0(%1)\n"
            "lqc2 $vf2, 0(%2)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, 0(%0)\n"
            : : "r"(out), "r"(in), "r"(down) : "memory");
    }
}
/* localdecomp:end func_003C5278 */

/* localdecomp:start func_003C52F8 */
extern void func_003C5278_003C52F8(void *);
 
/* Calls func_003C5278 with the moby's position (+0x10); the other arguments pass straight
   through. */
void func_003C52F8(void *moby) {
    func_003C5278_003C52F8((u8 *)moby + 0x10);
}
/* localdecomp:end func_003C52F8 */

LINKER_REMNANT("asm/remnants", func_003C5318);

/* localdecomp:start func_003C5320 */
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003C5370(s32, f32 *, s32);
/* Turns a matrix towards the negation of the vector b, through func_003C5370. */
void func_003C5320(s32 matrix, s32 down, s32 matrix_copy) {
    f32 up[4];
    ((void (*)(f32 *, f32))func_0038CE20)(up, -1.0f);
    func_003C5370(matrix, up, matrix_copy);
}
/* localdecomp:end func_003C5320 */

extern void func_0038CE90(f32 *, f32 *, s32);
extern void func_0038D810(f32 *, f32 *);
extern void func_0038D5F0(s32, f32 *, s32);
extern void func_0038CC88(s32, f32 *, s32);
/* localdecomp:start func_003C5370 */
#include "vu0.h"

/* Rotates a matrix so that its third row turns towards direction, building the turn as a
   quaternion from half the cross product (exact only for small angles). Also copies 48 bytes of
   the turn matrix to turn_copy if given. */
void func_003C5370(s32 matrix, f32 *direction, s32 turn_copy)
{
    float turn[12];
    float quat[4];
    float unit_dir[4];
    float sin_half;
    func_0038CF68(unit_dir, direction, 1.0f);
    func_0038CE90(quat, unit_dir, (char *)matrix + 32);
    func_0038CE20(quat, quat, 0.5f);
    sin_half = func_0038CEA8(quat);
    quat[3] = -sqrt_asm(1.0f - sin_half * sin_half);
    func_0038D810(quat, turn);
    func_0038D5F0((void *)matrix, turn, (void *)matrix);
    if (turn_copy != 0)
        func_0038CC88((void *)turn_copy, turn, 48);
}
/* localdecomp:end func_003C5370 */

LINKER_REMNANT("asm/remnants", func_003C5448);

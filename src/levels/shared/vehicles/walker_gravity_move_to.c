#include "common.h"

/* localdecomp:start func_L01_0045CED0 */
#include "vu0.h"
extern s32 func_L01_0045CF00(u8 *, void *, void *);

/* Calls the gravity walker step with goal and the direction from the moby to it. */
s32 func_L01_0045CED0(u8 *moby, u8 *goal) {
    vu0_v4 direction;

    vec_sub_ab(&direction, goal, moby + 0x10);
    return func_L01_0045CF00(moby, goal, &direction);
}
/* localdecomp:end func_L01_0045CED0 */

/* localdecomp:start func_L01_0045CF00 */
#include "vu0.h"
extern s32 D_L01_001DFB40_0045CF00;
extern u8 *func_L01_0045B958_0045CF00(u8 *);
extern void func_L01_0045C1D0_0045CF00(void);
extern void func_0038D5B0(void *, void *);
extern void func_L01_004511C0_0045CF00(u8 *, f32 *, s32);
extern void func_L01_004515D8_0045CF00(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_0045B908_0045CF00(u8 *, u8 *);
extern void func_L01_0045B8D8_0045CF00(u8 *, u8 *);
extern void func_L01_0045CDA0_0045CF00(u8 *, u8 *);
extern void func_L01_0045C510_0045CF00(u8 *self, u8 *p, void *tgt, s32 a3, s32 t0, s32 t1, s32 t2);
extern void func_L01_0045C7A8_0045CF00(u8 *, u8 *, void *, void *);
extern void func_L01_0045C950_0045CF00(u8 *a, u8 *b, u8 *c, s32 d);

/* One frame of a walker under local gravity: rotates its velocity into the moby's new frame,
   then steers, moves, collides and checks the ground. Runs once per game frame; returns the
   status flags, or 8 without a walker. */
s32 func_L01_0045CF00(u8 *moby, void *goal, void *direction) {
    f32 matrix[16] __attribute__((aligned(16)));
    f32 up[4] __attribute__((aligned(16)));
    f32 frame_change[12] __attribute__((aligned(16)));
    f32 v80[4] __attribute__((aligned(16)));
    f32 v90[4] __attribute__((aligned(16)));
    u8 *walker;
    f32 *matrix_ptr;
    s32 last_frame;

    walker = func_L01_0045B958_0045CF00(moby);
    if (walker == 0) {
        return 8;
    }
    if (D_L01_001DFB40_0045CF00 == *(s32 *)(walker + 0xBC)) {
        return *(s32 *)(walker + 0x94);
    }
    func_L01_0045C1D0_0045CF00();
    func_0038D5B0(matrix, moby + 0xC0);
    matrix_ptr = matrix;
    func_L01_004511C0_0045CF00(moby + 0x10, up, 0);
    func_L01_004515D8_0045CF00(moby + 0xC0, up, frame_change);
    func_0038D000(walker + 0xA0, walker + 0xA0, frame_change);
    *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
    *(s32 *)(walker + 0x94) = 0;
    func_L01_0045B908_0045CF00(moby, walker);
    func_L01_0045B8D8_0045CF00(moby, walker);
    last_frame = *(s32 *)(walker + 0xBC);
    if (D_L01_001DFB40_0045CF00 - last_frame >= 2 || last_frame == 0) {
        func_L01_0045CDA0_0045CF00(moby, walker);
        *(s32 *)(walker + 0x80) = 0;
        *(s32 *)(walker + 0x9C) &= ~2;
        walker[0xEA] = 0xFF;
        qzero(walker + 0xA0);
        *(s32 *)(walker + 0xB4) = 0;
    }
    *(s32 *)(walker + 0xBC) = D_L01_001DFB40_0045CF00;
    func_L01_0045C510_0045CF00(moby, walker, goal, (s32)direction, (s32)v80, (s32)v90, (s32)matrix_ptr);
    func_L01_0045C7A8_0045CF00(moby, walker, v90, matrix_ptr);
    func_L01_0045C950_0045CF00(moby, walker, goal, (s32)matrix_ptr);
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L01_0045CF00 */

LINKER_REMNANT("asm/levels", func_L01_0045D0A8);

#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037BCF8 */
typedef struct { vu0_v4 row[3]; } Basis_0037BCF8;
typedef struct { vu0_v4 vertex[4]; s32 rgba[4]; f32 uv[8]; u8 state[32]; } Quad_0037BCF8;
extern f32 D_L01_001D7C50[][4] __attribute__((section(".data")));
/* Draws one textured quad in the plane of a moby's matrix at a position, rolled by angle, pushed
   along the first axis by length and scaled by size; mode is the blend passed to the quad setup. */
void func_L01_0037BCF8(u8 *moby, void *position, s32 texture, s32 colour, s32 mode, f32 size, f32 push, f32 roll) {
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_0038D308(void *, void *);
    extern void func_0038D5F0(void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_003D2DA0(void *, s32, s32);
    Quad_0037BCF8 quad;
    vu0_v4 frame[4];
    vu0_v4 offset;
    vu0_v4 roll_matrix[3];
    s32 i;
    f32 *src, *dst;
    func_003D93B0(&quad, texture, mode, 128);
    quad.rgba[0] = quad.rgba[1] = quad.rgba[2] = quad.rgba[3] = colour;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    frame[3] = *(vu0_v4 *)position;
    *(Basis_0037BCF8 *)frame = *(Basis_0037BCF8 *)(moby + 0xC0);
    if (roll != 0.0f) {
        *(vu0_q *)&offset = 0;
        offset.x = roll;
        func_0038D308(roll_matrix, &offset);
        func_0038D5F0(frame, frame, roll_matrix);
    }
    i = 3;
    func_0038CE20(&offset, frame, push);
    vec_add_ab(&frame[3], &frame[3], &offset);
    src = D_L01_001D7C50[0];
    dst = (f32 *)quad.vertex;
    do {
        func_0038CE20(dst, src, size);
        src += 4;
        i--;
        func_0038D028(dst, dst, frame);
        dst += 4;
    } while (i >= 0);
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L01_0037BCF8 */

#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037BCF8 */
typedef struct {
    /* 0x00 */ vu0_v4 row[3];
} HoloQuadBasis;
typedef struct {
    /* 0x00 */ vu0_v4 vertex[4];
    /* 0x40 */ s32 rgba[4];
    /* 0x50 */ f32 uv[8];
    /* 0x70 */ u8 state[32];
} HoloQuadPacket;
extern f32 billboard_quad_corners[][4] __attribute__((section(".data")));
/* Draws one textured quad in the plane of a moby's matrix at a position, rolled by angle, pushed
   along the first axis by length and scaled by size; mode is the blend passed to the quad setup. */
void holo_quad(struct Moby *moby, void *position, s32 texture, s32 colour, s32 mode, f32 size, f32 push, f32 roll) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    HoloQuadPacket quad;
    vu0_v4 frame[4];
    vu0_v4 offset;
    vu0_v4 roll_matrix[3];
    s32 i;
    f32 *src, *dst;
    fx_quad_setup(&quad, texture, mode, 128);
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
    *(HoloQuadBasis *)frame = *(HoloQuadBasis *)moby->matrix;
    if (roll != 0.0f) {
        *(vu0_q *)&offset = 0;
        offset.x = roll;
        mat3_from_euler_vu0(roll_matrix, &offset);
        matrix_multiply(frame, frame, roll_matrix);
    }
    i = 3;
    vec_scale(&offset, frame, push);
    vec_add_ab(&frame[3], &frame[3], &offset);
    src = billboard_quad_corners[0];
    dst = (f32 *)quad.vertex;
    do {
        vec_scale(dst, src, size);
        src += 4;
        i--;
        vec4_transform(dst, dst, frame);
        dst += 4;
    } while (i >= 0);
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L01_0037BCF8 */

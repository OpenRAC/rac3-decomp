#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_003E5058 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ vu0_v4 v[4];
    /* 0x40 */ u32 color[4];
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ u8 pad70[0x20];
} BillboardQuadPacket;
typedef struct {
    /* 0x00 */ BillboardQuadPacket draw;
    /* 0x90 */ vu0_v4 basis[3];
    /* 0xC0 */ vu0_v4 pos;
    /* 0xD0 */ vu0_v4 delta;
} BillboardQuadWork;
typedef struct {
    u8 pad0[0x80];
    vu0_v4 unk_80;
    u8 pad90[0x3D0];
} Cam;

extern vu0_v4 camera_position;
extern Cam D_L11_001E18D0[];
extern vu0_v4 billboard_quad_corners[];
extern s32 current_view_index;
__asm__(".extern D_001D52F0, 16");
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);

/* from rac2-decomp's func_002820D0 */
void gfx_draw_billboard_quad_with_uv(vu0_v4 *position, s32 alpha, s32 uvs, f32 size, f32 jitter, f32 offset) {
    BillboardQuadWork w;
    s32 i;
    u32 color;

    w.pos = *position;
    vec_sub_ab(&w.basis[0], &camera_position, &w.pos);
    vec_set_length(&w.basis[0], &w.basis[0], 1.0f);
    {
        Cam *c = &D_L11_001E18D0[current_view_index];
        vec3_cross(&w.basis[1], &w.basis[0], &c->unk_80);
    }
    vec_set_length(&w.basis[1], &w.basis[1], 1.0f);
    vec3_cross(&w.basis[2], &w.basis[1], &w.basis[0]);
    vec_scale(&w.delta, w.basis, offset);
    vec_add_ab(&w.pos, &w.pos, &w.delta);
    for (i = 0; i < 4; i++) {
        vec_scale(&w.draw.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&w.draw.v[i], &w.draw.v[i], w.basis);
    }
    fx_quad_setup(&w.draw, 0x3B, 5, 0x80);
    color = (alpha << 24) | 0x808080;
    w.draw.color[3] = color;
    w.draw.color[2] = color;
    w.draw.color[1] = color;
    w.draw.color[0] = color;
    w.draw.uv[0][0] = 0; w.draw.uv[0][1] = 0;
    w.draw.uv[1][0] = 0; w.draw.uv[1][1] = 1;
    w.draw.uv[2][0] = 1; w.draw.uv[2][1] = 0;
    w.draw.uv[3][0] = 1; w.draw.uv[3][1] = 1;
    fx_quad_draw(&w.draw, 0, 0);
    fx_quad_setup(&w.draw, -1, 6, 0x80);
    vec_scale(&w.delta, w.basis, offset + 0.01f);
    if (uvs) {
        f32 **p = (f32 **)uvs;
        for (i = 0; i < 4; i++) {
            w.draw.uv[i][0] = p[i][0];
            w.draw.uv[i][1] = p[i][1];
            if (w.draw.uv[i][0] > 1.0f) w.draw.uv[i][0] = 1.0f;
            else if (w.draw.uv[i][0] < 0.0f) w.draw.uv[i][0] = 0.0f;
            if (w.draw.uv[i][1] > 1.0f) w.draw.uv[i][1] = 1.0f;
            else if (w.draw.uv[i][1] < 0.0f) w.draw.uv[i][1] = 0.0f;
        }
    } else {
        for (i = 0; i < 4; i++) {
            world_to_screen_uv(&w.draw.v[i], &w.draw.uv[i][0], &w.draw.uv[i][1]);
            if (i >> 1)
                w.draw.uv[i][0] -= jitter;
            else
                w.draw.uv[i][0] += jitter;
            {
                f32 value = w.draw.uv[i][1];
                w.draw.uv[i][1] = value = (i & 1) ? value - jitter : value + jitter;
            }
            if (w.draw.uv[i][0] > 1.0f) w.draw.uv[i][0] = 1.0f;
            else if (w.draw.uv[i][0] < 0.0f) w.draw.uv[i][0] = 0.0f;
            if (w.draw.uv[i][1] > 1.0f) w.draw.uv[i][1] = 1.0f;
            else if (w.draw.uv[i][1] < 0.0f) w.draw.uv[i][1] = 0.0f;
        }
    }
    fx_quad_draw(&w.draw, 0, 0);
}
/* localdecomp:end func_L11_003E5058 */

LINKER_REMNANT("asm/levels", func_L11_003E5438);

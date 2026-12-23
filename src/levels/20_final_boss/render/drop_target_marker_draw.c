#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003EBA98 */
typedef struct DropMarkerUv { f32 u,v; } DropMarkerUv;
typedef struct DropMarkerQuad {
    u8 vertices[0x50];
    DropMarkerUv uv[4];
    unsigned long regs[4];
} DropMarkerQuad;
typedef struct DropMarkerContext { u8 bytes[0x40]; } DropMarkerContext;
typedef struct DropMarkerVars { s32 timer; } DropMarkerVars;
typedef struct DropMarkerMissile {
    u8 pad0[0x20]; u8 state;
    u8 pad21[0x47]; DropMarkerVars *pvars;
    u8 pad6C[0x84]; f32 angle;
} DropMarkerMissile;
extern s32 drop_marker_warning_frames;
__asm__(".extern D_L20_001DF288, 4");
extern s32 drop_marker_texture;
__asm__(".extern D_L20_001DF2C8, 4");
extern f32 drop_marker_size;
__asm__(".extern D_L20_001DF2CC, 4");
extern f32 drop_marker_uvs_u[], drop_marker_uvs_v[];
extern void mat4_identity(DropMarkerContext *);
extern unsigned long fx_tex0(s32);
extern void quad_set_blended_color(DropMarkerQuad *,u32,u32,f32);
extern void quad_set_rotated_corners(DropMarkerVars *,DropMarkerQuad *,f32,f32);
extern void fx_quad_draw(DropMarkerQuad *,DropMarkerContext *,s32);
extern void quad_set_color(DropMarkerQuad *,u32);
/* Draw callback of the drop missile: the marker at its target point. While the missile is in
   state 3 the quads spin, converge and change color with the state's progress; in states 4 and 5
   (and the last part of 3) it is a steady marker. */
void drop_target_marker_draw(DropMarkerMissile *moby) {
    DropMarkerQuad quad;
    DropMarkerContext matrix;
    DropMarkerVars *pvars;
    f32 progress, blend, fade;
    s32 i;
    pvars = moby->pvars;
    if (moby->state < 3) return;
    if (moby->state == 3) progress = 1.0f - (f32)pvars->timer / (f32)drop_marker_warning_frames;
    else progress = 1.0f;
    mat4_identity(&matrix);
    quad.regs[1] = fx_tex0(drop_marker_texture);
    quad.regs[2] = 0xFF9000000260UL;
    quad.regs[3] = 0x8000000048UL;
    quad.regs[0] = 0;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = drop_marker_uvs_u[i * 2];
        quad.uv[i].v = drop_marker_uvs_v[i * 2];
    }
    switch (moby->state) {
    case 3:
        if (progress >= 0.0f && progress < 0.5f) {
            blend = (progress - 0.0f) * 2.0f;
            quad_set_blended_color(&quad,0x20C03030,0x80C03030,blend);
            fade = 1.0f - blend;
            quad_set_rotated_corners(pvars,&quad,drop_marker_size + fade * drop_marker_size * 0.5f,moby->angle + fade * 0.7853981852531433f);
            fx_quad_draw(&quad,&matrix,0);
            quad_set_rotated_corners(pvars,&quad,drop_marker_size - fade * drop_marker_size * 0.5f,moby->angle + fade * -0.7853981852531433f);
            fx_quad_draw(&quad,&matrix,0);
        }
        if (progress >= 0.5f && progress < 0.9f) {
            blend = (progress - 0.5f) / 0.3999999761581421f;
            quad_set_blended_color(&quad,0x6000F0F0,0x0000F0F0,blend);
            quad_set_rotated_corners(pvars,&quad,drop_marker_size + blend * drop_marker_size * 0.05f,moby->angle);
            fx_quad_draw(&quad,&matrix,0);
        }
        if (progress >= 0.5f && progress < 1.0f) {
            blend = (progress - 0.5f) * 2.0f;
            quad_set_blended_color(&quad,0x80800080,0x04F00060,blend);
            quad_set_rotated_corners(pvars,&quad,drop_marker_size + blend * drop_marker_size * 0.25f,moby->angle + blend * 0.2617993950843811f);
            fx_quad_draw(&quad,&matrix,0);
            quad_set_rotated_corners(pvars,&quad,drop_marker_size - blend * drop_marker_size * 0.25f,moby->angle + blend * -0.2617993950843811f);
            fx_quad_draw(&quad,&matrix,0);
        }
        if (progress >= 0.5f && progress < 0.7f) {
            quad_set_blended_color(&quad,0x102040D0,0x802050F0,(progress - 0.5f) / 0.19999998807907104f);
            quad_set_rotated_corners(pvars,&quad,drop_marker_size,moby->angle);
            fx_quad_draw(&quad,&matrix,0);
        }
        if (progress < 0.7f) break;
    case 4:
    case 5:
        quad_set_color(&quad,0x802050F0);
        quad_set_rotated_corners(pvars,&quad,drop_marker_size,moby->angle);
        fx_quad_draw(&quad,&matrix,0);
        break;
    }
}
/* localdecomp:end func_L20_003EBA98 */

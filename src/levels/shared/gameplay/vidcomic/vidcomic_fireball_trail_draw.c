#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* declared by functions of L30_003468C8.c, which this file was cut from */
extern void vidcomic_fireball_trail_draw();

/* localdecomp:start func_L30_00346988 */
#include "vu0.h"
typedef struct {
    u8 unk_00[0x40];
    s32 unk_40[4];
    u8 unk_50[0x20];
    long unk_70;
    long tex0;
    long unk_80;
    long unk_88;
} VidcomicFireballQuad;
__asm__(".extern D_L30_001DCF78_00346988, 4");
__asm__(".extern D_L30_001DCF7C, 4");
__asm__(".extern D_L30_001DCFB4, 4");
__asm__(".extern D_L30_001DCFB8, 4");
__asm__(".extern D_L30_001DCFBC, 4");
__asm__(".extern D_L30_001DCFC0, 4");
__asm__(".extern D_L30_001DCFCC, 4");
__asm__(".extern D_L30_001DCFD0, 4");
__asm__(".extern D_L30_001DCFD4, 4");
__asm__(".extern D_L30_001DCFD8, 4");
__asm__(".extern D_L30_001DCFDC, 4");
__asm__(".extern D_L30_001DCFE0, 4");
__asm__(".extern D_L30_001DCFE4, 4");
__asm__(".extern D_L30_001DCFE8, 4");
__asm__(".extern D_L30_001DCFEC, 4");
extern s32 D_L30_001DCF78_00346988;
extern s32 vidcomic_fireball_trail_glow_color_from;
extern s32 vidcomic_fireball_trail_color_to;
extern s32 vidcomic_fireball_trail_color_from;
extern s32 vidcomic_fireball_trail_edge_color_to;
extern s32 vidcomic_fireball_trail_edge_color_from;
extern f32 vidcomic_fireball_trail_height_to;
extern f32 vidcomic_fireball_trail_height_from;
extern s32 vidcomic_fireball_trail_life;
extern f32 vidcomic_fireball_trail_distort_scale_from;
extern f32 vidcomic_fireball_trail_distort_scale_to;
extern f32 vidcomic_fireball_trail_drop;
extern f32 vidcomic_fireball_trail_spacing;
extern f32 vidcomic_fireball_trail_width_to;
extern f32 vidcomic_fireball_trail_width_from;
extern VidcomicFireballQuad vidcomic_fireball_trail_glow_quad;
extern VidcomicFireballQuad vidcomic_fireball_trail_quad;
typedef struct {
    /* 0x00 */ f32 v[4];
} VidcomicFireballQuadCorner;
typedef struct {
    s32 e[16][2];
    u8 unk_80[0x10];
    f32 velocity[4];
    f32 unk_A0;
} VidcomicFireballTrailVars;
extern Vec2f vidcomic_fireball_trail_distort_uvs[];
extern VidcomicFireballQuadCorner vidcomic_iris_quad[];
extern void quad_set_rect(f32 *m, s32 a1, f32 a, f32 b, f32 c, f32 d, f32 e);
extern long fx_tex0(s32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_set_corners_xz(void *, void *, f32, f32, s32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback for the fireball's 16-part trail: each part is placed back along the velocity by
   how long ago it was born, and drawn as two billboards plus a screen-distorting quad, sized and
   colored by its age. */
void vidcomic_fireball_trail_draw(struct Moby *moby) {
    f32 position[4] __attribute__((aligned(16)));
    struct VidcomicFireballVars *pvars = moby->pvar;
    s32 i;
    s32 j;
    f32 age_fraction;
    f32 width;
    f32 height;
    f32 distort_scale;

    quad_set_rect((f32 *)&vidcomic_fireball_trail_glow_quad, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    vidcomic_fireball_trail_glow_quad.tex0 = fx_tex0(0x3B);
    vidcomic_fireball_trail_glow_quad.unk_88 = (0x8000L << 24) | 0x6A;
    vidcomic_fireball_trail_glow_quad.unk_80 = (0xFF90L << 32) | 0x260;
    vidcomic_fireball_trail_glow_quad.unk_70 = 0;
    vidcomic_fireball_trail_quad.tex0 = fx_tex0(-1);
    vidcomic_fireball_trail_quad.unk_80 = (0xFF90L << 32) | 0x260;
    vidcomic_fireball_trail_quad.unk_70 = 0;
    for (i = 0; i < 16; i++) {
        age_fraction = cycle_phase_curve(1, 0, 0, (f32)((VidcomicFireballTrailVars *)pvars)->e[i][0], (f32)vidcomic_fireball_trail_life, 1.0f);
        width = lerp(vidcomic_fireball_trail_width_from, vidcomic_fireball_trail_width_to, age_fraction);
        height = lerp(vidcomic_fireball_trail_height_from, vidcomic_fireball_trail_height_to, age_fraction);
        vec_scale(position, &pvars->velocity.x, (vidcomic_fireball_trail_spacing - 1.0f) * (f32)(vidcomic_fireball_trail_life - ((VidcomicFireballTrailVars *)pvars)->e[i][0]));
        vec_add_ab(position, position, &moby->position);
        position[1] -= vidcomic_fireball_trail_drop * (1.0f - age_fraction);
        fx_quad_set_corners_xz(&vidcomic_fireball_trail_glow_quad, position, width, height, 0, pvars->angle);
        for (j = 0; j < 4; j++) {
            vidcomic_fireball_trail_glow_quad.unk_40[j] = colour_lerp(vidcomic_fireball_trail_glow_color_from, D_L30_001DCF78_00346988, age_fraction);
        }
        fx_quad_set_corners_xz(&vidcomic_fireball_trail_quad, position, width, height, 0, pvars->angle);
        vidcomic_fireball_trail_quad.unk_40[0] = colour_lerp(vidcomic_fireball_trail_color_from, vidcomic_fireball_trail_color_to, age_fraction);
        vidcomic_fireball_trail_quad.unk_40[1] = colour_lerp(vidcomic_fireball_trail_color_from, vidcomic_fireball_trail_color_to, age_fraction);
        vidcomic_fireball_trail_quad.unk_40[2] = colour_lerp(vidcomic_fireball_trail_edge_color_from, 0x800000FF, age_fraction);
        vidcomic_fireball_trail_quad.unk_40[3] = colour_lerp(vidcomic_fireball_trail_edge_color_from, vidcomic_fireball_trail_edge_color_to, age_fraction);
        distort_scale = lerp(vidcomic_fireball_trail_distort_scale_from, vidcomic_fireball_trail_distort_scale_to, age_fraction);
        fx_quad_set_corners_xz(vidcomic_iris_quad, position, width * distort_scale, height * distort_scale, 0, pvars->angle);
        for (j = 0; j < 4; j++) {
            world_to_screen_uv(&vidcomic_iris_quad[j], &vidcomic_fireball_trail_distort_uvs[j].x, &vidcomic_fireball_trail_distort_uvs[j].y);
        }
        packet_set_gs_register(0x47, 0x31001);
        fx_quad_draw(&vidcomic_fireball_trail_glow_quad, 0, 0);
        if (i & 1) {
            vidcomic_fireball_trail_quad.unk_88 = (0x8000L << 24) | 0x58;
        }
        packet_set_gs_register(0x47, 0x53001);
        fx_quad_draw(&vidcomic_fireball_trail_quad, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L30_00346988 */

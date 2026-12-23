#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* declared by functions of L35_003A5780.c, which this file was cut from */
extern f32 fast_cos(f32);
void vidcomic_hazard_build_surface(void *);

/* localdecomp:start func_L35_003A5978 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A5978;
typedef struct {
    u8 pad00[0x10];
    V_003A5978 pos;
    u8 pad20[0xE0];
} VidcomicHazardFollowerMoby;
typedef struct {
    u8 pad00[0x10];
    V_003A5978 pts[1];
} VidcomicHazardSurfacePoints;
typedef struct {
    u8 pad00[0x48];
    f32 f48;
    u8 pad4C[4];
    f32 f50;
    u8 pad54[4];
    f32 f58;
    u8 pad5C[4];
    V_003A5978 *f60;
    u8 pad64[4];
    VidcomicHazardSurfacePoints *f68;
    u8 pad6C[4];
    s32 f70;
    s32 f74;
} VidcomicHazardVars;
extern u8 hero[];
__asm__(".extern D_L35_001DF89C, 16");
extern VidcomicHazardFollowerMoby *vidcomic_moby_base_l35;
extern V_003A5978 vidcomic_camera_position_l35;
__asm__(".extern D_L35_001DEAB0, 4");
extern s32 vidcomic_hazard_lip_point_count;
__asm__(".extern D_L35_001DEAB4, 4");
extern s32 vidcomic_hazard_front_point_count;
__asm__(".extern D_L35_001DEAB8, 4");
extern s32 vidcomic_hazard_back_point_count;
__asm__(".extern D_L35_001DEABC, 4");
extern f32 vidcomic_hazard_edge_offset_y;
__asm__(".extern D_L35_001DEAC0, 4");
extern f32 vidcomic_hazard_lip_end_y;
__asm__(".extern D_L35_001DEAC4, 4");
extern f32 vidcomic_hazard_box_depth;
__asm__(".extern D_L35_001DEAC8, 4");
extern f32 vidcomic_hazard_lip_start_y;
__asm__(".extern D_L35_001DEACC, 4");
extern f32 vidcomic_hazard_box_height;
__asm__(".extern D_L35_001DEAD0, 4");
extern f32 vidcomic_hazard_front_bottom_margin;
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void vidcomic_hazard_raise_entries(void *, f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 lerp(f32, f32, f32);

static __inline__ void vcopy_003A5978(V_003A5978 *d, V_003A5978 *s) { *(vu0_q *)d = *(vu0_q *)s; }
/* Rebuilds the hazard's shape for this frame across the camera's view: its box matrix and
   inverse, the two mobys that follow the camera, and the strip of point pairs for the surface
   and front face. */
void vidcomic_hazard_build_surface(void *moby) {
    VidcomicHazardVars *pvars = *(VidcomicHazardVars **)((u8 *)moby + 0x68);
    u8 *ratchet;
    f32 bounds[4];
    f32 center_x;
    s32 i;
    s32 k;
    VidcomicHazardFollowerMoby *moby_a;
    VidcomicHazardFollowerMoby *moby_b;

    /* View edges at the hero's depth: left, right, bottom, top. */
    vidcomic_view_bounds(&bounds[0], &bounds[1], &bounds[2], &bounds[3], 1.0f);
    ratchet = hero;
    center_x = (bounds[0] + bounds[1]) * 0.5f;
    qzero(&pvars->f60[0]);
    pvars->f60[0].x = fabs_asm(bounds[1] - center_x);
    qzero(&pvars->f60[1]);
    pvars->f60[1].y = fabs_asm(vidcomic_hazard_box_depth) * 0.5f;
    qzero(&pvars->f60[2]);
    pvars->f60[2].z = vidcomic_hazard_box_height * 0.5f;
    pvars->f60[3].x = center_x;
    pvars->f60[3].y = *(f32 *)(ratchet + 0x84) + vidcomic_hazard_edge_offset_y + vidcomic_hazard_box_depth * 0.5f;
    pvars->f60[3].z = pvars->f48;
    pvars->f60[3].w = 1.0f;
    qzero(&pvars->f60[4]);
    pvars->f60[4].x = 1.0f / pvars->f60[0].x;
    qzero(&pvars->f60[5]);
    pvars->f60[5].y = 1.0f / pvars->f60[1].y;
    qzero(&pvars->f60[6]);
    pvars->f60[6].z = 1.0f / pvars->f60[2].z;
    qzero(&pvars->f60[7]);

    moby_a = &vidcomic_moby_base_l35[pvars->f74];
    *(vu0_q *)&moby_a->pos = *(vu0_q *)&vidcomic_camera_position_l35;
    moby_a->pos.z -= 1.0f;
    moby_b = &vidcomic_moby_base_l35[pvars->f70];
    *(vu0_q *)&moby_b->pos = *(vu0_q *)&vidcomic_camera_position_l35;
    moby_b->pos.z -= 1.0f;
    vidcomic_hazard_raise_entries(moby_b, pvars->f58, pvars->f50);

    for (k = 0; k < vidcomic_hazard_back_point_count; k += 2) {
        u8 *h = hero;
        pvars->f68->pts[k].x = bounds[0] - 5.0f;
        pvars->f68->pts[k].y = *(f32 *)(h + 0x84) + 8.0f + vidcomic_hazard_lip_start_y * ((f32)k / (f32)vidcomic_hazard_front_point_count);
        pvars->f68->pts[k].z = pvars->f48;
        vcopy_003A5978(&pvars->f68->pts[k + 1], &pvars->f68->pts[k]);
        pvars->f68->pts[k + 1].x = bounds[1] + 5.0f;
    }
    for (i = 0; i < vidcomic_hazard_lip_point_count; i += 2) {
        u8 *h = hero;
        k = vidcomic_hazard_back_point_count + i;
        pvars->f68->pts[k].x = bounds[0];
        pvars->f68->pts[k].y = *(f32 *)(h + 0x84) + vidcomic_hazard_edge_offset_y + vidcomic_hazard_lip_start_y
            + (vidcomic_hazard_lip_end_y - vidcomic_hazard_lip_start_y) * (f32)i / (f32)vidcomic_hazard_lip_point_count;
        pvars->f68->pts[k].z = pvars->f48 + (vidcomic_hazard_lip_end_y - vidcomic_hazard_lip_start_y)
            * (1.0f - fast_cos(angle_wrap_front((f32)i * 1.5707964f / (f32)vidcomic_hazard_lip_point_count)));
        vcopy_003A5978(&pvars->f68->pts[k + 1], &pvars->f68->pts[k]);
        pvars->f68->pts[k + 1].x = bounds[1];
    }
    for (i = 0; i < vidcomic_hazard_front_point_count; i += 2) {
        u8 *h = hero;
        k = vidcomic_hazard_back_point_count + vidcomic_hazard_lip_point_count + i;
        pvars->f68->pts[k].x = bounds[0];
        pvars->f68->pts[k].y = *(f32 *)(h + 0x84) + vidcomic_hazard_edge_offset_y + vidcomic_hazard_lip_end_y;
        pvars->f68->pts[k].z = lerp(pvars->f48 + vidcomic_hazard_lip_end_y - vidcomic_hazard_lip_start_y,
                               bounds[2] - vidcomic_hazard_front_bottom_margin, (f32)i / (f32)(vidcomic_hazard_front_point_count - 2));
        vcopy_003A5978(&pvars->f68->pts[k + 1], &pvars->f68->pts[k]);
        pvars->f68->pts[k + 1].x = bounds[1];
    }
}
/* localdecomp:end func_L35_003A5978 */

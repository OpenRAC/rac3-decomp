#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* declared by functions of L35_003A5780.c, which this file was cut from */
extern f32 fast_cos(f32);
void vidcomic_hazard_build_surface(struct Moby *);

/* localdecomp:start func_L35_003A5978 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x10];
    vu0_v4 pts[1];
} VidcomicHazardSurfacePoints;
typedef struct {
    u8 pad00[0x48];
    f32 unk_48;
    u8 pad4C[4];
    f32 max_height;
    u8 pad54[4];
    f32 rise;
    u8 pad5C[4];
    vu0_v4 *unk_60;
    u8 pad64[4];
    VidcomicHazardSurfacePoints *unk_68;
    u8 pad6C[4];
    s32 unk_70;
    s32 unk_74;
} VidcomicHazardVars;
extern struct Hero hero;
__asm__(".extern D_L35_001DF89C, 16");
extern struct Moby *vidcomic_moby_base_l35;
extern vu0_v4 vidcomic_camera_position_l35;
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
extern f32 lerp(f32, f32, f32);

static __inline__ void vcopy_003A5978(vu0_v4 *d, vu0_v4 *s) { *(vu0_q *)d = *(vu0_q *)s; }
/* Rebuilds the hazard's shape for this frame across the camera's view: its box matrix and
   inverse, the two mobys that follow the camera, and the strip of point pairs for the surface
   and front face. */
void vidcomic_hazard_build_surface(struct Moby *moby) {
    VidcomicHazardVars *pvars = moby->pvar;
    struct Hero *ratchet;
    f32 bounds[4];
    f32 center_x;
    s32 i;
    s32 k;
    struct Moby *moby_a;
    struct Moby *moby_b;

    /* View edges at the hero's depth: left, right, bottom, top. */
    vidcomic_view_bounds(&bounds[0], &bounds[1], &bounds[2], &bounds[3], 1.0f);
    ratchet = &hero;
    center_x = (bounds[0] + bounds[1]) * 0.5f;
    qzero(&pvars->unk_60[0]);
    pvars->unk_60[0].x = fabs_asm(bounds[1] - center_x);
    qzero(&pvars->unk_60[1]);
    pvars->unk_60[1].y = fabs_asm(vidcomic_hazard_box_depth) * 0.5f;
    qzero(&pvars->unk_60[2]);
    pvars->unk_60[2].z = vidcomic_hazard_box_height * 0.5f;
    pvars->unk_60[3].x = center_x;
    pvars->unk_60[3].y = ratchet->pos.y + vidcomic_hazard_edge_offset_y + vidcomic_hazard_box_depth * 0.5f;
    pvars->unk_60[3].z = pvars->unk_48;
    pvars->unk_60[3].w = 1.0f;
    qzero(&pvars->unk_60[4]);
    pvars->unk_60[4].x = 1.0f / pvars->unk_60[0].x;
    qzero(&pvars->unk_60[5]);
    pvars->unk_60[5].y = 1.0f / pvars->unk_60[1].y;
    qzero(&pvars->unk_60[6]);
    pvars->unk_60[6].z = 1.0f / pvars->unk_60[2].z;
    qzero(&pvars->unk_60[7]);

    moby_a = &vidcomic_moby_base_l35[pvars->unk_74];
    *(vu0_q *)&moby_a->position = *(vu0_q *)&vidcomic_camera_position_l35;
    moby_a->position.z -= 1.0f;
    moby_b = &vidcomic_moby_base_l35[pvars->unk_70];
    moby_b->position = vidcomic_camera_position_l35;
    moby_b->position.z -= 1.0f;
    vidcomic_hazard_raise_entries(moby_b, pvars->rise, pvars->max_height);

    for (k = 0; k < vidcomic_hazard_back_point_count; k += 2) {
        struct Hero *h = &hero;
        pvars->unk_68->pts[k].x = bounds[0] - 5.0f;
        pvars->unk_68->pts[k].y = h->pos.y + 8.0f + vidcomic_hazard_lip_start_y * ((f32)k / (f32)vidcomic_hazard_front_point_count);
        pvars->unk_68->pts[k].z = pvars->unk_48;
        vcopy_003A5978(&pvars->unk_68->pts[k + 1], &pvars->unk_68->pts[k]);
        pvars->unk_68->pts[k + 1].x = bounds[1] + 5.0f;
    }
    for (i = 0; i < vidcomic_hazard_lip_point_count; i += 2) {
        struct Hero *h = &hero;
        k = vidcomic_hazard_back_point_count + i;
        pvars->unk_68->pts[k].x = bounds[0];
        pvars->unk_68->pts[k].y = h->pos.y + vidcomic_hazard_edge_offset_y + vidcomic_hazard_lip_start_y
            + (vidcomic_hazard_lip_end_y - vidcomic_hazard_lip_start_y) * (f32)i / (f32)vidcomic_hazard_lip_point_count;
        pvars->unk_68->pts[k].z = pvars->unk_48 + (vidcomic_hazard_lip_end_y - vidcomic_hazard_lip_start_y)
            * (1.0f - fast_cos(angle_wrap_front((f32)i * 1.5707964f / (f32)vidcomic_hazard_lip_point_count)));
        vcopy_003A5978(&pvars->unk_68->pts[k + 1], &pvars->unk_68->pts[k]);
        pvars->unk_68->pts[k + 1].x = bounds[1];
    }
    for (i = 0; i < vidcomic_hazard_front_point_count; i += 2) {
        struct Hero *h = &hero;
        k = vidcomic_hazard_back_point_count + vidcomic_hazard_lip_point_count + i;
        pvars->unk_68->pts[k].x = bounds[0];
        pvars->unk_68->pts[k].y = h->pos.y + vidcomic_hazard_edge_offset_y + vidcomic_hazard_lip_end_y;
        pvars->unk_68->pts[k].z = lerp(pvars->unk_48 + vidcomic_hazard_lip_end_y - vidcomic_hazard_lip_start_y,
                               bounds[2] - vidcomic_hazard_front_bottom_margin, (f32)i / (f32)(vidcomic_hazard_front_point_count - 2));
        vcopy_003A5978(&pvars->unk_68->pts[k + 1], &pvars->unk_68->pts[k]);
        pvars->unk_68->pts[k + 1].x = bounds[1];
    }
}
/* localdecomp:end func_L35_003A5978 */

#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

#include "structs/water.h"

/* A field of WaterVuData.
   KEPT: a plain field access tells the compiler that these stores cannot touch other data, and it orders them
   in another way. */
#define WATER_VU(type, field) (*(type *)((u8 *)water_wave_table_ptr_us + (u32)&((WaterVuData *)0)->field))

/*
 * NTSC-U version of `water_surface_draw` in src/levels/shared/gameplay/water_surface_update.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"
typedef unsigned long UL_0030FF48;
typedef struct WaterDrawSettings {
    s32 surface;
    s32 unk_04;
    u8 pad8[0x1C];
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    u8 unk_30;
    u8 unk_31;
    u8 unk_32;
    u8 pad33;
    u8 unk_34;
    u8 unk_35;
    u8 unk_36;
    u8 pad37[0x15];
    f32 unk_4C;
    u8 pad50[0x14];
    s8 unk_64[6];
} WaterDrawSettings;
extern void water_surface_draw_us(struct Moby *);
extern u8 D_L02_001E1300_00310500[];
extern UL_0030FF48 water_gs_packet_us[];
extern s32 water_gs_packet_qwc_us;
extern s32 water_mip_count_us;
extern s32 water_mip_tbp1_widths_us;
extern s32 water_mip_tbp2_widths_us;
extern f32 D_L02_001E5EC0[];
extern long fx_tex0_us(s32);
extern f32 water_reflection_scale_us;
extern f32 water_surface_grid_taper_us;
extern f32 *water_wave_table_ptr_us;
extern f32 angle_l02_wrap(f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_00310500 */
__asm__(".extern D_L02_001DC5A8, 4");

extern f32 D_L02_001DC5A8;
extern s32 level_frame_count_florana_us;
extern s32 vu1_loaded_program_florana_us;
extern f32 water_wave_total_amplitude_us;
extern f32 water_fog_near_value_us;
extern f32 water_fog_far_value_us;
extern f32 water_fog_slope_us;
extern f32 water_fog_offset_us;
extern f32 D_L02_001E5F70[];
extern f32 D_L02_001E5F74[];
extern u32 *vif_packet_cursor_florana_us;
extern u8 camera_view_florana_us[];
extern u8 D_L02_001E12E0[];
extern u8 D_L02_001E1330[];
extern u8 water_vu1_program_us[];
extern u16 water_vu1_program_qwc_us[];
extern u8 D_001D5477_00310500;

extern void vec4_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern f32 vec_distance_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void func_003A3DE8(void *, s32);
extern void random_point_near_us(s32, long);
extern void matrix_invert_rotation(void *, void *);
extern void line_plane_intersect(void *, void *, void *, void *, void *);
extern f32 fraction_part(f32);
extern void line_point_at_z(void *, f32 *, f32 *, f32);
extern void water_waves_fill_table(f32 *, f32 *, f32 *, f32);


/* Draw callback of a water surface moby: from the camera, works out the stretch of the plane that
   is on screen, then sends the material registers, the wave table and the matrices to the vector
   unit. */
void water_surface_draw_us(struct Moby *arg) {
    WaterDrawScratch s;
    WaterDrawSettings *p;
    f32 cur;
    f32 lim;
    f32 f26;
    f32 ang;
    f32 n0;
    f32 n1;
    f32 inv;
    f32 d;
    f32 ox;
    f32 nx;
    f32 q;
    f32 u1;
    f32 t;
    f32 r1;
    f32 r2;
    u32 k;
    long a;
    long b;
    long lo;
    long hi;
    struct CameraView3 *cam;

    p = arg->pvar;
    if (D_001D5477_00310500) {
        vec_scale_us(D_L02_001E1330, D_L02_001E1330, -1.0f);
    }
    cur = p->unk_4C;
    f26 = (f32)level_frame_count_florana_us * NTSC_FRAME_TIME;
    cam = camera_view_florana_us;
    lim = cam->lim;
    if (lim <= cur) {
        return;
    }
    if (lim <= cur + 0.5f) {
        cur = lim - 0.5f;
    }
    cur += water_wave_total_amplitude_us;
    ang = fast_atan2_us(cam->unk_188, cam->unk_178);
    n1 = cam->unk_160;
    n0 = -cam->unk_164;
    inv = 1.0f / sqrt_asm(n1 * n1 + n0 * n0);
    n1 = n1 * inv;
    n0 = n0 * inv;
    matrix_invert_rotation(&s, &cam->unk_160);
    ang = ang * 1.2732395f;
    ang = ang + 8.0f;
    s.unk_40.x = 1.0f;
    k = (s32)ang & 7;
    s.unk_40.w = 0.0f;
    switch (k) {
    case 0:
    case 1:
        s.unk_40.y = -D_L02_001E5EC0[0x2C];
        s.unk_40.z = -D_L02_001E5EC0[0x2D];
        break;
    case 2:
    case 3:
        s.unk_40.y = -D_L02_001E5EC0[0x2C];
        s.unk_40.z = D_L02_001E5EC0[0x2D];
        break;
    case 4:
    case 5:
        s.unk_40.y = D_L02_001E5EC0[0x2C];
        s.unk_40.z = D_L02_001E5EC0[0x2D];
        break;
    case 6:
    case 7:
        s.unk_40.y = D_L02_001E5EC0[0x2C];
        s.unk_40.z = -D_L02_001E5EC0[0x2D];
        break;
    }
    vec_rotate_by_matrix_us(&s.direction, &s.unk_40, D_L02_001E1300_00310500 + 0x20);
    if (0.0f <= s.direction.z) {
        return;
    }
    line_point_at_z(&s.origin, (f32 *)(D_L02_001E1300_00310500), (f32 *)&s.direction, cur);
    s.unk_80.w = 0.0f;
    switch (k) {
    case 0:
    case 3:
        s.unk_80.y = -1.0f;
        s.unk_80.x = D_L02_001E5F70[0];
        s.unk_80.z = 0.0f;
        break;
    case 1:
    case 6:
        s.unk_80.z = -1.0f;
        s.unk_80.x = D_L02_001E5F74[0];
        s.unk_80.y = 0.0f;
        break;
    case 2:
    case 5:
        s.unk_80.z = 1.0f;
        s.unk_80.x = D_L02_001E5F74[0];
        s.unk_80.y = 0.0f;
        break;
    case 4:
    case 7:
        s.unk_80.y = 1.0f;
        s.unk_80.x = D_L02_001E5F70[0];
        s.unk_80.z = 0.0f;
        break;
    }
    vec_rotate_by_matrix_us(&s.plane_normal, &s.unk_80, D_L02_001E1300_00310500 + 0x20);
        s.direction2.x = n0;
    s.direction2.y = n1;
    s.direction2.z = 0.0f;
    s.direction2.w = 0.0f;
    line_plane_intersect(&s.unk_60, &s.origin, &s.direction2, D_L02_001E1300_00310500, &s.plane_normal);
    d = vec_distance_us(&s.origin, &s.unk_60);
    vec_add_ab(&s.origin2, &s.origin, &s.unk_60);
    vec_scale_us(&s.origin2, &s.origin2, 0.5f);
    vec_sub_ab(&s.unk_100, &s.origin2, D_L02_001E1300_00310500);
    vec_rotate_by_matrix_us(&s.unk_100, &s.unk_100, &s.m);
    ox = s.unk_100.x;
    vec_sub_ba(&s.unk_100, &s.origin2, D_L02_001E1300_00310500);
    s.unk_100.x = s.unk_100.x + n1 * 650.0f;
    s.unk_100.y = s.unk_100.y + -n0 * 650.0f;
    vec_rotate_by_matrix_us(&s.unk_100, &s.unk_100, &s.m);
    nx = s.unk_100.x;
    q = d * nx / ox;
    if (d < 32.0f) {
        d = 32.0f;
    }
    water_surface_grid_taper_us = (q - d) * D_L02_001DC5A8 / ((nx - ox) * d);
    s.origin2.z = s.origin2.z - water_wave_total_amplitude_us;
    vec_scale_us(&s.axis_u, &s.direction2, d * 0.015625f);
    switch (k) {
    case 0:
    case 7:
        {
            u8 *c = camera_view_florana_us;
            s.unk_B0.z = 0.0f;
            s.unk_B0.x = ((struct WaterSurfaceCam *)c)->unk_174;
            s.unk_B0.y = -((struct WaterSurfaceCam *)c)->unk_170;
            s.unk_B0.w = 0.0f;
        }
        break;
    case 1:
    case 2:
        {
            u8 *c = camera_view_florana_us;
            s.unk_B0.z = 0.0f;
            s.unk_B0.x = -((struct WaterSurfaceCam *)c)->unk_184;
            s.unk_B0.y = ((struct WaterSurfaceCam *)c)->unk_180;
            s.unk_B0.w = 0.0f;
        }
        break;
    case 3:
    case 4:
        {
            u8 *c = camera_view_florana_us;
            s.unk_B0.z = 0.0f;
            s.unk_B0.x = -((struct WaterSurfaceCam *)c)->unk_174;
            s.unk_B0.y = ((struct WaterSurfaceCam *)c)->unk_170;
            s.unk_B0.w = 0.0f;
        }
        break;
    case 5:
    case 6:
        {
            u8 *c = camera_view_florana_us;
            s.unk_B0.z = 0.0f;
            s.unk_B0.x = ((struct WaterSurfaceCam *)c)->unk_184;
            s.unk_B0.y = -((struct WaterSurfaceCam *)c)->unk_180;
            s.unk_B0.w = 0.0f;
        }
        break;
    }
    inv = 1.0f / sqrt_asm(s.unk_B0.x * s.unk_B0.x + s.unk_B0.y * s.unk_B0.y);
    vec_scale_us(&s.unk_B0, &s.unk_B0, inv * D_L02_001DC5A8);
    vec_sub_ab(&s.unk_E0, &s.origin2, D_L02_001E1300_00310500);
    s.unk_E0.w = 1.0f;
    vec_scale_us(&s.unk_100, &s.unk_E0, 1024.0f);
    vec4_transform_us(&s.unk_F0, &s.unk_100, D_L02_001E1300_00310500 - 0x40);
    vec_scale_us(&s.unk_100, &s.axis_u, 1024.0f);
    vec4_transform_us(&s.unk_A0, &s.unk_100, D_L02_001E1300_00310500 - 0x40);
    vec_scale_us(&s.unk_100, &s.unk_B0, 1024.0f);
    vec4_transform_us(&s.unk_C0, &s.unk_100, D_L02_001E1300_00310500 - 0x40);
    if (vu1_loaded_program_florana_us != 10) {
        func_003A3DE8(water_vu1_program_us, water_vu1_program_qwc_us[0]);
        vu1_loaded_program_florana_us = 10;
    }
    vif_packet_cursor_florana_us[0] = water_gs_packet_qwc_us | 0x30000000;
    vif_packet_cursor_florana_us[1] = (u32)water_gs_packet_us;
    vif_packet_cursor_florana_us[2] = 0x13000000;
    a = 0;
    b = 0;
    vif_packet_cursor_florana_us[3] = water_gs_packet_qwc_us | 0x50000000;
    vif_packet_cursor_florana_us = vif_packet_cursor_florana_us + 4;
    if (p->surface >= 0) {
        a = fx_tex0_us(p->surface + 0x64);
        if (water_mip_count_us > 0) {
            lo = water_mip_tbp1_widths_us;
            hi = water_mip_tbp2_widths_us;
            lo |= fx_tex0_us(p->unk_64[0] + 0x64) & 0x3FFF;
            if (water_mip_count_us > 1) {
                lo |= (fx_tex0_us(p->unk_64[1] + 0x64) & 0x3FFF) << 20;
                if (water_mip_count_us > 2) {
                    lo |= (fx_tex0_us(p->unk_64[2] + 0x64) & 0x3FFF) << 40;
                    if (water_mip_count_us > 3) {
                        hi |= fx_tex0_us(p->unk_64[3] + 0x64) & 0x3FFF;
                        if (water_mip_count_us > 4) {
                            hi |= (fx_tex0_us(p->unk_64[4] + 0x64) & 0x3FFF) << 20;
                            if (water_mip_count_us > 5) {
                                hi |= (fx_tex0_us(p->unk_64[5] + 0x64) & 0x3FFF) << 40;
                            }
                        }
                        random_point_near_us(0x36, hi);
                    }
                }
            }
            random_point_near_us(0x34, lo);
        }
    }
    if (p->unk_04 >= 0) {
        b = fx_tex0_us(p->unk_04 + 0x64);
    }
    vif_packet_cursor_florana_us[0] = 0x1000002B;
    vif_packet_cursor_florana_us[1] = 0;
    vif_packet_cursor_florana_us[2] = 0x1000404;
    vif_packet_cursor_florana_us[3] = 0x6C2B0000;
    {
        struct VifPacketCursorFlorana *w = vif_packet_cursor_florana_us;
        water_wave_table_ptr_us = (f32 *)&w->unk_00[16];
        vif_packet_cursor_florana_us = &w->unk_2C0;
        ((u32 *)w)[0xB0] = 0x10000000;
    }
    vif_packet_cursor_florana_us[1] = 0;
    vif_packet_cursor_florana_us[2] = 0x14000000;
    vif_packet_cursor_florana_us[3] = 0x11000000;
    vif_packet_cursor_florana_us = vif_packet_cursor_florana_us + 4;
    water_waves_fill_table((f32 *)&s.origin2, (f32 *)&s.axis_u, (f32 *)&s.unk_B0, f26);
    WATER_VU(f32, colour.x) = (f32)p->unk_30;
    WATER_VU(f32, colour.y) = (f32)p->unk_31;
    WATER_VU(f32, colour.z) = (f32)p->unk_32;
    WATER_VU(f32, colour.w) = 0.0f;
    WATER_VU(vu0_q, origin) = *(vu0_q *)&s.unk_F0;
    WATER_VU(vu0_q, across) = *(vu0_q *)&s.unk_A0;
    WATER_VU(vu0_q, away) = *(vu0_q *)&s.unk_C0;
    u1 = 1.0f / p->unk_24;
    r1 = fast_cos_us(angle_l02_wrap(p->unk_28 * DEG_TO_RAD(1.0f)));
    t = p->unk_2C * r1;
    r2 = fast_sin_us(angle_l02_wrap(p->unk_28 * DEG_TO_RAD(1.0f)));
    WATER_VU(f32, texture_origin.x) = fraction_part((-s.origin2.y + f26 * (p->unk_2C * r2)) * u1);
    WATER_VU(f32, texture_origin.y) = fraction_part((s.origin2.x - f26 * t) * u1);
    WATER_VU(f32, texture_origin.z) = 1.0f;
    WATER_VU(f32, texture_across.x) = -s.axis_u.y * u1;
    WATER_VU(f32, texture_across.y) = s.axis_u.x * u1;
    WATER_VU(f32, texture_away.x) = -s.unk_B0.y * u1;
    WATER_VU(f32, texture_away.y) = s.unk_B0.x * u1;
    WATER_VU(f32, across.z) = water_surface_grid_taper_us;
    WATER_VU(f32, texture_origin.w) = 0.0f;
    WATER_VU(f32, texture_away.w) = 1.0f;
    vec4_scale_us((u8 *)water_wave_table_ptr_us + 0x180, D_L02_001E12E0, 1024.0f);
    WATER_VU(vu0_q, screen_scale) = *(vu0_q *)&((DataView2 *)D_L02_001E5EC0)->unk_190;
    WATER_VU(f32, screen_scale.x) = WATER_VU(f32, screen_scale.x) * D_L02_001E5EC0[0x74];
    WATER_VU(f32, screen_scale.y) = WATER_VU(f32, screen_scale.y) * D_L02_001E5EC0[0x75];
    WATER_VU(vu0_q, screen_offset) = ((DataView2 *)D_L02_001E5EC0)->unk_1A0;
    WATER_VU(s32, grid_counts[0]) = 0x21;
    WATER_VU(s32, grid_counts[1]) = 0x32;
    WATER_VU(s32, grid_counts[2]) = 0x32;
    WATER_VU(s32, grid_counts[3]) = 5;
    WATER_VU(f32, fog.z) = water_fog_near_value_us;
    WATER_VU(f32, fog.w) = water_fog_far_value_us;
    WATER_VU(f32, screen_scale.w) = water_fog_slope_us;
    WATER_VU(f32, screen_offset.w) = water_fog_offset_us;
    WATER_VU(s32, strip_tag[0]) = 0x8000;
    WATER_VU(s32, strip_tag[1]) = p->surface >= 0 ? 0x303E4000 : 0x30364000;
    WATER_VU(s32, strip_tag[2]) = 0x412;
    WATER_VU(s32, strip_tag[3]) = 0;
    vec_scale_us((u8 *)water_wave_table_ptr_us + 0x210, &s.unk_E0, -1.0f);
    vec_scale_us((u8 *)water_wave_table_ptr_us + 0x220, &s.axis_u, -1.0f);
    vec_scale_us((u8 *)water_wave_table_ptr_us + 0x230, &s.unk_B0, -1.0f);
    WATER_VU(f32, reflection_v.w) = n1 * water_reflection_scale_us;
    WATER_VU(f32, reflection_u.w) = -n0 * water_reflection_scale_us;
    WATER_VU(f32, reflection_v.z) = 1.0f;
    WATER_VU(s32, reflection_colour[0]) = p->unk_34;
    WATER_VU(s32, reflection_colour[1]) = p->unk_35;
    WATER_VU(s32, reflection_colour[2]) = p->unk_36;
    WATER_VU(s32, reflection_tag[0]) = 0x8000;
    WATER_VU(s32, reflection_tag[1]) = p->unk_04 >= 0 ? 0x313E4000 : 0x31364000;
    WATER_VU(s32, reflection_tag[2]) = 0x412;
    WATER_VU(s32, reflection_tag[3]) = 0;
    switch (k) {
    case 0:
    case 7:
        WATER_VU(s32, clip_flags[0]) = 0x32;
        WATER_VU(s32, clip_flags[1]) = 0x31;
        WATER_VU(s32, clip_flags[2]) = 8;
        break;
    case 1:
    case 2:
        WATER_VU(s32, clip_flags[0]) = 0x34;
        WATER_VU(s32, clip_flags[1]) = 0x38;
        WATER_VU(s32, clip_flags[2]) = 2;
        break;
    case 3:
    case 4:
        WATER_VU(s32, clip_flags[0]) = 0x31;
        WATER_VU(s32, clip_flags[1]) = 0x32;
        WATER_VU(s32, clip_flags[2]) = 4;
        break;
    case 5:
    case 6:
        WATER_VU(s32, clip_flags[0]) = 0x38;
        WATER_VU(s32, clip_flags[1]) = 0x34;
        WATER_VU(s32, clip_flags[2]) = 1;
        break;
    }
    if (D_001D5477_00310500) {
        s32 x = WATER_VU(s32, clip_flags[1]);
        s32 y = WATER_VU(s32, clip_flags[0]);
        WATER_VU(s32, clip_flags[0]) = x;
        WATER_VU(s32, clip_flags[1]) = y;
#ifdef VERSION_ASIA
        if (WATER_VU(s32, clip_flags[2]) & 3) {
            WATER_VU(s32, clip_flags[2]) ^= 3;
        }
#endif
    }
    WATER_VU(s32, texture_tag[0]) = 1;
    WATER_VU(s32, texture_tag[1]) = 0x10000000;
    WATER_VU(s32, texture_tag[2]) = 0xE;
    WATER_VU(s32, texture_tag[3]) = 0;
    WATER_VU(long, texture) = a;
    WATER_VU(s32, texture_register) = 6;
    WATER_VU(long, reflection_texture) = b;
    WATER_VU(s32, reflection_register) = 7;
    random_point_near_us(0x47, 0x5360B);
    if (D_001D5477_00310500) {
        vec_scale_us(D_L02_001E1330, D_L02_001E1330, -1.0f);
    }
}
/* localdecomp:end func_L02_00310500 */

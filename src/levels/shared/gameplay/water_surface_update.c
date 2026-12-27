#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/water_surface_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/water.h"

typedef struct WaterReflectionSettings {
    u8 pad30[0x30];
    u8 brightest;
    u8 green;
    u8 blue;
    u8 pad33[0x15];
    f32 unk_48;
} WaterReflectionSettings;

typedef struct WaterGsSettings {
    s32 unk_00;
    u8 pad04[0x20];
    f32 unk_24;
    u8 pad28[0xB];
    u8 unk_33;
    u8 pad34[3];
    u8 unk_37;
    u8 pad38;
    u8 unk_39;
    u8 unk_3A;
    u8 unk_3B;
    u8 unk_3C;
    u8 pad3D[0x23];
    f32 unk_60;
    s8 unk_64;
    s8 unk_65;
    s8 unk_66;
    s8 unk_67;
    s8 unk_68;
    s8 unk_69;
    u8 unk_6A;
} WaterGsSettings;
typedef unsigned long UL_0030FF48;


/* A field of WaterVuData.
   KEPT: a plain field access tells the compiler that these stores cannot touch other data, and it orders them
   in another way. */
#define WATER_VU(type, field) (*(type *)((u8 *)D_L02_001E00C0 + (u32)&((WaterVuData *)0)->field))

/* localdecomp:start func_L02_0030FA80 */
extern s32 point_in_cuboid(void *, s32, s32);
extern void draw_callback3_add(void *, void *);
extern void water_surface_init(u8*a0);
extern void water_surface_draw(struct Moby *);
extern struct Hero hero;
extern u8 camera_position[];
extern s32 current_chunk[];

/* Update of a water surface moby: unless the camera is outside its optional cuboid, sets it up
   on the first frame and queues its draw, except while the camera is inside either of two
   excluding cuboids. */
void water_surface_update(struct Moby *moby) {
    struct WaterSurface2Vars *pvars = moby->pvar;

    if (pvars->cuboid_index3 != -1 && point_in_cuboid(camera_position, pvars->cuboid_index3, 0) == 0) {
        return;
    }
    hero.no_dive_timer = 2;
    if (moby->state == 0) {
        water_surface_init(moby);
    }
    if (current_chunk[0] == pvars->unk_50) {
        if (point_in_cuboid(camera_position, pvars->cuboid_index, 0) == 0) {
            if (point_in_cuboid(camera_position, pvars->cuboid_index2, 0) == 0) {
                draw_callback3_add(water_surface_draw, moby);
            }
        }
    }
}
/* localdecomp:end func_L02_0030FA80 */

/* localdecomp:start func_L02_0030FB58 */
/* Wraps an angle in radians into -pi..pi. */
f32 angle_l02_wrap(f32 angle) {
    if (angle < 0.0f) {
        angle = 3.1415927f - angle;
        angle -= (f32)(s32)(angle / 6.2831855f) * 6.2831855f;
        return 3.1415927f - angle;
    }
    angle += 3.1415927f;
    angle -= (f32)(s32)(angle / 6.2831855f) * 6.2831855f;
    return angle - 3.1415927f;
}
/* localdecomp:end func_L02_0030FB58 */

/* localdecomp:start func_L02_0030FC08 */
/* Returns the fractional part of x in 0..1, counting upwards from the integer below for negative
   values. */
f32 fraction_part(f32 x) {
    if (x < 0.0f) {
        x = -x;
        x = x - (f32)(s32)x;
        return 1.0f - x;
    }
    return x - (f32)(s32)x;
}
/* localdecomp:end func_L02_0030FC08 */

/* localdecomp:start func_L02_0030FC68 */
typedef struct {
    u8 pad0[8];
    f32 unk_08;
    f32 unk_0C;
    f32 length_a;
    f32 length_b;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
} WaterWaveSettings;

extern struct WaterWaves water_waves_0030FC68[8];
extern s32 water_wave_spread_order[2];
__asm__(".extern D_L02_001DC570, 8");
extern f32 water_wave_gravity;
__asm__(".extern D_L02_001E00BC, 16");
extern f32 water_wave_total_slope_0030FC68;
__asm__(".extern D_L02_001E00D8_0030FC68, 16");
extern f32 water_wave_total_amplitude_0030FC68;
__asm__(".extern D_L02_001E00DC_0030FC68, 16");
extern f32 angle_l02_wrap_0030FC68(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/*
 * Builds the eight waves of a water surface from its settings: direction, wavelength, amplitude,
 * phase, wave vector and deep-water frequency. Also stores the gravity used and the total slope
 * and height of the waves.
 */
void water_waves_init(WaterWaveSettings *settings) {
    s32 i;
    s32 j;
    f32 length_a = settings->length_a;
    f32 length_b = settings->length_b;
    f32 slope_x;
    f32 slope_y;
    f32 total_amplitude = 0.0f;
    f32 length_mid;
    f32 amplitude;
    f32 wavelength;
    f32 direction;
    f32 dir_sin;
    f32 dir_cos;
    f32 omega_sq;
    f32 wave_x;
    f32 wave_y;

    slope_y = total_amplitude;
    slope_x = total_amplitude;
    length_mid = sqrt_asm(length_a * length_b);
    for (i = 0; i < 8; i++) {
        water_waves_0030FC68[i].unk_04 = (settings->unk_18 + settings->unk_1C * 45.0f * ((f32)water_wave_spread_order[i] - 3.5f)) * 0.0174532924f;
        if (i < 4) {
            water_waves_0030FC68[i].unk_08 = length_b + (length_mid - length_b) * settings->unk_20 * (f32)i * 0.291666657f;
        } else {
            water_waves_0030FC68[i].unk_08 = length_a + (length_mid - length_a) * settings->unk_20 * (f32)(7 - i) * 0.291666657f;
        }
        water_waves_0030FC68[i].unk_00 = water_waves_0030FC68[i].unk_08 * settings->unk_0C;
        water_waves_0030FC68[i].phase = (f32)i * 0.785398185f;
    }
    water_wave_gravity = settings->unk_08 * 6.28318548f * settings->unk_08 * 2.0f / (length_b + water_waves_0030FC68[3].unk_08);
    for (j = 0; j < 8; j++) {
        wavelength = water_waves_0030FC68[j].unk_08;
        amplitude = water_waves_0030FC68[j].unk_00;
        direction = angle_l02_wrap_0030FC68(water_waves_0030FC68[j].unk_04);
        dir_sin = fast_cos(direction);
        dir_cos = fast_sin(direction);
        wave_x = dir_sin * 6.28318548f / wavelength;
        wave_y = dir_cos * 6.28318548f / wavelength;
        omega_sq = water_wave_gravity * 6.28318548f / wavelength;
        water_waves_0030FC68[j].wave_x = wave_x;
        water_waves_0030FC68[j].wave_y = wave_y;
        water_waves_0030FC68[j].unk_18 = -sqrt_asm(omega_sq);
        if (0.0f <= wave_x) {
            slope_x += amplitude * wave_x;
        } else {
            slope_x -= amplitude * wave_x;
        }
        if (0.0f <= wave_y) {
            slope_y += amplitude * wave_y;
        } else {
            slope_y -= amplitude * wave_y;
        }
        total_amplitude += amplitude;
    }
    water_wave_total_slope_0030FC68 = sqrt_asm(slope_x * slope_x + slope_y * slope_y);
    water_wave_total_amplitude_0030FC68 = total_amplitude;
}
/* localdecomp:end func_L02_0030FC68 */

/* localdecomp:start func_L02_0030FF48 */
extern UL_0030FF48 water_gs_packet[];
extern s32 water_gs_packet_qwc;
extern s32 water_mip_count;
extern s32 water_mip_tbp1_widths;
extern s32 water_mip_tbp2_widths;
extern f32 D_L02_001E5E40[];
extern long fx_tex0(s32);
extern f32 fast_log2(f32);

/* Builds the water surface's GS register packet (blending, pixel tests, wrapping, fog color,
   texture filtering) and, when it has mipmap textures, counts them and packs their buffer
   widths. */
void water_surface_build_gs_packet(WaterGsSettings *surface) {
    s32 i;
    s32 texture_width;
    UL_0030FF48 tex0;
    UL_0030FF48 buffer_width;
    f32 lod_bias;

    i = 0;
    water_gs_packet[i++] = 0x1000000000008000UL;
    water_gs_packet[i++] = 0xE;
    water_gs_packet[i++] = ((UL_0030FF48)surface->unk_33 << 32) | (surface->unk_39 ? 0x68 : 0x64);
    water_gs_packet[i++] = 0x42;
    water_gs_packet[i++] = ((UL_0030FF48)surface->unk_37 << 32) | 0x64;
    water_gs_packet[i++] = 0x43;
    water_gs_packet[i++] = 0x50000;
    water_gs_packet[i++] = 0x47;
    water_gs_packet[i++] = 0x51001;
    water_gs_packet[i++] = 0x48;
    water_gs_packet[i++] = 0;
    water_gs_packet[i++] = 8;
    water_gs_packet[i++] = 0;
    water_gs_packet[i++] = 9;
    water_gs_packet[i++] = 0x60;
    water_gs_packet[i++] = 0x15;
    water_gs_packet[i++] = surface->unk_3A | ((UL_0030FF48)surface->unk_3B << 8) | ((UL_0030FF48)surface->unk_3C << 16);
    water_gs_packet[i++] = 0x3D;
    water_mip_count = 0;
    water_mip_tbp1_widths = 0;
    water_mip_tbp2_widths = 0;
    texture_width = 0;
    if (surface->unk_00 >= 0) {
        tex0 = fx_tex0(surface->unk_00 + 0x64);
        texture_width = 1 << (s32)((tex0 >> 26) & 0xF);
        buffer_width = (tex0 >> 14) & 0x3F;
        if (surface->unk_64 >= 0) {
            water_mip_count = 1;
            buffer_width = (buffer_width + 1) >> 1;
            water_mip_tbp1_widths |= buffer_width << 14;
            if (surface->unk_65 >= 0) {
                water_mip_count = 2;
                buffer_width = (buffer_width + 1) >> 1;
                if (surface->unk_66 >= 0) {
                    water_mip_count = 3;
                    buffer_width = (buffer_width + 1) >> 1;
                    if (surface->unk_67 >= 0) {
                        buffer_width = (buffer_width + 1) >> 1;
                        water_mip_tbp2_widths |= buffer_width << 14;
                        water_mip_count = 4;
                        if (surface->unk_68 >= 0) {
                            water_mip_count = 5;
                            if (surface->unk_69 >= 0) {
                                water_mip_count = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    if (water_mip_count > 0) {
        s32 min_filter;
        UL_0030FF48 k_field;
        UL_0030FF48 filter;
        lod_bias = fast_log2(surface->unk_24 * D_L02_001E5E40[0x84] * 1024.0f /
                          ((f32)texture_width * D_L02_001E5E40[0x2C] * D_L02_001E5E40[0x28]));
        k_field = (UL_0030FF48)(s32)((surface->unk_60 - lod_bias) * 16.0f) << 32;
        min_filter = surface->unk_6A ? 5 : 4;
        filter = ((UL_0030FF48)min_filter << 6) | 0x20;
        water_gs_packet[i++] = ((UL_0030FF48)water_mip_count << 2) | filter | k_field;
        water_gs_packet[i++] = 0x14;
    } else {
        water_gs_packet[i++] = 0x60;
        water_gs_packet[i++] = 0x14;
    }
    water_gs_packet[0] |= (i >> 1) - 1;
    water_gs_packet_qwc = i >> 1;
}
/* localdecomp:end func_L02_0030FF48 */

/* localdecomp:start func_L02_003102A8 */
extern f32 water_reflection_scale;
extern f32 water_wave_total_slope;

/*
 * Sets the factor `water_reflection_scale`, probably the surface's highlight strength: the value
 * over the waves' total slope, reduced when the brightest color channel is 128 or more.
 */
void water_surface_calc_reflection_scale(WaterReflectionSettings *surface) {
    WaterReflectionSettings *p;
    f32 headroom;
    u32 green;
    u32 blue;
    u32 brightest;

    p = surface;
    water_reflection_scale = 1.0f;
    brightest = p->brightest;
    green = p->green;
    blue = p->blue;
    if (brightest < green) {
        brightest = green;
    }
    if (brightest < blue) {
        brightest = blue;
    }
    if (brightest >= 0x80) {
        headroom = (f32)(u32)(0xFF - brightest);
        water_reflection_scale = water_reflection_scale * (headroom * 0.0078125f);
    }
    water_reflection_scale = water_reflection_scale * (p->unk_48 / water_wave_total_slope);
}
/* localdecomp:end func_L02_003102A8 */

/* localdecomp:start func_L02_00310368 */
__asm__(".extern D_L02_001E00E0_00310368, 16");
__asm__(".extern D_L02_001E00E4_00310368, 16");
__asm__(".extern D_L02_001E00EC_00310368, 16");
__asm__(".extern D_L02_001E5EE0_00310368, 16");
typedef struct {
    /* 0x00 */ f32 far_fog;
    /* 0x04 */ f32 unk_04;
} WaterFogFarSlope;
extern f32 water_fog_near_value_00310368;
extern WaterFogFarSlope water_fog_far_value_00310368;
extern f32 water_fog_offset_00310368;
extern f32 D_L02_001E5EE0_00310368[];

/* Computes the surface's linear fog ramp from its near and far fog percentages and distances. */
void water_surface_calc_fog_ramp(struct WaterSurfaceVars *surface) {
    struct WaterSurfaceCalcRecord *p = surface;
    f32 near_fog = (100.0f - (f32)p->unk_3D) * 2.55f;
    f32 far_fog = (100.0f - (f32)p->unk_3E) * 2.55f;
    f32 near_z = p->unk_40 * 1024.0f;
    f32 far_z = p->unk_44 * 1024.0f;
    f32 inv_range;

    water_fog_far_value_00310368.far_fog = far_fog;
    water_fog_near_value_00310368 = near_fog;
    inv_range = 1.0f / (far_z - near_z);
    water_fog_far_value_00310368.unk_04 = (far_fog - near_fog) * D_L02_001E5EE0_00310368[0] * inv_range;
    water_fog_offset_00310368 = (near_fog * far_z - far_fog * near_z) * inv_range;
}
/* localdecomp:end func_L02_00310368 */

/* localdecomp:start func_L02_00310428 */
extern void moby_set_state(void *, s32, s32);
extern void water_waves_init_00310428(void *);

/* Sets up a water surface moby: plays its sound 1 and builds the waves, reflection factor, fog
   ramp and register packet from its pvars. */
void water_surface_init(u8 *moby) {
    struct WaterSurfaceVars *pvars;

    moby_set_state(moby, 1, -1);
    pvars = ((struct Moby *)moby)->pvar;
    ((struct Moby *)moby)->update_dist = 0xFF;
    if (pvars->surface >= 0) {
        if (pvars->unk_33 < 0x10) {
            pvars->surface = -1;
        }
    }
    water_waves_init_00310428(pvars);
    water_surface_calc_reflection_scale((WaterReflectionSettings *)pvars);
    water_surface_calc_fog_ramp(pvars);
    water_surface_build_gs_packet((WaterGsSettings *)pvars);
}
/* localdecomp:end func_L02_00310428 */

/* localdecomp:start func_L02_003104A8 */
extern struct WaterWaves water_waves[];
extern f32 water_surface_grid_taper;
extern f32 *water_wave_table_ptr;
extern f32 angle_l02_wrap(f32);

typedef struct {
    /* 0x00 */ f32 frequency;
    /* 0x04 */ u8 pad_04[0x18];
} WaterSurfaceUpdateP18Entry;

typedef struct {
    /* 0x00 */ f32 amplitude;
    /* 0x04 */ u8 pad_04[0x18];
} WaterWaveEntry;


/* Fills the draw program's per-wave table for this frame: for each of the eight waves, the sine
   and cosine of its phase at the given time and offsets along the three vectors. */
void water_waves_fill_table(f32 *origin, f32 *axis_u, f32 *axis_v, f32 time) {
    s32 i;
    f32 wave_x, wave_y, r0, r1, r2, r3, r4, r5, r6, r7;
    f32 angle, amplitude, frequency, phase;
    f32 *p18;

    for (i = 0; i < 8; i++) {
        amplitude = ((WaterWaveEntry *)water_waves)[i].amplitude;
        wave_x = water_waves[i].wave_x;
        wave_y = water_waves[i].wave_y;
        phase = water_waves[i].phase;
        p18 = &water_waves[0].unk_18;
        frequency =((WaterSurfaceUpdateP18Entry *)p18)[i].frequency;
        angle = angle_l02_wrap(wave_x * origin[0] + wave_y * origin[1] + frequency * time + phase);
        r0 = amplitude * fast_cos(angle);
        r1 = amplitude * fast_sin(angle);
        angle = angle_l02_wrap(wave_x * axis_u[0] + wave_y * axis_u[1]);
        r2 = fast_cos(angle);
        r3 = fast_sin(angle);
        angle = angle_l02_wrap(wave_x * axis_v[0] + wave_y * axis_v[1]);
        r4 = fast_cos(angle);
        r5 = fast_sin(angle);
        angle = angle_l02_wrap(water_surface_grid_taper * (wave_x * axis_u[0] + wave_y * axis_u[1]));
        r6 = fast_cos(angle);
        r7 = fast_sin(angle);
        water_wave_table_ptr[i] = r0;
        water_wave_table_ptr[i + 8] = r1;
        water_wave_table_ptr[i + 16] = r2;
        water_wave_table_ptr[i + 24] = r3;
        water_wave_table_ptr[i + 32] = r4;
        water_wave_table_ptr[i + 40] = r5;
        water_wave_table_ptr[i + 48] = -wave_x;
        water_wave_table_ptr[i + 56] = -wave_y;
        water_wave_table_ptr[i + 116] = r6;
        water_wave_table_ptr[i + 124] = r7;
    }
}
/* localdecomp:end func_L02_003104A8 */

/* localdecomp:start func_L02_00310730 */
#include "vu0.h"
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);

/* Writes to dst the point where the line through a with direction b meets the plane through c
   with normal d. */
void line_plane_intersect(void *dst, void *origin, void *direction, void *plane_point, void *plane_normal) {
    vu0_v4 v0;
    vu0_v4 v10;
    f32 distance;
    f32 t;

    vec_sub_ba(&v0, plane_point, origin);
    distance = vec3_dot(plane_normal, &v0);
    t = distance / vec3_dot(plane_normal, direction);
    vec_scale(&v10, direction, t);
    vec_add_ab(dst, origin, &v10);
}
/* localdecomp:end func_L02_00310730 */

/* localdecomp:start func_L02_003107D8 */
#include "vu0.h"
/* Writes to out the point on the line through a with direction b at which z equals t. */
void line_point_at_z(void *out, f32 *origin, f32 *direction, f32 height) {
    f32 v[4];
    vec_scale(v, direction, (height - origin[2]) / direction[2]);
    vec_add_ba(out, v, origin);
}
/* localdecomp:end func_L02_003107D8 */

/* localdecomp:start func_L02_00310838 */
__asm__(".extern D_L02_001DC568, 4");

extern f32 D_L02_001DC568;
extern s32 level_frame_count;
extern s32 vu1_loaded_program_florana;
extern f32 water_wave_total_amplitude;
extern f32 water_fog_near_value;
extern f32 water_fog_far_value;
extern f32 water_fog_slope;
extern f32 water_fog_offset;
extern f32 D_L02_001E5EF0[];
extern f32 D_L02_001E5EF4[];
extern u32 *vif_packet_cursor_florana;
extern u8 camera_view[];
extern u8 D_L02_001E1260[];
extern u8 D_L02_001E12B0[];
extern u8 water_vu1_program[];
extern u16 water_vu1_program_qwc[];
extern u8 mirror_mode_active_florana;

extern void vec4_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void packet_add_dma_ref(void *, s32);
extern void packet_set_gs_register(s32, long);
extern void matrix_invert_rotation(void *, void *);
extern void line_plane_intersect(void *, void *, void *, void *, void *);
extern f32 fraction_part(f32);
extern void line_point_at_z(void *, f32 *, f32 *, f32);
extern void water_waves_fill_table(f32 *, f32 *, f32 *, f32);


/* Draw callback of a water surface moby: from the camera, works out the stretch of the plane
   that is on screen, then sends the material registers, the wave table and the matrices to the
   vector unit. */
void water_surface_draw(struct Moby *moby) {
    WaterDrawScratch work;
    struct WaterSurfaceVars *surface;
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
    struct WaterSurfaceCam *cam;

    surface = moby->pvar;
    if (mirror_mode_active_florana) {
        vec_scale(D_L02_001E12B0, D_L02_001E12B0, -1.0f);
    }
    cur = surface->unk_4C;
    f26 = (f32)level_frame_count * 0.020000001f;
    cam = camera_view;
    lim = cam->unk_148;
    if (lim <= cur) {
        return;
    }
    if (lim <= cur + 0.5f) {
        cur = lim - 0.5f;
    }
    cur += water_wave_total_amplitude;
    ang = fast_atan2(cam->unk_188, cam->unk_178);
    n1 = cam->unk_160;
    n0 = -cam->unk_164;
    inv = 1.0f / sqrt_asm(n1 * n1 + n0 * n0);
    n1 = n1 * inv;
    n0 = n0 * inv;
    matrix_invert_rotation(&work, &cam->unk_160);
    ang = ang * 1.2732395f;
    ang = ang + 8.0f;
    work.unk_40.x = 1.0f;
    k = (s32)ang & 7;
    work.unk_40.w = 0.0f;
    switch (k) {
    case 0:
    case 1:
        work.unk_40.y = -D_L02_001E5E40[0x2C];
        work.unk_40.z = -D_L02_001E5E40[0x2D];
        break;
    case 2:
    case 3:
        work.unk_40.y = -D_L02_001E5E40[0x2C];
        work.unk_40.z = D_L02_001E5E40[0x2D];
        break;
    case 4:
    case 5:
        work.unk_40.y = D_L02_001E5E40[0x2C];
        work.unk_40.z = D_L02_001E5E40[0x2D];
        break;
    case 6:
    case 7:
        work.unk_40.y = D_L02_001E5E40[0x2C];
        work.unk_40.z = -D_L02_001E5E40[0x2D];
        break;
    }
    vec_rotate_by_matrix(&work.direction, &work.unk_40, camera_position + 0x20);
    if (0.0f <= work.direction.z) {
        return;
    }
    line_point_at_z(&work.origin, (f32 *)(camera_position), (f32 *)&work.direction, cur);
    work.unk_80.w = 0.0f;
    switch (k) {
    case 0:
    case 3:
        work.unk_80.y = -1.0f;
        work.unk_80.x = D_L02_001E5EF0[0];
        work.unk_80.z = 0.0f;
        break;
    case 1:
    case 6:
        work.unk_80.z = -1.0f;
        work.unk_80.x = D_L02_001E5EF4[0];
        work.unk_80.y = 0.0f;
        break;
    case 2:
    case 5:
        work.unk_80.z = 1.0f;
        work.unk_80.x = D_L02_001E5EF4[0];
        work.unk_80.y = 0.0f;
        break;
    case 4:
    case 7:
        work.unk_80.y = 1.0f;
        work.unk_80.x = D_L02_001E5EF0[0];
        work.unk_80.z = 0.0f;
        break;
    }
    vec_rotate_by_matrix(&work.plane_normal, &work.unk_80, camera_position + 0x20);
        work.direction2.x = n0;
    work.direction2.y = n1;
    work.direction2.z = 0.0f;
    work.direction2.w = 0.0f;
    line_plane_intersect(&work.unk_60, &work.origin, &work.direction2, camera_position, &work.plane_normal);
    d = vec_distance(&work.origin, &work.unk_60);
    vec_add_ab(&work.origin2, &work.origin, &work.unk_60);
    vec_scale(&work.origin2, &work.origin2, 0.5f);
    vec_sub_ab(&work.unk_100, &work.origin2, camera_position);
    vec_rotate_by_matrix(&work.unk_100, &work.unk_100, &work.m);
    ox = work.unk_100.x;
    vec_sub_ba(&work.unk_100, &work.origin2, camera_position);
    work.unk_100.x = work.unk_100.x + n1 * 650.0f;
    work.unk_100.y = work.unk_100.y + -n0 * 650.0f;
    vec_rotate_by_matrix(&work.unk_100, &work.unk_100, &work.m);
    nx = work.unk_100.x;
    q = d * nx / ox;
    if (d < 32.0f) {
        d = 32.0f;
    }
    water_surface_grid_taper = (q - d) * D_L02_001DC568 / ((nx - ox) * d);
    work.origin2.z = work.origin2.z - water_wave_total_amplitude;
    vec_scale(&work.axis_u, &work.direction2, d * 0.015625f);
    switch (k) {
    case 0:
    case 7:
        {
            u8 *c = camera_view;
            work.unk_B0.z = 0.0f;
            work.unk_B0.x = ((struct WaterSurfaceCam *)c)->unk_174;
            work.unk_B0.y = -((struct WaterSurfaceCam *)c)->unk_170;
            work.unk_B0.w = 0.0f;
        }
        break;
    case 1:
    case 2:
        {
            u8 *c = camera_view;
            work.unk_B0.z = 0.0f;
            work.unk_B0.x = -((struct WaterSurfaceCam *)c)->unk_184;
            work.unk_B0.y = ((struct WaterSurfaceCam *)c)->unk_180;
            work.unk_B0.w = 0.0f;
        }
        break;
    case 3:
    case 4:
        {
            u8 *c = camera_view;
            work.unk_B0.z = 0.0f;
            work.unk_B0.x = -((struct WaterSurfaceCam *)c)->unk_174;
            work.unk_B0.y = ((struct WaterSurfaceCam *)c)->unk_170;
            work.unk_B0.w = 0.0f;
        }
        break;
    case 5:
    case 6:
        {
            u8 *c = camera_view;
            work.unk_B0.z = 0.0f;
            work.unk_B0.x = ((struct WaterSurfaceCam *)c)->unk_184;
            work.unk_B0.y = -((struct WaterSurfaceCam *)c)->unk_180;
            work.unk_B0.w = 0.0f;
        }
        break;
    }
    inv = 1.0f / sqrt_asm(work.unk_B0.x * work.unk_B0.x + work.unk_B0.y * work.unk_B0.y);
    vec_scale(&work.unk_B0, &work.unk_B0, inv * D_L02_001DC568);
    vec_sub_ab(&work.unk_E0, &work.origin2, camera_position);
    work.unk_E0.w = 1.0f;
    vec_scale(&work.unk_100, &work.unk_E0, 1024.0f);
    vec4_transform(&work.unk_F0, &work.unk_100, camera_position - 0x40);
    vec_scale(&work.unk_100, &work.axis_u, 1024.0f);
    vec4_transform(&work.unk_A0, &work.unk_100, camera_position - 0x40);
    vec_scale(&work.unk_100, &work.unk_B0, 1024.0f);
    vec4_transform(&work.unk_C0, &work.unk_100, camera_position - 0x40);
    if (vu1_loaded_program_florana != 10) {
        packet_add_dma_ref(water_vu1_program, water_vu1_program_qwc[0]);
        vu1_loaded_program_florana = 10;
    }
    vif_packet_cursor_florana[0] = water_gs_packet_qwc | 0x30000000;
    vif_packet_cursor_florana[1] = (u32)water_gs_packet;
    vif_packet_cursor_florana[2] = 0x13000000;
    a = 0;
    b = 0;
    vif_packet_cursor_florana[3] = water_gs_packet_qwc | 0x50000000;
    vif_packet_cursor_florana = vif_packet_cursor_florana + 4;
    if (surface->surface >= 0) {
        a = fx_tex0(surface->surface + 0x64);
        if (water_mip_count > 0) {
            lo = water_mip_tbp1_widths;
            hi = water_mip_tbp2_widths;
            lo |= fx_tex0(surface->unk_64 + 0x64) & 0x3FFF;
            if (water_mip_count > 1) {
                lo |= (fx_tex0(surface->unk_65 + 0x64) & 0x3FFF) << 20;
                if (water_mip_count > 2) {
                    lo |= (fx_tex0(surface->unk_66 + 0x64) & 0x3FFF) << 40;
                    if (water_mip_count > 3) {
                        hi |= fx_tex0(surface->unk_67 + 0x64) & 0x3FFF;
                        if (water_mip_count > 4) {
                            hi |= (fx_tex0(surface->unk_68 + 0x64) & 0x3FFF) << 20;
                            if (water_mip_count > 5) {
                                hi |= (fx_tex0(surface->unk_69 + 0x64) & 0x3FFF) << 40;
                            }
                        }
                        packet_set_gs_register(0x36, hi);
                    }
                }
            }
            packet_set_gs_register(0x34, lo);
        }
    }
    if (surface->unk_04 >= 0) {
        b = fx_tex0(surface->unk_04 + 0x64);
    }
    vif_packet_cursor_florana[0] = 0x1000002B;
    vif_packet_cursor_florana[1] = 0;
    vif_packet_cursor_florana[2] = 0x1000404;
    vif_packet_cursor_florana[3] = 0x6C2B0000;
    {
        u32 *w = vif_packet_cursor_florana;
        water_wave_table_ptr = (f32 *)(w + 4);
        vif_packet_cursor_florana = w + 0xB0;
        w[0xB0] = 0x10000000;
    }
    vif_packet_cursor_florana[1] = 0;
    vif_packet_cursor_florana[2] = 0x14000000;
    vif_packet_cursor_florana[3] = 0x11000000;
    vif_packet_cursor_florana = vif_packet_cursor_florana + 4;
    water_waves_fill_table((f32 *)&work.origin2, (f32 *)&work.axis_u, (f32 *)&work.unk_B0, f26);
    WATER_VU(f32, colour.x) = (f32)surface->unk_30;
    WATER_VU(f32, colour.y) = (f32)surface->unk_31;
    WATER_VU(f32, colour.z) = (f32)surface->unk_32;
    WATER_VU(f32, colour.w) = 0.0f;
    WATER_VU(vu0_q, origin) = *(vu0_q *)&work.unk_F0;
    WATER_VU(vu0_q, across) = *(vu0_q *)&work.unk_A0;
    WATER_VU(vu0_q, away) = *(vu0_q *)&work.unk_C0;
    u1 = 1.0f / surface->unk_24;
    r1 = fast_cos(angle_l02_wrap(surface->unk_28 * 0.017453292f));
    t = surface->unk_2C * r1;
    r2 = fast_sin(angle_l02_wrap(surface->unk_28 * 0.017453292f));
    WATER_VU(f32, texture_origin.x) = fraction_part((-work.origin2.y + f26 * (surface->unk_2C * r2)) * u1);
    WATER_VU(f32, texture_origin.y) = fraction_part((work.origin2.x - f26 * t) * u1);
    WATER_VU(f32, texture_origin.z) = 1.0f;
    WATER_VU(f32, texture_across.x) = -work.axis_u.y * u1;
    WATER_VU(f32, texture_across.y) = work.axis_u.x * u1;
    WATER_VU(f32, texture_away.x) = -work.unk_B0.y * u1;
    WATER_VU(f32, texture_away.y) = work.unk_B0.x * u1;
    WATER_VU(f32, across.z) = water_surface_grid_taper;
    WATER_VU(f32, texture_origin.w) = 0.0f;
    WATER_VU(f32, texture_away.w) = 1.0f;
    vec4_scale((u8 *)water_wave_table_ptr + 0x180, D_L02_001E1260, 1024.0f);
    WATER_VU(vu0_q, screen_scale) = *(vu0_q *)&((DataView2 *)D_L02_001E5E40)->unk_190;
    WATER_VU(f32, screen_scale.x) = WATER_VU(f32, screen_scale.x) * D_L02_001E5E40[0x74];
    WATER_VU(f32, screen_scale.y) = WATER_VU(f32, screen_scale.y) * D_L02_001E5E40[0x75];
    WATER_VU(vu0_q, screen_offset) = ((DataView2 *)D_L02_001E5E40)->unk_1A0;
    WATER_VU(s32, grid_counts[0]) = 0x21;
    WATER_VU(s32, grid_counts[1]) = 0x32;
    WATER_VU(s32, grid_counts[2]) = 0x32;
    WATER_VU(s32, grid_counts[3]) = 5;
    WATER_VU(f32, fog.z) = water_fog_near_value;
    WATER_VU(f32, fog.w) = water_fog_far_value;
    WATER_VU(f32, screen_scale.w) = water_fog_slope;
    WATER_VU(f32, screen_offset.w) = water_fog_offset;
    WATER_VU(s32, strip_tag[0]) = 0x8000;
    WATER_VU(s32, strip_tag[1]) = surface->surface >= 0 ? 0x303E4000 : 0x30364000;
    WATER_VU(s32, strip_tag[2]) = 0x412;
    WATER_VU(s32, strip_tag[3]) = 0;
    vec_scale((u8 *)water_wave_table_ptr + 0x210, &work.unk_E0, -1.0f);
    vec_scale((u8 *)water_wave_table_ptr + 0x220, &work.axis_u, -1.0f);
    vec_scale((u8 *)water_wave_table_ptr + 0x230, &work.unk_B0, -1.0f);
    WATER_VU(f32, reflection_v.w) = n1 * water_reflection_scale;
    WATER_VU(f32, reflection_u.w) = -n0 * water_reflection_scale;
    WATER_VU(f32, reflection_v.z) = 1.0f;
    WATER_VU(s32, reflection_colour[0]) = surface->unk_34;
    WATER_VU(s32, reflection_colour[1]) = surface->unk_35;
    WATER_VU(s32, reflection_colour[2]) = surface->unk_36;
    WATER_VU(s32, reflection_tag[0]) = 0x8000;
    WATER_VU(s32, reflection_tag[1]) = surface->unk_04 >= 0 ? 0x313E4000 : 0x31364000;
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
    if (mirror_mode_active_florana) {
        s32 x = WATER_VU(s32, clip_flags[1]);
        s32 y = WATER_VU(s32, clip_flags[0]);
        WATER_VU(s32, clip_flags[0]) = x;
        WATER_VU(s32, clip_flags[1]) = y;
    }
    WATER_VU(s32, texture_tag[0]) = 1;
    WATER_VU(s32, texture_tag[1]) = 0x10000000;
    WATER_VU(s32, texture_tag[2]) = 0xE;
    WATER_VU(s32, texture_tag[3]) = 0;
    WATER_VU(long, texture) = a;
    WATER_VU(s32, texture_register) = 6;
    WATER_VU(long, reflection_texture) = b;
    WATER_VU(s32, reflection_register) = 7;
    packet_set_gs_register(0x47, 0x5360B);
    if (mirror_mode_active_florana) {
        vec_scale(D_L02_001E12B0, D_L02_001E12B0, -1.0f);
    }
}
/* localdecomp:end func_L02_00310838 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"

typedef struct LayeredWaterScrollVars {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0xC];
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 pad34[0x20];
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    f32 f60[1];
} LayeredWaterScrollVars;

/* declared by functions of L02_003A2C98.c, which this file was cut from */
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* localdecomp:start func_L02_003A2EC8 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct V4_003A2EC8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003A2EC8;

typedef struct V3_003A2EC8 {
    f32 x, y, z;
} V3_003A2EC8;

typedef struct V2_003A2EC8 {
    f32 x, y;
} V2_003A2EC8;

typedef struct Path_003A2EC8 {
    s32 count;
    u8 pad04[0xC];
    V4_003A2EC8 pts[1];
} Path_003A2EC8;

typedef struct LayeredWaterVars {
    u8 c0[4];
    u8 pad04[4];
    u8 c1[4];
    u8 pad0C[4];
    s32 f10;
    s32 layer_count;
    s32 texture;
    u8 pad1C[0x18];
    s32 f34;
    u8 pad38[4];
    s32 path_index;
    f32 spin_period;
    s32 spin_about_moby;
    f32 inv_scale_x;
    f32 inv_scale_y;
    f32 spin_direction;
    u8 pad54[8];
    s32 end_fade_count;
    V2_003A2EC8 scroll[4];
    V4_003A2EC8 center;
    s32 wave_height;
    f32 wave_phase;
    s32 linked_moby_index;
    f32 wave_speed;
} LayeredWaterVars;

typedef struct LayeredWaterMoby {
    u8 pad00[0x10];
    V4_003A2EC8 pos;
    u8 pad20[0x48];
    LayeredWaterVars *vars;
} LayeredWaterMoby;

extern struct Hero hero;
extern Path_003A2EC8 *map_path_table[];
typedef struct Fog_003A2EC8 {
    u8 pad[0x238];
    f32 f238;
    f32 f23C;
} Fog_003A2EC8;
extern Fog_003A2EC8 D_L02_001E5E40;
extern u8 D_L02_001D60F8;
extern s32 game_mode_current;
extern f32 D_L02_001DDCA0;
__asm__(".extern D_L02_001DDCA0, 4");
extern u8 *moby_array;
extern s32 level_frame_count;
typedef struct Cam_003A2EC8 {
    u8 pad[0x140];
    V4_003A2EC8 pos;
} Cam_003A2EC8;
extern Cam_003A2EC8 camera_view;
extern f32 layered_water_layer_fade_heights_florana[4] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9A8, 16");
extern f32 layered_water_layer_alphas_florana[4] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9B8, 16");
extern f32 D_L02_001DC948_003A2EC8[4] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC948_003A2EC8, 16");
extern f32 layered_water_uv_scales_paired_florana[4] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC958, 16");

extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Draw callback of the path-shaped water surface. It draws the path's points as a base strip
   with faded ends and an optional wave, then draws each texture layer over it, with the texture
   coordinates optionally spun around a center. */
void layered_water_draw_l02(LayeredWaterMoby *moby) {
    V2_003A2EC8 d;
    V4_003A2EC8 c;
    V2_003A2EC8 spun[64];
    V3_003A2EC8 pos[64];
    s32 colors[64];
    s32 clear_colors[64];
    V2_003A2EC8 uv[64];
    LayeredWaterVars *pvars;
    Path_003A2EC8 *path;
    f32 saved_fog_near, saved_fog_far;
    f32 scale;
    f32 height_dist;
    f32 h;
    f32 *layer_scales;
    u32 color0_clear, color0;
    u32 color1_clear, color1;
    s32 fade;
    s32 i, j;


    saved_fog_near = D_L02_001E5E40.f238;
    saved_fog_far = D_L02_001E5E40.f23C;
    pvars = moby->vars;
    path = map_path_table[pvars->path_index];
    if (hero.state != 0x1C && D_L02_001D60F8 == 0) {
        D_L02_001E5E40.f238 = 255.0f;
        D_L02_001E5E40.f23C = 249.9f;
    }
    scale = D_L02_001DDCA0 * 2.5f;
    packet_set_gs_register(0x42, 0x3200000044);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260);
    fade = (pvars->c0[3] & 0x80) && pvars->end_fade_count == 0;
    if (fade) {
        packet_set_gs_register(0x47, 0x5310B);
    } else {
        packet_set_gs_register(0x47, 0x513F1);
    }
    packet_set_gs_register(6, fx_tex0(0x16));
    fx_strip_vu1_setup();
    color0 = (pvars->c0[3] << 24) | (pvars->c0[2] << 16) | (pvars->c0[1] << 8) | pvars->c0[0];
    color0_clear = (pvars->c0[2] << 16) | (pvars->c0[1] << 8) | pvars->c0[0];
    if (hero.state != 0x7D && game_mode_current == 0) {
        pvars->wave_phase = angle_add(pvars->wave_phase, pvars->wave_speed * 0.017453292f);
    }
    for (i = 0; i < path->count; i++) {
        s32 k = pvars->end_fade_count;
        if (k == 0) {
            colors[i] = color0;
        } else if (i <= k * 2) {
            colors[i] = colour_lerp(color0_clear, color0, (f32)(i / 2) / (f32)k);
        } else if (i >= path->count - k * 2) {
            colors[i] = colour_lerp(color0_clear, color0, (f32)((path->count - i - 1) / 2) / (f32)k);
        } else {
            colors[i] = color0;
        }
        uv[i].x = 0.0f;
        uv[i].y = 0.0f;
        pos[i].x = path->pts[i].x;
        pos[i].y = path->pts[i].y;
        pos[i].z = path->pts[i].z;
        if (pvars->wave_height != 0) {
            f32 cs = fast_sin(pvars->wave_phase);
            pos[i].z += (f32)(pvars->wave_height / 2);
            pos[i].z += (f32)(pvars->wave_height / 2) * cs;
        }
    }
    if (pvars->linked_moby_index != -1) {
        *(f32 *)(moby_array + (pvars->linked_moby_index << 8) + 0x18) = pos[0].z;
    }
    fx_strip(path->count, pos, colors, uv, 1);
    if (pvars->spin_period != 0.0f) {
        f32 a, sn, cs;
        a = (f32)(level_frame_count % (s32)pvars->spin_period);
        a /= pvars->spin_period;
        a += a;
        a *= 3.1415927f;
        a -= 3.1415927f;
        a *= pvars->spin_direction;
        sn = fast_cos(a);
        cs = fast_sin(a);
        if (pvars->spin_about_moby != 0) {
            c = moby->pos;
        } else {
            c = pvars->center;
        }
        for (i = 0; i < path->count; i++) {
            d.x = (pos[i].x - c.x) * pvars->inv_scale_x;
            d.y = (pos[i].y - c.y) * pvars->inv_scale_y;
            spun[i].x = d.x * sn + d.y * cs + c.x;
            spun[i].y = d.y * sn - d.x * cs + c.y;
        }
    }
    if (pvars->f10 != 0 && pvars->layer_count >= 3) {
        layer_scales = layered_water_uv_scales_paired_florana;
    } else {
        layer_scales = D_L02_001DC948_003A2EC8;
    }
    if (pvars->f10 != 0) {
        packet_set_gs_register(6, fx_tex0(pvars->texture + 100));
    } else {
        packet_set_gs_register(0x42, 0x8000000048);
    }
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260);
    packet_set_gs_register(0x47, 0x513F1);
    height_dist = fabs_asm(camera_view.pos.z - moby->pos.z);
    if (height_dist < 10.0f) {
        height_dist = 10.0f;
    }
    fade = (pvars->c0[3] & 0x80) && pvars->end_fade_count == 0;
    if (fade) {
        h = height_dist * D_L02_001DDCA0 * 2e-05f * 1.05f;
        if (h < 0.15f) {
            h = 0.15f;
        }
    } else {
        h = height_dist * D_L02_001DDCA0 * 2e-05f;
        if (h < 0.125f) {
            h = 0.125f;
        }
    }
    if (camera_view.pos.z < moby->pos.z) {
        h = -h;
    }
    color1 = (pvars->c1[3] << 24) | (pvars->c1[2] << 16) | (pvars->c1[1] << 8) | pvars->c1[0];
    color1_clear = (pvars->c1[2] << 16) | (pvars->c1[1] << 8) | pvars->c1[0];
    for (i = 0; i < path->count; i++) {
        s32 k = pvars->end_fade_count;
        if (k == 0) {
            colors[i] = color1;
        } else if (i <= k * 2) {
            colors[i] = colour_lerp(color1_clear, color1, (f32)(i / 2) / (f32)k);
        } else if (i >= path->count - k * 2) {
            colors[i] = colour_lerp(color1_clear, color1, (f32)((path->count - i - 1) / 2) / (f32)k);
        } else {
            colors[i] = color1;
        }
        clear_colors[i] = colors[i] & 0xFFFFFF;
    }
    for (j = 0; j < pvars->layer_count; j++) {
        f32 a = (1.0f - height_dist / layered_water_layer_fade_heights_florana[j]) * layered_water_layer_alphas_florana[j];
        f32 s;
        V2_003A2EC8 *scroll;
        if (1.0f < a) {
            a = 1.0f;
        } else if (a < 0.0f) {
            a = 0.0f;
        }
        if (pvars->f10 != 0) {
            if ((pvars->layer_count & 1) && j == pvars->layer_count - 1) {
                continue;
            }
            if (j & 1) {
                if (pvars->f34 != 0) {
                    packet_set_gs_register(0x42, 0x8000000051);
                } else {
                    packet_set_gs_register(0x42, 0x8000000058);
                }
            } else {
                packet_set_gs_register(0x42, 0x800000006A);
            }
        } else {
            packet_set_gs_register(6, fx_tex0(pvars->texture + 100 + j));
        }
        scroll = &pvars->scroll[j];
        s = layer_scales[j] / scale;
        for (i = 0; i < path->count; i++) {
            if (pvars->spin_period != 0.0f) {
                uv[i].x = (spun[i].x - pvars->center.x) * s + scroll->x;
                uv[i].y = (spun[i].y - pvars->center.y) * s + scroll->y;
            } else {
                uv[i].x = (pos[i].x - pvars->center.x) * s + scroll->x;
                uv[i].y = (pos[i].y - pvars->center.y) * s + scroll->y;
            }
        }
        if (pvars->f10 != 0 && (j & 1)) {
            fx_strip(i, pos, clear_colors, uv, 1);
        } else {
            fx_strip(i, pos, colors, uv, 1);
        }
    }
    D_L02_001E5E40.f238 = saved_fog_near;
    D_L02_001E5E40.f23C = saved_fog_far;
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L02_003A2EC8 */

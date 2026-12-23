#include "common.h"

typedef struct Obj_003A2C98 {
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
} Obj_003A2C98;

/* declared by functions of L02_003A2C98.c, which this file was cut from */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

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

typedef struct Vars_003A2EC8 {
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
} Vars_003A2EC8;

typedef struct Moby_003A2EC8 {
    u8 pad00[0x10];
    V4_003A2EC8 pos;
    u8 pad20[0x48];
    Vars_003A2EC8 *vars;
} Moby_003A2EC8;

extern struct Hero D_001A4BE0;
extern Path_003A2EC8 *D_L02_0021C700[];
typedef struct Fog_003A2EC8 {
    u8 pad[0x238];
    f32 f238;
    f32 f23C;
} Fog_003A2EC8;
extern Fog_003A2EC8 D_L02_001E5E40;
extern u8 D_L02_001D60F8;
extern s32 D_L02_001D6694;
extern f32 D_L02_001DDCA0;
__asm__(".extern D_L02_001DDCA0, 4");
extern u8 *D_L02_001DE99C;
extern s32 D_L02_001DE4C0;
typedef struct Cam_003A2EC8 {
    u8 pad[0x140];
    V4_003A2EC8 pos;
} Cam_003A2EC8;
extern Cam_003A2EC8 D_L02_001E1140;
extern f32 D_L02_001DC9A8[4] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9A8, 16");
extern f32 D_L02_001DC9B8[4] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC9B8, 16");
extern f32 D_L02_001DC948_003A2EC8[4] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC948_003A2EC8, 16");
extern f32 D_L02_001DC958[4] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC958, 16");

extern void func_003A9440(s32, unsigned long);
extern long func_00389598(s32);
extern void func_0038C750(void);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Draw callback of the path-shaped water surface. It draws the path's points as a base strip
   with faded ends and an optional wave, then draws each texture layer over it, with the texture
   coordinates optionally spun around a center. */
void func_L02_003A2EC8(Moby_003A2EC8 *moby) {
    V2_003A2EC8 d;
    V4_003A2EC8 c;
    V2_003A2EC8 spun[64];
    V3_003A2EC8 pos[64];
    s32 colors[64];
    s32 clear_colors[64];
    V2_003A2EC8 uv[64];
    Vars_003A2EC8 *pvars;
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
    path = D_L02_0021C700[pvars->path_index];
    if (D_001A4BE0.state != 0x1C && D_L02_001D60F8 == 0) {
        D_L02_001E5E40.f238 = 255.0f;
        D_L02_001E5E40.f23C = 249.9f;
    }
    scale = D_L02_001DDCA0 * 2.5f;
    func_003A9440(0x42, 0x3200000044);
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260);
    fade = (pvars->c0[3] & 0x80) && pvars->end_fade_count == 0;
    if (fade) {
        func_003A9440(0x47, 0x5310B);
    } else {
        func_003A9440(0x47, 0x513F1);
    }
    func_003A9440(6, func_00389598(0x16));
    func_0038C750();
    color0 = (pvars->c0[3] << 24) | (pvars->c0[2] << 16) | (pvars->c0[1] << 8) | pvars->c0[0];
    color0_clear = (pvars->c0[2] << 16) | (pvars->c0[1] << 8) | pvars->c0[0];
    if (D_001A4BE0.state != 0x7D && D_L02_001D6694 == 0) {
        pvars->wave_phase = func_0038DAB8(pvars->wave_phase, pvars->wave_speed * 0.017453292f);
    }
    for (i = 0; i < path->count; i++) {
        s32 k = pvars->end_fade_count;
        if (k == 0) {
            colors[i] = color0;
        } else if (i <= k * 2) {
            colors[i] = func_0038DBD8(color0_clear, color0, (f32)(i / 2) / (f32)k);
        } else if (i >= path->count - k * 2) {
            colors[i] = func_0038DBD8(color0_clear, color0, (f32)((path->count - i - 1) / 2) / (f32)k);
        } else {
            colors[i] = color0;
        }
        uv[i].x = 0.0f;
        uv[i].y = 0.0f;
        pos[i].x = path->pts[i].x;
        pos[i].y = path->pts[i].y;
        pos[i].z = path->pts[i].z;
        if (pvars->wave_height != 0) {
            f32 cs = func_0038D0B0(pvars->wave_phase);
            pos[i].z += (f32)(pvars->wave_height / 2);
            pos[i].z += (f32)(pvars->wave_height / 2) * cs;
        }
    }
    if (pvars->linked_moby_index != -1) {
        *(f32 *)(D_L02_001DE99C + (pvars->linked_moby_index << 8) + 0x18) = pos[0].z;
    }
    func_003D3A24(path->count, pos, colors, uv, 1);
    if (pvars->spin_period != 0.0f) {
        f32 a, sn, cs;
        a = (f32)(D_L02_001DE4C0 % (s32)pvars->spin_period);
        a /= pvars->spin_period;
        a += a;
        a *= 3.1415927f;
        a -= 3.1415927f;
        a *= pvars->spin_direction;
        sn = func_0038D098(a);
        cs = func_0038D0B0(a);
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
        layer_scales = D_L02_001DC958;
    } else {
        layer_scales = D_L02_001DC948_003A2EC8;
    }
    if (pvars->f10 != 0) {
        func_003A9440(6, func_00389598(pvars->texture + 100));
    } else {
        func_003A9440(0x42, 0x8000000048);
    }
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260);
    func_003A9440(0x47, 0x513F1);
    height_dist = fabs_asm(D_L02_001E1140.pos.z - moby->pos.z);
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
    if (D_L02_001E1140.pos.z < moby->pos.z) {
        h = -h;
    }
    color1 = (pvars->c1[3] << 24) | (pvars->c1[2] << 16) | (pvars->c1[1] << 8) | pvars->c1[0];
    color1_clear = (pvars->c1[2] << 16) | (pvars->c1[1] << 8) | pvars->c1[0];
    for (i = 0; i < path->count; i++) {
        s32 k = pvars->end_fade_count;
        if (k == 0) {
            colors[i] = color1;
        } else if (i <= k * 2) {
            colors[i] = func_0038DBD8(color1_clear, color1, (f32)(i / 2) / (f32)k);
        } else if (i >= path->count - k * 2) {
            colors[i] = func_0038DBD8(color1_clear, color1, (f32)((path->count - i - 1) / 2) / (f32)k);
        } else {
            colors[i] = color1;
        }
        clear_colors[i] = colors[i] & 0xFFFFFF;
    }
    for (j = 0; j < pvars->layer_count; j++) {
        f32 a = (1.0f - height_dist / D_L02_001DC9A8[j]) * D_L02_001DC9B8[j];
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
                    func_003A9440(0x42, 0x8000000051);
                } else {
                    func_003A9440(0x42, 0x8000000058);
                }
            } else {
                func_003A9440(0x42, 0x800000006A);
            }
        } else {
            func_003A9440(6, func_00389598(pvars->texture + 100 + j));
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
            func_003D3A24(i, pos, clear_colors, uv, 1);
        } else {
            func_003D3A24(i, pos, colors, uv, 1);
        }
    }
    D_L02_001E5E40.f238 = saved_fog_near;
    D_L02_001E5E40.f23C = saved_fog_far;
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L02_003A2EC8 */

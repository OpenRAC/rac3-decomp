#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/point_lights_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void lights_update(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D0EC8);

typedef int u128_3CB5B0 __attribute__((mode(TI)));
typedef struct { u8 p0[0x350]; f32 f350, f354, f358; s32 x35C; } FrontLightBlock;
typedef struct { u8 p0[0x10]; u128_3CB5B0 q10; } FrontPointLight;
typedef struct { u8 p0[0x10]; s32 state; u8 p1[0xC]; u128_3CB5B0 q20; } PointLightState;
extern s32 D_001D9310[2];
extern f32 render_view_yaw[];
extern u8 scene_light_table[];
extern FrontPointLight point_light_spheres[];
extern PointLightState point_light_caches[];
extern void angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance(void *, void *);
/* localdecomp:start func_003D0ED8 */
__asm__(".extern D_001D9310, 8");
extern void light_pieces_gather(void *);
extern void point_light_pieces_refresh(void *);
/* Per-frame update of the point lights: copies the quadword at D_001D9310 and a direction turned
   0.8 radians from the camera's yaw into `scene_light_table` (probably a camera-following light), then
   regathers the pieces of each of the 8 lights that moved or changed radius by more than 1. */
void lights_update(void) {
    FrontLightBlock *light_block;
    f32 yaw;
    s32 i;
    *(u128_3CB5B0 *)(scene_light_table + 0x340) = *(u128_3CB5B0 *)D_001D9310;
    yaw = ((f32 (*)(f32, f32))angle_add)(render_view_yaw[0], -0.8f);
    light_block = (FrontLightBlock *)scene_light_table;
    light_block->f350 = fast_cos(yaw) * 0.866f;
    light_block->f354 = fast_sin(yaw) * 0.866f;
    light_block->f358 = -0.5f;
    light_block->x35C = 0;
    for (i = 0; i < 8; i++) {
        FrontPointLight *light = &point_light_spheres[i];
        PointLightState *cache = &point_light_caches[i];
        if (cache->state != 0) {
            if (1.0f < vec_distance(&light->q10, &cache->q20) ||
                1.0f < fabsf(*(f32 *)((u8 *)light + 0x1C) - *(f32 *)((u8 *)cache + 0x2C))) {
                cache->q20 = light->q10;
                if (cache->state == 1) {
                    light_pieces_gather((void *)i);
                    cache->state = 2;
                } else if (cache->state == 2) {
                    point_light_pieces_refresh((void *)i);
                }
            }
        }
    }
}
/* localdecomp:end func_003D0ED8 */

/* localdecomp:start func_003D1070 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3CB748;
typedef struct { s16 h0, h2, h4, h6, h8, hA; u32 w; u8 pad[0x20]; } PointLightPieceLists;
extern u32 light_pieces_gather_ties(u32, u32, s32, void *);
extern u32 light_pieces_gather_shrubs(u32, u32, s32, void *);
extern u32 light_pieces_gather_tfrags(u32, u32, s32, void *);
/* Lists the pieces of the world within reach of one point light into the light's buffer, in
   three consecutive runs, and records the start and length (in 16-bit entries) of each run.
   Stops when the 0x400-byte buffer is full. */
void light_pieces_gather(void *light_index_arg) {
    s32 light_index = (s32)light_index_arg;
    PointLightPieceLists *cache = (PointLightPieceLists *)&point_light_caches[light_index];
    u8 *light = (u8 *)&point_light_spheres[light_index];
    u8 *light_sphere = light + 0x10;
    u32 cursor = cache->w;
    u32 buffer_end = cursor + 0x400;
    s32 offset;
    V_3CB748 unused_copy = *(V_3CB748 *)(light + 0x10);
    if (cursor < buffer_end) {
        cache->h0 = 0;
        cursor = light_pieces_gather_ties(cursor, buffer_end, light_index, light_sphere);
        offset = (s32)(cursor - cache->w) >> 1;
        cache->h2 = offset;
        if (cursor < buffer_end) {
            cache->h4 = offset;
            cursor = light_pieces_gather_shrubs(cursor, buffer_end, light_index, light_sphere);
            offset = (s32)(cursor - cache->w) >> 1;
            cache->h6 = offset - (u16)cache->h4;
            if (cursor < buffer_end) {
                cache->h8 = offset;
                cache->hA = ((s32)(light_pieces_gather_tfrags(cursor, buffer_end, light_index, light_sphere) - cache->w) >> 1) - (u16)cache->h8;
            }
        }
    }
}
/* localdecomp:end func_003D1070 */

/* localdecomp:start func_003D1188 */
extern void light_pieces_release();
extern void light_pieces_gather(void *);
/* Refreshes one point light: releases the pieces it had listed, then gathers them again. */
void point_light_pieces_refresh(void *light_index) {
    light_pieces_release(light_index);
    light_pieces_gather(light_index);
}
/* localdecomp:end func_003D1188 */

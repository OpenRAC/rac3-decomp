#include "common.h"
#include "names/boot_elf.h"
#include "vu0.h"
#include "structs/system_types.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void lights_update(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/boot_elf/remnants", func_003D0EC8);

extern s32 D_001D9310[2];
extern f32 render_view_yaw[];
extern u8 scene_light_table[];
extern FrontPointLight point_light_spheres[];
extern struct PointLightPieceListsMp point_light_caches[];
extern void angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance(void *, void *);
/* localdecomp:start func_003D0ED8 */
__asm__(".extern D_001D9310, 8");
extern void light_pieces_gather(void *);
extern void point_light_pieces_refresh(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unused_copy;
} PointLightsUpdateLight;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ f32 unk_2C;
} PointLightsUpdateCache;

typedef struct {
    /* 0x000 */ u8 pad_00[0x340];
    /* 0x340 */ vu0_q unk_340;
} SceneLightTableData;


/* Per-frame update of the point lights: copies the quadword at D_001D9310 and a direction turned
   0.8 radians from the camera's yaw into `scene_light_table` (probably a camera-following light), then
   regathers the pieces of each of the 8 lights that moved or changed radius by more than 1. */
void lights_update(void) {
    FrontLightBlock *light_block;
    f32 yaw;
    s32 i;
    *(vu0_q *)&((SceneLightTableData *)scene_light_table)->unk_340 = *(vu0_q *)D_001D9310;
    yaw = ((f32 (*)(f32, f32))angle_add)(render_view_yaw[0], -0.8f);
    light_block = (FrontLightBlock *)scene_light_table;
    light_block->unk_350 = fast_cos(yaw) * 0.866f;
    light_block->unk_354 = fast_sin(yaw) * 0.866f;
    light_block->unk_358 = -0.5f;
    light_block->unk_35C = 0;
    for (i = 0; i < 8; i++) {
        FrontPointLight *light = &point_light_spheres[i];
        struct PointLightPieceListsMp *cache = &point_light_caches[i];
        if (cache->unk_10 != 0) {
            if (1.0f < vec_distance(&light->unk_10, &cache->unk_20) ||
                1.0f < fabsf(((PointLightsUpdateLight *)light)->unused_copy.w - ((PointLightsUpdateCache *)cache)->unk_2C)) {
                cache->unk_20 = light->unk_10;
                if (cache->unk_10 == 1) {
                    light_pieces_gather((void *)i);
                    cache->unk_10 = 2;
                } else if (cache->unk_10 == 2) {
                    point_light_pieces_refresh((void *)i);
                }
            }
        }
    }
}
/* localdecomp:end func_003D0ED8 */

/* localdecomp:start func_003D1070 */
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
    vu0_v4 unused_copy = ((PointLightsUpdateLight *)light)->unused_copy;
    if (cursor < buffer_end) {
        cache->unk_00 = 0;
        cursor = light_pieces_gather_ties(cursor, buffer_end, light_index, light_sphere);
        offset = (s32)(cursor - cache->w) >> 1;
        cache->offset = offset;
        if (cursor < buffer_end) {
            cache->offset2 = offset;
            cursor = light_pieces_gather_shrubs(cursor, buffer_end, light_index, light_sphere);
            offset = (s32)(cursor - cache->w) >> 1;
            cache->unk_06 = offset - cache->offset2;
            if (cursor < buffer_end) {
                cache->offset3 = offset;
                cache->unk_0A = ((s32)(light_pieces_gather_tfrags(cursor, buffer_end, light_index, light_sphere) - cache->w) >> 1) - cache->offset3;
            }
        }
    }
}
/* localdecomp:end func_003D1070 */

/* localdecomp:start func_003D1188 */
extern void light_pieces_release();
/* Refreshes one point light: releases the pieces it had listed, then gathers them again. */
void point_light_pieces_refresh(void *light_index) {
    light_pieces_release(light_index);
    light_pieces_gather(light_index);
}
/* localdecomp:end func_003D1188 */

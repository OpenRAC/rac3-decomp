#include "common.h"
#include "names/frontbin.h"
#include "vu0.h"
#include "structs/system_types.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void lights_update(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003D0B10);

extern s32 D_001D9310[2];
extern f32 front_camera_yaw[];
extern u8 front_light_block[];
extern FrontPointLight front_point_lights[];
extern struct PointLightPieceListsMp point_light_piece_lists[];
extern void angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance(void *, void *);
/* localdecomp:start func_003D0B20 */
__asm__(".extern D_001D9310, 8");
extern void light_pieces_gather(void *);
extern void point_light_pieces_refresh(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} LightsUpdateLight;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ f32 unk_2C;
} LightsUpdateCache;

typedef struct {
    /* 0x000 */ u8 pad_00[0x340];
    /* 0x340 */ vu0_q unk_340;
} FrontLightBlockData;


/* Updates the lights each frame: turns a directional light with the camera, then for each of the
   8 point lights that moved or changed radius by more than 1, gathers again the world pieces it
   reaches. */
void lights_update(void) {
    FrontLightBlock *lights;
    f32 angle;
    s32 i;
    *(vu0_q *)&((FrontLightBlockData *)front_light_block)->unk_340 = *(vu0_q *)D_001D9310;
    angle = ((f32 (*)(f32, f32))angle_add)(front_camera_yaw[0], -0.8f);
    lights = (FrontLightBlock *)front_light_block;
    lights->unk_350 = fast_cos(angle) * 0.866f;
    lights->unk_354 = fast_sin(angle) * 0.866f;
    lights->unk_358 = -0.5f;
    lights->unk_35C = 0;
    for (i = 0; i < 8; i++) {
        FrontPointLight *light = &front_point_lights[i];
        struct PointLightPieceListsMp *cache = &point_light_piece_lists[i];
        if (cache->unk_10 != 0) {
            if (1.0f < vec_distance(&light->unk_10, &cache->unk_20) ||
                1.0f < fabsf(((LightsUpdateLight *)light)->unk_10.w - ((LightsUpdateCache *)cache)->unk_2C)) {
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
/* localdecomp:end func_003D0B20 */

/* localdecomp:start func_003D0CB8 */
extern u32 light_pieces_gather_ties(u32, u32, s32, void *);
extern u32 light_pieces_gather_shrubs(u32, u32, s32, void *);
extern u32 light_pieces_gather_tfrags(u32, u32, s32, void *);
/* Lists the world pieces that point light light_index reaches, for three kinds of piece, into
   the light's 0x400-byte buffer, recording each list's start and length in halfwords. */
void light_pieces_gather(void *light_arg) {
    s32 light_index = (s32)light_arg;
    PointLightPieceLists *lists = (PointLightPieceLists *)&point_light_piece_lists[light_index];
    u8 *light = (u8 *)&front_point_lights[light_index];
    u8 *sphere = light + 0x10;
    u32 cur = lists->w;
    u32 end = cur + 0x400;
    s32 offset;
    vu0_v4 v = ((LightsUpdateLight *)light)->unk_10;
    if (cur < end) {
        lists->unk_00 = 0;
        cur = light_pieces_gather_ties(cur, end, light_index, sphere);
        offset = (s32)(cur - lists->w) >> 1;
        lists->offset = offset;
        if (cur < end) {
            lists->offset2 = offset;
            cur = light_pieces_gather_shrubs(cur, end, light_index, sphere);
            offset = (s32)(cur - lists->w) >> 1;
            lists->unk_06 = offset - lists->offset2;
            if (cur < end) {
                lists->offset3 = offset;
                lists->unk_0A = ((s32)(light_pieces_gather_tfrags(cur, end, light_index, sphere) - lists->w) >> 1) - lists->offset3;
            }
        }
    }
}
/* localdecomp:end func_003D0CB8 */

/* localdecomp:start func_003D0DD0 */
extern void light_pieces_release();
/* Releases a point light's old piece lists and gathers them again. */
void point_light_pieces_refresh(void *light_index) {
    light_pieces_release(light_index);
    light_pieces_gather(light_index);
}
/* localdecomp:end func_003D0DD0 */

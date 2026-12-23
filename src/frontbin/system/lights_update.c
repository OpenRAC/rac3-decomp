#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/lights_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void lights_update(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003D0B10);

typedef int u128_3CB5B0 __attribute__((mode(TI)));
typedef struct { u8 p0[0x350]; f32 f350, f354, f358; s32 x35C; } FrontLightBlock;
typedef struct { u8 p0[0x10]; u128_3CB5B0 q10; } FrontPointLight;
typedef struct { u8 p0[0x10]; s32 state; u8 p1[0xC]; u128_3CB5B0 q20; } PointLightState;
extern s32 D_001D9310[2];
extern f32 front_camera_yaw[];
extern u8 front_light_block[];
extern FrontPointLight front_point_lights[];
extern PointLightState point_light_piece_lists[];
extern void angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance(void *, void *);
/* localdecomp:start func_003D0B20 */
__asm__(".extern D_001D9310, 8");
extern void light_pieces_gather(void *);
extern void point_light_pieces_refresh(void *);
/* Updates the lights each frame: turns a directional light with the camera, then for each of the
   8 point lights that moved or changed radius by more than 1, gathers again the world pieces it
   reaches. */
void lights_update(void) {
    FrontLightBlock *lights;
    f32 angle;
    s32 i;
    *(u128_3CB5B0 *)(front_light_block + 0x340) = *(u128_3CB5B0 *)D_001D9310;
    angle = ((f32 (*)(f32, f32))angle_add)(front_camera_yaw[0], -0.8f);
    lights = (FrontLightBlock *)front_light_block;
    lights->f350 = fast_cos(angle) * 0.866f;
    lights->f354 = fast_sin(angle) * 0.866f;
    lights->f358 = -0.5f;
    lights->x35C = 0;
    for (i = 0; i < 8; i++) {
        FrontPointLight *light = &front_point_lights[i];
        PointLightState *cache = &point_light_piece_lists[i];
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
/* localdecomp:end func_003D0B20 */

/* localdecomp:start func_003D0CB8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3CB748;
typedef struct { s16 h0, h2, h4, h6, h8, hA; u32 w; u8 pad[0x20]; } PointLightPieceLists;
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
    V_3CB748 v = *(V_3CB748 *)(light + 0x10);
    if (cur < end) {
        lists->h0 = 0;
        cur = light_pieces_gather_ties(cur, end, light_index, sphere);
        offset = (s32)(cur - lists->w) >> 1;
        lists->h2 = offset;
        if (cur < end) {
            lists->h4 = offset;
            cur = light_pieces_gather_shrubs(cur, end, light_index, sphere);
            offset = (s32)(cur - lists->w) >> 1;
            lists->h6 = offset - (u16)lists->h4;
            if (cur < end) {
                lists->h8 = offset;
                lists->hA = ((s32)(light_pieces_gather_tfrags(cur, end, light_index, sphere) - lists->w) >> 1) - (u16)lists->h8;
            }
        }
    }
}
/* localdecomp:end func_003D0CB8 */

/* localdecomp:start func_003D0DD0 */
extern void light_pieces_release();
extern void light_pieces_gather(void *);
/* Releases a point light's old piece lists and gathers them again. */
void point_light_pieces_refresh(void *light_index) {
    light_pieces_release(light_index);
    light_pieces_gather(light_index);
}
/* localdecomp:end func_003D0DD0 */

#include "common.h"
#include "names/levels/data_48.h"
#include "names/levels/level_48.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L48_003E05D0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3E05D0;
typedef struct { f32 x, y; } SewerWaterScrollInit;
typedef struct { u8 p0[0x14]; s32 f14; f32 f18; u8 p1C[0x30]; s32 f4C; u8 p50[0x10]; V4_3E05D0 v60; } SewerWaterInitVars;
typedef struct { u8 p0[0x30]; u8 b30; } SewerWaterInitMoby;
extern s32 mp_map_id;
extern s32 *mp_local_player_count_ref_sewers;
extern SewerWaterScrollInit water_plane_scroll_offsets[1];
extern V4_3E05D0 camera_position;
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void layered_water_build_mesh(void *, void *);

/* water_plane_init_sewers: first-frame set-up of the sewers' water plane: state 1, draw distance 0xFF, doubles the layer count (pVar +0x14, capped at 4; 1 in level 0x30 with 3 or more players), limits the tile size to 32, gives each layer a random scroll offset,
 * clears +0x4C and remembers the camera position (+0x60).
 * @param moby the plane
 * @param vars its var block */
void water_plane_init_sewers(SewerWaterInitMoby *moby, SewerWaterInitVars *vars) {
    s32 i;
    moby_set_state(moby, 1, -1);
    moby->b30 = 0xFF;
    vars->f14 = vars->f14 << 1;
    if (mp_map_id == 0x30) {
        if (mp_local_player_count_ref_sewers[0] >= 3) vars->f14 = 1;
    }
    if (vars->f14 > 4) vars->f14 = 4;
    else if (vars->f14 < 0) vars->f14 = 0;
    if (32.0f < vars->f18) vars->f18 = 32.0f;
    for (i = 0; i < vars->f14; i++) {
        water_plane_scroll_offsets[i].x = rand_range_mp(0.0f, 1.0f);
        water_plane_scroll_offsets[i].y = rand_range_mp(0.0f, 1.0f);
    }
    vars->f4C = 0;
    layered_water_build_mesh(moby, vars);
    vars->v60 = camera_position;
}
/* localdecomp:end func_L48_003E05D0 */

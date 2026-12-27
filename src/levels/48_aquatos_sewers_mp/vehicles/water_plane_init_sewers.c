#include "common.h"
#include "names/levels/data_48.h"
#include "names/levels/level_48.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"

/* localdecomp:start func_L48_003E05D0 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x30];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ vu0_v4 unk_60;
} SewerWaterInitVars;
extern s32 mp_map_id;
extern s32 *mp_local_player_count_ref_sewers;
extern struct WaterPlaneScrollOffsets water_plane_scroll_offsets[1];
extern vu0_v4 camera_position;
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void layered_water_build_mesh(void *, void *);

/*
 * First-frame set-up of the sewers' water plane: state 1, draw distance 0xFF, doubles the layer
 * count (pVar +0x14, capped at 4; 1 in level 0x30 with 3 or more players), limits the tile size to
 * 32, gives each layer a random scroll offset, clears +0x4C and remembers the camera position.
 * @param moby the plane
 * @param vars its var block.
 */
void water_plane_init_sewers(struct Moby *moby, SewerWaterInitVars *vars) {
    s32 i;
    moby_set_state(moby, 1, -1);
    moby->update_dist = 0xFF;
    vars->unk_14 = vars->unk_14 << 1;
    if (mp_map_id == 0x30) {
        if (mp_local_player_count_ref_sewers[0] >= 3) vars->unk_14 = 1;
    }
    if (vars->unk_14 > 4) vars->unk_14 = 4;
    else if (vars->unk_14 < 0) vars->unk_14 = 0;
    if (32.0f < vars->unk_18) vars->unk_18 = 32.0f;
    for (i = 0; i < vars->unk_14; i++) {
        water_plane_scroll_offsets[i].x = rand_range_mp(0.0f, 1.0f);
        water_plane_scroll_offsets[i].y = rand_range_mp(0.0f, 1.0f);
    }
    vars->unk_4C = 0;
    layered_water_build_mesh(moby, vars);
    vars->unk_60 = camera_position;
}
/* localdecomp:end func_L48_003E05D0 */

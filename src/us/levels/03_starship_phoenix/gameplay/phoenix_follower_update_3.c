#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"

extern u8 hero_position_us[];
extern void phoenix_follower_events_update_us();
extern void moby_anim_blend_us();
extern void moby_set_state();
extern void phoenix_follower_path_start_us(u8 *, u8 *);

/* localdecomp:start func_L03_0039BA28 */
extern u8 story_flags_us[];
extern u16 D_00143954[];
extern u16 D_001A864C[];
extern s32 help_state_phoenix_us[];
extern s32 D_L03_001DFA1C_0039BA28;
extern s32 D_00142C10[];
extern u8 game_camera_position_us[];
extern s32 func_0037E0F0_0039BA28();
extern void moby_set_triggered();
extern void objectives_refresh_all_us();
extern void phoenix_follower_path_start_us();
extern f32 vec_distance_squared();
extern void moby_ground_probe();
extern s32 damage_queue_get();


/* Updates a Starship Phoenix moby: once the hero is inside its cuboid it sets a global flag and
 * calls `objectives_refresh_all_us`; reacts to nearby hero and animation ends with moby_anim_blend and
 * moby_set_state (states 5 or 11). */
void phoenix_follower_events_update_us(PhoenixFollowerEventMoby *a) {
    PhoenixFollowerEventPvars *p = *(PhoenixFollowerEventPvars **)a->unk_68;
    if (story_flags_us[8] == 0) {
        if (D_00143954[0] == 0 || (D_001A864C[0] != 0 && help_state_phoenix_us[0] == 0 && help_state_phoenix_us[9] == -1)) {
            if (func_0037E0F0_0039BA28(hero_position_us, p->cuboid_index, 0) != 0) {
                moby_set_triggered(D_L03_001DFA1C_0039BA28 + (p->moby_index << 8), 1);
                story_flags_us[8] = 1;
                objectives_refresh_all_us();
            }
        }
    }
    if (a->state < 6 && (D_00142C10[0] & 0x10000)) {
        phoenix_follower_path_start_us(a, p);
    }
    if (((a->unk_34) ^ 1) & 1) {
        if (a->in_view != 0) {
            if (vec_distance_squared(game_camera_position_us, a->unk_10) < 576.0f) {
                moby_ground_probe(a);
                a->shadow_range = 0x16;
            }
        }
    }
    if ((u8)(a->state - 1) < 4) {
        if (damage_queue_get(a, -1, 0) != 0) {
            if (a->cur_seq != 10) moby_anim_blend_us(a, 10, 4, 3);
            moby_set_state(a, 5, -1);
        }
    } else {
        if (a->state == 6) {
            if (damage_queue_get(a, -1, 0) != 0) {
                if (a->cur_seq != 10) moby_anim_blend_us(a, 10, 4, 3);
                moby_set_state(a, 11, -1);
            }
        }
    }
    a->hit = 0xFF;
}
/* localdecomp:end func_L03_0039BA28 */

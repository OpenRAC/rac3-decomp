#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039D188 (src/levels/03_starship_phoenix/L03_0039C888.c) */
extern u8 hero_position_us[];
extern void phoenix_follower_events_update_us();
extern void func_003BE4F0();
extern void moby_set_state();
extern void phoenix_follower_path_start_us(u8 *, u8 *);

/* localdecomp:start func_L03_0039BA28 */
extern u8 story_flags_us[];
extern u16 D_00143954[];
extern u16 D_001A864C[];
extern s32 help_state_phoenix_us[];
extern u8 hero_position_us[];
extern s32 D_L03_001DFA1C_0039BA28;
extern s32 D_00142C10[];
extern u8 game_camera_position_us[];
extern s32 func_0037E0F0_0039BA28();
extern void moby_set_triggered();
extern void func_00399F90();
extern void phoenix_follower_path_start_us();
extern f32 vec_distance_squared();
extern void moby_ground_probe();
extern s32 damage_queue_get();
extern void func_003BE4F0();
extern void moby_set_state();

typedef struct {
    u8 p0[0x20]; u8 x20; u8 p21[0xF]; u8 x30; u8 x31; u8 p32[2]; u8 x34; u8 p35[0xE]; u8 x43;
    u8 p44[0x23]; u8 x67; u8 p68[4]; u8 x6C; u8 p6D[2]; u8 x6F; u8 p70[0x38]; u8 xA8;
} PhoenixFollowerEventMoby;
typedef struct { u8 p[0x310]; s32 x310; u8 p314[4]; s32 x318; } PhoenixFollowerEventPvars;

/* Updates a Starship Phoenix moby: once the hero is inside its cuboid it sets a global flag and
 * calls func_00399F90; reacts to nearby hero and animation ends with moby_anim_blend and
 * moby_set_state (states 5 or 11). */
void phoenix_follower_events_update_us(PhoenixFollowerEventMoby *a) {
    PhoenixFollowerEventPvars *p = *(PhoenixFollowerEventPvars **)((u8 *)a + 0x68);
    if (story_flags_us[8] == 0) {
        if (D_00143954[0] == 0 || (D_001A864C[0] != 0 && help_state_phoenix_us[0] == 0 && help_state_phoenix_us[9] == -1)) {
            if (func_0037E0F0_0039BA28(hero_position_us, p->x310, 0) != 0) {
                moby_set_triggered(D_L03_001DFA1C_0039BA28 + (p->x318 << 8), 1);
                story_flags_us[8] = 1;
                func_00399F90();
            }
        }
    }
    if (a->x20 < 6 && (D_00142C10[0] & 0x10000)) {
        phoenix_follower_path_start_us(a, p);
    }
    if (((a->x34) ^ 1) & 1) {
        if (a->x31 != 0) {
            if (vec_distance_squared(game_camera_position_us, (u8 *)a + 0x10) < 576.0f) {
                moby_ground_probe(a);
                a->x6F = 0x16;
            }
        }
    }
    if ((u8)(a->x20 - 1) < 4) {
        if (damage_queue_get(a, -1, 0) != 0) {
            if (a->x43 != 10) func_003BE4F0(a, 10, 4, 3);
            moby_set_state(a, 5, -1);
        }
    } else {
        if (a->x20 == 6) {
            if (damage_queue_get(a, -1, 0) != 0) {
                if (a->x43 != 10) func_003BE4F0(a, 10, 4, 3);
                moby_set_state(a, 11, -1);
            }
        }
    }
    a->xA8 = 0xFF;
}
/* localdecomp:end func_L03_0039BA28 */

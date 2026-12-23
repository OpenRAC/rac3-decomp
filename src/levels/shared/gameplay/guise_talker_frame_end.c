#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/guise_talker_frame_end.h"

/* localdecomp:start func_L22_003B6B90 */
extern void timer_tick(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, f32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 level_current;
extern s32 level_current_003B6B90[];
extern u8 game_camera[];

/* End-of-frame bookkeeping for the talking creature: counts down two pvars timers, advances the
   frames-in-state counter (stopping at 0xFFFF), scales a joint layer outside level 0x1B, and
   probes the ground when the moby's byte at +0x31 is set and it is within 24 units of the point
   at `game_camera` (probably the camera). */
void guise_talker_frame_end(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 level;
    timer_tick(vars + 0x450);
    timer_tick(vars + 0x454);
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
        level = level_current_003B6B90[0];
    } else {
        level = level_current;
    }
    if (level != 0x1B) {
        joint_layer_target_scale_by_flag(moby, vars + 0x3B0, 1.75f, 2, 1);
    }
    if (moby[0x31]) {
        if (vec_distance_squared(game_camera, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L22_003B6B90 */

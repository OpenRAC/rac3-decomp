#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L14_0035F7B8 */
typedef struct {
    char pad0[0x10];
    char pos[0x31 - 0x10];
    u8 unk31;
    char pad32[0x68 - 0x32];
    char *vars;
    char pad6C[0x6F - 0x6C];
    u8 state;
    char pad70[0x96 - 0x70];
    u16 timer;
} Moby;

extern char camera_transform_koros[];
extern void timer_tick(void *);
extern void joint_layer_target_scale_by_flag(Moby *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(Moby *);

/* Housekeeping each frame: ticks two timers and the moby's age counter, drives the joint layer,
   and if the byte at 0x31 is set and the moby is within 32 units of the point at `camera_transform_koros`,
   probes the ground and sets the byte at 0x6F to 30. */
void battledrone_tick(Moby *moby) {
    char *pvars = moby->vars;

    timer_tick(pvars + 724);
    timer_tick(pvars + 728);
    if (moby->timer < 0xFFFF) {
        moby->timer++;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 576, 1, 1, 2.5f);
    if (moby->unk31 != 0 && vec_distance_squared(camera_transform_koros, moby->pos) < 1024.0f) {
        moby_ground_probe(moby);
        moby->state = 30;
    }
}
/* localdecomp:end func_L14_0035F7B8 */

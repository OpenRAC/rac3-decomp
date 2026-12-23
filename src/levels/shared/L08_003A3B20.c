#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l08_001e1d40.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x30];
    u8 v30[0x0E];
    u8 b3E;
    u8 p3F[0x5E - 0x3F];
    u8 b5E;
    u8 b5F;
    u8 p60[0x160 - 0x60];
    u8 v160[0x304 - 0x160];
    s32 i304;
    f32 f308;
} S_Vars3A1638;
typedef struct {
    u8 p0[0x20]; u8 state;
    u8 p21[0x68 - 0x21]; S_Vars3A1638 *vars;
} S_Moby3A1638;
typedef struct {
    u8 pad0[16];
    u8 pos[33];
    u8 b49;
    u8 pad32[61];
    u8 b111;
    u8 pad70[38];
    u16 h150;
} Moby_3A1DD8;

/* localdecomp:start func_L08_003A3B20 */

extern u8 camera_position[];

extern void timer_tick(void *p);
extern void timer_tick_short(void *p);
extern void joint_layer_target_scale_by_flag(void *moby, void *p, s32 a, s32 b, f32 f);
extern f32 vec_distance_squared(void *a, void *b);
extern void moby_ground_probe(void *moby);

/* Ticks two timers and a frame counter, drives a joint scale layer and, while the moby is drawn
   and within 32 units of the point at `camera_position` (probably the camera), probes the ground
   under it. */
void func_L08_003A3B20(Moby_3A1DD8 *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 104);
    timer_tick(pvars + 780);
    timer_tick_short(pvars + 796);
    if (moby->h150 < 0xFFFF) {
        moby->h150++;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 576, 3, 1, 2.5f);
    if (moby->b49 != 0) {
        if (vec_distance_squared(camera_position, moby->pos) < 1024.0f) {
            moby_ground_probe(moby);
            moby->b111 = 30;
        }
    }
}
/* localdecomp:end func_L08_003A3B20 */

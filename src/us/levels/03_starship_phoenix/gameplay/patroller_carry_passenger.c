#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `patroller_carry_passenger` in
 * src/levels/03_starship_phoenix/gameplay/patroller_init.c. Constants changed from PAL to NTSC-U:
 * 0.00251327 -> 0.00174533; 0.125664 -> 0.10472.
 */
/* localdecomp:start func_L03_00395978 */
extern struct Moby *moby_array_us;
extern struct Moby *D_001DFA1C_sda;
__asm__(".extern D_001DFA1C_sda, 4");
extern u8 game_camera_position_us[];
extern void moby_point_position_us(void *, s32, void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* Per-frame update that turns a moby's part toward its target with angle_approach. When the hero is
 * within 24 units of the moby (or of its linked entry) it calls `moby_ground_probe` and sets byte
 * 0x6F to 0x16. */
void patroller_carry_passenger_us(void *arg) {
    PatrollerCarryPassengerView *a = arg;
    PatrollerInitView *p = a->pvars;
    moby_point_position_us(a, 0, (u8 *)&moby_array_us[p->idx].bsphere + 0x10);
    angle_approach((u8 *)&moby_array_us[p->idx].bsphere + 0xF8, p->unk_144, 0, a->slew, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    if (a->on) {
        if (vec_distance_squared(game_camera_position_us, a->pos) < 576.0f) {
            moby_ground_probe(a);
            a->pad3[3] = 0x16;
        }
    }
    {
        struct Moby *e;
        if (moby_array_us[p->idx].in_view) {
            e = moby_array_us + p->idx;
            if (vec_distance_squared(game_camera_position_us, (u8 *)&e->bsphere + 0x10) < 576.0f) {
                moby_ground_probe((u8 *)&D_001DFA1C_sda[p->idx].bsphere);
                moby_array_us[p->idx].shadow_range = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L03_00395978 */

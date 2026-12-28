#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `explosion_dome_update` in
 * src/levels/shared/gameplay/pickups/bolt_coin_spin_init.c. Constants changed from PAL to NTSC-U:
 * 0.0628319 -> 0.0523599.
 */
/* localdecomp:start func_L01_002F9760 */


extern f32 func_0038DAB8_002F9760(f32, f32);
extern s32 func_0038CB00_002F9760(void *p);
extern void func_003C2880_002F9760(void *);

/*
 * The explosions' dome (class 0x70) grows to its scale over its life, turns on all three axes and
 * fades over the last half of its life.
 */
void explosion_dome_update_us(struct Moby *moby)
{
    DomeVars *vars = moby->pvar;
    f32 turn = DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME; /* 2 pi / 100 rad (3.6 degrees) a frame: NTSC-U turns 3 degrees at 60 Hz */
    s32 half;

    moby->scale = (f32)(vars->life - vars->timer) * vars->scale / (f32)vars->life;
    moby->rotation.x = func_0038DAB8_002F9760(moby->rotation.x, turn);
    moby->rotation.y = func_0038DAB8_002F9760(moby->rotation.y, turn);
    moby->rotation.z = func_0038DAB8_002F9760(moby->rotation.z, turn);
    if (func_0038CB00_002F9760(&vars->timer)) {
        func_003C2880_002F9760(moby);
        return;
    }
    half = vars->life / 2;
    if (vars->timer < half) {
        moby->opacity = vars->timer * vars->opacity / half;
    }
}
/* localdecomp:end func_L01_002F9760 */

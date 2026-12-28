#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `laser_bot_spin` in
 * src/levels/07_annihilation_nation/weapons/laser_bot_update.c. Constants changed from PAL to
 * NTSC-U: 0.0628319 -> 0.0523599.
 */
/* localdecomp:start func_L07_003C7738 */
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);

/*
 * Advances a stored angle by a fixed step, then writes its difference from the moby's angle into
 * two fields.
 */
void laser_bot_spin_us(struct Moby *a0) {
    struct LaserBot2Vars *p = a0->pvar;
    f32 t = angle_add_us(p->unk_4C8, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);

    p->unk_4C8 = t;
    t = angle_sub_us(t, a0->rotation.z);
    p->unk_288 = t;
    p->unk_2A8 = t;
}
/* localdecomp:end func_L07_003C7738 */

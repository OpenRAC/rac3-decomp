#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vidcomic_gunship_strafe_init` in
 * src/levels/34_vidcomic_3/gameplay/vidcomic/vidcomic_bolt_spawn.c. Constants changed from PAL to
 * NTSC-U: 0.1 -> 0.0833333.
 */
/* localdecomp:start func_L34_003512F8 */
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);

/*
 * Initialises a moby's data block: sets a flag to 1, a random rate between 0.8 and 1.2 times 1/12,
 * a value from `rand_angle`, and copies the moby's height.
 */
void vidcomic_gunship_strafe_init_us(struct Moby *a0) {
    struct VidcomicGunshipStrafeVars *p = a0->pvar;
    f32 r;

    p->unk_144 = 1;
    r = rand_range_us(0.8f, 1.2f) * 0.0833333358f;
    p->speed = r;
    p->angle = rand_angle_us();
    p->position_z = a0->position.z;
}
/* localdecomp:end func_L34_003512F8 */

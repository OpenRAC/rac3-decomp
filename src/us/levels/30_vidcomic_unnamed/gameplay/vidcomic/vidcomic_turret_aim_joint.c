#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vidcomic_turret_aim_joint` in
 * src/levels/30_vidcomic_unnamed/gameplay/vidcomic/vidcomic_turret_boss_pick_idle_aim.c. Constants
 * changed from PAL to NTSC-U: 0.0432 -> 0.03; 0.432 -> 0.3.
 */
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L30_0034AAA0 */
extern f32 fast_cos_us(f32);
extern void joint_layer_drive(f32, f32, void *, void *, s32);
__asm__(".extern D_L30_001DD4A0, 4");
extern f32 vidcomic_turret_min_aim_sine_us;
__asm__(".extern D_L30_001DD49C, 4");
extern f32 D_L30_001DD49C;

/*
 * Computes a turn angle from the vars and the moby's heading, sets the two turn values, and calls
 * `joint_layer_drive` to apply the turn. Returns 0 if already near the target angle, else 1.
 */
s32 vidcomic_turret_aim_joint_us(struct Moby *a0) {
    struct VidcomicTurretVars *p = a0->pvar;
    f32 f20;
    s32 ret = 1;
    f32 r2;

    f20 = p->aim_angle + a0->rotation.y;
    if (fast_sin_us(f20) < vidcomic_turret_min_aim_sine_us) {
        r2 = fast_cos_us(f20);
        f20 = (r2 < 0.0f) ? 3.1415927f : 0.0f;
        ret = 0;
    }
    if (fast_cos_us(f20) < 0.0f) {
        p->unk_1F8 = -D_L30_001DD49C;
        p->unk_1F0 = f20 - 3.1415927f;
    } else {
        p->unk_1F8 = D_L30_001DD49C;
        p->unk_1F0 = -f20;
    }
    joint_layer_drive(0.0299999993f, 0.300000012f, a0, p->unk_190, 1);
    return ret;
}
/* localdecomp:end func_L30_0034AAA0 */

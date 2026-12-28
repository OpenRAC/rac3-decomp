#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 D_L23_001D6694_003B5D78;
extern s32 frame_counter_holostar;
extern void moby_sounds_stop(void *, s32);
extern f32 angle_wrap_us(f32);
extern f32 fast_sin_us(f32);
extern void moby_record_motion_us(void *, void *, void *, void *);

/* localdecomp:start func_L23_003B5D78 */
#include "vu0.h"
__asm__(".extern D_L23_001D6694_003B5D78, 16");
__asm__(".extern D_L23_001DECC0, 16");

/* Steps a bobbing moby: copies its visibility flags and position from its owner (or hides it and
 * stops its sounds in mode 2), and each frame moves it up and down on a sine wave from its start
 * height, then updates its rotation from the movement. */
void bobbing_platform_twin_update_holostar_us(struct Moby *a0)
{
    struct BobbingPlatformTwinUpdateHolostarVars *v = a0->pvar;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d;

    if (D_L23_001D6694_003B5D78 == 2) {
        a0->collision = 0;
        a0->mode_flags = (a0->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(a0, 1);
    } else {
        struct MobyClass *o = a0->pclass;
        a0->mode_flags &= ~0x41;
        a0->mode_flags |= o->mode_flags & 0x1000;
        a0->collision = o->collision;
    }
    if (a0->state == 0) {
        if (v->unk_74 < 10)
            v->unk_74 = v->unk_74 * 60.0f;
        if (v->unk_78 < 10)
            v->unk_78 = v->unk_78 * 60.0f;
        *(vu0_v4 *)&v->new_pos = *(vu0_v4 *)&a0->position;
        v->unk_6C |= 1;
        a0->state = 1;
    }
    a = *(vu0_v4 *)&a0->position;
    b = *(vu0_v4 *)&v->new_pos;
    b.z += fast_sin_us(angle_wrap_us((f32)((frame_counter_holostar + v->unk_78) % v->unk_74) / (f32)v->unk_74 * DEG_TO_RAD(360.0f))) * v->unk_70;
    *(vu0_v4 *)&a0->position = b;
    vec_sub_ab(&d, &b, &a);
    moby_record_motion_us(&v->unk_00[48], &d, &a0->rotation, &a0->rotation);
}
/* localdecomp:end func_L23_003B5D78 */

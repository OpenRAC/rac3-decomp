#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* NTSC-U counterpart of `megabot_spawn_mortar_shell` (src/levels/shared/L06_00356C80.c): +0x1C takes the count as it is (no 50 Hz rescale), so the 1.0f store is the last one (it must be the last use of v for sched1), the $gp data 0x40 later */
/* localdecomp:start func_L06_00357C38 */
extern u8 *func_003BCFB0(s32 a, s32 b);
extern f32 func_00388A28(f32 a, f32 b);
extern f32 func_003887A0(f32 *v);
extern void func_00388BD0(u8 *a, u8 *b);
extern s32 megabot_shot_lifetime_us;
__asm__(".extern D_L06_001DD398, 4");
extern f32 megabot_shot_start_scale_us;
__asm__(".extern D_L06_001DD39C, 4");
extern s32 megabot_shot_shrink_delay_us;
__asm__(".extern D_L06_001DD3AC, 4");

struct Moby *megabot_spawn_shot(struct Moby *a0, f32 *a1, f32 *a2, s32 a3, f32 f12, f32 f13) {
    struct Moby *m = (struct Moby *)func_003BCFB0(0x1738, 0x80);
    u8 *v;
    s32 n, k;
    f32 g;

    if (m != 0) {
        m->pad_30[0] = 0xFF;
        m->state = 0;
        m->draw_dist = 0xFF;
        m->pad_30[1] = 1;
        v = m->pvar;
        *(long *)((u8 *)m + 0x38) = *(long *)((u8 *)a0 + 0x38);
        *(vu0_q *)&m->position = *(vu0_q *)a1;
        *(vu0_q *)v = *(vu0_q *)a2;
        n = megabot_shot_lifetime_us;
        k = megabot_shot_shrink_delay_us;
        g = megabot_shot_start_scale_us;
        *(s32 *)(v + 0x1C) = n;
        *(s32 *)(v + 0x28) = k;
        *(struct Moby **)(v + 0x18) = a0;
        *(s32 *)(v + 0x20) = a3;
        *(f32 *)(v + 0x14) = f13;
        *(f32 *)(v + 0x24) = g;
        *(f32 *)(v + 0x2C) = 1.0f;
        m->rotation.x = f12;
        m->rotation.z = func_00388A28(a2[0], a2[1]);
        m->rotation.y = -func_00388A28(func_003887A0(a2), a2[2]);
        func_00388BD0((u8 *)m->matrix, (u8 *)&m->rotation);
    }
    return m;
}
/* localdecomp:end func_L06_00357C38 */

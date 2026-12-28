#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_003AC840 */
extern f32 D_L01_001DE4E8;
__asm__(".extern D_L01_001DE4E8, 4");
extern f32 D_L01_001DE4EC;
__asm__(".extern D_L01_001DE4EC, 4");
extern s32 D_L01_001DE4E4;
__asm__(".extern D_L01_001DE4E4, 4");
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_us(void *);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void bomb_explosion_effects_us(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);

/*
 * Moves the bomb by its velocity under gravity and spins it. When its timer runs out or its path
 * hits something, it explodes and enters state 2.
 */
void bomb_fly_us(struct Moby *p) {
    vu0_q old;
    struct Bomb3Vars *s = p->pvar;
    f32 step;
    f32 step2;
    f32 r;

    old = *(vu0_q *)&p->position;
    vec_add_ba(&p->position, s, &p->position);
    step = D_L01_001DE4E8 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    s->unk_08 = s->unk_08 - 0.0027222223f;
    r = angle_add_us(p->rotation.y, step);
    step2 = D_L01_001DE4EC * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    p->rotation.y = r;
    p->rotation.z = angle_add_us(p->rotation.z, step2);
    if (timer_tick_us(&s->timer_14) != 0 || coll_line_us(&old, &p->position, 0, 0, 0) != 0) {
        bomb_explosion_effects_us(p);
        s->timer_14 = D_L01_001DE4E4;
        moby_set_state(p, 2, -1);
    }
}
/* localdecomp:end func_L01_003AC840 */

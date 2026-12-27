#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_36.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_U_L36_0031D218 */
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, struct Moby *, s32);
extern s32 timer_tick_us(u8 *);
extern void vidcomic_bomb_explode(struct Moby *);
extern u8 coll_result_vidcomic_l36[];
/* Moves the bomb by its velocity and applies gravity. It explodes when its path hits a moby or
   solid surface, or when its timer runs out. */
void vidcomic_bomb_fly_us(struct Moby *a0) {
    struct VidcomicBombFlyVars *s = a0->pvar;
    vu0_v4 old;
    vu0_v4 w;
    u8 *pos;
    struct CollResult *g;
    if (s != 0) {
        pos = &a0->position;
        {
            vu0_q qp, qd, qs;
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)pos));
            old = *(vu0_v4 *)pos;
            __asm__("vmr32.xyzw %0, $vf0" : "=j"(qd));
            __asm__("lqc2 %0, %1" : "=j"(qs) : "m"(s->unk_00));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qs) : "j"(qs), "j"(qp));
            __asm__("sqc2 %1, %0" : "=m"(w) : "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)pos) : "j"(qs));
        }
        vec_scale_us(&w, &w, 0.003055555745959282f);
        vec_sub_ab(s, s, &w);
        if (coll_line_us(&old, pos, 0x10, a0, 0) != 0) {
            g = coll_result_vidcomic_l36;
            if (g->moby != 0 || g->surface > 0) {
                *(vu0_q *)pos = *(vu0_q *)&g->pos;
                a0->position.z = a0->position.z + 1.0f;
                vidcomic_bomb_explode(a0);
            }
        } else if (timer_tick_us(s->unk_18) != 0) {
            vidcomic_bomb_explode(a0);
        }
    }
}
/* localdecomp:end func_U_L36_0031D218 */

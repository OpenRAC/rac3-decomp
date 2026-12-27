#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* NTSC-U timing counterpart of `fire_hazard_glow`. */
/* localdecomp:start func_L07_003A57F0 */
extern s32 timer_tick_us(void *);
extern f32 quad_ease_out(f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} FireHazardGlowData;


/* With the flag set, starts the hazard's 80-frame afterglow timer; otherwise counts it down and
   sizes the nine glow sprites by what is left. */
void fire_hazard_glow_us(struct Moby *moby, s32 arg1) {
    struct FireHazardVars *p = moby->pvar;
    u8 **q;
    s32 i;
    f32 t;
    FireHazardGlowData *o;

    if (arg1 != 0) {
        p->timer_158 = 0x50;
        return;
    }
    timer_tick_us(&p->timer_158);
    t = (f32) p->timer_158 / 40.0f;
    if (1.0f < t) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    quad_ease_out(t);
    q = (u8 **)&p->grid[144];
    for (i = 8; i >= 0; i--) {
        o = *q;
        if (o != 0) {
            o->unk_0C = t * 210000.0f * 0.75f;
        }
        q++;
    }
}
/* localdecomp:end func_L07_003A57F0 */

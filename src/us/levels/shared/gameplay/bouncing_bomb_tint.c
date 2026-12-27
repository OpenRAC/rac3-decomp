#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#define CHK(m) ((m) != 0 && ((struct Moby *)(m))->pclass != 0 && ((struct Moby *)(m))->pclass->kind == 18)
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void bouncing_bomb_tint_us(struct Moby *a0);

/* localdecomp:start func_L01_0031F768 */
typedef union {
    vu0_q q;
    f32 f[4];
} V_0031FC60;
/*
 * Ticks the timer at pvars+0x10 and tints the moby: gray while the timer is at 30, turning red as
 * it runs down to 0.
 */
void bouncing_bomb_tint_us(struct Moby *m) {
    extern s32 timer_tick_us(s32);
    V_0031FC60 color;
    struct BouncingBombTintVars *p = m->pvar;
    f32 t;
    f32 r, g, b;
    u32 c, d;
    if (p != 0) {
        color.q = 0;
        color.f[0] = 128.0f;
        color.f[1] = 128.0f;
        color.f[2] = 128.0f;
        color.f[3] = 255.0f;
        timer_tick_us((s32)(&p->unk_10));
        t = (f32)p->unk_10 / 30.0f;
        r = (color.f[0] - 255.0f) * t + 255.0f;
        g = (color.f[1] - 64.0f) * t + 64.0f;
        b = (color.f[2] - 64.0f) * t + 64.0f;
        c = ((s32)g << 8) | 0xFF000000;
        d = ((s32)b << 16) | c;
        m->glow_color = d | (s32)r;
    }
}
/* localdecomp:end func_L01_0031F768 */

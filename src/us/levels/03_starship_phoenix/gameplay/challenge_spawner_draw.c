#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `challenge_spawner_draw` in
 * src/levels/03_starship_phoenix/gameplay/challenge_spawner_dust.c. Constants changed from PAL to
 * NTSC-U: 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L03_00398B18 */
#include "vu0.h"
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern void fx_billboard_us(void *, s32, s32, s32, f32, f32, f32);
extern void draw_lightning_bolt(void *, void *);
extern void challenge_spawner_draw_floor_bolts(void *);

/* Draws the effect for four orbiting sparks around a moby: three fx_billboard glows above it, then
 * each spark rises and falls with random height, spin and angle, linked to the moby by
 * `draw_lightning_bolt`. */
void challenge_spawner_draw_us(void *arg) {
    ChallengeSpawnerDrawView *a = arg;
    ChallengeSpawnerArcVars *s = a->pvars;
    vu0_v4 pos;
    int i;
    pos = a->pos;
    pos.z += 1.7f;
    fx_billboard_us(&pos, 0x29, 0x20404040, 1, 0.8f, 0.0f, 0.0f);
    fx_billboard_us(&pos, 0x31, 0x80802020, 1, 1.0f, 0.0f, rand_angle_us());
    fx_billboard_us(&pos, 0x2C, 0xA0A0A0A0, 1, 0.2f, 0.0f, rand_angle_us());
    for (i = 0; i < 4; i++) {
        ChallengeSpawnerArc *e = &s->e[i];
        vu0_v4 w;
        vu0_v4 v;
        if (((s->unk_80 >> i) ^ 1) & 1) {
            if (((s->unk_7F >> i) & 1) || rand_below_us(0x5A) == 0) {
                e->h = rand_range_us(-0.95f, 1.15f);
                e->dh = rand_range_us(-4.0f, 4.0f) * NTSC_FRAME_TIME;
                e->ang = rand_angle_us();
                e->spin = rand_range_us(-90.0f, 90.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
                s->unk_7F &= ~(1 << i);
            }
            e->h = e->h + e->dh;
            if (e->h > 1.15f) {
                e->h = 1.15f;
                e->dh = -e->dh;
            } else if (e->h < -0.95f) {
                e->h = -0.95f;
                e->dh = -e->dh;
            }
            e->ang = angle_add_us(e->ang, e->spin);
            *(vu0_q *)&v = 0;
            v.x = fast_sin_us(e->ang) * 2.2f;
            v.y = fast_cos_us(e->ang) * 2.2f;
            v.z = e->h;
            w = v;
            vec_add_ab(&w, &w, &pos);
            draw_lightning_bolt(&pos, &w);
        }
    }
    if (s->unk_80 != 0) challenge_spawner_draw_floor_bolts(a);
}
/* localdecomp:end func_L03_00398B18 */

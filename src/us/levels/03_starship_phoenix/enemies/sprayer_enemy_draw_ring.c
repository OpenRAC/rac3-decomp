#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "vu0.h"
#include "structs/starship_phoenix_records.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `sprayer_enemy_draw_ring` in
 * src/levels/03_starship_phoenix/enemies/sprayer_enemy_update.c. Constants changed from PAL to
 * NTSC-U: 0.096 -> 0.08.
 */
void sprayer_enemy_draw_ring_us(struct SprayerEnemyDrawRingArg0 *);

/* localdecomp:start func_L03_0039DAF0 */
typedef struct {
    /* 0x000 */ unsigned char pad0[0x2F0];
    /* 0x2F0 */ vu0_v4 pos;
    /* 0x300 */ unsigned char pad300[4];
    /* 0x304 */ float t;
    /* 0x308 */ unsigned char a;
} SprayerRingVars;
void mat4_scale_uniform_us(void *, float);
void fx_ring_fan_us(void *, int, int, int, int, float);

/* Advances a looping 0-1 timer in the moby's variables and draws a red ring effect (`fx_ring_fan`)
 * at the moby's position, with alpha scaled by a counter. */
void sprayer_enemy_draw_ring_us(struct SprayerEnemyDrawRingArg0 *arg0) {
    SprayerRingVars *s = arg0->unk_68;
    SprayerGroundRing l;
    float t;
    t = s->t + 0.0799999982f;
    s->t = t;
    if (1.0f < t) {
        s->t = t - 1.0f;
    }
    mat4_scale_uniform_us(&l, 0.75f);
    l.pos = arg0->pos;
    l.unk_28 = -0.85f;
    l.pos.z += 0.85f;
    fx_ring_fan_us(&l, 0x28, ((int)(s->a / 15.0f * 255.0f) << 24) | 0xFF4040, 5, 1, s->t);
}
/* localdecomp:end func_L03_0039DAF0 */

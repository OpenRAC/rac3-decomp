#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `zap_draw` in src/levels/shared/gameplay/scoutbot_zap.c: the count test is <
 * 10, not < 8.
 */
/* localdecomp:start func_L05_003BBBC8 */
typedef struct {
    u8 pad0[0x10];
    s32 frames_left;
    u8 pad14[0x60 - 0x14];
    s32 slot;
} ZapVars;


extern u8 zap_strand_points_daxx_us[];

extern void zap_strand_draw(void *, s32, s32, f32, f32, f32, s32, s32, s32);

/* Draw callback for a zap: draws its four lightning strands, thickening over the first frames.
   The owner's class picks the colors. */
void zap_draw_us(struct Moby *o) {
    s32 c1 = 0xFF1010;
    s32 c2 = 0xFF2020;
    f32 half = 0.5f;
    ZapVars *m;
    s32 kind;
    s32 n;

    kind = ((struct Moby *)*(u8 **)&o->parent)->oclass;
    m = *(ZapVars **)&o->pvar;
    if (kind == 0x1BF6 || kind == 0x1BDC || kind == 0x1B6C) {
        c1 = 0x1010FF;
        c2 = 0x2020FF;
    }
    if (m->frames_left < 10) {
        n = m->frames_left * 3;
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 0), n, n, half * 0.12f, half * 0.22f, 0.2f, 10, 0x7F7F7F, c2);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 160), m->frames_left * 2, m->frames_left * 2, half * 0.1f, half * 0.19f, 0.2f, 10, 0x7F7F7F, c1);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 320), m->frames_left * 2, m->frames_left * 2, half * 0.1f, half * 0.19f, 0.2f, 10, 0x7F7F7F, c1);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 480), m->frames_left * 2, m->frames_left * 2, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, c1);
        return;
    }
    if (((struct Moby *)*(u8 **)&o->parent)->oclass == 0x1BF6) {
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 0), 0x80, 0x80, 0.2f, 0.4f, 0.5f, 10, 0x7F7F7F, c1);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 160), 0x40, 0x40, 0.15f, 0.2f, 0.5f, 10, 0x7F7F7F, c1);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 320), 0x40, 0x40, 0.15f, 0.2f, 0.5f, 10, 0x7F7F7F, c1);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 480), 0x40, 0x40, 0.15f, 0.2f, 0.5f, 10, 0x7F7F7F, c1);
    } else {
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 0), 0x32, 0x32, 0.04f, 0.15f, 0.2f, 10, 0x7F7F7F, c1);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 160), 0xF, 0xF, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, c1);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 320), 0xF, 0xF, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, c1);
        zap_strand_draw((zap_strand_points_daxx_us + m->slot * 0x280 + 480), 0xF, 0xF, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, c1);
    }
}
/* localdecomp:end func_L05_003BBBC8 */

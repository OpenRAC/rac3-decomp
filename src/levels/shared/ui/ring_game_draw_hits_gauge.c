#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003AE9A0 */
extern s32 PulseColor(s32, s32, f32);
extern void screen_gauge_show(s32, s32, s32, s32, f32);
__asm__(".extern D_L03_001DE7D8, 4");
extern s32 ring_game_gauge_colour;
extern s32 ring_game_gauge_flash_colour[];

/* Draws gauge 3 filled with the fraction of hits the round still needs, its color pulsing when
   fewer than two remain. */
void ring_game_draw_hits_gauge(struct Moby *moby) {
    struct RingGameVars *vars = moby->pvar;
    s32 hits = vars->hits;
    s32 hits_needed = ((u8 *)vars)[(vars->unk_2C << 5) + 0x20A];
    f32 remaining = 1.0f - (f32)hits / (f32)hits_needed;
    s32 color;
    if (hits_needed - hits < 2) {
        color = PulseColor(ring_game_gauge_colour, ring_game_gauge_flash_colour[0], vars->phase);
    } else {
        color = ring_game_gauge_colour;
    }
    screen_gauge_show(3, color, 0, 0, remaining);
}
/* localdecomp:end func_L03_003AE9A0 */

/* localdecomp:start func_L03_003AEA48 */

typedef struct {
    vu0_q a;
    vu0_q b;
    s32 unk_20;
    s32 unk_24;
    u8 pad28[0x88];
} RingGameBeam;

typedef struct {
    void *moby;
    u8 pad4[0x26C];
    RingGameBeam arr[8];
    u8 unk_7F0[0x10];
} RingGameBeamVars;


extern void moby_point_position(void *, s32, vu0_q *);
extern void fx_curve_wobble_init(void *, void *);

/* Sets up the eight jagged beams from ring joint 0x41 to the eight lane joints. */
void ring_game_init_beams(struct Moby *moby) {
    vu0_q joints[9];
    RingGameBeamVars *vars = *(RingGameBeamVars **)&moby->pvar;
    s32 i, j;

    for (i = 0; i < 8; i++) {
        moby_point_position(vars->moby, i * 4 + 0x20, &joints[i + 1]);
    }
    moby_point_position(vars->moby, 0x41, &joints[0]);
    for (j = 0; j < 8; j++) {
        RingGameBeamVars *beam_base = (RingGameBeamVars *)((u8 *)vars + j * 0xB0);
        vu0_q *joint = &joints[j];
        beam_base->arr[0].unk_20 = 0x1B4E206C;
        beam_base->arr[0].unk_24 = -1;
        fx_curve_wobble_init(beam_base->arr, vars->unk_7F0);
        beam_base->arr[0].a = joints[0];
        beam_base->arr[0].b = joint[1];
    }
}
/* localdecomp:end func_L03_003AEA48 */

/* localdecomp:start func_L03_003AEB30 */
typedef struct {
    u8 pad0[0xB0];
} S_3AD1F8c;

typedef struct {
    u8 pad0[0x270];
    S_3AD1F8c arr[8];
    u8 unk_7F0[0x10];
} S_3AD1F8b;


extern void curve_handles_wobble(S_3AD1F8c *a0, u8 *a1);
extern void jagged_curve_draw(S_3AD1F8c *a0, u8 *a1);

/* Draw callback that wobbles and draws the eight jagged beams. */
void ring_game_draw_beams(struct Moby *moby) {
    S_3AD1F8b *vars = moby->pvar;
    s32 i;
    for (i = 0; i < 8; i++) {
        curve_handles_wobble(&vars->arr[i], vars->unk_7F0);
        jagged_curve_draw(&vars->arr[i], vars->unk_7F0);
    }
}
/* localdecomp:end func_L03_003AEB30 */

/* localdecomp:start func_L03_003AEB98 */
/* Fills in the parameter block at pvars+0x7F0 that the jagged beams are drawn with. */
void ring_game_init_beam_params(struct Moby *moby) {
    struct RingGame2Vars *vars = moby->pvar;

    vars->unk_7F0 = 12;
    vars->unk_7F4 = 0.33f;
    vars->unk_7F8 = 1200.0f;
    vars->unk_7FC = 1500.0f;
    vars->unk_800 = 3.0f;
    vars->unk_804 = 3.5f;
    vars->unk_808 = 0.08f;
    vars->unk_80C = 0.02f;
    vars->unk_810 = 0.05f;
    vars->unk_814 = 3.0f;
    vars->unk_818 = 5.0f;
    vars->unk_81C = 0.2f;
    vars->unk_820 = 1.0f;
    vars->unk_824 = 0;
    vars->unk_828 = 0;
}
/* localdecomp:end func_L03_003AEB98 */

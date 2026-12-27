#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/kerwan_records.h"
#include "structs/moby.h"
#include "vu0.h"

extern s32 kerwan_cinematic_arc_params;
__asm__(".extern D_L16_001D6C48, 4");

/* localdecomp:start func_L16_00434938 */

void fx_curve_wobble_init(void *, s32 *);
void vec_jitter(void *, f32);
extern u8 kerwan_cinematic_arcs[];
extern u8 kerwan_cinematic_arc_points[];

/* Initializes ten lightning arcs with their colors and wobble and, if a moby is given, scatters
   nine target points widely around it. */
void kerwan_cinematic_arcs_init(struct Moby *moby) {
    struct KerwanCinematicArcsArc *arc;
    void *point;
    s32 points_left;
    u8 *tmp;

    arc = kerwan_cinematic_arcs;
    do {
        arc->unk_20 = 0x7F7F2000;
        arc->unk_24 = 0x7F7F2000;
        arc->unk_28 = 0x7F505000;
        arc->unk_2C = 0x7F505000;
        fx_curve_wobble_init(arc, &kerwan_cinematic_arc_params);
        arc = (u8 *)arc + 0xB0;
    } while ((s32) arc < (s32) (kerwan_cinematic_arcs + 0x6E0));

    if (moby != 0) {
        tmp = kerwan_cinematic_arc_points;
        point = tmp + 0x10;
        points_left = 8;
        do {
            vu0_q tmp = *(vu0_q *)&moby->position;
            points_left = points_left - 1;
            *(vu0_q *)point = tmp;
            vec_jitter(point, 50.0f);
            point = (u8 *)point + 0x10;
        } while (points_left >= 0);
    }
}
/* localdecomp:end func_L16_00434938 */

/* localdecomp:start func_L16_00434A00 */
void jagged_curve_draw(s32, void *);

/* Draw callback that draws the ten lightning arcs. */
void kerwan_cinematic_arcs_draw(void) {
    void *arc;

    arc = kerwan_cinematic_arcs;
    do {
        jagged_curve_draw((s32) arc, &kerwan_cinematic_arc_params);
        arc += 0xB0;
    } while ((s32) arc < (s32) (kerwan_cinematic_arcs + 0x6E0));
}
/* localdecomp:end func_L16_00434A00 */

/* localdecomp:start func_L16_00434A50 */
__asm__(".extern D_L16_001EFAB0, 16");

/* Sets the first arc point to the moby's position plus an offset. */
void kerwan_cinematic_arc_origin_set(struct Moby *moby, void *offset) {
    vu0_q tmp;

    tmp = *(vu0_q *)offset;
    vec_add_ab(kerwan_cinematic_arc_points, &moby->position, &tmp);
}
/* localdecomp:end func_L16_00434A50 */

/* localdecomp:start func_L16_00434A78 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
} ArcEndPair;
extern void curve_handles_wobble(void *, s32);

/* Sets one lightning arc's ends (the first relative to the moby, if given, the second absolute),
   sets its colors and moves its handles with `curve_handles_wobble`. */
void kerwan_cinematic_arc_set(struct Moby *moby, vu0_v4 *start_offset, vu0_v4 *end, struct KerwanCinematicArcRecord *arc, s32 params) {
    ArcEndPair t;

    t.a = *start_offset;
    t.b = *end;
    if (moby != 0) {
        vec_add_ab(arc, &moby->position, &t.a);
    }
    arc->unk_10 = t.b;
    arc->unk_24 = 0x7F7F2000;
    arc->unk_20 = 0x7F7F2000;
    arc->unk_2C = 0x7F505000;
    arc->unk_28 = 0x7F505000;
    curve_handles_wobble(arc, params);
}
/* localdecomp:end func_L16_00434A78 */

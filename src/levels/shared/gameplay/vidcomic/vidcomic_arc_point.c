#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
} VidcomicArcPath;


/* localdecomp:start func_L31_00349D18 */
__asm__(".extern D_L31_001DD0EC, 4");
__asm__(".extern D_L31_001DD0E8, 4");
extern f32 vidcomic_arc_swing_rate;
extern f32 vidcomic_arc_swing_angle;
extern f32 lerp(f32, f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);

/* Computes the point at progress t on the hazard's arc: x and z are interpolated from start to
   target with a parabolic rise, and the first angle of out2 swings with t. */
void vidcomic_arc_point(struct Moby *moby, f32 *pos, f32 *rotation, f32 t) {
    VidcomicArcPath *arc;
    f32 swing;
    f32 z;
    f32 wrapped;
    arc = moby->pvar;
    pos[0] = lerp(arc->unk_10, arc->unk_00, t);
    z = lerp(arc->unk_18, arc->unk_08, t);
    pos[2] = z;
    z = z + arc->unk_24 * 4.0f * t * (1.0f - t);
    swing = vidcomic_arc_swing_rate * t;
    pos[2] = z;
    wrapped = angle_wrap_front(swing);
    rotation[0] = vidcomic_arc_swing_angle * fast_sin(wrapped);
}
/* localdecomp:end func_L31_00349D18 */

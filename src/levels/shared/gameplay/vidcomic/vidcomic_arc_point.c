#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} VidcomicArcPath;
typedef struct {
    u8 pad[0x68];
    VidcomicArcPath *w68;
} VidcomicArcPathMoby;

extern f32 vidcomic_target_height_margin;
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);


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
void vidcomic_arc_point(VidcomicArcPathMoby *moby, f32 *pos, f32 *rotation, f32 t) {
    VidcomicArcPath *arc;
    f32 swing;
    f32 z;
    f32 wrapped;
    arc = moby->w68;
    pos[0] = lerp(arc->f10, arc->f0, t);
    z = lerp(arc->f18, arc->f8, t);
    pos[2] = z;
    z = z + arc->f24 * 4.0f * t * (1.0f - t);
    swing = vidcomic_arc_swing_rate * t;
    pos[2] = z;
    wrapped = angle_wrap_front(swing);
    rotation[0] = vidcomic_arc_swing_angle * fast_sin(wrapped);
}
/* localdecomp:end func_L31_00349D18 */

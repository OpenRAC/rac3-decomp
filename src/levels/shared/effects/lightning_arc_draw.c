#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_00432178 */
#include "vu0.h"
typedef struct {
    vu0_v4 unk_00;
    vu0_v4 unk_10;
    vu0_v4 unk_20;
    vu0_v4 unk_30;
    s32 target_moby;
    u8 pad44[8];
    f32 progress;
} LightningArc;
extern s32 lightning_arc_sprite1_colour_a;
__asm__(".extern D_L40_00247A60, 4");
extern s32 lightning_arc_beam_colour_0;
__asm__(".extern D_L40_00247A80, 4");
extern s32 lightning_arc_beam_colour_1;
__asm__(".extern D_L40_00247A84, 4");
extern s32 lightning_arc_beam_colour_2;
__asm__(".extern D_L40_00247A88, 4");
extern s32 lightning_arc_beam_colour_3;
__asm__(".extern D_L40_00247A8C, 4");
extern s32 lightning_arc_beam_texture;
__asm__(".extern D_L40_00247A90, 4");
extern s32 lightning_arc_sprite1_colour_b[];
extern s32 lightning_arc_sprite2_colour_a[];
extern s32 lightning_arc_sprite2_colour_b[];
extern s32 lightning_arc_sprite3_colour_a[];
extern s32 lightning_arc_sprite3_colour_b[];
extern s32 lightning_arc_sprite4_colour_a[];
extern s32 lightning_arc_sprite4_colour_b[];
extern f32 fast_sin(f32);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_angle_mp(void);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern void moby_point_position(s32, s32, void *);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, s32, s32, s32, s32);

/*
 * Draw callback of an electric arc: eases between two control points (pVar +0x00..+0x30, weight
 * sin(pi * +0x4C)), draws four flickering sprites (textures 0x31 and 0xB, random colours and
 * spins) and a beam from the first point to the joint of the moby at pVar +0x40.
 * @param moby the arc moby.
 */
void lightning_arc_draw(struct Moby *moby) {
    struct LightningArcVars *arc = moby->pvar;
    vu0_v4 start_point;
    vu0_v4 end_point;
    vu0_v4 arc_point;
    vu0_v4 joint_position;
    f32 sway;
    s32 colour;

    sway = fast_sin(arc->progress * 3.1415927f);
    vec_add_ba(&start_point, &((LightningArc *)arc)->unk_00, &arc->unk_10);
    vec3_lerp((f32 *)&start_point, (f32 *)&((LightningArc *)arc)->unk_00, (f32 *)&start_point, sway);
    vec_add_ba(&end_point, &arc->unk_20, &arc->unk_30);
    vec3_lerp((f32 *)&end_point, &arc->unk_20.x, (f32 *)&end_point, sway);
    vec3_lerp((f32 *)&arc_point, (f32 *)&start_point, (f32 *)&end_point, arc->progress);
    colour = colour_lerp(lightning_arc_sprite1_colour_a, lightning_arc_sprite1_colour_b[0], rand_range_mp(0.0f, 1.0f));
    fx_billboard(&arc_point, 0x31, colour, 1, 1.0f, 0.0f, rand_angle_mp());
    colour = colour_lerp(lightning_arc_sprite2_colour_a[0], lightning_arc_sprite2_colour_b[0], rand_range_mp(0.0f, 1.0f));
    fx_billboard(&arc_point, 0x31, colour, 1, 0.6f, 0.0f, rand_angle_mp());
    colour = colour_lerp(lightning_arc_sprite3_colour_a[0], lightning_arc_sprite3_colour_b[0], rand_range_mp(0.0f, 1.0f));
    fx_billboard(&arc_point, 0xB, colour, 1, 1.4f, 0.0f, rand_angle_mp());
    colour = colour_lerp(lightning_arc_sprite4_colour_a[0], lightning_arc_sprite4_colour_b[0], rand_range_mp(0.0f, 1.0f));
    fx_billboard(&arc_point, 0xB, colour, 1, 0.9f, 0.0f, rand_angle_mp());
    moby_point_position(arc->target_moby, 0, &joint_position);
    fx_beam(&joint_position, &arc_point, lightning_arc_beam_texture, 1, 0.05f, 0.5f, 0.0f,
                      lightning_arc_beam_colour_0, lightning_arc_beam_colour_1, lightning_arc_beam_colour_2, lightning_arc_beam_colour_3);
}
/* localdecomp:end func_L40_00432178 */

#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L01_003E2DB8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 time;
    /* 0x04 */ f32 width;
    /* 0x08 */ f32 scale;
    /* 0x0C */ s32 color;
} MaterializeGlowKey;
extern vu0_v4 camera_position;
extern MaterializeGlowKey materialize_fx_glow_keys[];
extern f32 materialize_fx_glow_depth;
__asm__(".extern D_L01_001DF5D8, 4");
extern f32 materialize_fx_glow_radius_pad;
__asm__(".extern D_L01_001DF5DC, 4");
extern f32 materialize_fx_glow_height_pad;
__asm__(".extern D_L01_001DF5E0, 4");
extern f32 materialize_fx_glow_size_factor;
__asm__(".extern D_L01_001DF5E4, 4");
extern f32 materialize_fx_glow_grow_width;
__asm__(".extern D_L01_001DF5E8, 4");
extern s32 materialize_fx_glow_grow_rgba;
__asm__(".extern D_L01_001DF5EC, 4");
extern f32 materialize_fx_glow_grow_scale_min;
__asm__(".extern D_L01_001DF5F0, 4");
typedef struct MaterializeGlowMoby {
    u8 unk_00[0x10];
    vu0_q pos;
    u8 state;
    u8 unk_21[0x68 - 0x21];
    u8 *vars;
    u8 unk_6C[0xB8 - 0x6C];
    struct MaterializeGlowMoby *parent;
    u8 unk_BC[0xE0 - 0xBC];
    vu0_q up;
} MaterializeGlowMoby;
extern void vec3_cross(vu0_v4 *, vu0_v4 *, vu0_v4 *);
extern void vec_set_length(vu0_q *, vu0_q *, f32);
extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_angle(void);
extern void fx_warp_disc(vu0_v4 *, s32, f32, f32, s32, s32, s32, s32, s32);
/* Draw callback of the effect: draws a camera-facing glow around the target, sized from its
   measured height and radius. State 1 grows it with progress; state 2 follows the keyframe table
   `materialize_fx_glow_keys` of width, scale and color. */
void materialize_fx_draw_glow(struct Moby *moby)
{
    MaterializeGlowMoby *effect = (MaterializeGlowMoby *)moby;
    vu0_v4 center_of_target, depth_axis, side_axis, up_axis, center;
    struct MaterializeFxDrawRecord *vars = effect->vars;
    MaterializeGlowMoby *target;
    f32 width, scale;
    s32 color, rim_color;
    s32 i;
    if (vars == 0) return;
    target = effect->parent;
    *(vu0_q *)&center_of_target = target->pos;
    center_of_target.z += vars->unk_10 * 0.5f;
    vec_sub_ba(&depth_axis, &center_of_target, &camera_position);
    *(vu0_q *)&up_axis = target->up;
    vec3_cross(&side_axis, &depth_axis, &up_axis);
    vec_set_length((vu0_q *)&depth_axis, (vu0_q *)&depth_axis, materialize_fx_glow_depth);
    vec_set_length((vu0_q *)&side_axis, (vu0_q *)&side_axis, (vars->unk_14 + materialize_fx_glow_radius_pad) * materialize_fx_glow_size_factor);
    vec_set_length((vu0_q *)&up_axis, (vu0_q *)&up_axis, (vars->unk_10 * 0.5f + materialize_fx_glow_height_pad) * materialize_fx_glow_size_factor);
    vec_set_length((vu0_q *)&center, (vu0_q *)&depth_axis, materialize_fx_glow_depth);
    vec_add_ab(&center, &center, &center_of_target);
    switch (effect->state) {
    case 1: {
        f32 t = vars->unk_08;
        width = t * materialize_fx_glow_grow_width;
        scale = materialize_fx_glow_grow_scale_min + t * (1.0f - materialize_fx_glow_grow_scale_min);
        color = colour_lerp(0x7F808080, materialize_fx_glow_grow_rgba, t);
        break;
    }
    case 2: {
        f32 fraction;
        i = 1;
        while (materialize_fx_glow_keys[i].time < vars->unk_08) i++;
        if (materialize_fx_glow_keys[i].time > 1.0f) return;
        fraction = (vars->unk_08 - materialize_fx_glow_keys[i - 1].time) / (materialize_fx_glow_keys[i].time - materialize_fx_glow_keys[i - 1].time);
        width = materialize_fx_glow_keys[i - 1].width + (materialize_fx_glow_keys[i].width - materialize_fx_glow_keys[i - 1].width) * fraction;
        scale = materialize_fx_glow_keys[i - 1].scale + (materialize_fx_glow_keys[i].scale - materialize_fx_glow_keys[i - 1].scale) * fraction;
        color = colour_lerp(materialize_fx_glow_keys[i - 1].color, materialize_fx_glow_keys[i].color, fraction);
        break;
    }
    default:
        return;
    }
    vec_scale(&side_axis, &side_axis, scale);
    vec_scale(&up_axis, &up_axis, scale);
    rim_color = (color & 0xFF000000) | 0x808080;
    fx_warp_disc(&depth_axis, 16, width, rand_angle(), rim_color, color, 0x80808080, 77, -1);
}
/* localdecomp:end func_L01_003E2DB8 */

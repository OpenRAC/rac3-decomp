#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_render_records.h"
#include "vu0.h"


/* localdecomp:start func_L01_003676F0 */
extern s32 D_L01_001DFBC0_003676F0;
extern f32 refractor_sphere_radius_us;

/*
 * Draws one laser beam from the record's origin to its target as two counter-rotating ribbons,
 * with a color pulsing between its two colors and a scrolling texture. NTSC-U uses a 135-frame
 * colour cycle and computes the spin phase at 60 Hz.
 */
void refractor_beam_ribbons_draw_us(struct RefractorBeamRibbonsRecord *data) {
    extern void matrix_from_angles_us(vu0_q *, vu0_v4 *);
    extern void mat4_multiply_us(vu0_q *, void *, vu0_q *);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 fast_fmod(f32, f32);
    extern f32 fast_sin_us(f32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern f32 vec_length_xy_us(void *);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_wrap_us(f32);
    extern void fx_ring_fan_us(void *, s32, f32, s32, s32, s32);
    vu0_v4 angles, delta;
    vu0_q out[4], basis[4], spin[4];
    s32 color;
    f32 progress, phase;

    {
        f32 part = fast_fmod((f32)D_L01_001DFBC0_003676F0, 135.0f) / 135.0f;
        color = colour_lerp_us(data->unk_08, data->unk_0C,
              (fast_sin_us(part * DEG_TO_RAD(360.0f)) + 1.0f) * 0.5f);
    }
    progress = fast_fmod((f32)D_L01_001DFBC0_003676F0, data->unk_04 * 60.0f)/
             (data->unk_04 * 60.0f);
    phase = fast_fmod((f32)D_L01_001DFBC0_003676F0, data->unk_04 * 60.0f * 10.0f)/
          (data->unk_04 * 60.0f * 10.0f) * DEG_TO_RAD(360.0f);
    vec_sub_ba(&delta, &data->unk_30, &data->unk_20);
    angles.x = 0.0f;
    angles.y = -fast_atan2_us(vec_length_xy_us(&delta), delta.z) + DEG_TO_RAD(90.0f);
    angles.z = fast_atan2_us(delta.x, delta.y);
    angles.w = 1.0f;
    matrix_from_angles_us(basis, &angles);
    qzero(&angles);
    angles.z = angle_wrap_us(phase);
    matrix_from_angles_us(spin, &angles);
    mat4_multiply_us(out, basis, spin);
    out[3]=*(vu0_q *)&data->unk_20;
    vec_scale_us(&out[0], &out[0], refractor_sphere_radius_us);
    vec_scale_us(&out[1], &out[1], refractor_sphere_radius_us);
    vec_scale_us(&out[2], &out[2], refractor_sphere_radius_us);
    fx_ring_fan_us(out, data->texture, progress, color, data->mode, 1);
    progress += 0.5f;
    angles.z = angle_wrap_us(-phase);
    matrix_from_angles_us(spin, &angles);
    mat4_multiply_us(out, basis, spin);
    out[3]=*(vu0_q *)&data->unk_20;
    vec_scale_us(&out[0], &out[0], refractor_sphere_radius_us);
    vec_scale_us(&out[1], &out[1], refractor_sphere_radius_us);
    vec_scale_us(&out[2], &out[2], refractor_sphere_radius_us);
    fx_ring_fan_us(out, data->texture, progress, color, data->mode, 1);
}
/* localdecomp:end func_L01_003676F0 */

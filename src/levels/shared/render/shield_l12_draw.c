#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} Class19E1Interface;

/* localdecomp:start func_L12_003E61E0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003E61E0;

typedef struct {
    u8 pad00[0x4C];
    f32 radius;
    s32 i50;
    u8 pad54[0x5C - 0x54];
    f32 growth;
} ShieldDrawVars;

typedef struct {
    u8 pad000[0x250];
    s32 r;
    s32 g;
    s32 b;
} LevelFogRecord;

extern s32 sphere_frustum_classify(void *, f32);
extern f32 vec_distance(void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_wrap_front(f32);
extern void matrix_from_angles(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void matrix_multiply(void *, void *, void *);
extern void fx_sphere_draw(void *, s32, s32, s32, s32, f32, f32, f32);

extern u8 view_camera_position[];
extern s32 level_frame_counter_rilgar;
extern LevelFogRecord level_fog_record_rilgar;

extern f32 shield_l12_fade_distance;
__asm__(".extern D_L12_001DF2F0, 4");
extern s32 shield_l12_shell_texture;
__asm__(".extern D_L12_001DF324, 4");
extern s32 shield_l12_ripple_texture;
__asm__(".extern D_L12_001DF328, 4");
extern s32 shield_l12_shell_colour;
__asm__(".extern D_L12_001DF32C, 4");
extern s32 shield_l12_ripple_colour;
__asm__(".extern D_L12_001DF330, 4");
extern s32 shield_l12_wobble_period;
__asm__(".extern D_L12_001DF334, 4");
extern f32 shield_l12_wobble_degrees;
__asm__(".extern D_L12_001DF338, 4");
extern f32 shield_l12_shell_facing_threshold;
__asm__(".extern D_L12_001DF344, 4");
extern f32 shield_l12_shell_facing_slope;
__asm__(".extern D_L12_001DF348, 4");
extern f32 shield_l12_ripple_facing_threshold;
__asm__(".extern D_L12_001DF34C, 4");
extern f32 shield_l12_ripple_facing_slope;
__asm__(".extern D_L12_001DF350, 4");
extern s32 shield_l12_scroll_period;
__asm__(".extern D_L12_001DF354, 4");
extern f32 shield_l12_ripple_fade_in_start;
__asm__(".extern D_L12_001DF358, 4");
extern f32 shield_l12_ripple_fade_in_end;
__asm__(".extern D_L12_001DF35C, 4");
extern f32 shield_l12_shell_fade_in_start;
__asm__(".extern D_L12_001DF360, 4");
extern f32 shield_l12_shell_fade_in_end;
__asm__(".extern D_L12_001DF364, 4");
extern f32 shield_l12_ripple_fade_out_start;
__asm__(".extern D_L12_001DF368, 4");
extern f32 shield_l12_ripple_fade_out_end;
__asm__(".extern D_L12_001DF36C, 4");
extern f32 shield_l12_shell_fade_out_start;
__asm__(".extern D_L12_001DF370, 4");
extern f32 shield_l12_shell_fade_out_end;
__asm__(".extern D_L12_001DF374, 4");

/* Draw callback for the shield: fades its layers by growth and camera distance, then draws a
   scrolling sphere and two rippling ones with fog color set to black. */
void shield_l12_draw(u8 *moby) {
    V4_003E61E0 bounds;
    V4_003E61E0 angles;
    V4_003E61E0 matrix[4];
    V4_003E61E0 *pos;
    ShieldDrawVars *pvars;
    f32 camera_distance;
    f32 shell_alpha;
    f32 ripple_alpha;
    f32 fade_start;
    f32 scroll;
    s32 color;
    u8 type;

    pos = (V4_003E61E0 *)(moby + 0x10);
    bounds = *pos;
    pvars = *(ShieldDrawVars **)(moby + 0x68);
    bounds.w = pvars->radius;
    if (sphere_frustum_classify(&bounds, (f32)*(s16 *)(moby + 0x32)) == -1) {
        return;
    }
    camera_distance = vec_distance(pos, view_camera_position);
    if ((f32)*(s16 *)(moby + 0x32) < camera_distance) {
        return;
    }
    type = moby[0x20];
    if (type == 2) {
        if (pvars->growth < shield_l12_ripple_fade_in_start) {
            ripple_alpha = 0.0f;
        } else if (shield_l12_ripple_fade_in_end < pvars->growth) {
            ripple_alpha = 1.0f;
        } else {
            ripple_alpha = (pvars->growth - shield_l12_ripple_fade_in_start) / (shield_l12_ripple_fade_in_end - shield_l12_ripple_fade_in_start);
        }
        if (pvars->growth < shield_l12_shell_fade_in_start) {
            shell_alpha = 0.0f;
        } else if (shield_l12_shell_fade_in_end < pvars->growth) {
            shell_alpha = 1.0f;
        } else {
            shell_alpha = (pvars->growth - shield_l12_shell_fade_in_start) / (shield_l12_shell_fade_in_end - shield_l12_shell_fade_in_start);
        }
    } else if (type == 3) {
        if (shield_l12_ripple_fade_out_start < pvars->growth) {
            ripple_alpha = 1.0f;
        } else if (pvars->growth < shield_l12_ripple_fade_out_end) {
            ripple_alpha = 0.0f;
        } else {
            ripple_alpha = (pvars->growth - shield_l12_ripple_fade_out_end) / (shield_l12_ripple_fade_out_start - shield_l12_ripple_fade_out_end);
        }
        if (shield_l12_shell_fade_out_start < pvars->growth) {
            shell_alpha = 1.0f;
        } else if (pvars->growth < shield_l12_shell_fade_out_end) {
            shell_alpha = 0.0f;
        } else {
            shell_alpha = (pvars->growth - shield_l12_shell_fade_out_end) / (shield_l12_shell_fade_out_start - shield_l12_shell_fade_out_end);
        }
    } else {
        ripple_alpha = 1.0f;
        shell_alpha = 1.0f;
    }
    fade_start = (f32)*(s16 *)(moby + 0x32) - shield_l12_fade_distance;
    if (fade_start < camera_distance) {
        f32 k = 1.0f - (camera_distance - fade_start) / shield_l12_fade_distance;
        ripple_alpha *= k;
        shell_alpha *= k;
    }
    packet_set_gs_register(0x3D, 0);
    scroll = (f32)(level_frame_counter_rilgar % shield_l12_scroll_period) / (f32)shield_l12_scroll_period;
    if (0.0f < shell_alpha) {
        f32 phase;

        color = colour_lerp(0x7F000000, shield_l12_shell_colour, shell_alpha);
        qzero(&angles);
        phase = (f32)(level_frame_counter_rilgar % shield_l12_wobble_period) / (f32)shield_l12_wobble_period;
        phase = (phase + phase) * 3.1415927f - 3.1415927f;
        angles.z = angle_wrap_front(fast_cos(phase) * (shield_l12_wobble_degrees * 0.017453292f));
        matrix_from_angles(matrix, &angles);
        vec_scale(&matrix[0], &matrix[0], pvars->radius);
        vec_scale(&matrix[1], &matrix[1], pvars->radius);
        vec_scale(&matrix[2], &matrix[2], pvars->radius);
        matrix_multiply(matrix, moby + 0xC0, matrix);
        matrix[3] = *(V4_003E61E0 *)(moby + 0x10);
        fx_sphere_draw(matrix, shield_l12_shell_texture, color, pvars->i50, 1, scroll + 0.5f, shield_l12_shell_facing_threshold, shield_l12_shell_facing_slope);
    }
    if (0.0f < ripple_alpha) {
        f32 phase;

        color = colour_lerp(0x7F000000, shield_l12_ripple_colour, ripple_alpha);
        qzero(&angles);
        phase = (f32)((level_frame_counter_rilgar + shield_l12_wobble_period / 2) % shield_l12_wobble_period) / (f32)shield_l12_wobble_period * 2.0f * 3.1415927f - 3.1415927f;
        angles.z = angle_wrap_front(fast_cos(phase) * (shield_l12_wobble_degrees * 0.017453292f));
        matrix_from_angles(matrix, &angles);
        vec_scale(&matrix[0], &matrix[0], pvars->radius);
        vec_scale(&matrix[1], &matrix[1], pvars->radius);
        vec_scale(&matrix[2], &matrix[2], pvars->radius);
        matrix_multiply(matrix, moby + 0xC0, matrix);
        matrix[3] = *(V4_003E61E0 *)(moby + 0x10);
        fx_sphere_draw(matrix, shield_l12_ripple_texture, color, pvars->i50, 1, scroll, shield_l12_ripple_facing_threshold, shield_l12_ripple_facing_slope);
        qzero(&angles);
        angles.z = angle_wrap_front(fast_sin(phase) * (shield_l12_wobble_degrees * 0.017453292f));
        matrix_from_angles(matrix, &angles);
        vec_scale(&matrix[0], &matrix[0], pvars->radius);
        vec_scale(&matrix[1], &matrix[1], pvars->radius);
        vec_scale(&matrix[2], &matrix[2], pvars->radius);
        matrix_multiply(matrix, moby + 0xC0, matrix);
        matrix[3] = *(V4_003E61E0 *)(moby + 0x10);
        fx_sphere_draw(matrix, shield_l12_ripple_texture, color, pvars->i50, 1, scroll + 0.5f, shield_l12_ripple_facing_threshold, shield_l12_ripple_facing_slope);
    }
    packet_set_gs_register(0x3D, (unsigned long)level_fog_record_rilgar.r | ((unsigned long)level_fog_record_rilgar.g << 8) | ((unsigned long)level_fog_record_rilgar.b << 16));
}
/* localdecomp:end func_L12_003E61E0 */

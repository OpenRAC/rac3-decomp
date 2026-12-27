#include "common.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/globals_weapons.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_rebuild_projection();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_init_viewport */
extern struct MpVideoState mp_video_state_0027D190;

typedef struct {
    /* 0x000 */ u8 unk_00[0xA0];
    /* 0x0A0 */ f32 nearClip;
    /* 0x0A4 */ f32 farClip;
    /* 0x0A8 */ u8 unk_A8[8];
    /* 0x0B0 */ f32 horizontalFov;
    /* 0x0B4 */ u8 unk_B4[0x1A0 - 0xB4];
    /* 0x1A0 */ f32 centerX;
    /* 0x1A4 */ f32 centerY;
    /* 0x1A8 */ u8 unk_1A8[0x210 - 0x1A8];
    /* 0x210 */ f32 halfWidth;
    /* 0x214 */ f32 halfHeight;
    /* 0x218 */ f32 screenX;
    /* 0x21C */ f32 screenY;
    /* 0x220 */ u8 unk_220[8];
    /* 0x228 */ f32 fogNear;
    /* 0x22C */ f32 fogFar;
    /* 0x230 */ u8 unk_230[8];
    /* 0x238 */ f32 nearIntensity;
    /* 0x23C */ f32 farIntensity;
    /* 0x240 */ s32 left;
    /* 0x244 */ s32 right;
    /* 0x248 */ s32 top;
    /* 0x24C */ s32 bottom;
    /* 0x250 */ u8 unk_250[0x18];
    /* 0x268 */ s32 wideSplit;
} ViewportDefaults;

extern ViewportDefaults mp_view_parameters_0027D190;
extern s32 mp_screen_width_0027D190, mp_screen_height_0027D190;
extern s32 mp_half_screen_width_0027D190, mp_half_screen_height_0027D190;
extern s32 mp_screen_left_fixed_0027D190, mp_screen_top_fixed_0027D190;
extern s32 mp_viewport_fixed_right, mp_viewport_fixed_bottom;

/*
 * Derive the viewport edges from the display size. Set the default clipping planes, field of view,
 * fog and full-screen scissor.
 */
void mp_init_viewport(void) {
    mp_screen_width_0027D190 = (s16)mp_video_state_0027D190.width;
    mp_screen_height_0027D190 = (s16)mp_video_state_0027D190.height;
    mp_half_screen_width_0027D190 = mp_screen_width_0027D190 >> 1;
    mp_half_screen_height_0027D190 = mp_screen_height_0027D190 >> 1;
    /* GS coordinates use a centre of 2048 and four fractional bits. */
    mp_screen_left_fixed_0027D190 = (0x800 - mp_half_screen_width_0027D190) << 4;
    mp_screen_top_fixed_0027D190 = (0x800 - mp_half_screen_height_0027D190) << 4;
    mp_viewport_fixed_right = (mp_half_screen_width_0027D190 + 0x800) << 4;
    mp_viewport_fixed_bottom = (mp_half_screen_height_0027D190 + 0x800) << 4;
    mp_view_parameters_0027D190.nearClip = 32.0f;
    mp_view_parameters_0027D190.farClip = 1048576.0f;
    mp_view_parameters_0027D190.horizontalFov = 0.62f;
    mp_view_parameters_0027D190.halfWidth = (f32)mp_screen_width_0027D190 * 0.5f;
    mp_view_parameters_0027D190.halfHeight = (f32)mp_screen_height_0027D190 * 0.5f;
    mp_view_parameters_0027D190.centerX = 2048.0f;
    mp_view_parameters_0027D190.centerY = 2048.0f;
    mp_view_parameters_0027D190.screenX = mp_view_parameters_0027D190.halfWidth * 4.0f;
    mp_view_parameters_0027D190.screenY = mp_view_parameters_0027D190.halfHeight * 4.0f;
    mp_view_parameters_0027D190.fogFar = 524288.0f;
    mp_view_parameters_0027D190.nearIntensity = 255.0f;
    mp_view_parameters_0027D190.right = mp_screen_width_0027D190 - 1;
    mp_view_parameters_0027D190.bottom = mp_screen_height_0027D190 - 1;
    mp_view_parameters_0027D190.fogNear = 0.0f;
    mp_view_parameters_0027D190.farIntensity = 0.0f;
    mp_view_parameters_0027D190.left = 0;
    mp_view_parameters_0027D190.top = 0;
    mp_view_parameters_0027D190.wideSplit = 0;
}
/* localdecomp:end mp_init_viewport */

/* localdecomp:start mp_rebuild_projection */
/* Port of frontbin's func_003873C0 (itself from rac2-decomp's func_0027AB40): the view's
   projection, clip and fog constants. */
typedef union {
    vu0_q q;
    f32 f[4];
    s32 i[4];
} ProjectionWord;
typedef struct {
    s32 fog_color; s32 tagControl; s32 tagRegisters; s32 tagHigh;     /* 0x00 */
    ProjectionWord regs[5];                               /* 0x10 */
    ProjectionWord gif[4];                                /* 0x60 */
    f32 near_clip, far_clip, aspect_x, aspect_y;      /* 0xA0 */
    ProjectionWord fov;                                   /* 0xB0 */
    f32 proj[16];                                     /* 0xC0 */
    f32 proj2[16];                                    /* 0x100 */
    f32 proj3[16];                                    /* 0x140 */
    ProjectionWord inverse_screen_scale;                  /* 0x180 */
    ProjectionWord screen_scale;                          /* 0x190 */
    ProjectionWord screen_bias;                           /* 0x1A0 */
    ProjectionWord inverse_projection_scale;              /* 0x1B0 */
    ProjectionWord viewport_aspect;                       /* 0x1C0 */
    ProjectionWord inverse_viewport_aspect;               /* 0x1D0 */
    ProjectionWord aspect_scale;                          /* 0x1E0 */
    ProjectionWord clip_scale;                            /* 0x1F0 */
    ProjectionWord clip_distances;                        /* 0x200 */
    f32 half_width, half_height, scr_x, scr_y;        /* 0x210 */
    f32 fog_mul, fog_add, fog_near_dist, fog_far_dist; /* 0x220 */
    f32 fog_slope, fog_base, fog_near_int, fog_far_int; /* 0x230 */
    u8 pad240[0x28];
    s32 wideSplit;                                         /* 0x268 */
} ProjectionState;
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ s32 mul;
    /* 0x2C */ s32 max;
    /* 0x30 */ s32 far_int;
    /* 0x34 */ s32 near_int;
    /* 0x38 */ u8 pad38[8];
    /* 0x40 */ ProjectionWord scale;
    /* 0x50 */ ProjectionWord bias;
} FogPacket;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 mul;
    /* 0x14 */ s32 far_int;
    /* 0x18 */ s32 near_int;
    /* 0x1C */ u8 pad1c[0x44];
    /* 0x60 */ ProjectionWord constants[3];
    /* 0x90 */ u8 pad90[0x10];
    /* 0xA0 */ s32 x, y;
} ProjectionPacket;

extern ProjectionState mp_view_parameters;
extern struct MpPlayerSettings mp_player_settings;
extern s32 mp_last_local_view;
extern s32 mp_current_mode;
extern ProjectionWord mp_view_clip_vectors[4];
extern f32 mp_view_fog_multiplier[];
extern f32 mp_fog_multiplier_table[];
extern f32 mp_projection_fog_multiplier;
__asm__(".extern mp_projection_fog_multiplier, 16");
extern FogPacket mp_projection_scale_packet;
extern FogPacket mp_projection_fog_limits;
extern ProjectionPacket mp_projection_constants;
extern f32 mp_projection_viewport_factors[4];
extern f32 func_002804C8(f32, f32);
extern f32 func_00280498(f32);
extern void mp_update_geometry_projection(void);
extern void func_00280180();

/*
 * Compute projection, clipping and fog coefficients for the active viewport. Copy the resulting
 * constants into the packets used by the vector programs.
 */
void mp_rebuild_projection(void) {
    ProjectionState *view;
    ProjectionState *clip_view;
    f32 depth_scale;
    f32 depth_bias;
    f32 horizontal_clip_scale;
    f32 vertical_clip_scale;
    f32 fog_distance_range;
    f32 fog_intensity_range;
    f32 fog_distance_slope;
    f32 near_clip;
    f32 far_clip;
    f32 fog_multiplier;
    f32 projection_fog_multiplier;
    f32 horizontal_fov;
    f32 vertical_fov;
    f32 viewport_width;
    f32 viewport_height;
    s32 near_bits;
    s32 far_bits;
    s32 mul_bits;

    depth_scale = -8388080.0f;
    depth_bias = 8388112.0f;
    if (mp_player_settings.pal != 0) {
        mp_view_parameters.fov.f[1] = mp_view_parameters.fov.f[0] * 0.756f;
    } else {
        mp_view_parameters.fov.f[1] = mp_view_parameters.fov.f[0] * 0.775f;
    }
    /* Compensate for widescreen and the wide two-player view. */
    if (mp_player_settings.widescreen || (mp_last_local_view == 1 && mp_view_parameters.wideSplit != 0)) {
        mp_view_parameters.fov.f[1] /= 1.3333333f;
    }
    view = &mp_view_parameters;
    view->aspect_x = view->scr_x / view->half_width;
    view->aspect_y = view->scr_y / view->half_height;
    view->fov.f[2] = 1.0f / func_00280498(func_002804C8(1.0f, view->fov.f[0]));
    view->fov.f[3] = 1.0f / func_00280498(func_002804C8(1.0f, view->fov.f[1]));
    horizontal_clip_scale = 1.0f / func_00280498(func_002804C8(1.0f, view->fov.f[0] * view->aspect_x));
    vertical_clip_scale = 1.0f / func_00280498(func_002804C8(1.0f, view->fov.f[1] * view->aspect_y));
    horizontal_clip_scale /= view->fov.f[2];
    vertical_clip_scale /= view->fov.f[3];
    horizontal_clip_scale += vertical_clip_scale;
    horizontal_clip_scale *= 0.5f;
    if (mp_current_mode == 2 && view->fov.f[0] < 0.62f)
        horizontal_clip_scale *= 1.15f;
    clip_view = &mp_view_parameters;
    clip_view->aspect_scale.f[2] = 1.0f / clip_view->aspect_x;
    clip_view->aspect_scale.f[3] = 1.0f / clip_view->aspect_y;
    clip_view->clip_scale.f[0] = clip_view->fov.f[2];
    clip_view->clip_scale.f[1] = clip_view->fov.f[3];
    clip_view->clip_scale.f[2] = horizontal_clip_scale;
    clip_view->clip_distances.f[0] = clip_view->far_clip;
    clip_view->clip_distances.f[1] = clip_view->near_clip;
    clip_view->aspect_scale.f[0] = clip_view->aspect_x;
    clip_view->aspect_scale.f[1] = clip_view->aspect_y;
    mp_view_clip_vectors[0].q = clip_view->fov.q;
    mp_view_clip_vectors[1].q = clip_view->aspect_scale.q;
    mp_view_clip_vectors[2].q = clip_view->clip_scale.q;
    mp_view_clip_vectors[3].q = clip_view->clip_distances.q;

    if (clip_view->fog_far_dist < clip_view->fog_near_dist + 1024.0f)
        clip_view->fog_far_dist = clip_view->fog_near_dist + 1024.0f;

    far_bits = *(s32 *)&clip_view->fog_far_int;
    near_bits = *(s32 *)&clip_view->fog_near_int;
    fog_distance_range = clip_view->fog_far_dist - clip_view->fog_near_dist;
    fog_intensity_range = clip_view->fog_far_int - clip_view->fog_near_int;
    fog_multiplier = fog_intensity_range * clip_view->near_clip / fog_distance_range;
    fog_distance_slope = fog_intensity_range / (fog_distance_range / 1024.0f);
    clip_view->fog_add =
        (clip_view->fog_near_int * clip_view->fog_far_dist - clip_view->fog_far_int * clip_view->fog_near_dist) /
        fog_distance_range;
    clip_view->fog_slope = fog_distance_slope;
    clip_view->fog_base = clip_view->fog_near_int - clip_view->fog_near_dist / 1024.0f * fog_distance_slope;
    clip_view->fog_mul = fog_multiplier;
    mp_projection_fog_multiplier = fog_multiplier;
    mp_fog_multiplier_table[0] = fog_multiplier;
    mp_view_fog_multiplier[0] = fog_multiplier;
    mul_bits = *(s32 *)&clip_view->fog_mul;
    mp_projection_constants.mul = mul_bits;
    mp_projection_constants.far_int = far_bits;
    mp_projection_constants.near_int = near_bits;
    mp_projection_fog_limits.mul = mul_bits;
    mp_projection_fog_limits.far_int = far_bits;
    mp_projection_fog_limits.near_int = near_bits;
    mp_projection_scale_packet.mul = mul_bits;
    mp_projection_scale_packet.far_int = far_bits;
    mp_projection_scale_packet.near_int = near_bits;
    mp_projection_fog_limits.max = 0x437EFFFF;
    mp_projection_scale_packet.max = 0x437EFFFF;
    mp_update_geometry_projection();

    near_clip = clip_view->near_clip;
    far_clip = clip_view->far_clip;
    horizontal_fov = clip_view->fov.f[0];
    vertical_fov = clip_view->fov.f[1];
    viewport_width = clip_view->half_width;
    viewport_height = clip_view->half_height;
    projection_fog_multiplier = clip_view->fog_mul;
    mp_projection_viewport_factors[0] = 0.5f / 210000.0f;
    mp_projection_viewport_factors[1] = -0.5f / 210000.0f;
    mp_projection_viewport_factors[2] = 0.5f;
    mp_projection_viewport_factors[3] = viewport_width / (horizontal_fov * 210000.0f);
    clip_view->proj[0] = viewport_width / (horizontal_fov * near_clip);
    clip_view->proj[1] = 0.0f;
    clip_view->proj[2] = 0.0f;
    clip_view->proj[3] = 0.0f;
    clip_view->proj[4] = 0.0f;
    clip_view->proj[5] = viewport_height / (vertical_fov * near_clip);
    clip_view->proj[6] = 0.0f;
    clip_view->proj[7] = 0.0f;
    clip_view->proj[8] = 0.0f;
    clip_view->proj[9] = 0.0f;
    clip_view->proj[10] = (far_clip + near_clip) / (near_clip * (far_clip - near_clip)) * depth_scale;
    clip_view->proj[11] = 1.0f / near_clip * projection_fog_multiplier;
    clip_view->proj[12] = 0.0f;
    clip_view->proj[13] = 0.0f;
    clip_view->proj[14] = -2.0f * near_clip * far_clip / (near_clip * (far_clip - near_clip)) * depth_scale;
    clip_view->proj[15] = 0.0f;
    func_00280180(clip_view->proj2, clip_view->proj, 0x40);
    clip_view->proj2[11] = 1.0f / clip_view->near_clip;
    func_00280180(clip_view->proj3, clip_view->proj2, 0x40);
    clip_view->proj3[0] /= clip_view->scr_x;
    clip_view->proj3[5] /= clip_view->scr_y;
    clip_view->proj3[10] /= depth_scale;
    clip_view->proj3[14] /= depth_scale;
    clip_view->inverse_screen_scale.f[0] = 1.0f / clip_view->scr_x;
    clip_view->inverse_screen_scale.f[1] = 1.0f / clip_view->scr_y;
    clip_view->inverse_screen_scale.f[2] = 1.0f / depth_scale;
    clip_view->inverse_screen_scale.f[3] = 1.0f / clip_view->fog_mul;
    clip_view->screen_scale.f[0] = clip_view->scr_x;
    clip_view->screen_scale.f[1] = clip_view->scr_y;
    clip_view->screen_scale.f[2] = depth_scale;
    clip_view->screen_scale.f[3] = clip_view->fog_mul;
    clip_view->inverse_projection_scale.f[0] = clip_view->scr_x / clip_view->proj[0];
    clip_view->inverse_projection_scale.f[1] = clip_view->scr_y / clip_view->proj[5];
    clip_view->inverse_projection_scale.f[2] = depth_scale / clip_view->proj[10];
    clip_view->inverse_projection_scale.f[3] = clip_view->fog_mul;
    clip_view->screen_bias.f[2] = depth_bias;
    clip_view->screen_bias.f[3] = clip_view->fog_add;
    clip_view->viewport_aspect.f[0] = clip_view->scr_x / clip_view->half_width;
    clip_view->viewport_aspect.f[1] = clip_view->scr_y / clip_view->half_height;
    clip_view->viewport_aspect.f[2] = 1.0f;
    clip_view->viewport_aspect.f[3] = 1.0f;
    clip_view->inverse_viewport_aspect.f[0] = 1.0f / clip_view->viewport_aspect.f[0];
    clip_view->inverse_viewport_aspect.f[1] = 1.0f / clip_view->viewport_aspect.f[1];
    clip_view->inverse_viewport_aspect.f[2] = 1.0f;
    clip_view->inverse_viewport_aspect.f[3] = 1.0f;
    clip_view->fog_color = *(s32 *)&clip_view->fog_far_int;
    clip_view->tagControl = 0x103E4000;
    clip_view->tagRegisters = 0xE;
    clip_view->tagHigh = 0;

    clip_view->gif[0].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[0].i[1] = 0x303E4000;
    clip_view->gif[0].i[2] = 0x412;
    clip_view->gif[0].i[3] = 0x303EC000;
    clip_view->gif[1].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[1].i[1] = 0x302E4000;
    clip_view->gif[1].i[2] = 0x412;
    clip_view->gif[1].i[3] = 0x302EC000;
    clip_view->gif[2].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[2].i[1] = 0x20364000;
    clip_view->gif[2].i[2] = 0x41;
    clip_view->gif[2].i[3] = 0;
    clip_view->gif[3].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[3].i[1] = 0x20264000;
    clip_view->gif[3].i[2] = 0x41;
    clip_view->gif[3].i[3] = 0;
    clip_view->regs[0].q = clip_view->gif[0].q;
    clip_view->regs[1].q = clip_view->viewport_aspect.q;
    clip_view->regs[2].q = clip_view->inverse_screen_scale.q;
    clip_view->regs[3].q = clip_view->screen_scale.q;
    clip_view->regs[4].q = clip_view->screen_bias.q;
    mp_projection_constants.constants[0].q = clip_view->screen_bias.q;
    mp_projection_constants.constants[1].q = clip_view->inverse_screen_scale.q;
    mp_projection_constants.constants[2].q = clip_view->screen_scale.q;
    mp_projection_constants.x = clip_view->viewport_aspect.i[0];
    mp_projection_constants.y = clip_view->viewport_aspect.i[1];
    mp_projection_scale_packet.scale.q = clip_view->screen_scale.q;
    mp_projection_scale_packet.bias.q = clip_view->screen_bias.q;
}
/* localdecomp:end mp_rebuild_projection */

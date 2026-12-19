#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_0027D2E8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027D2E8 */
/* Port of frontbin's func_003873C0 (itself from rac2-decomp's func_0027AB40): the view's
   projection, clip and fog constants. */
typedef int Q_0027D2E8 __attribute__((mode(TI)));
typedef union { Q_0027D2E8 q; f32 f[4]; s32 i[4]; } V_0027D2E8;
typedef struct {
    s32 fog_color; s32 unk4; s32 unk8; s32 unkC;     /* 0x00 */
    V_0027D2E8 regs[5];                               /* 0x10 */
    V_0027D2E8 gif[4];                                /* 0x60 */
    f32 near_clip, far_clip, aspect_x, aspect_y;      /* 0xA0 */
    V_0027D2E8 fov;                                   /* 0xB0 */
    f32 proj[16];                                     /* 0xC0 */
    f32 proj2[16];                                    /* 0x100 */
    f32 proj3[16];                                    /* 0x140 */
    V_0027D2E8 inverse_screen_scale;                  /* 0x180 */
    V_0027D2E8 screen_scale;                          /* 0x190 */
    V_0027D2E8 screen_bias;                           /* 0x1A0 */
    V_0027D2E8 inverse_projection_scale;              /* 0x1B0 */
    V_0027D2E8 viewport_aspect;                       /* 0x1C0 */
    V_0027D2E8 inverse_viewport_aspect;               /* 0x1D0 */
    V_0027D2E8 aspect_scale;                          /* 0x1E0 */
    V_0027D2E8 clip_scale;                            /* 0x1F0 */
    V_0027D2E8 clip_distances;                        /* 0x200 */
    f32 half_width, half_height, scr_x, scr_y;        /* 0x210 */
    f32 fog_mul, fog_add, fog_near_dist, fog_far_dist; /* 0x220 */
    f32 fog_slope, fog_base, fog_near_int, fog_far_int; /* 0x230 */
    u8 pad240[0x28];
    s32 f268;                                         /* 0x268 */
} S_0027D2E8;
typedef struct { s32 pal; u8 pad4[0xA9]; u8 fAD; } P_0027D2E8;
typedef struct { u8 pad[0x28]; s32 mul, max, far_int, near_int; u8 pad38[8]; V_0027D2E8 scale, bias; } F_0027D2E8;
typedef struct { u8 pad[0x10]; s32 mul, far_int, near_int; u8 pad1c[0x44]; V_0027D2E8 constants[3]; u8 pad90[0x10]; s32 x, y; } T_0027D2E8;

extern S_0027D2E8 D_00246000;
extern P_0027D2E8 D_001A5810;
extern s32 D_00241D64;
extern s32 D_00241128;
extern V_0027D2E8 D_002462C0[4];
extern f32 D_00244010[];
extern f32 D_0027AC90[];
extern f32 D_00243150;
__asm__(".extern D_00243150, 16");
extern F_0027D2E8 D_0027A630;
extern F_0027D2E8 D_0027A5E0;
extern T_0027D2E8 D_0027A480;
extern f32 D_00242BE0[4];
extern f32 func_002804C8(f32, f32);
extern f32 func_00280498(f32);
extern void func_0029F780(void);
extern void func_00280180();

void func_0027D2E8(void) {
    S_0027D2E8 *view;
    S_0027D2E8 *clip_view;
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
    if (D_001A5810.pal != 0) {
        D_00246000.fov.f[1] = D_00246000.fov.f[0] * 0.756f;
    } else {
        D_00246000.fov.f[1] = D_00246000.fov.f[0] * 0.775f;
    }
    if (D_001A5810.fAD || (D_00241D64 == 1 && D_00246000.f268 != 0)) {
        D_00246000.fov.f[1] /= 1.3333333f;
    }
    view = &D_00246000;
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
    if (D_00241128 == 2 && view->fov.f[0] < 0.62f)
        horizontal_clip_scale *= 1.15f;
    clip_view = &D_00246000;
    clip_view->aspect_scale.f[2] = 1.0f / clip_view->aspect_x;
    clip_view->aspect_scale.f[3] = 1.0f / clip_view->aspect_y;
    clip_view->clip_scale.f[0] = clip_view->fov.f[2];
    clip_view->clip_scale.f[1] = clip_view->fov.f[3];
    clip_view->clip_scale.f[2] = horizontal_clip_scale;
    clip_view->clip_distances.f[0] = clip_view->far_clip;
    clip_view->clip_distances.f[1] = clip_view->near_clip;
    clip_view->aspect_scale.f[0] = clip_view->aspect_x;
    clip_view->aspect_scale.f[1] = clip_view->aspect_y;
    D_002462C0[0].q = clip_view->fov.q;
    D_002462C0[1].q = clip_view->aspect_scale.q;
    D_002462C0[2].q = clip_view->clip_scale.q;
    D_002462C0[3].q = clip_view->clip_distances.q;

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
    D_00243150 = fog_multiplier;
    D_0027AC90[0] = fog_multiplier;
    D_00244010[0] = fog_multiplier;
    mul_bits = *(s32 *)&clip_view->fog_mul;
    D_0027A480.mul = mul_bits;
    D_0027A480.far_int = far_bits;
    D_0027A480.near_int = near_bits;
    D_0027A5E0.mul = mul_bits;
    D_0027A5E0.far_int = far_bits;
    D_0027A5E0.near_int = near_bits;
    D_0027A630.mul = mul_bits;
    D_0027A630.far_int = far_bits;
    D_0027A630.near_int = near_bits;
    D_0027A5E0.max = 0x437EFFFF;
    D_0027A630.max = 0x437EFFFF;
    func_0029F780();

    near_clip = clip_view->near_clip;
    far_clip = clip_view->far_clip;
    horizontal_fov = clip_view->fov.f[0];
    vertical_fov = clip_view->fov.f[1];
    viewport_width = clip_view->half_width;
    viewport_height = clip_view->half_height;
    projection_fog_multiplier = clip_view->fog_mul;
    D_00242BE0[0] = 0.5f / 210000.0f;
    D_00242BE0[1] = -0.5f / 210000.0f;
    D_00242BE0[2] = 0.5f;
    D_00242BE0[3] = viewport_width / (horizontal_fov * 210000.0f);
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
    clip_view->unk4 = 0x103E4000;
    clip_view->unk8 = 0xE;
    clip_view->unkC = 0;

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
    D_0027A480.constants[0].q = clip_view->screen_bias.q;
    D_0027A480.constants[1].q = clip_view->inverse_screen_scale.q;
    D_0027A480.constants[2].q = clip_view->screen_scale.q;
    D_0027A480.x = clip_view->viewport_aspect.i[0];
    D_0027A480.y = clip_view->viewport_aspect.i[1];
    D_0027A630.scale.q = clip_view->screen_scale.q;
    D_0027A630.bias.q = clip_view->screen_bias.q;
}
/* localdecomp:end func_0027D2E8 */

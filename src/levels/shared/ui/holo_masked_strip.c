#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037BE80 */
#include "vu0.h"
extern vu0_v4 billboard_quad_corners[];
/* Draws a two-pass masked quad in a moby's plane: the first pass writes the mask texture's alpha
   into the frame, the second draws the other texture weighted by it. mask_zoom and texture_zoom
   scale the texture coordinates, texture_turn rotates the second pass's, and a nonzero mode
   mixes it instead of adding it. */
void holo_masked_strip(struct Moby *moby, vu0_v4 *position, s32 mask_texture, s32 texture, u32 colour, f32 size, f32 mask_zoom, f32 texture_zoom, f32 roll, f32 texture_turn, f32 push, s32 mode) {
    extern unsigned long fx_tex0(s32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    struct {
        vu0_v4 v[4];
        u32 colors[4];
        f32 uv[8];
        unsigned long tag, tex, alpha, prim;
    } packet;
    vu0_v4 frame[4];
    vu0_v4 off;
    vu0_v4 roll_matrix[3];
    s32 i;
    f32 *u, *v;
    f32 *pu, *pv;
    unsigned long tex = fx_tex0(mask_texture);
    packet.tex = tex;
    packet.alpha = 0xFF9000000260UL;
    packet.tag = 5;
    packet.prim = 0x800000006AUL;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = colour;
    frame[3] = *position;
    frame[0] = moby->matrix[0];
    frame[1] = moby->matrix[1];
    frame[2] = moby->matrix[2];
    packet.uv[0] = 0; packet.uv[1] = 0; packet.uv[2] = 0; packet.uv[3] = 1;
    packet.uv[4] = 1; packet.uv[5] = 0; packet.uv[6] = 1; packet.uv[7] = 1;
    if (roll != 0.0f) {
        *(vu0_q *)&off = 0;
        off.x = roll;
        mat3_from_euler_vu0(roll_matrix, &off);
        matrix_multiply(frame, frame, roll_matrix);
    }
    {
        f32 inv = 1.0f / mask_zoom;
        f32 *cv, *cu;
        s32 n;
        pu = &packet.uv[0]; pv = &packet.uv[1];
        cv = pv; cu = pu;
        for (n = 3; n >= 0; n--) {
            f32 x = *cu, y = *cv;
            *cu = (x - 0.5f) * inv + 0.5f;
            *cv = (y - 0.5f) * inv + 0.5f;
            cu += 2; cv += 2;
        }
    }
    vec_scale(&off, frame, push);
    vec_add_ab(&frame[3], &frame[3], &off);
    for (i = 0; i < 4; i++) {
        vec_scale(&packet.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&packet.v[i], &packet.v[i], frame);
    }
    packet_set_gs_register(0x47, 0x51001);
    fx_quad_draw(&packet, 0, 0);
    packet.tex = fx_tex0(texture);

    if (mode != 0) packet.prim = 0x8000000054UL;
    else packet.prim = 0x8000000058UL;

    packet.uv[0] = 0; packet.uv[1] = 0; packet.uv[2] = 0; packet.uv[3] = 1;
    packet.uv[4] = 1; packet.uv[5] = 0; packet.uv[6] = 1; packet.uv[7] = 1;
    v = pv; u = pu;
    for (i = 3; i >= 0; i--) {
        f32 x = *u - 0.5f;
        f32 y = *v - 0.5f;
        
        *u = (x * fast_cos(texture_turn) - y * fast_sin(texture_turn)) * (1.0f / texture_zoom) + 0.5f;
        *v = (y * fast_cos(texture_turn) + x * fast_sin(texture_turn)) * (1.0f / texture_zoom) + 0.5f;
        u += 2; v += 2;
    }
    fx_quad_draw(&packet, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_0037BE80 */

/* localdecomp:start func_L01_0037C208 */
extern f32 angle_add(f32, f32);
extern void fx_billboard(u8 *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ u8 *pvars;
} HoloMaskedStripShield;


/* Draws the Holo Shield in flight: six billboards on top of each other, rolling at different
   rates from a phase in its pvars that it advances each call. */
void holo_shield_flight_draw(u8 *shield) {
    struct HoloVars *pvars;

    pvars = ((HoloMaskedStripShield *)shield)->pvars;
    *(f32 *)pvars->unk_10 = angle_add(*(f32 *)pvars->unk_10, DEG_TO_RAD(1.0f));
    fx_billboard(shield + 16, 57, 0x40505050, 1, 0.5f, 0.08f, angle_add(*(f32 *)pvars->unk_10 * 2.5f, 0.0f));
    fx_billboard(shield + 16, 42, 0x207F2040, 1, 0.5f, 0.08f, angle_add(-*(f32 *)pvars->unk_10 * 1.5f, 0.0f));
    fx_billboard(shield + 16, 44, 0x207F2040, 1, 0.5f, 0.08f, angle_add(*(f32 *)pvars->unk_10, 0.0f));
    fx_billboard(shield + 16, 49, 0x20FF7F00, 1, 0.36f, 0.08f, *(f32 *)pvars->unk_10 * 0.5f);
    fx_billboard(shield + 16, 49, 0x0020FF7F, 1, 0.36f, 0.08f, *(f32 *)pvars->unk_10 * -0.5f);
    fx_billboard(shield + 16, 47, 0x507F7F7F, 1, 0.11f, 0.08f, rand_angle());
}
/* localdecomp:end func_L01_0037C208 */

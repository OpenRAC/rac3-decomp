#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/weapons/beam_piece_draw_lod.h"
#include "structs/weapons_types.h"


/* declared by functions of L01_0040A8B8.c, which this file was cut from */
extern s32 colour_lerp(u32 a, u32 b, f32 f);

/* localdecomp:start func_L01_0040B3C0 */
#include "vu0.h"


typedef void (*Fan_0040B3C0)(f32 *dir, f32 *a, f32 *b, f32 lo, f32 hi, f32 *p);
typedef void (*Draw_0040B3C0)(s32 a0, f32 *a1, f32 *a2, f32 f12, s32 a3, s32 t0, s32 t1);

extern u8 camera_position[];
extern f32 vec_distance_squared(void *, void *);
extern void beam_piece_colours(u32 a, u32 b, BeamPieceCorner *items);
extern void beam_piece_corners(f32 *dir, f32 *a, f32 *b, f32 *p, f32 lo, f32 hi);
extern void beam_piece_draw_two_pass(s32 a0, f32 *a1, f32 *a2, f32 f12, s32 a3, s32 t0, s32 t1);
extern void beam_piece_draw(s32 a0, f32 *a1, f32 *a2, s32 a3, s32 t0, s32 t1, f32 f12);

/* Draws one piece of a beam with detail by camera distance: within params' near distance several
   layers, beyond the far distance a single one, and in between the near layers fade out as the
   far one fades in. */
void beam_piece_draw_lod(BeamPieceParams *params, BeamPieceSegment *segment) {
    BeamPieceSegment segment_copy = *segment;
    BeamPieceSegment *seg = &segment_copy;
    f32 start_dist_sq = vec_distance_squared(camera_position, seg->unk_00);
    f32 end_dist_sq = vec_distance_squared(camera_position, seg->p1);
    f32 start_far;
    f32 end_far;
    s32 c0;
    s32 c1;

    if (start_dist_sq < params->r0 * params->r0 && end_dist_sq < params->r0 * params->r0) {
        beam_piece_colours(seg->unk_28, seg->unk_28, (BeamPieceCorner *)params->unk_40);
        ((Fan_0040B3C0)beam_piece_corners)(seg->dir, seg->unk_00, seg->p1, seg->lo, seg->hi, (f32 *)params->unk_40);
        beam_piece_draw_two_pass((s32)params, seg->scroll_a, seg->scroll_b, seg->scale, 1, params->corners_a, params->unk_40);
        beam_piece_colours(seg->c2c, seg->c2c, (BeamPieceCorner *)params->corners_b);
        ((Fan_0040B3C0)beam_piece_corners)(seg->dir, seg->unk_00, seg->p1, seg->lo, seg->hi, (f32 *)params->corners_b);
        beam_piece_draw_two_pass((s32)params, seg->scroll_a2, seg->scroll_b2, seg->scale, 0, params->corners_a, params->corners_b);
        ((Fan_0040B3C0)beam_piece_corners)(seg->dir, seg->unk_00, seg->p1, -seg->lo, -seg->hi, (f32 *)params->corners_b);
        beam_piece_draw_two_pass((s32)params, seg->scroll_a2, seg->scroll_b2, seg->scale, 1, params->corners_a, params->corners_b);
        return;
    }
    if (params->r1 * params->r1 < start_dist_sq && params->r1 * params->r1 < end_dist_sq) {
        beam_piece_colours(seg->unk_28, seg->unk_28, (BeamPieceCorner *)params->corners_a);
        ((Fan_0040B3C0)beam_piece_corners)(seg->dir, seg->unk_00, seg->p1, seg->lo, seg->hi, (f32 *)params->corners_a);
        ((Draw_0040B3C0)beam_piece_draw)((s32)params, seg->scroll_a, seg->scroll_b, seg->scale, 1, params->corners_a, params->corners_a);
        return;
    }
    start_far = (sqrt_asm(start_dist_sq) - params->r0) * (1.0f / (params->r1 - params->r0));
    if (start_far > 1.0f) {
        start_far = 1.0f;
    } else if (start_far < 0.0f) {
        start_far = 0.0f;
    }
    end_far = (sqrt_asm(end_dist_sq) - params->r0) * (1.0f / (params->r1 - params->r0));
    if (end_far > 1.0f) {
        end_far = 1.0f;
    } else if (end_far < 0.0f) {
        end_far = 0.0f;
    }
    c0 = colour_lerp(0, seg->unk_28, start_far);
    c1 = colour_lerp(0, seg->unk_28, end_far);
    beam_piece_colours(c0, c1, (BeamPieceCorner *)params->corners_a);
    ((Fan_0040B3C0)beam_piece_corners)(seg->dir, seg->unk_00, seg->p1, seg->lo, seg->hi, (f32 *)params->corners_a);
    ((Draw_0040B3C0)beam_piece_draw)((s32)params, seg->scroll_a, seg->scroll_b, seg->scale, 1, params->corners_a, params->corners_a);
    c0 = colour_lerp(seg->unk_28, 0, start_far);
    c1 = colour_lerp(seg->unk_28, 0, end_far);
    beam_piece_colours(c0, c1, (BeamPieceCorner *)params->unk_40);
    ((Fan_0040B3C0)beam_piece_corners)(seg->dir, seg->unk_00, seg->p1, seg->lo, seg->hi, (f32 *)params->unk_40);
    beam_piece_draw_two_pass((s32)params, seg->scroll_a, seg->scroll_b, seg->scale, 1, params->corners_a, params->unk_40);
    c0 = colour_lerp(seg->c2c, 0, start_far);
    c1 = colour_lerp(seg->c2c, 0, end_far);
    beam_piece_colours(c0, c1, (BeamPieceCorner *)params->corners_b);
    ((Fan_0040B3C0)beam_piece_corners)(seg->dir, seg->unk_00, seg->p1, seg->lo, seg->hi, (f32 *)params->corners_b);
    beam_piece_draw_two_pass((s32)params, seg->scroll_a2, seg->scroll_b2, seg->scale, 0, params->corners_a, params->corners_b);
    ((Fan_0040B3C0)beam_piece_corners)(seg->dir, seg->unk_00, seg->p1, -seg->lo, -seg->hi, (f32 *)params->corners_b);
    beam_piece_draw_two_pass((s32)params, seg->scroll_a2, seg->scroll_b2, seg->scale, 1, params->corners_a, params->corners_b);
}
/* localdecomp:end func_L01_0040B3C0 */

/* localdecomp:start func_L01_0040B858 */
extern W16Params beam_default_params;
extern s32 frame_counter_0040B858;
__asm__(".extern D_L01_001DFB40_0040B858, 16");
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 4");
extern s32 D_001D6430_sda;
__asm__(".extern D_001D6430_sda, 4");
extern s32 D_001D6450_sda;
__asm__(".extern D_001D6450_sda, 4");
extern s32 D_001D6410_sda;
__asm__(".extern D_001D6410_sda, 4");
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 fast_fmod(f32, f32);
extern void packet_set_gs_register(s32, unsigned long);
extern unsigned long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern void vec_scale(void *, void *, f32);

static __inline__ f32 g16(f32 x) {
    return (x * 5.0f + 2.0f) / 6.0f;
}

/* Draws a beam in pieces of bounded length, its width growing while it fades in and shrinking
   while it fades out (state 2, which ends the line), with four texture layers scrolling by the
   frame counter. */
void fx_beam_rings(W16Line *beam, W16Params *params) {
    vu0_v4 dir, cam, side, from, to;
    W16Draw draw;
    W16Vals vals;
    f32 t, width, length, done, first_width, piece, end, next, r;
    s32 elapsed;
    if (!beam->state) return;
    if (!params) params = &beam_default_params;
    if (beam->state == 2) {
        elapsed = frame_counter_0040B858 - beam->time;
        if (elapsed >= params->fadeout) { beam->state = 0; beam->time = 0; return; }
        width = 1.0f - (f32)elapsed / (f32)params->fadeout;
    } else if (beam->time > 0) {
        elapsed = frame_counter - beam->time;
        if (elapsed >= params->fadein) { beam->time = 0; width = 1.0f; }
        else width = (f32)elapsed / (f32)params->fadein * params->fade;
    } else width = 1.0f;
    width = width * params->width;
    first_width = width * params->widthScale;
    vec_sub_ba(&dir, &beam->to, &beam->from);
    length = vec_length(&dir);
    done = 0.0f;
    vec_set_length(&dir, &dir, 1.0f);
    vec_sub_ba(&cam, camera_position, &beam->from);
    vec3_cross(&side, &cam, &dir);
    vec_set_length(&side, &side, 1.0f);
    if (!params->unk_40) params->unk_40 = &D_001D6430_sda;
    if (!params->unk_44) params->unk_44 = &D_001D6450_sda;
    if (!params->unk_48) params->unk_48 = &D_001D6410_sda;
    r = fast_fmod((f32)frame_counter_0040B858, g16(1.0f / params->p0));
    t = g16(1.0f / params->p1);
    vals.v[1] = r / g16(1.0f / params->p0) - 8.0f;
    r = fast_fmod((f32)frame_counter_0040B858, t);
    t = g16(1.0f / (params->p0 * params->p2));
    vals.v[0] = r / g16(1.0f / params->p1) - 8.0f;
    r = fast_fmod((f32)frame_counter_0040B858, t);
    t = g16(1.0f / (params->p1 * params->p3));
    vals.v[3] = r / g16(1.0f / (params->p0 * params->p2)) - 8.0f;
    r = fast_fmod((f32)frame_counter_0040B858, t);
    t = r / g16(1.0f / (params->p1 * params->p3)) - 8.0f;
    draw.a = &from; draw.b = &to; draw.cross = &side;
    draw.width = width; draw.other = width;
    draw.f0 = &vals.v[0]; draw.f1 = &vals.v[1]; draw.f2 = &vals.v[2]; draw.f3 = &vals.v[3];
    draw.unk_28 = params->a; draw.b2c = params->b;
    vals.v[2] = t;
    packet_set_gs_register(8, 0);
    packet_set_gs_register(20, 0xff9000000260UL);
    packet_set_gs_register(71, 0x513f1);
    packet_set_gs_register(6, fx_tex0(params->texture));
    fx_strip_vu1_setup();
    if (params->first > 0.0f) {
        piece = params->first;
        if (length < piece) piece = length;
        from = beam->from;
        vec_scale(&to, &dir, piece);
        done = piece + done;
        vec_add_ab(&to, &to, &beam->from);
        draw.width = first_width; draw.length = piece;
        beam_piece_draw_lod((BeamPieceParams *)params, (BeamPieceSegment *)&draw);
        draw.width = width;
    }
    while (done < length - 0.05f) {
        piece = length - done;
        if (params->step * (f32)params->count < piece) piece = params->step * (f32)params->count;
        vec_scale(&from, &dir, done);
        next = done + piece;
        vec_add_ab(&from, &from, &beam->from);
        vec_scale(&to, &dir, next);
        done = next;
        vec_add_ab(&to, &to, &beam->from);
        draw.length = piece;
        beam_piece_draw_lod((BeamPieceParams *)params, (BeamPieceSegment *)&draw);
    }
    packet_set_gs_register(71, 0x5360b);
}
/* localdecomp:end func_L01_0040B858 */

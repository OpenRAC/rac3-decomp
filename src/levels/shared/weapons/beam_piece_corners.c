#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/weapons/beam_piece_corners.h"

typedef struct {
    f32 value;
    s32 pad;
} BeamPieceCorner;


/* localdecomp:start func_L01_0040AF60 */
extern s32 game_mode_current[];

/* Returns 1 when the current game mode is 0 (probably normal play). */
s32 game_mode_is_normal(void) {
    return game_mode_current[0] == 0;
}
/* localdecomp:end func_L01_0040AF60 */

/* localdecomp:start func_L01_0040AF70 */
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern void vec_scale(f32 *, f32 *, f32);
extern f32 beam_corner_x[];
extern f32 beam_corner_y[];
extern f32 beam_corner_z[];

/* Builds the four corners of a beam piece between a and b: corner i lies at fraction corners[2i]
   along it and is offset along dir by the width there (lo to hi), to the side given by p[2i+1]. */
void beam_piece_corners(f32 *dir, f32 *a, f32 *b, f32 *corners, f32 lo, f32 hi) {
    s32 i;
    f32 center[4];
    f32 side_offset[4];
    f32 t;

    for (i = 0; i < 4; i++) {
        vec3_lerp(center, a, b, corners[i * 2]);
        t = corners[i * 2 + 1] - 0.5f;
        vec_scale(side_offset, dir, (lo + (hi - lo) * corners[i * 2]) * (t + t));
        beam_corner_x[i * 3] = center[0] + side_offset[0];
        beam_corner_y[i * 3] = center[1] + side_offset[1];
        beam_corner_z[i * 3] = center[2] + side_offset[2];
    }
}
/* localdecomp:end func_L01_0040AF70 */

/* localdecomp:start func_L01_0040B0B0 */
extern u8 beam_corner_u[];
extern u8 beam_corner_v[];

/* Writes the texture coordinates of a beam piece length long, starting at *u_start and repeating
   every params +0x30 units, and returns the fractional part of the end coordinate so the next
   piece can continue. */
f32 beam_piece_uvs(s32 params, f32 length, f32 *u_start, s32 corners) {
    u8 *o = (u8 *)params;
    f32 *corner = (f32 *)corners;
    f32 u_end = *u_start - length * (1.0f / *(f32 *)(o + 0x30));
    f32 *v_out = (f32 *)beam_corner_v;
    f32 *u_out = (f32 *)beam_corner_u;
    s32 i;

    for (i = 3; i >= 0; i--) {
        *u_out = *u_start + (u_end - *u_start) * corner[0];
        u_out += 2;
        *v_out = corner[1];
        corner += 2;
        v_out += 2;
    }
    return u_end - (f32)(s32)u_end;
}
/* localdecomp:end func_L01_0040B0B0 */

/* localdecomp:start func_L01_0040B138 */

extern u32 D_L01_001DBCA0;
extern s32 beam_corner_colours[];

extern s32 colour_lerp(u32 a, u32 b, f32 f);

/* Sets the four corner colors of a beam piece by blending from start_colour to end_colour at
   each corner's fraction; an alpha above 0x80 in either sets bit 0 of D_L01_001DBCA0. */
void beam_piece_colours(u32 start_colour, u32 end_colour, BeamPieceCorner *corners) {
    s32 i;
    if ((start_colour & 0xFF000000) > 0x80000000 || (end_colour & 0xFF000000) > 0x80000000) {
        D_L01_001DBCA0 |= 1;
    }
    for (i = 0; i < 4; i++) {
        beam_corner_colours[i] = colour_lerp(start_colour, end_colour, corners[i].value);
    }
}
/* localdecomp:end func_L01_0040B138 */

/* localdecomp:start func_L01_0040B1F0 */
extern u8 beam_corner_x_0040B1F0;
extern u8 beam_corner_colours_0040B1F0;
extern u8 beam_corner_u_0040B1F0;
__asm__(".extern D_L01_001DFA60_0040B1F0, 48");
__asm__(".extern D_L01_001DFA90_0040B1F0, 16");
__asm__(".extern D_L01_001DFAA0_0040B1F0, 32");
extern f32 beam_piece_uvs(s32 a0, f32 f12, f32 *a1, s32 a2);
extern void packet_set_gs_register(s32 a0, long a1);
extern void fx_strip(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 t0);

/* Draws the current beam piece in two passes with different blend modes, each with its own
   scroll and corner set; unless keep_scroll is 0, stores the advanced scroll values. */
void beam_piece_draw_two_pass(s32 params, f32 *scroll_a, f32 *scroll_b, f32 length, s32 keep_scroll, s32 corners_a, s32 corners_b) {
    f32 next_scroll;
    packet_set_gs_register(66, 0x800000006AUL);
    next_scroll = ((f32 (*)(s32, f32 *, f32, s32))beam_piece_uvs)(params, scroll_a, length, corners_a);
    if (keep_scroll != 0) {
        *scroll_a = next_scroll;
    }
    fx_strip(4, &beam_corner_x_0040B1F0, &beam_corner_colours_0040B1F0, &beam_corner_u_0040B1F0, 1);
    packet_set_gs_register(66, 0x8000000058UL);
    next_scroll = ((f32 (*)(s32, f32 *, f32, s32))beam_piece_uvs)(params, scroll_b, length, corners_b);
    if (keep_scroll != 0) {
        *scroll_b = next_scroll;
    }
    fx_strip(4, &beam_corner_x_0040B1F0, &beam_corner_colours_0040B1F0, &beam_corner_u_0040B1F0, 1);
}
/* localdecomp:end func_L01_0040B1F0 */

/* localdecomp:start func_L01_0040B300 */
extern s32 beam_corner_colours[];
extern f32 beam_corner_x[];
extern u8 beam_corner_u[];
extern f32 beam_piece_uvs(s32 a0, f32 f12, f32 *a1, s32 a2);
extern void packet_set_gs_register(s32 a0, long a1);
extern void fx_strip(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 t0);
/* Draws the current beam piece once with blend 0x8000000048, using the second coordinate set;
   both scroll values are advanced and, when keep_scroll is not 0, stored. */
void beam_piece_draw(s32 params, f32 *scroll_a, f32 *scroll_b, s32 keep_scroll, s32 corners_a, s32 corners_b, f32 length) {
    f32 next_scroll;
    next_scroll = beam_piece_uvs(params, length, scroll_a, corners_a);
    if (keep_scroll != 0) {
        *scroll_a = next_scroll;
    }
    packet_set_gs_register(66, 0x8000000048UL);
    next_scroll = beam_piece_uvs(params, length, scroll_b, corners_b);
    if (keep_scroll != 0) {
        *scroll_b = next_scroll;
    }
    fx_strip(4, ((u8 *)&beam_corner_x), ((u8 *)&beam_corner_colours), beam_corner_u, 1);
}
/* localdecomp:end func_L01_0040B300 */

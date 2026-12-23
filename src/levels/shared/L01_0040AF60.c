#include "common.h"

typedef struct {
    f32 value;
    s32 pad;
} Item_408D28;


/* localdecomp:start func_L01_0040AF60 */
extern s32 D_L01_001D6694[];

/* Returns 1 when the current game mode is 0 (probably normal play). */
s32 func_L01_0040AF60(void) {
    return D_L01_001D6694[0] == 0;
}
/* localdecomp:end func_L01_0040AF60 */

/* localdecomp:start func_L01_0040AF70 */
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern void func_0038CE20(f32 *, f32 *, f32);
extern f32 D_L01_001DFA60[];
extern f32 D_L01_001DFA64[];
extern f32 D_L01_001DFA68[];

/* Builds the four corners of a beam piece between a and b: corner i lies at fraction corners[2i]
   along it and is offset along dir by the width there (lo to hi), to the side given by p[2i+1]. */
void func_L01_0040AF70(f32 *dir, f32 *a, f32 *b, f32 *corners, f32 lo, f32 hi) {
    s32 i;
    f32 center[4];
    f32 side_offset[4];
    f32 t;

    for (i = 0; i < 4; i++) {
        func_0038CDF8(center, a, b, corners[i * 2]);
        t = corners[i * 2 + 1] - 0.5f;
        func_0038CE20(side_offset, dir, (lo + (hi - lo) * corners[i * 2]) * (t + t));
        D_L01_001DFA60[i * 3] = center[0] + side_offset[0];
        D_L01_001DFA64[i * 3] = center[1] + side_offset[1];
        D_L01_001DFA68[i * 3] = center[2] + side_offset[2];
    }
}
/* localdecomp:end func_L01_0040AF70 */

/* localdecomp:start func_L01_0040B0B0 */
extern u8 D_L01_001DFAA0[];
extern u8 D_L01_001DFAA4[];

/* Writes the texture coordinates of a beam piece length long, starting at *u_start and repeating
   every params +0x30 units, and returns the fractional part of the end coordinate so the next
   piece can continue. */
f32 func_L01_0040B0B0(s32 params, f32 length, f32 *u_start, s32 corners) {
    u8 *o = (u8 *)params;
    f32 *corner = (f32 *)corners;
    f32 u_end = *u_start - length * (1.0f / *(f32 *)(o + 0x30));
    f32 *v_out = (f32 *)D_L01_001DFAA4;
    f32 *u_out = (f32 *)D_L01_001DFAA0;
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
extern s32 D_L01_001DFA90[];

extern s32 func_0038DBD8(u32 a, u32 b, f32 f);

/* Sets the four corner colors of a beam piece by blending from start_colour to end_colour at
   each corner's fraction; an alpha above 0x80 in either sets bit 0 of D_L01_001DBCA0. */
void func_L01_0040B138(u32 start_colour, u32 end_colour, Item_408D28 *corners) {
    s32 i;
    if ((start_colour & 0xFF000000) > 0x80000000 || (end_colour & 0xFF000000) > 0x80000000) {
        D_L01_001DBCA0 |= 1;
    }
    for (i = 0; i < 4; i++) {
        D_L01_001DFA90[i] = func_0038DBD8(start_colour, end_colour, corners[i].value);
    }
}
/* localdecomp:end func_L01_0040B138 */

/* localdecomp:start func_L01_0040B1F0 */
extern u8 D_L01_001DFA60_0040B1F0;
extern u8 D_L01_001DFA90_0040B1F0;
extern u8 D_L01_001DFAA0_0040B1F0;
__asm__(".extern D_L01_001DFA60_0040B1F0, 48");
__asm__(".extern D_L01_001DFA90_0040B1F0, 16");
__asm__(".extern D_L01_001DFAA0_0040B1F0, 32");
extern f32 func_L01_0040B0B0(s32 a0, f32 f12, f32 *a1, s32 a2);
extern void func_003A9440(s32 a0, long a1);
extern void func_003D3A24(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 t0);

/* Draws the current beam piece in two passes with different blend modes, each with its own
   scroll and corner set; unless keep_scroll is 0, stores the advanced scroll values. */
void func_L01_0040B1F0(s32 params, f32 *scroll_a, f32 *scroll_b, f32 length, s32 keep_scroll, s32 corners_a, s32 corners_b) {
    f32 next_scroll;
    func_003A9440(66, 0x800000006AUL);
    next_scroll = ((f32 (*)(s32, f32 *, f32, s32))func_L01_0040B0B0)(params, scroll_a, length, corners_a);
    if (keep_scroll != 0) {
        *scroll_a = next_scroll;
    }
    func_003D3A24(4, &D_L01_001DFA60_0040B1F0, &D_L01_001DFA90_0040B1F0, &D_L01_001DFAA0_0040B1F0, 1);
    func_003A9440(66, 0x8000000058UL);
    next_scroll = ((f32 (*)(s32, f32 *, f32, s32))func_L01_0040B0B0)(params, scroll_b, length, corners_b);
    if (keep_scroll != 0) {
        *scroll_b = next_scroll;
    }
    func_003D3A24(4, &D_L01_001DFA60_0040B1F0, &D_L01_001DFA90_0040B1F0, &D_L01_001DFAA0_0040B1F0, 1);
}
/* localdecomp:end func_L01_0040B1F0 */

/* localdecomp:start func_L01_0040B300 */
extern s32 D_L01_001DFA90[];
extern f32 D_L01_001DFA60[];
extern u8 D_L01_001DFAA0[];
extern f32 func_L01_0040B0B0(s32 a0, f32 f12, f32 *a1, s32 a2);
extern void func_003A9440(s32 a0, long a1);
extern void func_003D3A24(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 t0);
/* Draws the current beam piece once with blend 0x8000000048, using the second coordinate set;
   both scroll values are advanced and, when keep_scroll is not 0, stored. */
void func_L01_0040B300(s32 params, f32 *scroll_a, f32 *scroll_b, s32 keep_scroll, s32 corners_a, s32 corners_b, f32 length) {
    f32 next_scroll;
    next_scroll = func_L01_0040B0B0(params, length, scroll_a, corners_a);
    if (keep_scroll != 0) {
        *scroll_a = next_scroll;
    }
    func_003A9440(66, 0x8000000048UL);
    next_scroll = func_L01_0040B0B0(params, length, scroll_b, corners_b);
    if (keep_scroll != 0) {
        *scroll_b = next_scroll;
    }
    func_003D3A24(4, ((u8 *)&D_L01_001DFA60), ((u8 *)&D_L01_001DFA90), D_L01_001DFAA0, 1);
}
/* localdecomp:end func_L01_0040B300 */

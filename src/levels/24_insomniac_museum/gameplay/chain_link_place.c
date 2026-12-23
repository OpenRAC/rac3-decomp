#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/single/d_l24_001e2180.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L24_0034C618 */
extern void moby_joint_matrix(char *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_anim_advance(char *);
extern void moby_update_bounds(char *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(char *);

/* Puts an arm link at the given position and turns it to line up with a joint of the previous
   link; bits of flags negate the joint's axes. The link copies the previous link's hidden state. */
void chain_link_place(char *parent, char *link, s32 joint, u128_t *position, s32 flags)
{
    u128_t work[5];
    f32 *values = (f32 *)work;
    f32 dist;
    char *link_position;

    work[0] = *position;
    moby_joint_matrix(parent, joint, &values[4]);
    link_position = link + 0x10;
    *(u128_t *)(link + 0x10) = work[0];
    if (flags & 1) {
        vec_scale(&values[4], &values[4], -1.0f);
    }
    if (flags & 2) {
        vec_scale(&values[8], &values[8], -1.0f);
    }
    if (flags & 4) {
        vec_scale(&values[12], &values[12], -1.0f);
    }
    moby_anim_advance(link);
    if ((*(u16 *)(link + 0x34) & 4) == 0) {
        moby_update_bounds(link);
    }
    *(f32 *)(link + 0xF8) = fast_atan2(values[16] - *(f32 *)(link + 0x10), values[17] - *(f32 *)(link + 0x14));
    *(f32 *)(link + 0xF8) = angle_add(*(f32 *)(link + 0xF8), 3.1415927f);
    dist = vec_distance_xy(link_position, &values[16]);
    *(f32 *)(link + 0xF4) = fast_atan2(dist, values[18] - *(f32 *)(link + 0x18));
    *(f32 *)(link + 0xF0) = 1.5707964f;
    mat3_from_euler_vu0(link + 0xC0, link + 0xF0);
    refresh_moby_spatial_bounds_from_basis(link);
    if (*(u16 *)(parent + 0x34) & 1) {
        *(u16 *)(link + 0x34) |= 0x41;
    } else {
        *(u16 *)(link + 0x34) &= 0xFFBE;
    }
    *(u16 *)(link + 0x34) |= 6;
}
/* localdecomp:end func_L24_0034C618 */

/* localdecomp:start func_L24_0034C7A8 */
extern void moby_point_position(void *, s32, void *);
extern void chain_beam_segment_draw(void *, void *, void *);

/* Draw callback of the chain-arm walker: scrolls the beam texture and draws a beam between each
   pair of neighboring links of both arms. */
void chain_arms_draw(u8 *moby) {
    u8 from[16];
    u8 to[16];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 j;
    void **left_links;
    void **right_links;
    f32 scroll;

    scroll = *(f32 *)(pvars + 0x580) + 0.1f;
    *(f32 *)(pvars + 0x580) = scroll;
    if (scroll >= 4.0f) {
        *(f32 *)(pvars + 0x580) = scroll - 4.0f;
    }
    left_links = (void **)(pvars + 0x540);
    right_links = (void **)(pvars + 0x560);
    for (i = 1; i < 5; i++) {
        moby_point_position(left_links[i - 1], 0, from);
        moby_point_position(left_links[i], 1, to);
        chain_beam_segment_draw(moby, from, to);
    }
    for (j = 1; j < 5; j++) {
        moby_point_position(right_links[j - 1], 0, from);
        moby_point_position(right_links[j], 1, to);
        chain_beam_segment_draw(moby, from, to);
    }
}
/* localdecomp:end func_L24_0034C7A8 */

/* localdecomp:start func_L24_0034C8D0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_34C8D0;
typedef struct { f32 u, v; } BeamTexCoord;
typedef struct { V_34C8D0 p[4]; s32 c[4]; BeamTexCoord uv[4]; } BeamQuad;
__asm__(".extern D_L24_001DD3A8, 4");
__asm__(".extern D_L24_001DD3AC, 4");
__asm__(".extern D_L24_001DD3B0, 4");
__asm__(".extern D_L24_001DD3B4, 4");
extern s32 chain_beam_color;
extern s32 chain_beam_core_color;
extern f32 chain_beam_from_width;
extern f32 chain_beam_to_width;
extern V_34C8D0 camera_position;
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Returns the VU0 difference of the two vectors (vec_sub_ba). */
static __inline__ V_34C8D0 vsub_34C8D0(V_34C8D0 *a, V_34C8D0 *b) {
    V_34C8D0 result;
    vec_sub_ba(&result, a, b);
    return result;
}

/* Returns the VU0 sum of the two vectors (vec_add_ba). */
static __inline__ V_34C8D0 vadd_34C8D0(V_34C8D0 *a, V_34C8D0 *b) {
    V_34C8D0 result;
    vec_add_ba(&result, a, b);
    return result;
}

/* Draws one beam segment between two points as two camera-facing textured strips, the second
   half as wide in its own color, with the texture scrolled by pvars+0x580. */
void chain_beam_segment_draw(void *moby, void *start, void *end) {
    V_34C8D0 from = *(V_34C8D0 *)start;
    V_34C8D0 to = *(V_34C8D0 *)end;
    BeamQuad quad;
    char buf[32];
    V_34C8D0 from_side;
    V_34C8D0 to_side;
    V_34C8D0 along;
    V_34C8D0 *from_ptr = &from;
    V_34C8D0 *to_ptr = &to;
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    s32 color;
    s32 i;

    fx_quad_setup(&quad, 0xE, 1, 0x80);
    color = chain_beam_color;
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= *(f32 *)(pvars + 0x580);
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&along, from_ptr, to_ptr);
    vec_set_length(&along, &along, 1.0f);
    vec_sub_ba(&from_side, from_ptr, &camera_position);
    vec_sub_ba(&to_side, to_ptr, &camera_position);
    vec3_cross(&from_side, &from_side, &along);
    vec_set_length(&from_side, &from_side, chain_beam_from_width);
    vec3_cross(&to_side, &to_side, &along);
    vec_set_length(&to_side, &to_side, chain_beam_to_width);
    {
        quad.p[0] = vsub_34C8D0(from_ptr, &from_side);
    }
    {
        quad.p[1] = vadd_34C8D0(from_ptr, &from_side);
    }
    {
        quad.p[2] = vsub_34C8D0(to_ptr, &to_side);
    }
    {
        quad.p[3] = vadd_34C8D0(to_ptr, &to_side);
    }
    fx_quad_draw(&quad, 0, 0);

    fx_quad_setup(&quad, 0xE, 1, 0x80);
    color = chain_beam_core_color;
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= *(f32 *)(pvars + 0x580);
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&along, from_ptr, to_ptr);
    vec_set_length(&along, &along, 1.0f);
    vec_sub_ba(&from_side, from_ptr, &camera_position);
    vec_sub_ba(&to_side, to_ptr, &camera_position);
    vec3_cross(&from_side, &from_side, &along);
    vec_set_length(&from_side, &from_side, chain_beam_from_width * 0.5f);
    vec3_cross(&to_side, &to_side, &along);
    vec_set_length(&to_side, &to_side, chain_beam_to_width * 0.5f);
    {
        quad.p[0] = vsub_34C8D0(from_ptr, &from_side);
    }
    {
        quad.p[1] = vadd_34C8D0(from_ptr, &from_side);
    }
    {
        quad.p[2] = vsub_34C8D0(to_ptr, &to_side);
    }
    {
        quad.p[3] = vadd_34C8D0(to_ptr, &to_side);
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L24_0034C8D0 */

/* localdecomp:start func_L24_0034CCA0 */
void timer_tick(s32);
void timer_tick_short(s32);

/* Ticks the two timers at pvars+0x4B0 and +0x4B4 and counts frames in moby+0x96, stopping at
   0xFFFF. */
void chain_arm_walker_tick_timers(void *moby) {
    s32 pvars;
    u16 frames;

    pvars = *(s32 *)((u8 *)moby + 0x68);
    timer_tick(pvars + 0x4B0);
    timer_tick_short(pvars + 0x4B4);
    frames = *(u16 *)((u8 *)moby + 0x96);
    if (frames <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L24_0034CCA0 */

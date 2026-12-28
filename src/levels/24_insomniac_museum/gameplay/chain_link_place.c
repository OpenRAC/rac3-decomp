#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/single/d_l24_001e2180.h"
#include "pvars/insomniac_museum.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"


/* localdecomp:start func_L24_0034C618 */
extern void moby_joint_matrix(char *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_anim_advance(struct Moby *);
extern void moby_update_bounds(struct Moby *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(struct Moby *);

/* Puts an arm link at the given position and turns it to line up with a joint of the previous
   link; bits of flags negate the joint's axes. The link copies the previous link's hidden state. */
void chain_link_place(struct Moby *parent, struct Moby *link, s32 joint, vu0_q *position, s32 flags)
{
    vu0_q work[5];
    struct ChainLinkPlaceValues *values = (struct ChainLinkPlaceValues *)work;
    f32 dist;
    char *link_position;

    work[0] = *position;
    moby_joint_matrix(parent, joint, &values->unk_10.x);
    link_position = &link->position;
    *(vu0_q *)&link->position = work[0];
    if (flags & 1) {
        vec_scale(&values->unk_10.x, &values->unk_10.x, -1.0f);
    }
    if (flags & 2) {
        vec_scale(&values->unk_20.x, &values->unk_20.x, -1.0f);
    }
    if (flags & 4) {
        vec_scale(&values->unk_30.x, &values->unk_30.x, -1.0f);
    }
    moby_anim_advance(link);
    if ((link->mode_flags & 4) == 0) {
        moby_update_bounds(link);
    }
    link->rotation.z = fast_atan2(values->unk_40.x - link->position.x, values->unk_40.y - link->position.y);
    link->rotation.z = angle_add(link->rotation.z, DEG_TO_RAD(180.0f));
    dist = vec_distance_xy(link_position, &values->unk_40.x);
    link->rotation.y = fast_atan2(dist, values->unk_40.z - link->position.z);
    link->rotation.x = DEG_TO_RAD(90.0f);
    mat3_from_euler_vu0(link->matrix, &link->rotation);
    refresh_moby_spatial_bounds_from_basis(link);
    if (parent->mode_flags & 1) {
        link->mode_flags |= 0x41;
    } else {
        link->mode_flags &= 0xFFBE;
    }
    link->mode_flags |= 6;
}
/* localdecomp:end func_L24_0034C618 */

/* localdecomp:start func_L24_0034C7A8 */
extern void moby_point_position(void *, s32, void *);
extern void chain_beam_segment_draw(struct Moby *, void *, void *);

/* Draw callback of the chain-arm walker: scrolls the beam texture and draws a beam between each
   pair of neighboring links of both arms. */
void chain_arms_draw(struct Moby *moby) {
    u8 from[16];
    u8 to[16];
    struct ChainL24Vars *pvars = moby->pvar;
    s32 i;
    s32 j;
    void **left_links;
    void **right_links;
    f32 scroll;

    scroll = pvars->scroll + 0.1f;
    pvars->scroll = scroll;
    if (scroll >= 4.0f) {
        pvars->scroll = scroll - 4.0f;
    }
    left_links = (void **)&pvars->unk_00[1344];
    right_links = (void **)&pvars->unk_00[1376];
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
typedef struct {
    /* 0x00 */ f32 u, v;
} BeamTexCoord;
typedef struct {
    /* 0x00 */ vu0_v4 p[4];
    /* 0x40 */ s32 c[4];
    /* 0x50 */ BeamTexCoord uv[4];
} BeamQuad;
__asm__(".extern D_L24_001DD3A8, 4");
__asm__(".extern D_L24_001DD3AC, 4");
__asm__(".extern D_L24_001DD3B0, 4");
__asm__(".extern D_L24_001DD3B4, 4");
extern s32 chain_beam_color;
extern s32 chain_beam_core_color;
extern f32 chain_beam_from_width;
extern f32 chain_beam_to_width;
extern vu0_v4 camera_position;
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Returns the VU0 difference of the two vectors (vec_sub_ba). */
static __inline__ vu0_v4 vsub_34C8D0(vu0_v4 *a, vu0_v4 *b) {
    vu0_v4 result;
    vec_sub_ba(&result, a, b);
    return result;
}

/* Returns the VU0 sum of the two vectors (vec_add_ba). */
static __inline__ vu0_v4 vadd_34C8D0(vu0_v4 *a, vu0_v4 *b) {
    vu0_v4 result;
    vec_add_ba(&result, a, b);
    return result;
}

/* Draws one beam segment between two points as two camera-facing textured strips, the second
   half as wide in its own color, with the texture scrolled by pvars+0x580. */
void chain_beam_segment_draw(struct Moby *moby, void *start, void *end) {
    vu0_v4 from = *(vu0_v4 *)start;
    vu0_v4 to = *(vu0_v4 *)end;
    BeamQuad quad;
    char buf[32];
    vu0_v4 from_side;
    vu0_v4 to_side;
    vu0_v4 along;
    vu0_v4 *from_ptr = &from;
    vu0_v4 *to_ptr = &to;
    struct ChainL24Vars *pvars = moby->pvar;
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
        quad.uv[i].u -= pvars->scroll;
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
        quad.uv[i].u -= pvars->scroll;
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
void chain_arm_walker_tick_timers(struct Moby *moby) {
    s32 pvars;
    u16 frames;

    pvars = (s32)moby->pvar;
    timer_tick(pvars + 0x4B0);
    timer_tick_short(pvars + 0x4B4);
    frames = moby->state_time;
    if (frames <= 0xFFFEU) {
        moby->state_time = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L24_0034CCA0 */

#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/variants/levels/shared/weapons/tracer_shot_update.h"
#include "vu0.h"

/* localdecomp:start func_L05_003CA628 */
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void tracer_impact_debris(void *);
extern void tracer_impact_embers(void *);
extern void draw_callback_add(void *, void *);
extern void tracer_shot_draw(u8 *);
extern u8 triple_beam_aim_offset_from[8];
extern u8 *coll_hit_moby[];
extern vu0_q collision_hit_point[];

/* Writes v set to length s into d. */
static __inline__ void scale_003CA628(void *out, void *in, f32 length) {
    vec_set_length(out, in, length);
}

/* Update for a fast shot moby. It moves by its velocity and looks ahead for a collision; on the
   first hit it records the point and the frames left to reach it, and spawns impact effects. It
   is removed when its timer runs out or it leaves the world bounds. */
void tracer_shot_update(u8 *moby) {
    vu0_v4 previous_position;
    vu0_v4 segment_end;
    vu0_q damage[3];
    u8 *pvars;
    u8 *hit_moby;
    s32 hit_found;
    f32 frames;

    previous_position = *(vu0_v4 *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (moby_state_entered(moby) == 0) {
            vec_add_ab(moby + 0x10, moby + 0x10, pvars);
        }
        if (timer_tick(pvars + 0x24)) {
            moby_remove(moby);
            return;
        }
        if (*(s32 *)(pvars + 0x30) == 0) {
            if (vec_length(pvars) > *(f32 *)(pvars + 0x20)) {
                vec_add_ab(&segment_end, moby + 0x10, pvars);
            } else {
                scale_003CA628(&segment_end, pvars, *(f32 *)(pvars + 0x20));
                vec_add_ab(&segment_end, &segment_end, moby + 0x10);
            }
            damage_info_fill(damage, moby, 0x10001, *(f32 *)(pvars + 0x34), triple_beam_aim_offset_from);
            moby_list_coll_on();
            hit_found = coll_line(moby + 0x10, &segment_end, 16, moby, damage);
            if (hit_found && (hit_moby = coll_hit_moby[0]) && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
            moby_list_coll_off();
            if (hit_found) {
                *(s32 *)(pvars + 0x30) = 1;
                *(vu0_q *)(pvars + 0x10) = collision_hit_point[0];
                frames = vec_distance(moby + 0x10, pvars + 0x10);
                frames = frames / vec_length(pvars);
                *(s32 *)(pvars + 0x24) = ((s32)frames * 5 + 2) / 6;
                *(f32 *)(pvars + 0x28) = 1.0f / (f32)*(s32 *)(pvars + 0x24);
                if (*(u8 **)((u8 *)collision_hit_point - 8) == 0) {
                    tracer_impact_debris(moby);
                } else {
                    tracer_impact_embers(pvars + 0x10);
                }
            }
        }
        draw_callback_add(tracer_shot_draw, moby);
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
        *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
        *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L05_003CA628 */

/* localdecomp:start func_L05_003CA8F0 */
__asm__(".extern D_L05_001DEDF8, 4");
__asm__(".extern D_L05_001DEDFC, 4");
__asm__(".extern D_L05_001DEE00, 4");
__asm__(".extern D_L05_001DEE04, 4");
__asm__(".extern D_L05_001DEE08, 4");
__asm__(".extern D_L05_001DEE0C, 4");
__asm__(".extern D_L05_001DEE10, 4");
__asm__(".extern D_L05_001DEE14, 4");
__asm__(".extern D_L05_001DEE18, 4");
typedef struct {
    vu0_v4 p[4];
    u32 col[4];
    f32 uv[8];
    u8 pad70[0x20];
} TracerShotQuad;
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern vu0_v4 view_position;
extern s32 tracer_shot_beam_red;
extern s32 tracer_shot_beam_green;
extern s32 tracer_shot_beam_blue;
extern s32 tracer_shot_beam_alpha;
extern f32 tracer_shot_end_fraction;
extern s32 tracer_shot_glow_red;
extern s32 tracer_shot_glow_green;
extern s32 tracer_shot_glow_blue;
extern s32 tracer_shot_glow_alpha;

/* Draw callback for the shot: builds a camera-facing strip from it to its hit point (or ahead
   along its velocity) and draws it as two layers of textured quads that fade with the time left. */
void tracer_shot_draw(u8 *moby) {
    TracerShotQuad quad;
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 along;
    vu0_v4 corners[8];
    vu0_v4 from_camera;
    vu0_v4 side;
    vu0_v4 near_point;
    vu0_v4 far_point;
    vu0_v4 mid_point;
    u8 *pvars;
    f32 *uv;
    f32 scroll;
    f32 fade;
    s32 i;
    s32 tail_color;
    u8 state;

    pvars = *(u8 **)(moby + 0x68);
    if (moby == 0) {
        return;
    }
    state = moby[0x20];
    if (state == 0xFE) {
        return;
    }
    if (state == 0xFD) {
        return;
    }
    if (pvars == 0) {
        return;
    }
    start = *(vu0_v4 *)(moby + 0x10);
    if (*(s32 *)(pvars + 0x30) != 0) {
        end = *(vu0_v4 *)(pvars + 0x10);
        vec_sub_ab(&along, &end, &start);
    } else {
        vec_set_length(&along, pvars, *(f32 *)(pvars + 0x20));
        vec_add_ab(&end, &start, &along);
    }
    fade = (f32)*(s32 *)(pvars + 0x24) * *(f32 *)(pvars + 0x28);

    fx_quad_setup(&quad, 0x17, 0, 0x80);
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.col[1] = ((s32)(fade * 64.0f) << 24) | 0x108080;
    quad.col[0] = ((s32)(fade * 64.0f) << 24) | 0x108080;
    quad.col[3] = ((s32)(fade * 64.0f) << 24) | 0x101080;
    quad.col[2] = ((s32)(fade * 64.0f) << 24) | 0x101080;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    uv = quad.uv;
    for (i = 3; i >= 0; i--) {
        scroll = *uv - *(f32 *)(pvars + 0x2C);
        *uv = scroll;
        if (scroll <= 7.0f) {
            *uv = scroll + 7.0f;
        }
        uv += 2;
    }
    scroll = *(f32 *)(pvars + 0x2C) + 0.1f;
    *(f32 *)(pvars + 0x2C) = scroll;
    if (4.0f <= scroll) {
        *(f32 *)(pvars + 0x2C) = scroll - 4.0f;
    }

    vec_sub_ab(&from_camera, moby + 0x10, &view_position);
    vec3_cross(&side, &from_camera, &along);
    vec_set_length(&side, &side, 1.0f);
    vec_scale(&near_point, &along, tracer_shot_end_fraction);
    vec_scale(&far_point, &along, 1.0f - tracer_shot_end_fraction);
    vec_scale(&mid_point, &along, 0.5f);
    vec_add_ba(&near_point, &near_point, &start);
    vec_add_ab(&far_point, &far_point, &start);
    vec_add_ab(&mid_point, &mid_point, &start);
    vec_add_ab(&corners[0], &start, &side);
    vec_sub_ba(&corners[1], &start, &side);
    vec_add_ab(&corners[2], &near_point, &side);
    vec_sub_ba(&corners[3], &near_point, &side);
    vec_add_ab(&corners[4], &far_point, &side);
    vec_sub_ba(&corners[5], &far_point, &side);
    vec_add_ab(&corners[6], &end, &side);
    vec_sub_ba(&corners[7], &end, &side);

    quad.p[0] = corners[0];
    quad.p[1] = corners[1];
    quad.p[2] = corners[2];
    quad.p[3] = corners[3];
    quad.col[0] = (tracer_shot_beam_blue << 16) | (tracer_shot_beam_green << 8) | tracer_shot_beam_red;
    quad.col[1] = (tracer_shot_beam_blue << 16) | (tracer_shot_beam_green << 8) | tracer_shot_beam_red;
    quad.col[2] = (tracer_shot_beam_alpha << 24) | (tracer_shot_beam_blue << 16) | (tracer_shot_beam_green << 8) | tracer_shot_beam_red;
    quad.col[3] = (tracer_shot_beam_alpha << 24) | (tracer_shot_beam_blue << 16) | (tracer_shot_beam_green << 8) | tracer_shot_beam_red;
    fx_quad_draw(&quad, 0, 0);

    quad.p[0] = corners[4];
    quad.p[1] = corners[5];
    quad.col[0] = (tracer_shot_beam_alpha << 24) | (tracer_shot_beam_blue << 16) | (tracer_shot_beam_green << 8) | tracer_shot_beam_red;
    quad.col[1] = (tracer_shot_beam_alpha << 24) | (tracer_shot_beam_blue << 16) | (tracer_shot_beam_green << 8) | tracer_shot_beam_red;
    fx_quad_draw(&quad, 0, 0);

    quad.p[2] = corners[6];
    quad.p[3] = corners[7];
    quad.col[2] = (tracer_shot_beam_blue << 16) | (tracer_shot_beam_green << 8) | tracer_shot_beam_red;
    quad.col[3] = (tracer_shot_beam_blue << 16) | (tracer_shot_beam_green << 8) | tracer_shot_beam_red;
    fx_quad_draw(&quad, 0, 0);

    fx_quad_setup(&quad, 0xE, 1, 0x80);
    tail_color = ((s32)(fade * 64.0f) << 24) | 0x40FF;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    quad.col[3] = tail_color;
    quad.col[2] = tail_color;
    quad.col[1] = tail_color;
    quad.col[0] = tail_color;
    vec_set_length(&side, &side, 2.0f);
    vec_add_ba(&corners[0], &start, &side);
    vec_sub_ba(&corners[1], &start, &side);
    vec_add_ba(&corners[2], &mid_point, &side);
    vec_sub_ba(&corners[3], &mid_point, &side);
    vec_add_ba(&corners[4], &end, &side);
    vec_sub_ab(&corners[5], &end, &side);
    quad.p[0] = corners[0];
    quad.p[1] = corners[1];
    quad.p[2] = corners[2];
    quad.p[3] = corners[3];
    quad.col[0] = (tracer_shot_glow_blue << 16) | (tracer_shot_glow_green << 8) | tracer_shot_glow_red;
    quad.col[1] = (tracer_shot_glow_blue << 16) | (tracer_shot_glow_green << 8) | tracer_shot_glow_red;
    quad.col[2] = (tracer_shot_glow_alpha << 24) | (tracer_shot_glow_blue << 16) | (tracer_shot_glow_green << 8) | tracer_shot_glow_red;
    quad.col[3] = (tracer_shot_glow_alpha << 24) | (tracer_shot_glow_blue << 16) | (tracer_shot_glow_green << 8) | tracer_shot_glow_red;
    fx_quad_draw(&quad, 0, 0);
    quad.p[0] = corners[4];
    quad.p[1] = corners[5];
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L05_003CA8F0 */

#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern void beam_ribbon_draw(void *, StrandPointRow *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* localdecomp:start func_L19_00335898 */
#include "vu0.h"

typedef struct {
    vu0_v4 v[4];
    s32 rgba[4];
    f32 uv[4][2];
    long unk_70;
    u8 pad78[0x18];
} BeamRibbonQuad;
typedef struct {
    vu0_v4 base;
    u8 pad10[8];
    s32 unk_18;
    s32 unk_1C;
    u8 pad20[4];
    s32 unk_24;
    u8 pad28[0x3C - 0x28];
    s32 unk_3C;
    u8 pad40[0x80 - 0x40];
    s32 unk_80;
    f32 unk_84;
    u8 pad88[0x9C - 0x88];
    s32 unk_9C;
    u8 padA0[0xAC - 0xA0];
    f32 unk_AC;
    f32 unk_B0;
    u8 padB4[0xCC - 0xB4];
    f32 unk_CC;
    f32 unk_D0;
} BeamRibbonVars;
extern vu0_v4 camera_position;
extern vu0_v4 random_vector_table_entry_1;
extern void fx_quad_init_colored(u8 *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void fx_quad_draw(void *, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void packet_set_gs_register(s32, unsigned long);

/* Draws a camera-facing ribbon along a list of points in two textured layers. In states 2 and 3
   a bright pulse spreads or travels along it, blending color and width between the two sets
   given. */
void beam_ribbon_draw(void *moby_arg, StrandPointRow *points, s32 point_count, s32 core_color, s32 core_pulse_color, s32 outer_color, s32 outer_pulse_color, f32 core_width, f32 core_pulse_width,
                       f32 outer_width, f32 outer_pulse_width, f32 stretch) {
    vu0_v4 to_camera;
    BeamRibbonQuad outer_quad;
    BeamRibbonQuad core_quad;
    vu0_v4 dir;
    vu0_v4 side;
    vu0_v4 pos;
    vu0_v4 d;
    struct Moby *moby = moby_arg;
    struct BeamRibbonVars *pvars = moby->pvar;
    vu0_v4 *point = (vu0_v4 *)points;
    f32 pulse_dist;
    f32 cc;
    f32 l;
    f32 a;
    f32 pulse_a;
    f32 pulse_b;
    f32 scale;
    f32 len;
    f32 wwa0;
    f32 wwa1;
    f32 wwb0;
    f32 wwb1;
    s32 ca0;
    s32 ca1;
    s32 cb0;
    s32 cb1;
    s32 i;
    s32 j;

    pulse_dist = 0.0f;
    fx_quad_init_colored((u8 *)&core_quad, pvars->texture_9C, 1, core_color);
    core_quad.unk_70 = 0;
    for (j = 0; j < 4; j++) {
        core_quad.uv[j][0] += pvars->unk_84;
    }
    fx_quad_init_colored((u8 *)&outer_quad, pvars->texture_80, 1, outer_color);
    pos = moby->position;
    pos.z += 1.1f;
    outer_quad.unk_70 = 0;
    if (moby->state == 3) {
        cc = pvars->unk_CC;
        pulse_dist = (cc + cc + 1.0f) * (1.0f - (f32)pvars->unk_24 / (f32)pvars->unk_1C) - cc;
        if (1.0f - cc < pulse_dist && (pvars->unk_3C & 2)) {
            vec_set_length(&d, &random_vector_table_entry_1, pvars->unk_D0);
            vec_add_ab(&moby->position, &((BeamRibbonVars *)pvars)->base, &d);
        }
    }
    for (i = 0; i < point_count - 1; i++) {
        pulse_b = 0.0f;
        pulse_a = 0.0f;
        if (moby->state == 3) {
            vec_sub_ab(&d, &pos, &point[i]);
            l = vec_length(&d) / 1.1f;
            a = fabs_asm(pulse_dist - l);
            if (a < pvars->unk_CC) {
                pulse_a = 1.0f - a / pvars->unk_CC;
            }
            vec_sub_ab(&d, &pos, &point[i + 1]);
            l = vec_length(&d) / 1.1f;
            a = fabs_asm(pulse_dist - l);
            if (a < pvars->unk_CC) {
                pulse_b = 1.0f - a / pvars->unk_CC;
            }
        } else if (moby->state == 2) {
            vec_sub_ab(&d, &pos, &point[i]);
            l = vec_length(&d) / 1.1f;
            if (l < pvars->unk_CC) {
                pulse_a = (1.0f - l / pvars->unk_CC) * (1.0f - (f32)pvars->unk_24 / (f32)pvars->unk_18);
            }
            vec_sub_ab(&d, &pos, &point[i + 1]);
            l = vec_length(&d) / 1.1f;
            if (l < pvars->unk_CC) {
                pulse_b = 1.0f - l / pvars->unk_CC;
            }
        }
        scale = 1.0f;
        ca0 = colour_lerp(core_color, core_pulse_color, pulse_a);
        ca1 = colour_lerp(outer_color, outer_pulse_color, pulse_a);
        wwa0 = lerp(core_width, core_pulse_width, pulse_a);
        wwa1 = lerp(outer_width, outer_pulse_width, pulse_a);
        cb0 = colour_lerp(core_color, core_pulse_color, pulse_b);
        cb1 = colour_lerp(outer_color, outer_pulse_color, pulse_b);
        wwb0 = lerp(core_width, core_pulse_width, pulse_b);
        wwb1 = lerp(outer_width, outer_pulse_width, pulse_b);
        if (pvars->unk_3C & 4) {
            f32 dist;
            vec_sub_ba(&dir, &point[i], &pos);
            dist = vec_length(&dir);
            if (dist < pvars->unk_B0) {
                scale = pvars->unk_AC * (1.0f - dist / pvars->unk_B0) + 1.0f;
            }
        }
        vec_sub_ab(&to_camera, &point[i], &camera_position);
        vec_sub_ab(&dir, &point[i + 1], &point[i]);
        len = vec_length(&dir);
        vec3_cross(&side, &dir, &to_camera);
        core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = ca0;
        vec_set_length(&side, &side, scale * wwa0 * len);
        vec_add_ba(&core_quad.v[0], &point[i], &side);
        vec_sub_ba(&core_quad.v[1], &point[i], &side);
        core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = cb0;
        vec_set_length(&side, &side, scale * wwb0 * len);
        vec_add_ba(&core_quad.v[2], &point[i + 1], &side);
        vec_sub_ab(&core_quad.v[3], &point[i + 1], &side);
        fx_quad_draw(&core_quad, 0, 0);
        outer_quad.rgba[0] = outer_quad.rgba[1] = outer_quad.rgba[2] = outer_quad.rgba[3] = ca1;
        vec_set_length(&side, &side, scale * wwa1 * len);
        vec_add_ba(&outer_quad.v[0], &point[i], &side);
        vec_sub_ba(&outer_quad.v[1], &point[i], &side);
        outer_quad.rgba[0] = outer_quad.rgba[1] = outer_quad.rgba[2] = outer_quad.rgba[3] = cb1;
        vec_set_length(&side, &side, scale * wwb1 * len);
        vec_add_ba(&outer_quad.v[2], &point[i + 1], &side);
        vec_sub_ab(&outer_quad.v[3], &point[i + 1], &side);
        vec_scale(&dir, &dir, stretch);
        vec_sub_ab(&outer_quad.v[0], &outer_quad.v[0], &dir);
        vec_sub_ab(&outer_quad.v[1], &outer_quad.v[1], &dir);
        vec_add_ba(&outer_quad.v[2], &outer_quad.v[2], &dir);
        vec_add_ab(&outer_quad.v[3], &outer_quad.v[3], &dir);
        fx_quad_draw(&outer_quad, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L19_00335898 */

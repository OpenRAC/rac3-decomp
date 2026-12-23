#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/effects/fx_billboards_draw.h"
#include "vu0.h"

typedef struct {
    u8 p0[0xE];
    u8 b14;
} BreakApartDamageRecord;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
} MessageSlot;
typedef int s128_44FB80 __attribute__((mode(TI)));
typedef union {
    s128_44FB80 q;
    f32 f[4];
} GroundProbeVec;

/* localdecomp:start func_L01_00451A68 */
typedef struct {
    f32 v[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    f32 axis[4];
    f32 m[4][4];
    f32 e[4];
} BillboardQuad;

extern vu0_v4 camera_position;
extern u8 billboard_quad_corners[8];
__asm__(".extern D_L01_001D7C50, 8");
extern long fx_tex0(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);

/* Draws a camera-facing quad at each of n points, each in its own color. sa scales the corners
   and sb moves the quad towards the camera. */
void fx_billboards_draw(s32 count, vu0_q *points, s32 *colors, f32 size, f32 camera_offset) {
    BillboardQuad quad;
    s32 i;
    s32 k;
    s32 color;
    s32 c;
    f32 *t;
    f32 *p;

    *(vu0_q *)quad.axis = 0;
    quad.axis[2] = 1.0f;
    quad.axis[3] = 1.0f;
    quad.x78 = fx_tex0(11);
    color = colors[0];
    quad.x88 = 0x8000000048L;
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 5;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    for (i = 0; i < count; i++) {
        *(vu0_q *)quad.m[3] = points[i];
        vec_sub_ab(quad.m[0], &camera_position, quad.m[3]);
        vec_set_length(quad.m[0], quad.m[0], 1.0f);
        vec3_cross(quad.m[1], quad.m[0], quad.axis);
        vec_set_length(quad.m[1], quad.m[1], 1.0f);
        vec3_cross(quad.m[2], quad.m[1], quad.m[0]);
        vec_scale(quad.e, quad.m[0], camera_offset);
        vec_add_ab(quad.m[3], quad.m[3], quad.e);
        c = colors[i];
        if (c != color) {
            quad.c4C = c;
            quad.c48 = c;
            quad.c44 = c;
            quad.c40 = c;
            color = c;
        }
        t = (f32 *)billboard_quad_corners;
        p = quad.v[0];
        for (k = 3; k >= 0; k--) {
            vec_scale(p, t, size);
            t += 4;
            vec4_transform(p, p, quad.m[0]);
            p += 4;
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_00451A68 */

/* localdecomp:start func_L01_00451C98 */
/* m2c3 */
f32 ring_angle_00451C98(s32 arg0, s32 arg1) __asm__("func_L01_00451C98");
/* Returns the angle, from -pi to pi, of item arg0 in a ring of arg1 items. */
f32 ring_angle_00451C98(s32 index, s32 count) {
    return ((2.0f * (f32) (index % count) * 3.1415927f) / (f32) count) - 3.1415927f;
}
/* localdecomp:end func_L01_00451C98 */

/* localdecomp:start func_L01_00451CD8 */
extern f32 ring_angle(void *, void *);
extern f32 fast_sin(f32);
extern void colour_lerp(void *, void *, f32);

/* Blends two colors by the sine of the item's ring angle, so a row of items shows a gradient. */
void ring_item_pulse_color(void *index, void *count, void *color_a, void *color_b) {
    f32 wave = fast_sin(ring_angle(index, count));
    colour_lerp(color_a, color_b, wave * 0.5f + 0.5f);
}
/* localdecomp:end func_L01_00451CD8 */

LINKER_REMNANT("asm/levels", func_L01_00451D30);

/* localdecomp:start func_L01_00451D38 */
extern void colour_lerp(void *, void *, f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);

/* Returns the blend of two colors by sin(phase) / 2 + 0.5 and advances the phase by step. */
void colour_pulse_step(f32 *phase, s32 color_a, s32 color_b, f32 step) {
    f32 t;

    t = fast_sin(*phase) * 0.5f + 0.5f;
    *phase = angle_add(*phase, step);
    ((void (*)(s32, s32, f32))colour_lerp)(color_a, color_b, t);
}
/* localdecomp:end func_L01_00451D38 */

/* localdecomp:start func_L01_00451DB8 */
extern void colour_pulse_step(f32 *a, s32 b, s32 c, f32 step);

/* Advances the phase and sets the moby's color (+0x78) to the pulsing blend of the two colors. */
void moby_colour_pulse(u8 *moby, s32 phase, s32 color_a, s32 color_b) {
    *(s32 *)(moby + 120) = ((s32 (*)(s32 phase, s32 color_a, s32 color_b))colour_pulse_step)(phase, color_a, color_b);
}
/* localdecomp:end func_L01_00451DB8 */

LINKER_REMNANT("asm/levels", func_L01_00451DF0);

/* localdecomp:start func_L01_00451DF8 */
extern u8 joint_layer_scale_enabled __attribute__((section(".sdata")));
extern void joint_layer_drive(void *a0, void *a1, int a2, float f12, float f13);

/* from rac2-decomp's func_002B0990 */
void joint_layer_target_scale_by_flag(void *moby, float *layer, float scale, int point, int drive)
{
    if (joint_layer_scale_enabled != 0) {
        layer[28] = scale;
    } else {
        layer[28] = 1.0f;
    }
    if (drive != 0) {
        if (layer[28] != layer[8]) {
            joint_layer_drive(moby, layer, point, 0.0432f, 0.43200004f);
        }
    }
}
/* localdecomp:end func_L01_00451DF8 */

LINKER_REMNANT("asm/levels", func_L01_00451E70);

/* localdecomp:start func_L01_00451E78 */
extern u8 hero_position[];
extern u32 level_current;
extern s32 bolt_drop_amount_per_level[];
extern u8 challenge_bolt_mult[];
extern f32 vec_distance(void *, void *);
extern void bolts_drop(void *, s32, s32, s32, s32, s32, f32);

/* Drops the level's bolt amount times a1, less one, scaled by the challenge-mode multiplier and
   doubled while the hero's byte at +0x2848 is set. It splits into 3 drops when the moby is
   within 7 of the hero, else 1. */
void func_L01_00451E78(u8 *moby, s32 times, f32 height) {
    u8 *hero_pos = hero_position;
    s32 drops = 1;
    u32 level;
    s32 amount;
    if (vec_distance(moby + 16, hero_pos) < 7.0f) {
        drops = 3;
    }
    level = level_current;
    if (level >= 60) {
        level = 59;
    }
    amount = (bolt_drop_amount_per_level[level] * times - 1) * ((challenge_bolt_mult[0] + 1) << hero_pos[10312]);
    bolts_drop(moby, amount, amount, drops, -1, 0, height);
}
/* localdecomp:end func_L01_00451E78 */

LINKER_REMNANT("asm/levels", func_L01_00451F58);

/* localdecomp:start func_L01_00451F60 */
extern void font_select(s32);
extern s32 text_get(s32);
extern void hud_label_show(s32, s32, s32);
/* Plays sound 1 through `font_select` (probably a menu sound) and shows the text for the given
   number of frames. */
void message_show(s32 text, s32 frames, s32 line) {
    font_select(1);
    hud_label_show(text_get(text), frames, line);
}
/* localdecomp:end func_L01_00451F60 */

/* localdecomp:start func_L01_00451FB8 */
extern void hud_label_show_format();

/* Shows a HUD message with a count; its arguments are passed straight on to `hud_label_show_format`. */
void func_L01_00451FB8(void) {
    hud_label_show_format();
}
/* localdecomp:end func_L01_00451FB8 */

LINKER_REMNANT("asm/levels", func_L01_00451FD8);

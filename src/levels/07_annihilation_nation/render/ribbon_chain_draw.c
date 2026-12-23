#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/render/ribbon_chain_draw.h"
#include "vu0.h"

/* localdecomp:start func_L07_003A80A0 */
#include "vu0.h"
typedef int Q_003A80A0 __attribute__((mode(TI)));
typedef union { Q_003A80A0 q; f32 f[4]; } __attribute__((aligned(16))) V4_003A80A0;
typedef struct {
    V4_003A80A0 v[4];
    s32 col[4];
    f32 uv[4][2];
    long clamp, tex0, tex1, alpha;
} RibbonStripPacket;

extern u8 annihilation_camera_position_003A80A0[];
extern s32 whip_ribbon_texture_id;
extern s32 D_L07_001DE3F4;
__asm__(".extern D_L07_001DE3F0, 4");
__asm__(".extern D_L07_001DE3F4, 4");
extern long fx_tex0(s32);
extern void fx_l04_quad_init(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw();
extern void vec_scale(f32 *, void *, f32);

/* Draws a camera-facing ribbon along a chain of 16-byte points as two overlaid strips, one quad
   per segment: a main strip and a second one with its own color, width (half_width x glow_scale)
   and a third of the alpha. The last quad fades to zero and the second strip's texture steps
   along by a third per segment. */
void ribbon_chain_draw(u8 *points, s32 point_count, s32 alpha, s32 color, s32 glow_color, s32 unused, f32 half_width, f32 glow_scale) {
    V4_003A80A0 axis_along, axis_up, axis_side, origin;
    RibbonStripPacket strip;
    RibbonStripPacket glow;
    V4_003A80A0 edge, glow_edge;
    s32 i;
    f32 u_start, u_end;

    strip.tex0 = fx_tex0(whip_ribbon_texture_id);
    strip.tex1 = 0xFF9000000260;
    strip.alpha = ((long)alpha << 32) | 0x68;
    strip.col[3] = color;
    strip.col[2] = color;
    strip.col[1] = color;
    strip.col[0] = color;
    strip.clamp = 0;
    fx_l04_quad_init(&strip);
    strip.uv[0][0] = 0.0f;
    strip.uv[0][1] = 0.0f;
    strip.uv[1][0] = 0.0f;
    strip.uv[1][1] = 1.0f;
    strip.uv[2][0] = 1.0f;
    strip.uv[2][1] = 0.0f;
    strip.uv[3][0] = 1.0f;
    strip.uv[3][1] = 1.0f;
    glow.tex0 = fx_tex0(whip_ribbon_texture_id);
    glow.tex1 = 0xFF9000000260;
    glow.col[3] = glow_color;
    glow.col[2] = glow_color;
    glow.col[1] = glow_color;
    glow.col[0] = glow_color;
    glow.clamp = 0;
    glow.alpha = ((long)(alpha / 3) << 32) | 0x68;
    fx_l04_quad_init(&glow);
    edge.q = 0;
    glow_edge.q = 0;
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 0.33f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 0.33f;
    glow.uv[3][1] = 1.0f;
    edge.f[3] = 1.0f;
    glow_edge.f[3] = 1.0f;
    edge.f[2] = half_width;
    glow_edge.f[2] = half_width * glow_scale;
    vec_sub_ba(&axis_along, points + 16, points);
    vec_set_length(&axis_along, &axis_along, 1.0f);
    vec_sub_ba(&axis_up, annihilation_camera_position_003A80A0, points);
    vec3_cross(&axis_side, &axis_up, &axis_along);
    vec_set_length(&axis_side, &axis_side, 1.0f);
    vec3_cross(&axis_up, &axis_along, &axis_side);
    strip.v[0].q = edge.q;
    origin.q = *(Q_003A80A0 *)points;
    vec_scale(strip.v[1].f, &strip.v[0], -1.0f);
    vec4_transform(&strip.v[0], &strip.v[0], &axis_along);
    vec4_transform(&strip.v[1], &strip.v[1], &axis_along);
    glow.v[0].q = glow_edge.q;
    vec_scale(glow.v[1].f, &glow.v[0], -1.0f);
    vec4_transform(&glow.v[0], &glow.v[0], &axis_along);
    vec4_transform(&glow.v[1], &glow.v[1], &axis_along);
    for (i = 1; i < point_count; i++) {
        strip.v[2].q = edge.q;
        vec_scale(strip.v[3].f, &strip.v[2], -1.0f);
        glow.v[2].q = glow_edge.q;
        vec_scale(glow.v[3].f, &glow.v[2], -1.0f);
        vec_sub_ab(&axis_along, points + i * 16 + 16, points + i * 16);
        vec_set_length(&axis_along, &axis_along, 1.0f);
        vec_sub_ab(&axis_up, annihilation_camera_position_003A80A0, points + i * 16);
        vec3_cross(&axis_side, &axis_up, &axis_along);
        vec_set_length(&axis_side, &axis_side, 1.0f);
        vec3_cross(&axis_up, &axis_along, &axis_side);
        origin.q = *(Q_003A80A0 *)(points + i * 16);
        vec4_transform(&strip.v[2], &strip.v[2], &axis_along);
        vec4_transform(&strip.v[3], &strip.v[3], &axis_along);
        vec4_transform(&glow.v[2], &glow.v[2], &axis_along);
        vec4_transform(&glow.v[3], &glow.v[3], &axis_along);
        if (i == point_count - 1) {
            strip.col[2] = 0;
            strip.col[3] = 0;
            glow.col[2] = 0;
            glow.col[3] = 0;
        }
        /* This texture is replaced by texture 0x2B two lines below. */
        strip.tex0 = fx_tex0(D_L07_001DE3F4);
        strip.alpha = ((long)alpha << 32) | 0x68;
        strip.tex0 = fx_tex0(0x2B);
        fx_quad_draw(&strip, 0, 0);
        fx_quad_draw(&glow, 0, 0);
        u_start = i * 0.33f;
        u_end = u_start + 0.33f;
        if (u_start >= 1.0f) {
            u_start -= 1.0f;
            u_end -= 1.0f;
        }
        glow.uv[0][0] = u_start;
        glow.uv[2][0] = u_end;
        glow.uv[1][0] = u_start;
        glow.uv[3][0] = u_end;
        strip.v[0].q = strip.v[2].q;
        strip.v[1].q = strip.v[3].q;
        glow.v[0].q = glow.v[2].q;
        glow.v[1].q = glow.v[3].q;
    }
}
/* localdecomp:end func_L07_003A80A0 */

/* localdecomp:start func_L07_003A8538 */
#include "vu0.h"
typedef int Q_003A8538 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003A8538;
typedef struct {
    Q_003A8538 vertices[4];
    s32 colors[4];
    f32 uv[4][2];
    unsigned long state[4];
} BeamQuadPacket;
extern s32 D_001DE408_sda, D_001DE3F8_sda, D_001DE3FC_sda;
extern f32 D_001DE400_sda, D_001DE404_sda;
extern V_003A8538 annihilation_camera_position;
__asm__(".extern D_001DE408_sda, 4");
__asm__(".extern D_001DE3F8_sda, 4");
__asm__(".extern D_001DE3FC_sda, 4");
__asm__(".extern D_001DE400_sda, 4");
__asm__(".extern D_001DE404_sda, 4");

/* Returns a minus b (x, y and z). */
static __inline__ V_003A8538 sub_003A8538(V_003A8538 *a, V_003A8538 *b) {
    V_003A8538 result;
    vec_sub_ba(&result, a, b);
    return result;
}

/* Returns a plus b (x, y and z). */
static __inline__ V_003A8538 add_003A8538(V_003A8538 *a, V_003A8538 *b) {
    V_003A8538 result;
    vec_add_ba(&result, a, b);
    return result;
}

/* Returns a plus b (x, y and z), passing the operands to the vector add in the other order. */
static __inline__ V_003A8538 add2_003A8538(V_003A8538 *a, V_003A8538 *b) {
    V_003A8538 result;
    vec_add_ab(&result, a, b);
    return result;
}


/* Draws a camera-facing beam between two points as two quads: a wide one, then a narrower one
   (half the width) with another texture and color. The moby's pvars +0x2B0 scrolls the texture
   along the beam. */
void beam_segment_draw(u8 *moby, Q_003A8538 *from, Q_003A8538 *to) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    V_003A8538 start_point, end_point;
    BeamQuadPacket quad;
    V_003A8538 start_side, end_side, direction, corner;
    V_003A8538 *start = &start_point, *finish = &end_point;
    f32 *uvb;
    u8 *pvars;
    f32 *uv;
    s32 i;
    *(Q_003A8538 *)start = *from;
    *(Q_003A8538 *)finish = *to;
    pvars = *(u8 **)(moby + 0x68);
    fx_quad_setup(&quad, D_001DE408_sda, 1, 128);
    uvb = &quad.uv[0][0];
    quad.colors[3] = D_001DE3F8_sda;
    quad.colors[2] = quad.colors[3];
    quad.colors[1] = quad.colors[3];
    quad.colors[0] = quad.colors[3];
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    uv = uvb;
    for (i = 3; i >= 0; i--) {
        *uv -= *(f32 *)(pvars + 0x2B0);
        if (*uv <= 7.0f) *uv += 7.0f;
        uv += 2;
    }
    vec_sub_ba(&direction, start, finish);
    vec_set_length(&direction, &direction, 1.0f);
    vec_sub_ba(&start_side, start, &annihilation_camera_position);
    vec_sub_ba(&end_side, finish, &annihilation_camera_position);
    vec3_cross(&start_side, &start_side, &direction);
    vec_set_length(&start_side, &start_side, D_001DE400_sda);
    vec3_cross(&end_side, &end_side, &direction);
    vec_set_length(&end_side, &end_side, D_001DE404_sda);
    corner = sub_003A8538(start, &start_side);
    quad.vertices[0] = *(Q_003A8538 *)&corner;
    corner = add_003A8538(start, &start_side);
    quad.vertices[1] = *(Q_003A8538 *)&corner;
    corner = sub_003A8538(finish, &end_side);
    quad.vertices[2] = *(Q_003A8538 *)&corner;
    corner = add2_003A8538(finish, &end_side);
    quad.vertices[3] = *(Q_003A8538 *)&corner;
    fx_quad_draw(&quad, 0, 0);
    fx_quad_setup(&quad, 14, 1, 128);
    quad.colors[3] = D_001DE3FC_sda;
    quad.colors[2] = quad.colors[3];
    quad.colors[1] = quad.colors[3];
    quad.colors[0] = quad.colors[3];
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    uv = uvb;
    for (i = 3; i >= 0; i--) {
        *uv -= *(f32 *)(pvars + 0x2B0);
        if (*uv <= 7.0f) *uv += 7.0f;
        uv += 2;
    }
    vec_sub_ba(&direction, start, finish);
    vec_set_length(&direction, &direction, 1.0f);
    vec_sub_ba(&start_side, start, &annihilation_camera_position);
    vec_sub_ba(&end_side, finish, &annihilation_camera_position);
    vec3_cross(&start_side, &start_side, &direction);
    vec_set_length(&start_side, &start_side, D_001DE400_sda * 0.5f);
    vec3_cross(&end_side, &end_side, &direction);
    vec_set_length(&end_side, &end_side, D_001DE404_sda * 0.5f);
    corner = sub_003A8538(start, &start_side);
    quad.vertices[0] = *(Q_003A8538 *)&corner;
    corner = add_003A8538(start, &start_side);
    quad.vertices[1] = *(Q_003A8538 *)&corner;
    corner = sub_003A8538(finish, &end_side);
    quad.vertices[2] = *(Q_003A8538 *)&corner;
    corner = add2_003A8538(finish, &end_side);
    quad.vertices[3] = *(Q_003A8538 *)&corner;
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L07_003A8538 */

/* localdecomp:start func_L07_003A8908 */
extern f32 hero_position_y[];
extern u8 sound_slots_base[];
extern s32 arena_controller_hero_in_area(u8 *, s32);
extern s32 moby_state_entered(u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern f32 lerp(f32, f32, f32);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update of an arena obstacle that slides along its local y axis on a timed schedule while its
   controller enables it: it sinks 8.5 units, waits, rises back with a cosine ease and waits
   again, with per-pattern delays kept in pvars. Each frame's movement is passed to
   `moby_record_motion`, probably to carry whatever rides on it. */
void arena_sliding_block_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *controller = *(u8 **)(pvars + 0xC8);
    f32 movement[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    s32 pattern;
    s32 sound_slot;
    u8 *slot;
    f32 distance;

    if (controller == 0) {
        return;
    }
    if (arena_controller_hero_in_area(controller, moby[0x21]) == 0) {
        return;
    }
    pattern = *(s16 *)(pvars + 0xC6);
    *(vu0_q *)movement = *(vu0_q *)(moby + 0x10);
    /* States: 1 start delay, 2 waiting up, 3 sinking, 4 waiting down, 5 rising. Delays are
       stored in 60 Hz frames and scaled by 5/6. */
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        *(s32 *)(pvars + 0x6C) |= 0x10;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            u8 *timing = pvars + pattern * 2;
            u16 frames = *(u16 *)(timing + 0x70);
            *(u16 *)(pvars + 0xC4) = frames;
            if ((s16)frames == -1) {
                moby_set_state(moby, 6, -1);
                break;
            }
        }
        if (timer_tick_short(pvars + 0xC4) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            u8 *timing = pvars + pattern * 2;
            *(u16 *)(pvars + 0xC4) = *(u16 *)(timing + 0xB0);
        }
        if (timer_tick_short(pvars + 0xC4) != 0 && hero_position_y[0] < *(f32 *)(moby + 0x14) + 1.0f) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            u8 *timing = pvars + pattern * 2;
            s32 frames = (*(s16 *)(timing + 0x80) * 5 + 2) / 6;
            sound_slot = *(s32 *)(pvars + 0xCC);
            *(u16 *)(pvars + 0xC4) = frames;
            *(f32 *)(pvars + 0xC0) = 1.0f / (f32)(s16)frames;
            if (sound_slot == -1 ||
                (slot = (u8 *)((sound_slot << 7) + (s32)sound_slots_base),
                 *(u8 **)(slot + 0xDC) != moby || slot[0xD0] == 0)) {
                *(s32 *)(pvars + 0xCC) = moby_play_sound(0, 4, moby);
            }
        }
        if (timer_tick_short(pvars + 0xC4) != 0) {
            s32 release_id = *(s32 *)(pvars + 0xCC);
            if (release_id != -1) {
                u8 *entry = (u8 *)((release_id << 7) + (s32)sound_slots_base);
                if (*(u8 **)(entry + 0xDC) == moby && entry[0xD0] != 0) {
                    sound_stop(release_id);
                }
            }
            *(s32 *)(pvars + 0xCC) = -1;
            moby_set_state(moby, 4, -1);
        }
        distance = lerp(-8.5f, 0.0f, (f32)*(s16 *)(pvars + 0xC4) * *(f32 *)(pvars + 0xC0));
        goto apply_offset;
    case 4:
        if (moby_state_entered(moby) != 0) {
            u8 *timing = pvars + pattern * 2;
            *(u16 *)(pvars + 0xC4) = (*(s16 *)(timing + 0xA0) * 5 + 2) / 6;
        }
        if (timer_tick_short(pvars + 0xC4) != 0) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            u8 *timing = pvars + pattern * 2;
            s32 frames = (*(s16 *)(timing + 0x90) * 5 + 2) / 6;
            sound_slot = *(s32 *)(pvars + 0xCC);
            *(u16 *)(pvars + 0xC4) = frames;
            *(f32 *)(pvars + 0xC0) = 1.0f / (f32)(s16)frames;
            if (sound_slot == -1 ||
                (slot = (u8 *)((sound_slot << 7) + (s32)sound_slots_base),
                 *(u8 **)(slot + 0xDC) != moby || slot[0xD0] == 0)) {
                *(s32 *)(pvars + 0xCC) = moby_play_sound(1, 4, moby);
            }
        }
        if (timer_tick_short(pvars + 0xC4) != 0) {
            s32 release_id = *(s32 *)(pvars + 0xCC);
            if (release_id != -1) {
                u8 *entry = (u8 *)((release_id << 7) + (s32)sound_slots_base);
                if (*(u8 **)(entry + 0xDC) == moby && entry[0xD0] != 0) {
                    sound_stop(release_id);
                }
            }
            *(s32 *)(pvars + 0xCC) = -1;
            moby_set_state(moby, 2, -1);
        }
        distance = cosine_ease(0.0f, -8.5f, (f32)*(s16 *)(pvars + 0xC4) * *(f32 *)(pvars + 0xC0));
apply_offset:
        vec_scale(offset, moby + 0xD0, distance);
        vec_add_ab(moby + 0x10, pvars + 0xD0, offset);
        break;
    }
    vec_sub_ba(movement, moby + 0x10, movement);
    moby_record_motion(pvars + 0x30, movement, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L07_003A8908 */

/* localdecomp:start func_L07_003A8D58 */
typedef int u128_t __attribute__((mode(TI)));
/* Sets up a sliding arena obstacle for its controller: records its current position as home, its
   timing pattern index and the controller moby. */
void arena_sliding_block_attach(void *moby, s16 pattern, s32 controller) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    *(u128_t *)(pvars + 0xD0) = *(u128_t *)((u8 *)moby + 0x10);
    *(s16 *)(pvars + 0xC6) = pattern;
    *(s32 *)(pvars + 0xC8) = controller;
}
/* localdecomp:end func_L07_003A8D58 */

/* localdecomp:start func_L07_003A8D70 */
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern void moby_set_state(void *, s32, s32);
/* Resets a sliding arena obstacle: moves it back to its home position, clears its home, timers,
   pattern and controller, and returns it to state 0. */
void arena_sliding_block_reset(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0xD0);
    *(u128_t *)(pvars + 0xD0) = *(u128_t *)zero_vector;
    *(s32 *)(pvars + 0xC0) = 0;
    *(s16 *)(pvars + 0xC4) = 0;
    *(s16 *)(pvars + 0xC6) = 0;
    *(s32 *)(pvars + 0xC8) = 0;
    moby_set_state(moby, 0, -1);
}
/* localdecomp:end func_L07_003A8D70 */

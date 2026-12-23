#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* declared by functions of L07_003A9DB0.c, which this file was cut from */
void arena_enemy_deactivate(void *);
void arena_enemy_activate();
extern void moby_point_position(u8 *a, s32 b, f32 *out);

/* localdecomp:start func_L07_003ACA00 */
void arena_enemy_deactivate(void *);
void arena_trail_enemy_set_state(void *, s32);

/* Reset callback of the trail enemy: clears its wheel angle and turning flag, resets the shared
   enemy data and returns it to state 1. */
void arena_trail_enemy_reset(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(s32 *)(pvars + 0x56C) = 0;
    *(s32 *)(pvars + 0x188) &= ~0x10;
    arena_enemy_deactivate(moby);
    arena_trail_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L07_003ACA00 */

/* localdecomp:start func_L07_003ACA48 */
void arena_enemy_activate();
void arena_trail_enemy_set_state(void *, s32);

/* Activate callback of the trail enemy: sets its scale to three quarters of its class's,
   switches it on and puts it in state 2. */
void arena_trail_enemy_activate(void *moby) {
    *(f32 *)((u8 *)moby + 0x2C) = (f32) ((*(f32 *)((u8 *)((*(void **)((u8 *)moby + 0x24))) + 0x24)) * 0.75f);
    arena_enemy_activate();
    arena_trail_enemy_set_state(moby, 2);
}
/* localdecomp:end func_L07_003ACA48 */

/* localdecomp:start func_L07_003ACA90 */
/* Puts the trail enemy into a state: picks its animation and walking speed. State 10 clears the
   trails and picks an attack at random, which decides which of the two points leave trails. */
void arena_trail_enemy_set_state(void *moby_ptr, s32 state) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void arena_trail_enemy_clear_trails(void *);
    extern f32 rand_range(f32, f32);
    extern void moby_set_state(void *, s32, s32);
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 roll;
    switch (state) {
    case 1: break;
    case 2:
        if (moby[0x43] != 0) moby_anim_blend(moby_ptr, 0, 0, 0);
        break;
    case 4:
        if (moby[0x43] != 4) moby_anim_blend(moby_ptr, 4, 0, 4);
        *(f32 *)(pvars + 0x170) = 0.0026000002399086952f;
        *(f32 *)(pvars + 0x174) = 0.0026000002399086952f;
        *(f32 *)(pvars + 0x178) = 0.1300000101327896f;
        *(u16 *)(moby + 0x34) |= 0x5000;
        break;
    case 6:
        if (moby[0x43] != 3) moby_anim_blend(moby_ptr, 3, 0, 4);
        break;
    case 7:
        *(f32 *)(pvars + 0x170) = 0.0026000002399086952f;
        *(f32 *)(pvars + 0x174) = 0.0026000002399086952f;
        *(f32 *)(pvars + 0x178) = 0.1300000101327896f;
        if (moby[0x43] != 4) moby_anim_blend(moby_ptr, 4, 0, 4);
        break;
    case 8:
        *(u32 *)(pvars + 0x188) |= 0x10;
        *(f32 *)(pvars + 0x170) = 0.0014000000664964318f;
        *(f32 *)(pvars + 0x174) = 0.0014000000664964318f;
        *(f32 *)(pvars + 0x178) = 0.07000000774860382f;
        if (moby[0x43] != 3) moby_anim_blend(moby_ptr, 3, 0, 4);
        break;
    case 10:
        *(s16 *)(pvars + 0x564) = 0;
        arena_trail_enemy_clear_trails(moby_ptr);
        pvars[0x566] = 0;
        /* pvars +0x567 is a mask of the trailing points; the roll is below 1, so the both-points
           attack (and state 11) is probably never chosen. */
        roll = rand_range(0.0f, 1.0f);
        if (roll < 0.5f) {
            pvars[0x567] = 1;
            if (moby[0x43] != 5) moby_anim_blend(moby_ptr, 5, 0, 2);
        } else if (roll < 1.0f) {
            pvars[0x567] = 2;
            if (moby[0x43] != 6) moby_anim_blend(moby_ptr, 6, 0, 2);
        } else {
            pvars[0x567] = 3;
            if (moby[0x43] != 7) moby_anim_blend(moby_ptr, 7, 0, 2);
            state = 11;
        }
        break;
    case 12:
        if (moby[0x43] != 8) moby_anim_blend(moby_ptr, 8, 0, 2);
        break;
    case 13:
        *(u32 *)(pvars + 0x188) |= 0x10;
        *(f32 *)(pvars + 0x170) = 0.0014000000664964318f;
        *(f32 *)(pvars + 0x174) = 0.0014000000664964318f;
        *(f32 *)(pvars + 0x178) = 0.07000000774860382f;
        if (moby[0x43] != 3) moby_anim_blend(moby_ptr, 3, 0, 4);
        break;
    }
    moby_set_state(moby_ptr, state, -1);
}
/* localdecomp:end func_L07_003ACA90 */

/* localdecomp:start func_L07_003ACD58 */
extern s32 annihilation_frame_counter;

/* Walks the trail enemy towards the point the given radius from its target at its assigned
   bearing, steering round obstacles (refreshed every eighth frame), and turns it to face the way
   it moves or the reverse, whichever keeps it towards the target. */
void arena_trail_enemy_approach(u8 *moby, f32 radius)
{
    extern void vec_offset_by_angle_xy(void *, void *, f32, f32);
    extern void arena_group_spread_angle(void *, void *, s32, s32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 arena_steer_turn(void *, void *, void *, f32);
    extern void walker_step_weaving(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 angle_add(f32, f32);
    extern f32 dist2_xy(void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
    vu0_v4 goal;
    vu0_v4 old_position;
    vu0_v4 movement;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *position;
    f32 angle;
    f32 target_yaw;

    vec_offset_by_angle_xy(&goal, pvars + 0x130, *(f32 *)(pvars + 0x254), radius);
    if ((annihilation_frame_counter & 7) == (((s32)moby >> 8) & 7)) {
        arena_group_spread_angle(*(void **)(pvars + 0x240), moby, 0, 0, radius);
        *(f32 *)(pvars + 0x258) = arena_steer_turn(*(void **)(pvars + 0x240), moby, &goal,
            angle_sub(*(f32 *)(pvars + 0x250), *(f32 *)(pvars + 0x254)) * 0.25f);
    }
    *(vu0_q *)&old_position = *(vu0_q *)(moby + 0x10);
    position = moby + 0x10;
    walker_step_weaving(moby, &goal, *(f32 *)(pvars + 0x258));
    vec_sub_ba(&movement, moby + 0x10, &old_position);
    *(f32 *)(pvars + 0x56C) = angle_add(*(f32 *)(pvars + 0x56C), vec3_dot(&movement, moby + 0xC0) / 0.3f);
    if ((*(s32 *)(pvars + 0x188) & 0x10) && dist2_xy(&old_position, position) > 0.0001f) {
        angle = fast_atan2(*(f32 *)(moby + 0x10) - old_position.x, *(f32 *)(moby + 0x14) - old_position.y);
        target_yaw = fast_atan2(*(f32 *)(pvars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x134) - *(f32 *)(moby + 0x14));
        if (angle_between(target_yaw, angle) > 1.5707964f) {
            angle = angle_add(angle, 3.1415927f);
        }
        angle_approach(moby + 0xF8, pvars + 0x204, 0, angle, *(f32 *)(pvars + 0x164), *(f32 *)(pvars + 0x168), *(f32 *)(pvars + 0x16C));
    }
}
/* localdecomp:end func_L07_003ACD58 */

/* localdecomp:start func_L07_003ACF40 */
typedef struct {
    u8 pad_0[0x25C0];
    void *moby;         /* 0x25C0 */
} S_003ACF40_HERO;

extern S_003ACF40_HERO hero;
extern void *sphere_hit_mobys[];

extern void moby_point_position(u8 *a, s32 b, f32 *out);
extern s32 ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);

/* Applies damage around each trailing point of the trail enemy and notes in pvars +0x566 when
   the hero is among those hit. */
void arena_trail_enemy_trail_hit(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 point[3];
    s32 i;
    s32 j;
    s32 hit_count;

    for (i = 0; i < 2; i++) {
        if ((pvars[0x567] >> i) & 1) {
            moby_point_position(moby, i, point);
            hit_count = ball_damage_pushed(moby, point, 0x10001, 0, 1, 0, 0.5625f, (f32)pvars[0x44], 1.0f);
            for (j = 0; j < hit_count; j++) {
                if (sphere_hit_mobys[j] == hero.moby) {
                    pvars[0x566] = 1;
                    break;
                }
            }
        }
    }
}
/* localdecomp:end func_L07_003ACF40 */

/* localdecomp:start func_L07_003AD058 */
/* Empties both of the trail enemy's point trails by zeroing their point counts and start indices
   in pvars. */
void arena_trail_enemy_clear_trails(void *moby) {
    s32 i;
    void *counts;

    i = 1;
    counts = (*(s32 *)((u8 *)moby + 0x68)) + 0x560;
    do {
        *(s8 *)((u8 *)counts + 2) = 0;
        i -= 1;
        (*(s8 *)counts) = 0;
        counts += 1;
    } while (i >= 0);
}
/* localdecomp:end func_L07_003AD058 */

/* localdecomp:start func_L07_003AD088 */
extern void moby_point_position(u8 *a, s32 b, f32 *out);

/* Appends the current position of each trailing point to its ring of 10 trail points, dropping
   the oldest when the ring is full. */
void arena_trail_enemy_record_trails(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    u8 *starts = pvars + 0x562;
    u8 *counts = pvars + 0x560;
    s32 max_points = 10;
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((pvars[0x567] >> i) & 1) {
            u8 *count_ptr = counts + i;
            u8 *start_ptr = pvars + 0x562;
            if (++starts[i - 2] > 10) {
                starts[i - 2] = max_points;
                starts[i] = (starts[i] + 1) % max_points;
            }
            moby_point_position(moby, i, (f32 *)(pvars + 0x420 + i * 0xA0 + ((start_ptr[i] + *count_ptr - 1) % max_points) * 16));
        }
    }
}
/* localdecomp:end func_L07_003AD088 */

/* localdecomp:start func_L07_003AD180 */
void trail_ribbon_draw(void *, void *, s32, s32, s32);

/* Draw callback that draws the ribbon for each of the trail enemy's active trails. */
void arena_trail_enemy_draw_trails(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    u8 *start_ptr = pvars + 0x562;
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((pvars[0x567] >> i) & 1) {
            trail_ribbon_draw(moby, pvars + 0x420 + i * 0xA0, start_ptr[-2], start_ptr[0], pvars[0x568] + 0x64);
        }
        start_ptr++;
    }
}
/* localdecomp:end func_L07_003AD180 */

/* localdecomp:start func_L07_003AD210 */
#include "vu0.h"
typedef struct { f32 x, y, z; } TrailRibbonVertex;
typedef struct { f32 x, y, z, w; } TrailRibbonTexCoord;
extern vu0_v4 annihilation_camera;
extern TrailRibbonVertex arena_ribbon_vertices[];
extern f32 arena_ribbon_segment_lengths[] __attribute__((section(".sdata")));
extern u32 arena_ribbon_colors[][2];
extern TrailRibbonTexCoord arena_ribbon_texcoords[];
extern void fx_strip_vu1_setup(void);
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern f32 vec_length(void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_strip(s32, void *, void *, void *, s32);

/* Draws a camera-facing ribbon about one unit wide through a ring buffer of points, beginning at
   index start, with its color blended along its length. Does nothing with fewer than two points. */
void trail_ribbon_draw(void *moby, void *points, s32 count, s32 start, s32 texture)
{
    vu0_v4 *ring = points;
    vu0_v4 segment, previous, tangent, to_camera, side, vertex;
    f32 length, u;
    s32 vertex_index, i, index, next, color, k;

    if (count < 2) return;
    fx_strip_vu1_setup();
    length = 0.0f;
    packet_set_gs_register(6, fx_tex0(texture));
    packet_set_gs_register(0x14, 0x0000FF9000000260UL);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x42, 0x4000000044UL);
    vertex_index = 0;
    for (i = 0; i < count; i++, vertex_index += 2) {
        index = (i + start) % count;
        next = (index + 1) % count;
        if (i != count - 1) {
            f32 d;
            vec_sub_ab(&segment, &ring[index], &ring[next]);
            d = vec_length(&segment);
            length += d;
            arena_ribbon_segment_lengths[i] = d;
        }
        if (i != 0 && i != count - 1) {
            vec_add_ab(&tangent, &segment, &previous);
        } else {
            *(vu0_q *)&tangent = *(vu0_q *)&segment;
        }
        vec_sub_ab(&to_camera, &annihilation_camera, &ring[index]);
        vec3_cross(&side, &to_camera, &tangent);
        vec_set_length(&side, &side, 0.5f);
        vec_add_ba(&vertex, &ring[index], &side);
        arena_ribbon_vertices[vertex_index].x = vertex.x;
        arena_ribbon_vertices[vertex_index].y = vertex.y;
        arena_ribbon_vertices[vertex_index].z = vertex.z;
        vec_sub_ba(&vertex, &ring[index], &side);
        arena_ribbon_vertices[vertex_index + 1].x = vertex.x;
        arena_ribbon_vertices[vertex_index + 1].y = vertex.y;
        arena_ribbon_vertices[vertex_index + 1].z = vertex.z;
    }
    length = 1.0f / length;
    u = 0.0f;
    for (k = 0; k < count; k++) {
        color = colour_lerp(0x00804020, 0x30202080, u);
        arena_ribbon_colors[k][1] = color;
        arena_ribbon_colors[k][0] = color;
        arena_ribbon_texcoords[k].x = u;
        arena_ribbon_texcoords[k].y = 0.0f;
        arena_ribbon_texcoords[k].z = u;
        arena_ribbon_texcoords[k].w = 1.0f;
        u += arena_ribbon_segment_lengths[k] * length;
    }
    fx_strip(count * 2, arena_ribbon_vertices, arena_ribbon_colors, arena_ribbon_texcoords, 1);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L07_003AD210 */

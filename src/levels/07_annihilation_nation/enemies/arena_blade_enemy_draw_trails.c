#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"


/* localdecomp:start func_L07_003BEAC0 */
extern void fx_point_trail_draw(void *, void *, s32, s32, s32);

/* Draw callback: draws the trail of each active blade. */
void arena_blade_enemy_draw_trails(struct Moby *moby) {
    struct ArenaBladeEnemyVars *vars = moby->pvar;
    u8 *head = &vars->unk_3B0[322];
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((vars->unk_4FB >> i) & 1) {
            fx_point_trail_draw(moby, (u8 *)vars->unk_3B0 + i * 0xA0, head[i - 2], head[i], vars->unk_4FC + 0x64);
        }
    }
}
/* localdecomp:end func_L07_003BEAC0 */

/* localdecomp:start func_L07_003BEB50 */
#include "vu0.h"
extern vu0_v4 annihilation_camera;
extern f32 arena_blade_trail_lengths[] __attribute__((section(".sdata")));
typedef struct {
    /* 0x00 */ f32 a[3];
    /* 0x0C */ f32 b[3];
} ArenaBladeTrailEdge;
extern ArenaBladeTrailEdge arena_blade_trail_vertices[];
extern u32 arena_blade_trail_colors[][2];
extern vu0_v4 arena_blade_trail_tex_coords[];
/* Draws a ribbon through a ring buffer of points, oldest at start, turned to face the camera
   (flat for animation 7), with color and texture coordinate running along its length. */
void fx_point_trail_draw(void *moby_arg, void *points_arg, s32 count, s32 start, s32 texture) {
    struct Moby *moby = moby_arg;
    vu0_v4 *points = points_arg;
    extern void fx_strip_vu1_setup(void);
    extern long fx_tex0(s32);
    extern void packet_set_gs_register(s32, long);
    extern f32 vec_length(vu0_v4 *);
    extern void vec3_cross(vu0_v4 *, vu0_v4 *, vu0_v4 *);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    extern void copy_memory_aligned(void *, void *, s32);
    extern u32 colour_lerp(u32, u32, f32);
    extern void fx_strip(s32, void *, void *, void *, s32);
    vu0_v4 segment;
    vu0_v4 previous_segment;
    vu0_v4 normal;
    vu0_v4 half_width;
    vu0_v4 tmp;
    f32 total_length, along, length;
    s32 i, j, index, next;
    u32 color;

    if (count < 2) {
        return;
    }
    fx_strip_vu1_setup();
    total_length = 0.0f;
    packet_set_gs_register(6, fx_tex0(texture));
    packet_set_gs_register(0x14, 0xFF9000000260L);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x42, 0x4000000044L);
    for (i = 0; i < count; i++) {
        index = (i + start) % count;
        next = (index + 1) % count;
        if (i != count - 1) {
            vec_sub_ab(&segment, &points[index], &points[next]);
            length = vec_length(&segment);
            total_length += length;
            arena_blade_trail_lengths[i] = length;
        }
        if (i != 0 && i != count - 1) {
            vec_add_ab(&normal, &segment, &previous_segment);
        } else {
            normal = segment;
        }
        if (moby->prev_seq == 7) {
            qzero(&half_width);
            half_width.z = 0.5f;
        } else {
            vec_sub_ab(&tmp, &annihilation_camera, &points[index]);
            vec3_cross(&half_width, &tmp, &normal);
            vec_set_length(&half_width, &half_width, 0.5f);
        }
        vec_add_ab(&tmp, &points[index], &half_width);
        copy_memory_aligned(arena_blade_trail_vertices[i].a, &tmp, 12);
        vec_sub_ab(&tmp, &points[index], &half_width);
        copy_memory_aligned(arena_blade_trail_vertices[i].b, &tmp, 12);
    }
    total_length = 1.0f / total_length;
    along = 0.0f;
    for (j = 0; j < count; j++) {
        color = colour_lerp(0x804020, 0x30202080, along);
        arena_blade_trail_colors[j][1] = color;
        arena_blade_trail_colors[j][0] = color;
        arena_blade_trail_tex_coords[j].x = along;
        arena_blade_trail_tex_coords[j].z = along;
        arena_blade_trail_tex_coords[j].y = 0;
        arena_blade_trail_tex_coords[j].w = 1.0f;
        along += arena_blade_trail_lengths[j] * total_length;
    }
    fx_strip(count * 2, arena_blade_trail_vertices, arena_blade_trail_colors, arena_blade_trail_tex_coords, 1);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L07_003BEB50 */

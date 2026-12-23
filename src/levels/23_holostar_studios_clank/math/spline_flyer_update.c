#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/math/spline_flyer_update.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 oclass; f32 x4; f32 x8; f32 xC; u8 x10; u8 pad11[3]; } PropKind;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    V4 axis;
    V4 r[4];
} DustRingQuad;
typedef struct {
    u8 pad0[0x140];
    f32 x140;
    f32 x144;
} CameraPositionBlock;
typedef struct {
    s32 group_db6;
    s32 group_d9d;
} CrushableShrubsPvars;
typedef struct {
    f32 pos[4][4];
    u32 rgba[4];
    f32 uv[4][2];
    unsigned long count;
    unsigned long tex;
    unsigned long tex0;
    unsigned long alpha;
} ArcPropQuad;
typedef struct {
    s32 tie_group;
    s32 shrub_group;
    f32 ground_z;
    f32 health;
    u8 pad10[4];
    s32 fall_speed;
    s32 shake_timer;
    s32 sound_slot;
    s32 kind;
    f32 radius;
    f32 half_height;
    u8 pad2C[4];
    u128_t rest_position;
    u128_t x40;
    u8 links[0x10];
} FallingSceneryInitPvars;
typedef struct {
    u8 pad0[0x10];
    V4 pos;
    u8 x20;
    u8 x21;
    u8 pad22[0xA];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    FallingSceneryInitPvars *vars;
    u8 pad6C[0x54];
    V4 xC0;
    V4 xD0;
    V4 xE0;
} FallingSceneryInitMoby;
typedef struct {
    V4 a;
    V4 b;
    V4 c;
    V4 pos;
} ShrubMatrix;
typedef struct {
    u8 pad0[0xC];
    f32 xC;
    u8 pad10[6];
    u8 x16;
    u8 pad17[3];
    u8 x1A;
} ShrubInstance;
typedef struct {
    s32 spline;
    f32 speed;
    f32 distance;
    f32 length;
    f32 segment_lengths[12];
} SplineFlyerPvars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    SplineFlyerPvars *vars;
    u8 pad6C[0x2C];
    s32 x98;
    u8 pad9C[0x5C];
    f32 rotz;
} SplineFlyerMoby;

/* localdecomp:start func_L23_003A6688 */
#include "vu0.h"
extern f32 spline_flyer_step;
__asm__(".extern D_L23_001DE0B8, 4");
extern f32 spline_flyer_ease;
__asm__(".extern D_L23_001DE0BC, 4");
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern void draw_callback3_add(void *, void *);
f32 spline_length(s32 index, f32 *lengths, s32 max);
void spline_point_at_distance(void *out, f32 dist, s32 idx, f32 *lens, s32 n);
void scorch_mark_draw(u8 *);
void explosion_at_point(u8 *self, f32 scale);

/* Update of a moby that flies along a spline at a constant step, easing toward the point on it
   and facing that way, and loops at the end. When `damage_queue_get` reports a hit it explodes,
   and from then on only queues its mark on the ground. */
void spline_flyer_update(SplineFlyerMoby *self)
{
    SplineFlyerPvars *pvars = self->vars;
    vu0_v4 spline_point;
    vu0_v4 offset;

    if (self->state == 0) {
        self->scale *= 0.5f;
        pvars->distance = pvars->speed;
        pvars->length = spline_length(pvars->spline, pvars->segment_lengths, 12);
        moby_set_state(self, 1, -1);
    } else if (self->state == 1) {
        pvars->distance += spline_flyer_step;
        if (pvars->distance > pvars->length)
            pvars->distance -= pvars->length;
        spline_point_at_distance(&spline_point, pvars->distance, pvars->spline, pvars->segment_lengths, 12);
        vec_sub_ab(&offset, &spline_point, &self->pos);
        vec_set_length(&offset, &offset, spline_flyer_ease);
        vec_sub_ab(&self->pos, &spline_point, &offset);
        self->rotz = fast_atan2(spline_point.x - self->pos.x, spline_point.y - self->pos.y);
        if (damage_queue_get(self, -1, 0) != 0) {
            explosion_at_point((u8 *)&self->pos, 0.6f);
            self->rotz = rand_range(-3.1415927f, 3.1415927f);
            moby_set_state(self, 2, -1);
        }
    } else if (self->state == 2) {
        if (moby_state_entered(self) != 0) {
            self->x98 = 0;
            self->x34 |= 0x41;
        }
        draw_callback3_add(scorch_mark_draw, self);
    }
}
/* localdecomp:end func_L23_003A6688 */

/* localdecomp:start func_L23_003A6838 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 pad4[0xC];
    V4 pts[1];
} Path_3A6838;
extern void *path_table[];
__asm__(".extern D_L23_001DE0C0, 4");
extern s32 spline_max_point_count;
extern f32 vec_length(void *);
extern void math_lerp_vec4(void *, void *, void *, f32);

/* Writes to out the point at distance dist along spline idx. Segment lengths come from lens for
   the first n segments and are measured otherwise; past the end out is left unchanged. */
void spline_point_at_distance(void *out, f32 dist, s32 spline_index, f32 *segment_lengths, s32 cached_count) {
    Path_3A6838 *spline;
    V4 start;
    V4 end;
    V4 delta;
    f32 length;
    s32 i;

    spline = path_table[spline_index];
    start = spline->pts[0];
    if (spline_max_point_count < spline->count) {
        spline_max_point_count = spline->count;
    }
    for (i = 1; i < spline->count; i++) {
        end = spline->pts[i];
        if (segment_lengths == 0 || cached_count < i) {
            vec_sub_ab(&delta, &end, &start);
            length = vec_length(&delta);
        } else {
            length = segment_lengths[i - 1];
        }
        if (dist < length) {
            math_lerp_vec4(out, &start, &end, dist / length);
            return;
        }
        dist -= length;
        start = end;
    }
}
/* localdecomp:end func_L23_003A6838 */

/* localdecomp:start func_L23_003A6970 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 p4[0xC];
    vu0_v4 points[1];
} SplinePath;


extern void *path_table[];
extern f32 vec_length(void *);

/* Returns the total length of spline index, and stores the lengths of its first max segments in
   lengths when that is not null. */
f32 spline_length(s32 spline_index, f32 *lengths, s32 max) {
    SplinePath *spline = path_table[spline_index];
    vu0_v4 previous;
    vu0_v4 current;
    vu0_v4 delta;
    f32 total = 0.0f;
    f32 length;
    s32 i;

    previous = spline->points[0];
    for (i = 1; i < spline->count; i++) {
        current = spline->points[i];
        vec_sub_ab(&delta, &current, &previous);
        length = vec_length(&delta);
        total += length;
        if (lengths != 0 && i <= max) {
            lengths[i - 1] = length;
        }
        previous = current;
    }
    return total;
}
/* localdecomp:end func_L23_003A6970 */

/* localdecomp:start func_L23_003A6A60 */
/* 4 diff */
#include "vu0.h"


extern s32 spline_flyer_scorch_textures[2];
__asm__(".extern D_L23_001DE0C8, 8");
extern f32 spline_flyer_scorch_half_size;
__asm__(".extern D_L23_001DE0C4, 4");
extern void mat4_from_mat3(void *, void *);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback: draws a flat textured quad at the moby's position, lifted 0.02 and turned with
   the moby. The texture is one of two, picked by the moby's address; probably a scorch mark left
   where it blew up. */
void scorch_mark_draw(u8 *moby)
{
    f32 matrix[4][4] __attribute__((aligned(16)));
    ArcPropQuad quad __attribute__((aligned(16)));
    f32 half_size;

    mat4_from_mat3(matrix, moby + 0xC0);
    *(u128_t *)matrix[3] = *(u128_t *)(moby + 0x10);
    matrix[3][3] = 1.0f;
    matrix[3][2] += 0.02f;
    quad.tex = fx_tex0(spline_flyer_scorch_textures[((s32)moby >> 8) % 2]);
    half_size = spline_flyer_scorch_half_size;
    qzero(quad.pos[0]);
    qzero(quad.pos[1]);
    qzero(quad.pos[2]);
    qzero(quad.pos[3]);
    quad.uv[1][1] = 1.0f;
    quad.tex0 = 0xFF9000000379;
    quad.uv[0][0] = 0.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.count = 5;
    quad.uv[3][1] = 1.0f;
    quad.alpha = 0x8000000044;
    quad.uv[1][0] = 0.0f;
    quad.uv[2][1] = 0.0f;
    quad.rgba[3] = 0x50000000;
    quad.rgba[2] = 0x50000000;
    quad.pos[0][3] = 1.0f;
    quad.pos[1][3] = 1.0f;
    quad.rgba[1] = 0x50000000;
    quad.rgba[0] = 0x50000000;
    quad.pos[2][3] = 1.0f;
    quad.pos[0][0] = -half_size;
    quad.pos[2][1] = -half_size;
    quad.pos[1][1] = half_size;
    quad.pos[3][3] = 1.0f;
    quad.pos[3][0] = half_size;
    fx_quad_draw(&quad, matrix[0], 0);
}
/* localdecomp:end func_L23_003A6A60 */

/* localdecomp:start func_L23_003A6B98 */
extern u8 D_L23_001FDA19[];
extern u8 *D_L23_001FB440[];
extern s32 explosion_big_sound_pitch;
__asm__(".extern D_L23_001DE0D0, 4");
extern s32 sound_start(u8 *, s32, s32, void *, s32);
extern void sound_set_pitch(s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Makes an explosion of the given scale at a position: starts a sound there (with
   `sound_set_pitch` applied to it when scale is over 1.5) and spawns the explosion, adding more
   to it for larger scales. */
void explosion_at_point(u8 *position, f32 scale)
{
    s32 sound_slot;

    sound_slot = sound_start(*(u8 **)(D_L23_001FB440[D_L23_001FDA19[0]] + 0x28), 0, 0, position, 0x400);
    if (sound_slot >= 0 && scale > 1.5f)
        sound_set_pitch(sound_slot, explosion_big_sound_pitch);
    explosion_spawn(position, scale > 1.5f, 4, 10, 2, 10, 20, 4, scale, 0.0f, 0.0f, 0.0f,
                      0, 1, scale > 2.0f, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF,
                      0x70303280, 0x7F004020, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L23_003A6B98 */

/* localdecomp:start func_L23_003A6D18 */
extern s32 moby_pitch_spin_period;
__asm__(".extern D_L23_001DE0D8, 4");
extern s32 frame_counter;

/* Sets the moby's pitch (+0xF4) from the frame counter, so that it turns a full circle every
   `moby_pitch_spin_period` frames. */
void moby_spin_pitch_update(u8 *moby)
{
    *(f32 *)(moby + 0xF4) = (f32)(frame_counter % moby_pitch_spin_period) * 6.2831855f / (f32)moby_pitch_spin_period + -3.1415927f;
}
/* localdecomp:end func_L23_003A6D18 */

/* localdecomp:start func_L23_003A6D70 */
extern f32 swing_open_left_accel;
extern f32 swing_open_left_max_speed;
__asm__(".extern D_L23_001DE0DC, 4");
__asm__(".extern D_L23_001DE0E0, 4");
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(u8 *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 angle_approach(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);
extern void moby_set_state(u8 *, s32, s32);

/* Update of a swinging part: once the moby is triggered it turns its yaw to +80 degrees, playing
   sound 0 as the turn starts, then sets bit 2 of the flags at +0x34. */
void swing_gate_positive_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(0, 0, moby);
            *(s32 *)pvars = 0;
        }
        if (angle_approach(moby + 0xF8, pvars, 1.3962634f, swing_open_left_accel, swing_open_left_accel, swing_open_left_max_speed, 0) <= 0.0f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L23_003A6D70 */

/* localdecomp:start func_L23_003A6E68 */
extern f32 swing_open_right_accel;
extern f32 swing_open_right_max_speed;
__asm__(".extern D_L23_001DE0E4, 4");
__asm__(".extern D_L23_001DE0E8, 4");
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(u8 *);
extern f32 angle_approach(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);
extern void moby_set_state(u8 *, s32, s32);

/* Like `swing_gate_positive_update`, but turns the yaw to -80 degrees and plays no sound. */
void swing_gate_negative_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)pvars = 0;
        }
        if (angle_approach(moby + 0xF8, pvars, -1.3962634f, swing_open_right_accel, swing_open_right_accel, swing_open_right_max_speed, 0) >= 0.0f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L23_003A6E68 */

/* localdecomp:start func_L23_003A6F50 */
__asm__(".extern D_L23_001DE0EC, 4");
__asm__(".extern D_L23_001DE0F0, 4");
extern f32 flap_drop_accel;
extern f32 flap_drop_max_speed;
extern s32 moby_is_triggered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_state(u8 *, s32, s32);
extern f32 angle_approach(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);

/* Update of a flap that holds its pitch (+0xF4) at 90 degrees until the moby is triggered, then
   plays sound 0, turns it down to 0 and stays there. */
void flap_lower_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby[0x20] == 0) {
        *(s32 *)pvars = 0;
        moby_set_state(moby, 1, -1);
    } else if (moby[0x20] == 1) {
        *(f32 *)(moby + 0xF4) = 1.5707964f;
        if (moby_is_triggered(moby)) {
            moby_play_sound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
    } else if (moby[0x20] == 3) {
        *(f32 *)(moby + 0xF4) = 0.0f;
        *(u16 *)(moby + 0x34) |= 2;
    } else if (moby[0x20] == 2) {
        angle_approach(moby + 0xF4, pvars, 0.0f, flap_drop_accel, flap_drop_accel, flap_drop_max_speed, 0);
        if (*(f32 *)(moby + 0xF4) == 0.0f)
            moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L23_003A6F50 */

/* localdecomp:start func_L23_003A7048 */
#include "vu0.h"
#include "structs/hero.h"
extern u16 **shrub_groups_holostar_us;
__asm__(".extern D_L23_001D676C, 16");
extern u8 *shrub_instances;
__asm__(".extern D_L23_001DFF08, 16");
extern u8 *shrub_matrices;
__asm__(".extern D_L23_001DFF10, 16");
extern u8 *holostar_boss_moby;
extern s32 frame_counter;
extern struct Hero hero;
extern void breakable_shrubs_draw(u8 *);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void explosion_at_point(u8 *, f32);
extern void breakable_shrubs_init(u8 *);
extern u8 *shrub_debris_spawn(u8 *, u8 *, vu0_q *);

/* Update of a pair of destructible shrub groups. Every third frame it checks one group against
   the hero and the moby in `holostar_boss_moby`: shrubs of the first that are touched explode and are
   rewritten with a new rotation and size; shrubs of the second are marked and replaced by a
   thrown moby with a burst of particles. */
void breakable_shrubs_update(u8 *moby)
{
    s32 *groups = *(s32 **)(moby + 0x68);
    ShrubInstance *shrub;
    ShrubMatrix *matrix;
    f32 scale;
    s32 i;

    if (moby[0x20] == 0) {
        breakable_shrubs_init(moby);
    } else if (moby[0x20] == 2) {
        return;
    }
    if (groups[0] >= 0 && frame_counter % 3 == 1) {
        u16 *member =  shrub_groups_holostar_us[groups[0]];
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[groups[0]])) {
            shrub = (ShrubInstance *)(shrub_instances + ((*member & 0x7FFF) << 5));
            if (shrub == 0)
                break;
            if (!(shrub->x16 & 1)) {
                matrix = (ShrubMatrix *)(shrub_matrices + ((*member & 0x7FFF) << 6));
                if ((fabs_asm(matrix->pos.z - hero.pos.z) < 0.5f &&
                     dist2_xy(&matrix->pos, &hero.pos) < 4.0f) ||
                    (fabs_asm(matrix->pos.z - *(f32 *)(holostar_boss_moby + 0x18)) < 0.5f &&
                     dist2_xy(&matrix->pos, holostar_boss_moby + 0x10) < 4.0f)) {
                    f32 ang;

                    explosion_at_point((u8 *)&matrix->pos, shrub->xC * 0.75f);
                    scale = shrub->xC * 2.0f * rand_range(0.9f, 1.1f);
                    ang = rand_range(-3.1415927f, 3.1415927f);
                    matrix->a.x = fast_cos(ang) * scale;
                    matrix->a.y = fast_sin(ang) * scale;
                    matrix->a.z = 0.0f;
                    matrix->b.x = fast_cos(angle_add(ang, 1.5707964f)) * scale;
                    matrix->b.y = fast_sin(angle_add(ang, 1.5707964f)) * scale;
                    qzero(&matrix->c);
                    matrix->b.z = 0.0f;
                    matrix->c.z = scale;
                    matrix->pos.z += 0.2f / scale;
                    matrix->pos.w = 1.0f;
                    shrub->x16 |= 1;
                }
            }
            member++;
        }
    }
    if (groups[1] >= 0 && frame_counter % 3 == 2) {
        u16 *member;
        s32 id;
        member =  shrub_groups_holostar_us[groups[1]];
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[groups[1]])) {
            id = *member & 0x7FFF;
            shrub = (ShrubInstance *)(shrub_instances + (id << 5));
            if (shrub == 0)
                break;
            if (!(shrub->x16 & 1)) {
                V4 vel;
                V4 start_velocity;
                V4 end_velocity;
                s32 touched = 0;

                matrix = (ShrubMatrix *)(shrub_matrices + (id << 6));
                if (fabs_asm(matrix->pos.z - hero.pos.z) < 0.5f &&
                    dist2_xy(&matrix->pos, &hero.pos) < 4.0f) {
                    f32 ang;

                    touched = 1;
                    ang = fast_atan2(matrix->pos.x - hero.pos.x, matrix->pos.y - hero.pos.y);
                    angle_add(ang, rand_range(-0.5235988f, 0.5235988f));
                    vel.x = fast_cos(ang) * rand_range(0.080000006f, 0.16000001f);
                    vel.y = fast_sin(ang) * rand_range(0.080000006f, 0.16000001f);
                    vel.z = 0.0f;
                    vec_add_ba(&vel, &vel, &hero.vel);
                    vel.z = 0.080000006f;
                } else if (fabs_asm(matrix->pos.z - *(f32 *)(holostar_boss_moby + 0x18)) < 0.5f &&
                           dist2_xy(&matrix->pos, holostar_boss_moby + 0x10) < 4.0f) {
                    f32 ang;

                    touched = 1;
                    ang = fast_atan2(matrix->pos.x - *(f32 *)(holostar_boss_moby + 0x10),
                                        matrix->pos.y - *(f32 *)(holostar_boss_moby + 0x14));
                    angle_add(ang, rand_range(-0.5235988f, 0.5235988f));
                    vel.x = fast_cos(ang) * rand_range(0.080000006f, 0.16000001f);
                    vel.y = fast_sin(ang) * rand_range(0.080000006f, 0.16000001f);
                    vel.z = 0.0f;
                    vec_add_ab(&vel, &vel, *(u8 **)(holostar_boss_moby + 0x68) + 0x110);
                    vel.z = 0.080000006f;
                }
                if (touched) {
                    shrub->x16 |= 1;
                    shrub_debris_spawn((u8 *)shrub, (u8 *)matrix, (vu0_q *)&vel);
                    level_l01_sound_play(0x10, 0, 0, 0);
                    qzero(&start_velocity);
                    qzero(&end_velocity);
                    for (i = 0; i < 12; i++) {
                        start_velocity.x = rand_range(-0.10000001f, 0.20000002f);
                        start_velocity.y = rand_range(-0.10000001f, 0.20000002f);
                        start_velocity.z = rand_range(0.10000001f, 0.20000002f);
                        end_velocity.w = start_velocity.w = rand_range(0.1f, 0.4f);
                        end_velocity.z = 0.0f;
                        particle_spawn_three_phase(&matrix->pos, &start_velocity, &end_velocity,
                                          colour_lerp(0x80004080, 0x80408080, rand_range(0.0f, 1.0f)),
                                          colour_lerp(0x4080, 0x408080, rand_range(0.0f, 1.0f)),
                                          rand_int(1, 8), rand_int(8, 0x11),
                                          rand_int(0xC, 0x19), 0x1003C);
                    }
                }
            }
            member++;
        }
    }
    /* The draw callback shows what is left of both groups. */
    draw_callback2_add(breakable_shrubs_draw, moby);
}
/* localdecomp:end func_L23_003A7048 */

/* localdecomp:start func_L23_003A77F0 */
extern u16 **shrub_groups_holostar_us;
__asm__(".extern D_L23_001D676C, 16");
extern s32 shrub_group_count;
__asm__(".extern D_L23_001D6770, 16");
extern u8 *shrub_instances;
__asm__(".extern D_L23_001DFF08, 16");
extern s16 shrub_class_ids[];


/* Finds the two shrub groups the moby manages, the first holding at least four shrubs of class
   0xDB6 and the second at least four of class 0xD9D, stores their indices (or -1) in pvars and
   moves to state 1. */
void breakable_shrubs_init(u8 *moby) {
    CrushableShrubsPvars *groups = *(CrushableShrubsPvars **)(moby + 0x68);
    s32 i;
    s32 count_db6;
    s32 count_d9d;
    u16 *member;
    u8 *shrub;
    s16 oclass;

    groups->group_db6 = -1;
    groups->group_d9d = -1;
    for (i = 0; i < shrub_group_count; i++) {
        member = shrub_groups_holostar_us[i];
        count_db6 = 0;
        count_d9d = 0;
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[i])) {
            shrub = shrub_instances + ((*member & 0x7FFF) << 5);
            if (shrub == 0)
                break;
            oclass = shrub_class_ids[shrub[0x1A]];
            if (oclass == 0xD9D) {
                count_d9d++;
            } else if (oclass == 0xDB6) {
                count_db6++;
            }
            if (count_d9d >= 4) {
                groups->group_d9d = i;
                break;
            }
            if (count_db6 >= 4) {
                groups->group_db6 = i;
                break;
            }
            member++;
        }
        if (groups->group_db6 >= 0 && groups->group_d9d >= 0)
            break;
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L23_003A77F0 */

/* localdecomp:start func_L23_003A7908 */
#include "vu0.h"
extern s16 shrub_class_ids[];
extern s32 shrub_debris_colour;
__asm__(".extern D_L23_001DE120, 4");
extern s32 shrub_debris_source_class_1bd6;
__asm__(".extern D_L23_001DE124, 4");
extern s32 shrub_debris_source_class_1bd7;
__asm__(".extern D_L23_001DE128, 4");
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern f32 vec_length(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern f32 fast_sin(f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void debris_init(u8 *, s32, s32, vu0_q *, vu0_q *, s32, s32, f32);
extern void drop_piece_update(u8 *);

/* Spawns the loose moby that replaces a knocked-over shrub (class 0x1BD6 or 0x1BD7, chosen by
   the shrub's class), placed, scaled and colored, and throws it as debris with the given
   velocity and a small spin. Returns it, or null. */
u8 *shrub_debris_spawn(u8 *shrub, u8 *matrix, vu0_q *velocity)
{
    s32 oclass = -1;
    s16 shrub_class = shrub_class_ids[shrub[0x1A]];
    u8 *moby;
    f32 spin_sine;
    f32 spin[4];

    if (shrub_class == shrub_debris_source_class_1bd6) {
        oclass = 0x1BD6;
    }
    if (shrub_class == shrub_debris_source_class_1bd7) {
        oclass = 0x1BD7;
    }
    if (oclass < 0) {
        return 0;
    }
    moby = moby_spawn(oclass, 0x80);
    if (moby != 0) {
        moby_follow_parent(moby, 0);
        moby_set_colour_packed(moby, shrub_debris_colour);
        *(f32 *)(moby + 0x2C) *= vec_length(matrix + 0x20);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(matrix + 0x30);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        refresh_moby_spatial_bounds_from_basis(moby);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x100) & ~0x30;
        *(void (**)(u8 *))(moby + 0x64) = drop_piece_update;
        *(s32 *)(moby + 0x98) = 0;
        *(s32 *)(*(u8 **)(moby + 0x68) + 0x54) = 0;
        spin_sine = fast_sin(0.0069813174f);
        vec_random_direction_length(spin, spin_sine, spin_sine);
        spin[3] = sqrt_asm(1.0f - spin_sine * spin_sine);
        debris_init(moby, 2, 0, velocity, (vu0_q *)spin, 0xFF, 0x96, 15.0f);
        *(u16 *)(moby + 0x34) &= ~2;
    }
    return moby;
}
/* localdecomp:end func_L23_003A7908 */

/* localdecomp:start func_L23_003A7A90 */
extern u16 **shrub_groups_holostar_us_3A7A90;
__asm__(".extern D_L23_001D676C_3A7A90, 4");
extern u8 *shrub_matrices;
__asm__(".extern D_L23_001DFF10, 16");
extern u8 camera_transform_holostar[];
extern s32 shrub_broken_textures[2];
__asm__(".extern D_L23_001DE118, 8");
extern f32 shrub_sprite_camera_offset;
__asm__(".extern D_L23_001DE0F8, 4");
extern f32 shrub_sprite_fade_start_dist;
__asm__(".extern D_L23_001DE0FC, 4");
extern f32 shrub_sprite_fade_end_dist;
__asm__(".extern D_L23_001DE100, 4");
extern s32 shrub_sprite_colour;
__asm__(".extern D_L23_001DE104, 4");
extern s32 shrub_sprite_colour_d9d;
__asm__(".extern D_L23_001DE108, 4");
extern f32 shrub_sprite_height;
__asm__(".extern D_L23_001DE10C, 4");
extern f32 shrub_sprite_height_d9d;
__asm__(".extern D_L23_001DE110, 4");
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 dist2_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, void *, s32);
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Draw callback for the two shrub groups: a flat quad on each broken shrub of the first group,
   and a camera-facing quad in front of each still standing shrub of the second, colored by its
   class. Both fade out with distance and are skipped when far to the side of the view. */
void breakable_shrubs_draw(u8 *moby)
{
    s32 *groups = *(s32 **)(moby + 0x68);
    ArcPropQuad quad;
    V4 axis;
    V4 matrix[4];
    u16 *member;
    u8 *shrub;
    u8 *shrub_matrix;
    s32 index = 0;
    s32 last_texture = -1;
    s32 texture;
    s32 color;
    s32 base_color;
    f32 direction;
    f32 view_angle;
    f32 height;

    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    qzero(quad.pos[0]);
    quad.tex0 = 0xFF9000000379L;
    qzero(quad.pos[2]);
    quad.count = 5;
    quad.alpha = 0x8000000044L;
    quad.pos[0][0] = -1.0f;
    qzero(quad.pos[1]);
    quad.pos[0][3] = 1.0f;
    quad.pos[2][1] = -1.0f;
    quad.pos[1][1] = 1.0f;
    quad.pos[1][3] = 1.0f;
    quad.pos[2][3] = 1.0f;
    qzero(quad.pos[3]);
    quad.pos[3][0] = 1.0f;
    quad.pos[3][3] = 1.0f;
    if (groups[0] >= 0) {
        member = shrub_groups_holostar_us_3A7A90[groups[0]];
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[groups[0]])) {
            shrub = shrub_instances + ((*member & 0x7FFF) << 5);
            if (shrub == 0)
                break;
            index++;
            if (shrub[0x16] & 1) {
                f32 dist;

                shrub_matrix = shrub_matrices + ((*member & 0x7FFF) << 6);
                direction = fast_atan2(*(f32 *)(shrub_matrix + 0x30) - *(f32 *)&camera_transform_holostar[0],
                                    *(f32 *)(shrub_matrix + 0x34) - *(f32 *)&camera_transform_holostar[4]);
                view_angle = angle_between(*(f32 *)&camera_transform_holostar[0x18], direction);
                dist = dist2_xy(shrub_matrix + 0x30, camera_transform_holostar);
                if (!(view_angle > 1.2217305f && dist > 64.0f) && !(dist > 1600.0f)) {
                    if (dist > 1024.0f) {
                        color = colour_lerp(0x50000000, 0, (dist - 1024.0f) / (1600.0f - 1024.0f));
                        quad.rgba[3] = color;
                        quad.rgba[2] = color;
                        quad.rgba[1] = color;
                        quad.rgba[0] = color;
                    } else {
                        quad.rgba[3] = 0x50000000;
                        quad.rgba[2] = 0x50000000;
                        quad.rgba[1] = 0x50000000;
                        quad.rgba[0] = 0x50000000;
                    }
                    texture = shrub_broken_textures[index % 2];
                    if (texture != last_texture) {
                        quad.tex = fx_tex0(texture);
                        last_texture = texture;
                    }
                    fx_quad_draw(&quad, shrub_matrix, 0);
                }
            }
            member++;
        }
    }
    quad.tex = fx_tex0(0x6B);
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 1.0f;
    quad.uv[1][1] = 0.0f;
    quad.uv[2][0] = 0.0f;
    quad.uv[2][1] = 1.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    quad.pos[0][0] = -0.5f;
    *(u128_t *)&axis = 0;
    quad.pos[2][0] = -0.5f;
    quad.pos[0][1] = 1.0f;
    quad.pos[1][0] = 0.5f;
    quad.pos[3][0] = 0.5f;
    quad.pos[1][1] = 1.0f;
    quad.pos[2][1] = 0.0f;
    quad.pos[3][1] = 0.0f;
    axis.z = 1.0f;
    axis.w = 1.0f;
    if (groups[1] >= 0) {
        member = shrub_groups_holostar_us_3A7A90[groups[1]];
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[groups[1]])) {
            shrub = shrub_instances + ((*member & 0x7FFF) << 5);
            if (shrub == 0)
                break;
            if (!(shrub[0x16] & 1)) {
                f32 dist;

                height = shrub_sprite_height;
                base_color = shrub_sprite_colour;
                if (shrub_class_ids[shrub[0x1A]] == 0xD9D) {
                    height = shrub_sprite_height_d9d;
                    base_color = shrub_sprite_colour_d9d;
                }
                shrub_matrix = shrub_matrices + ((*member & 0x7FFF) << 6);
                direction = fast_atan2(*(f32 *)(shrub_matrix + 0x30) - *(f32 *)&camera_transform_holostar[0],
                                    *(f32 *)(shrub_matrix + 0x34) - *(f32 *)&camera_transform_holostar[4]);
                view_angle = angle_between(*(f32 *)&camera_transform_holostar[0x18], direction);
                dist = dist2_xy(shrub_matrix + 0x30, camera_transform_holostar);
                if (!(view_angle > 1.2217305f && dist > 64.0f) && !(dist > shrub_sprite_fade_end_dist)) {
                    if (dist > shrub_sprite_fade_start_dist) {
                        color = colour_lerp(base_color, 0, (dist - shrub_sprite_fade_start_dist) / (shrub_sprite_fade_end_dist - shrub_sprite_fade_start_dist));
                        quad.rgba[3] = color;
                        quad.rgba[2] = color;
                        quad.rgba[1] = color;
                        quad.rgba[0] = color;
                    } else {
                        quad.rgba[3] = base_color;
                        quad.rgba[2] = base_color;
                        quad.rgba[1] = base_color;
                        quad.rgba[0] = base_color;
                    }
                    matrix[2].x = fast_cos(direction);
                    matrix[2].y = fast_sin(direction);
                    matrix[2].z = 0.0f;
                    vec_scale(&matrix[1], &axis, height);
                    vec3_cross(&matrix[0], &matrix[1], &matrix[2]);
                    matrix[3].x = fast_cos(direction) * -shrub_sprite_camera_offset;
                    matrix[3].y = fast_sin(direction) * -shrub_sprite_camera_offset;
                    matrix[3].z = 0.0f;
                    vec_add_ba(&matrix[3], &matrix[3], shrub_matrix + 0x30);
                    fx_quad_draw(&quad, &matrix[0], 0);
                }
            }
            member++;
        }
    }
}
/* localdecomp:end func_L23_003A7A90 */

/* localdecomp:start func_L23_003A8028 */
typedef struct { u8 pad0[0x24]; f32 x24; } FallingSceneryMobyClass;
typedef struct { u8 pad0[0x2C]; f32 damage; } FallingSceneryHit;
typedef struct {
    u8 pad0[0x10];
    V4 pos;
    u8 x20;
    u8 pad21[2];
    u8 x23;
    FallingSceneryMobyClass *cls;
    u8 pad28[4];
    f32 scale;
    u8 x30;
    u8 pad31[3];
    u16 x34;
    u8 pad36[0x46];
    u16 x7C;
    u8 pad7E[0x18];
    u16 timer;
    u8 pad98[0x10];
    u8 xA8;
    u8 padA9;
    s16 xAA;
    u8 padAC[0x14];
    V4 xC0;
    u8 padD0[0x28];
    f32 xF8;
} FallingSceneryMoby;
typedef struct {
    s32 tie_group;
    s32 shrub_group;
    f32 ground_z;
    f32 health;
    u8 pad10[4];
    f32 fall_speed;
    s32 shake_timer;
    s32 sound_slot;
    s32 kind;
    u8 pad24[8];
    s32 dust_alpha;
    f32 rest_x;
    f32 rest_y;
    u8 pad38[0x18];
    u8 links[0x10];
} FallingSceneryPvars;

extern struct Hero hero;
extern u8 sound_slots_base[];
extern PropKind falling_scenery_kinds[];
extern u8 camera_transform_holostar[];
extern s32 frame_counter;
__asm__(".extern D_L23_001DEC40, 16");
extern s32 frame_counter_3A8028;
__asm__(".extern D_L23_001DEC40_3A8028, 4");
extern s32 shake_duration_holostar;
__asm__(".extern D_L23_001DE130, 4");
extern s32 falling_scenery_next_hit_frame;
__asm__(".extern D_L23_001DE134, 4");
extern V4 falling_scenery_smoke_offsets[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE140, 4");
extern s32 zero_vector[2];
__asm__(".extern D_L23_001D66B0, 16");
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u16 **shrub_groups_holostar_us;
__asm__(".extern D_L23_001D676C, 16");
extern u8 *shrub_instances;
__asm__(".extern D_L23_001DFF08, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");

extern void hanging_prop_init(FallingSceneryInitMoby *);
extern void hanging_prop_dust_draw(u8 *);
extern u8 *particle_spawn_droplet(void *, void *, s32, s32, float, float, s32, float);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 fast_atan2(f32, f32);
extern s32 timer_tick(void *);
extern s32 lerp_int(s32, s32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 moby_state_entered(u8 *);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_attachments_place(void *, void *);
extern void moby_set_state(u8 *, s32, s32);
extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void sound_stop(s32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_bangle_sphere(void *, s32, void *);
extern void moby_class_bangles(void *, s32 *, s32 *);
extern u8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_0013D3E0(void);

/* Update of a breakable hanging prop that takes the place of a tie. Hits shake it and shed
   pieces and particles; at no health it drops, trailing debris, and once on the ground it
   settles with dust, marking its shrub group and tie group. */
void hanging_prop_update(FallingSceneryMoby *moby)
{
    FallingSceneryPvars *pvars = (FallingSceneryPvars *)*(void **)((u8 *)moby + 0x68);
    FallingSceneryHit *hit;
    V4 a, b, c, d, e, g, f, m, k;
    s32 i, alpha, bangle, j, k5, i2b, i3b;
    s32 bangle_mask, bangle_count;
    f32 half_width, base_width, size, direction, fade, fade_in, fade_out, spin;
    u16 *member;
    u8 *sound_slot_entry;

    if (pvars->tie_group < 0)
        return;
    switch (moby->x20) {
    case 0:
        hanging_prop_init((FallingSceneryInitMoby *)moby);
        break;
    case 1:
        timer_tick(&pvars->shake_timer);
        if (falling_scenery_kinds[pvars->kind].oclass == 0x1D20 &&
            (frame_counter & 3) == (((s32)moby >> 8) & 3)) {
            for (i = 0; i < 3; i++) {
                vec_scale(&a, &falling_scenery_smoke_offsets[i], moby->scale / moby->cls->x24);
                vec_rotate_by_matrix(&a, &a, &moby->xC0);
                vec_add_ab(&a, &a, &moby->pos);
                b.x = rand_range_signed(0.0f, 0.0060000005f);
                b.y = rand_range_signed(0.0f, 0.0060000005f);
                b.z = 0.080000006f;
                b.w = 0.8f;
                c = b;
                c.w = 1.6f;
                particle_spawn_three_phase(&a, &b, &c, 0x80000000, 0x60202020, 1, 0x32, 0x19, -1);
            }
        }
        hit = (FallingSceneryHit *)damage_queue_get(moby, -1, 0);
        if (hit != 0) {
            if (frame_counter_3A8028 >= falling_scenery_next_hit_frame && pvars->shake_timer <= 0 && 3.0f < hit->damage) {
                moby_play_sound(1, 0x10, moby);
                pvars->health -= hit->damage;
                pvars->shake_timer = shake_duration_holostar;
                falling_scenery_next_hit_frame = frame_counter + pvars->shake_timer;
                moby->x34 &= ~0x10;
                if (hero.pos.z - pvars->ground_z < 0.5f) {
                    f32 hero_direction, half_size, corner_distance;

                    hero_direction = fast_atan2(hero.hand_history[14][1].x - moby->pos.x, hero.hand_history[14][1].y - moby->pos.y);
                    half_size = moby->scale * 0.5f / moby->cls->x24;
                    corner_distance = half_size * half_size;
                    corner_distance = sqrt_asm(corner_distance + corner_distance);
                    a.x = moby->pos.x + corner_distance * fast_cos(hero_direction);
                    a.y = moby->pos.y + corner_distance * fast_sin(hero_direction);
                    a.z = hero.hand_history[14][1].z < moby->pos.z + half_size * 20.0f ? hero.hand_history[14][1].z : moby->pos.z + half_size * 20.0f;
                    vec_sub_ab(&b, &hero.hand_history[14][1], &a);
                    vec_set_length(&b, &b, 1.0f);
                    *(u128_t *)&c = 0;
                    c.z = 1.0f;
                    c.w = 1.0f;
                    g = b;
                    vec3_cross(&d, &c, &g);
                    vec3_cross(&e, &g, &d);
                    qzero(&c);
                    vec_sub_ab(&f, &a, &moby->pos);
                    glint_pieces_spawn(moby, &a, 1.0f, 10, 1, zero_vector, 3.0f, 1.75f, 2.25f, 0x50604040, 0, 0xB4);
                    for (j = 7; j >= 0; j--) {
                        f32 angle = rand_range(-3.1415927f, 3.1415927f);
                        f32 floor_z;

                        m.x = rand_range(0.10000001f, 0.20000002f) * fast_cos(angle);
                        m.y = rand_range(0.10000001f, 0.20000002f) * fast_sin(angle);
                        m.z = rand_range(0.020000001f, 0.040000003f);
                        vec_rotate_by_matrix(&m, &m, &d);
                        vec_scale(&k, &m, 0.25f);
                        k.z = -0.10000001f;
                        particle_spawn_three_phase(&a, &m, &k, colour_lerp(0x80202020, 0x80707070, rand_range(0.0f, 1.0f)), 0x40707070, 4, ((rand_below(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
                        size = rand_range(0.05f, 0.2f);
                        floor_z = pvars->ground_z - 1.0f;
                        particle_spawn_droplet(&a, &m, 0, 0x80606060, size, floor_z, rand_int(1, 2), 0.004f);
                    }
                }
            }
            moby->xA8 = 0xFF;
        }
        if (pvars->shake_timer > 0) {
            f32 angle = rand_range(-3.1415927f, 3.1415927f);
            f32 half_extent;
            f32 shake = (f32)(pvars->shake_timer - 1) / (f32)shake_duration_holostar;
            shake = shake * 0.24000001f;
            a.x = pvars->rest_x - moby->pos.x + shake * fast_cos(angle);
            a.y = pvars->rest_y - moby->pos.y + shake * fast_sin(angle);
            a.z = 0.0f;
            a.w = 1.0f;
            vec_add_ab(&moby->pos, &moby->pos, &a);
            moby_attachments_place(moby, pvars->links);
            half_extent = moby->scale * 0.5f / moby->cls->x24;
            for (k5 = 5; k5 >= 0; k5--) {
                a = moby->pos;
                a.z = rand_range(pvars->ground_z, moby->pos.z);
                if (rand_below(2) != 0) {
                    a.x += (f32)(rand_int(0, 1) * 2 - 1) * (half_extent + 0.24000001f);
                    a.y += rand_range(-half_extent, half_extent);
                } else {
                    a.y += (f32)(rand_int(0, 1) * 2 - 1) * (half_extent + 0.24000001f);
                    a.x += rand_range(-half_extent, half_extent);
                }
                vec_sub_ab(&b, &a, &moby->pos);
                b.z = 0.0f;
                vec_set_length(&b, &b, rand_range(0.0f, 0.020000001f));
                qzero(&c);
                b.w = 0.6f;
                c.z = -0.16000001f;
                c.w = 0.75f;
                particle_spawn_three_phase(&a, &b, &c, colour_lerp(0x60202020, 0x60707070, rand_range(0.0f, 1.0f)), 0x30707070, 4, ((rand_below(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
            }
        }
        if (pvars->health <= 0.0f)
            moby_set_state((u8 *)moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered((u8 *)moby) != 0) {
            u8 *st;

            pvars->sound_slot = moby_play_sound(0, 0x14, moby);
            pvars->fall_speed = 0;
            st = camera_transform_holostar;
            moby->x30 = 0xFF;
            *(f32 *)(st + 0x20) = 0.1f;
            *(s32 *)(st + 0x28) = 250;
            *(s32 *)(st + 0x2C) = 0;
        }
        direction = rand_range(-3.1415927f, 3.1415927f);
        pvars->fall_speed += 0.0024f;
        a.x = pvars->rest_x - moby->pos.x + fast_cos(direction) * 0.24000001f;
        a.y = pvars->rest_y - moby->pos.y + fast_sin(direction) * 0.24000001f;
        a.z = -pvars->fall_speed;
        a.w = 1.0f;
        vec_add_ab(&moby->pos, &moby->pos, &a);
        moby_attachments_place(moby, pvars->links);
        half_width = moby->scale * 0.5f / moby->cls->x24;
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            f32 z;

            moby_class_bangles(moby, &bangle_mask, &bangle_count);
            bangle = rand_int(0, bangle_count - 1);
            moby_bangle_sphere(moby, bangle, &b);
            c = moby->pos;
            z = rand_range(pvars->ground_z, moby->pos.z);
            qzero(&d);
            c.z = z - (b.z - moby->pos.z);
            b.z = z;
            vec_sub_ab(&e, &b, &moby->pos);
            e.z = -pvars->fall_speed * 0.5f;
            vec_set_length(&e, &e, rand_range(0.020000001f, 0.16000001f));
            e.w = 1.0f;
            spin = rand_range(-10.0f, 10.0f);
            if (falling_scenery_kinds[pvars->kind].x10 != 0 && rand_below(2) != 0) {
                func_L01_003F79D8(moby, 2, moby->xAA, bangle, &c, &d, &e, 0xFF, spin, 10.0f, 0xB4, 0, 0x80);
            } else {
                g = c;
                if (rand_below(2) != 0) {
                    g.x += (f32)(rand_int(0, 1) * 2 - 1) * half_width;
                    g.y += rand_range(-half_width, half_width);
                } else {
                    g.y += (f32)(rand_int(0, 1) * 2 - 1) * half_width;
                    g.x += rand_range(-half_width, half_width);
                }
                glint_pieces_spawn(moby, &g, 1.0f, 2, 1, zero_vector, 3.0f, 1.75f, 3.25f, 0x50604040, 0, 0xB4);
            }
            if (rand_below(2) != 0) {
                explosion_spawn((u8 *)&b, 0, 10, 10, 0, 10, 10, 1, rand_range(0.2f, 0.5f), 0.0f, 0.0f, 0.0f,
                                  0, 0, 0, 0, 0, 0, 0, 0, 0x80F7F7, 0xF0F7, 0x70000000, 0x700020FF,
                                  0x8FAF, 0x70303280, 0x7F103030, 0x280000FF, 0x3064FF, 0);
            }
        }
        for (i2b = 0; i2b < 3; i2b++) {
            b = moby->pos;
            b.z = rand_range(pvars->ground_z, moby->pos.z);
            if (rand_below(2) != 0) {
                b.x += (f32)(rand_int(0, 1) * 2 - 1) * half_width;
                b.y += rand_range(-half_width, half_width);
            } else {
                b.y += (f32)(rand_int(0, 1) * 2 - 1) * half_width;
                b.x += rand_range(-half_width, half_width);
            }
            vec_sub_ab(&c, &b, &moby->pos);
            c.z = rand_range(-pvars->fall_speed, half_width);
            vec_set_length(&c, &c, rand_range(0.020000001f, 0.16000001f));
            qzero(&d);
            c.w = 0.4f;
            d.w = 3.0f;
            vec_sub_ab(&e, &b, &moby->pos);
            vec_add_ab(&e, &e, &a);
            e.z = rand_range(-pvars->fall_speed, 0.0f);
            vec_set_length(&e, &e, rand_range(0.0f, 0.16000001f));
            e.w = rand_range(0.05f, 0.2f);
            particle_spawn_three_phase(&b, &c, &d, 0x75000000, 0x60404040, 4, 8, 8, -1);
            if (frame_counter & 1) {
                f32 floor_z = pvars->ground_z - 1.0f;

                particle_spawn_droplet(&b, &e, 0, 0x80606060, e.w, floor_z, rand_int(1, 2), 0.004f);
            } else {
                f32 floor_z;

                b.z = pvars->ground_z;
                e.z = rand_range(0.0f, 0.16000001f);
                floor_z = pvars->ground_z - 1.0f;
                particle_spawn_droplet(&b, &e, 0, 0x80606060, e.w, floor_z, rand_int(1, 2), 0.004f);
            }
            b.z = pvars->ground_z + rand_range(0.0f, (moby->pos.z - pvars->ground_z) * 0.5f);
            c.z = 0.0f;
            particle_spawn_three_phase(&b, &c, &d, colour_lerp(0x80202020, 0x80707070, rand_range(0.0f, 1.0f)), 0x40707070, 4, ((rand_below(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
        }
        if (moby->pos.z < pvars->ground_z)
            moby_set_state((u8 *)moby, 3, -1);
        fade_in = (f32)moby->timer / 60.0f;
        fade_in = 1.0f < fade_in ? 1.0f : fade_in;
        pvars->dust_alpha = lerp_int(0, 0x70, fade_in);
        draw_callback2_add(hanging_prop_dust_draw, (u8 *)moby);
        break;
    case 3:
        if (moby_state_entered((u8 *)moby) != 0) {
            u8 *st = camera_transform_holostar;

            *(s32 *)(st + 0x28) = 0x32;
            *(f32 *)(st + 0x20) = 0.25f;
            moby->x23 = 0;
            moby->x34 = (moby->x34 & 0xFEFF) | 0x2800;
            moby->xF8 = rand_angle();
            moby->x7C = 0;
            moby->x34 &= 0xFFBE;
            moby->pos.z = pvars->ground_z + moby->scale / moby->cls->x24 * 0.094f;
            moby->scale *= falling_scenery_kinds[pvars->kind].xC;
            if (pvars->sound_slot != -1) {
                sound_slot_entry = sound_slots_base + (pvars->sound_slot << 7);
                if (*(void **)(sound_slot_entry + 0xDC) == moby && sound_slot_entry[0xD0] != 0)
                    sound_stop(pvars->sound_slot);
            }
            pvars->sound_slot = -1;
            if (pvars->shrub_group >= 0) {
                member = shrub_groups_holostar_us[pvars->shrub_group];
                while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[pvars->shrub_group])) {
                    u8 *ent = shrub_instances + ((*member & 0x7FFF) << 5);

                    if (ent == 0)
                        break;
                    ent[0x16] |= 1;
                    member++;
                }
            }
            member = scenery_groups_holostar[pvars->tie_group];
            while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[pvars->tie_group])) {
                u8 *ent = scenery_instances_holostar + ((*member & 0x7FFF) << 5);

                if (ent == 0)
                    break;
                ent[0x1E] |= 4;
                member++;
            }
        }
        fade = (f32)moby->timer / 50.0f;
        fade = 1.0f < fade ? 1.0f : fade;
        alpha = lerp_int(0, 0x80, fade);
        moby->x23 = alpha;
        base_width = moby->scale * 0.5f / moby->cls->x24;
        if ((s8)alpha >= 0) {
            for (i3b = 0; i3b < 3; i3b++) {
                a = moby->pos;
                a.x += rand_range(-base_width, base_width) * 0.8f;
                a.y += rand_range(-base_width, base_width) * 0.8f;
                a.z = pvars->ground_z;
                vec_sub_ab(&b, &a, &moby->pos);
                b.z = rand_range(1.0f, 4.0f * base_width);
                vec_set_length(&b, &b, rand_range(0.020000001f, 0.16000001f) * 2.0f);
                qzero(&c);
                b.w = 0.5f;
                c.w = rand_range(1.5f, 3.0f);
                particle_spawn_three_phase(&a, &b, &c, colour_lerp(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((rand_below(0x14) + 0x1E) * 5 + 2) / 6, ((rand_below(0xA) + 0x1E) * 5 + 2) / 6, -1);
            }
        }
        a = moby->pos;
        a.x += rand_range(-base_width, base_width) * 0.5f;
        a.y += rand_range(-base_width, base_width) * 0.5f;
        a.z = pvars->ground_z;
        vec_sub_ab(&b, &moby->pos, &a);
        vec_scale(&b, &b, 1.0f / 60.0f);
        b.z = rand_range(0.020000001f, 0.16000001f);
        qzero(&c);
        b.w = 0.5f;
        c.z = b.z;
        c.w = rand_range(1.5f, 3.0f);
        particle_spawn_three_phase(&a, &b, &c, colour_lerp(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((rand_below(0x14) + 0x1E) * 5 + 2) / 6, ((rand_below(0xA) + 0x1E) * 5 + 2) / 6, -1);
        if (moby->timer >= 0xA8)
            moby->x34 = (moby->x34 & 0xD7FF) | 2;
        fade_out = (f32)moby->timer / 100.0f;
        fade_out = 1.0f < fade_out ? 1.0f : fade_out;
        pvars->dust_alpha = lerp_int(0x70, 0, fade_out);
        draw_callback2_add(hanging_prop_dust_draw, (u8 *)moby);
        break;
    }
    moby->timer++;
}
/* localdecomp:end func_L23_003A8028 */

/* localdecomp:start func_L23_003A97B8 */
/* MATCH: needs Rec14 at the top of L23_003A6688.c changed to { s32 id; f32 x4; f32 x8; s32 xC[2]; } (same 0x14 size; only .id is used elsewhere). Verified: whole file with that change, all 16 functions MATCH (full_file_check.c). */
#include "vu0.h"
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern u8 *scenery_matrices_holostar;
__asm__(".extern D_L23_001E001C, 16");
extern s16 scenery_class_ids_holostar[];
extern PropKind falling_scenery_kinds[];
extern u16 **shrub_groups_holostar_us;
__asm__(".extern D_L23_001D676C, 16");
extern s32 shrub_group_count;
__asm__(".extern D_L23_001D6770, 16");
extern u8 *shrub_matrices;
__asm__(".extern D_L23_001DFF10, 16");
extern s32 falling_scenery_next_hit_frame;
__asm__(".extern D_L23_001DE134, 4");
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 dist2_xy(void *, void *);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);



/* Sets up a breakable hanging prop: takes size, rotation and position from the highest tie of
   its group whose class is in the prop table, picks health by height, finds the shrub group
   lying around it and builds the list of attached objects. */
void hanging_prop_init(FallingSceneryInitMoby *moby)
{
    FallingSceneryInitPvars *pvars = moby->vars;
    u8 *tie_matrix = 0;
    f32 best_z = 0.0f;
    u16 *member;
    u16 *shrub_member;
    u8 *shrub;
    u8 *matrix;
    s32 oclass;
    s32 j;
    s32 i;
    s32 count;
    s32 best_group;
    f32 best_distance;
    f32 distance;
    f32 reach;
    V4 centre;

    member = scenery_groups_holostar[pvars->tie_group];
    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[pvars->tie_group])) {
        matrix = scenery_matrices_holostar + ((*member & 0x7FFF) << 6);
        if (matrix == 0)
            break;
        if (!(*(f32 *)(matrix + 0x38) < best_z)) {
            oclass = scenery_class_ids_holostar[(scenery_instances_holostar + ((*member & 0x7FFF) << 5))[0x1D]];
            for (j = 0; falling_scenery_kinds[j].oclass >= 0 && oclass != falling_scenery_kinds[j].oclass; j++)
                ;
            if (falling_scenery_kinds[j].oclass >= 0) {
                pvars->kind = j;
                tie_matrix = matrix;
                best_z = *(f32 *)(matrix + 0x38);
            }
        }
        member++;
    }
    pvars->radius = vec_length(tie_matrix) > vec_length(tie_matrix + 0x10) ? vec_length(tie_matrix) : vec_length(tie_matrix + 0x10);
    pvars->half_height = vec_length(tie_matrix + 0x20);
    if (pvars->kind >= 0) {
        pvars->radius *= falling_scenery_kinds[pvars->kind].x4;
        pvars->half_height *= falling_scenery_kinds[pvars->kind].x8;
    }
    moby->scale *= pvars->radius;
    vec_set_length(&moby->xC0, tie_matrix, 1.0f);
    vec_set_length(&moby->xD0, tie_matrix + 0x10, 1.0f);
    vec_set_length(&moby->xE0, tie_matrix + 0x20, 1.0f);
    moby->pos = *(V4 *)(tie_matrix + 0x30);
    pvars->ground_z = raycast_down_height_front(&moby->pos, 2, moby, 2.0f);
    moby->pos.z = *(f32 *)(tie_matrix + 0x38) + pvars->half_height;
    reach = pvars->radius * 0.5f + 1.0f;
    reach = reach * reach;
    best_distance = reach + reach;
    best_group = -1;
    for (i = 0; i < shrub_group_count; i++) {
        qzero(&centre);
        count = 0;
        shrub_member = shrub_groups_holostar_us[i];
        while (shrub_member != 0 && ((s16)shrub_member[-1] >= 0 || shrub_member == shrub_groups_holostar_us[i])) {
            shrub = shrub_matrices + ((*shrub_member & 0x7FFF) << 6);
            if (shrub == 0)
                break;
            vec_add_ab(&centre, shrub + 0x30, &centre);
            count++;
            shrub_member++;
            if (count > 16)
                break;
        }
        if (count != 0) {
            vec_scale(&centre, &centre, 1.0f / count);
            if (count < 0x10) {
                distance = dist2_xy(&centre, tie_matrix + 0x30);
                if (distance < best_distance) {
                    best_distance = distance;
                    best_group = i;
                }
            }
        }
    }
    pvars->shrub_group = best_group;
    pvars->sound_slot = -1;
    pvars->fall_speed = 0;
    pvars->shake_timer = 0;
    if (pvars->half_height < 6.0f)
        pvars->health = 25.0f;
    else if (pvars->half_height < 9.0f)
        pvars->health = 60.0f;
    else
        pvars->health = 101.0f;
    pvars->rest_position = *(u128_t *)&moby->pos;
    qzero(&pvars->x40);
    moby->x21 = 0xFF;
    moby->x34 |= 0x110;
    falling_scenery_next_hit_frame = 0;
    moby_build_attachment_transforms(moby, pvars->links, 0x10, -1, pvars->tie_group, pvars->shrub_group, 7, 0);
    moby->x34 |= 0x41;
    moby_set_state((u8 *)moby, 1, -1);
}
/* localdecomp:end func_L23_003A97B8 */

/* localdecomp:start func_L23_003A9C40 */
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern s16 scenery_class_ids_holostar[];
extern PropKind falling_scenery_kinds[];

/* Returns 1 if tie group idx has a tie whose class is in the breakable prop table, else 0. */
s32 tie_group_has_prop(s32 tie_group)
{
    u16 *member = scenery_groups_holostar[tie_group];
    u8 *tie;
    s32 oclass;
    s32 i;

    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[tie_group])) {
        tie = scenery_instances_holostar + ((*member & 0x7FFF) << 5);
        if (tie == 0)
            break;
        oclass = scenery_class_ids_holostar[tie[0x1D]];
        for (i = 0; falling_scenery_kinds[i].oclass >= 0; i++) {
            if (oclass == falling_scenery_kinds[i].oclass)
                return 1;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003A9C40 */

/* localdecomp:start func_L23_003A9D00 */
#include "vu0.h"
extern CameraPositionBlock camera_state;
extern long fx_tex0(s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback for a falling or landed prop: draws a ring of tilted translucent quads around
   its rest position, just above the ground, with the alpha in pvars+0x2C. Probably a dust cloud. */
void hanging_prop_dust_draw(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    DustRingQuad quad;
    s32 i;
    s32 count;
    s32 color;
    f32 camera_direction;
    f32 slot_angle;
    f32 tilt;

    quad.x78 = fx_tex0(0x6A);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 4;
    quad.x88 = 0x8000000044L;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x64 = 0;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    color = (*(s32 *)(pvars + 0x2C) << 24) | 0x303030;
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    *(u128_t *)&quad.axis = 0;
    quad.m[0][0] = 3.0f;
    quad.m[0][3] = 1.0f;
    quad.c4C = color;
    quad.m[1][1] = 3.0f;
    quad.c48 = color;
    quad.m[1][3] = 1.0f;
    quad.c44 = color;
    quad.c40 = color;
    quad.m[2][3] = 1.0f;
    quad.m[2][1] = -3.0f;
    quad.m[3][0] = -3.0f;
    quad.m[3][3] = 1.0f;
    quad.axis.z = 1.0f;
    quad.axis.w = 1.0f;
    count = *(f32 *)(pvars + 0x24) * 8.0f / 3.0f;
    for (i = 0; i < count; ) {
        camera_direction = fast_atan2(camera_state.x140 - *(f32 *)(moby + 0x10),
                            camera_state.x144 - *(f32 *)(moby + 0x14));
        slot_angle = angle_wrap_front((f32)i * 2 * 3.1415927f / (f32)count);
        tilt = (f32)((frame_counter + i * 16) % 100) / 100.0f * 6.2831855f - 1.5707964f;
        if (angle_wrap_front(camera_direction - slot_angle) > 0.0f) {
            tilt = -tilt;
        }
        i++;
        quad.r[2].x = fast_cos(camera_direction);
        quad.r[2].y = fast_sin(camera_direction);
        quad.r[2].z = 0.0f;
        vec_rotate_axis(&quad.r[0], &quad.axis, &quad.r[2], tilt);
        vec3_cross(&quad.r[1], &quad.r[0], &quad.r[2]);
        quad.r[3].x = fast_cos(slot_angle) * (*(f32 *)(pvars + 0x24) * 0.6f);
        quad.r[3].y = fast_sin(slot_angle) * (*(f32 *)(pvars + 0x24) * 0.6f);
        quad.r[3].z = 0.0f;
        vec_add_ab(&quad.r[3], &quad.r[3], pvars + 0x30);
        quad.r[3].z = *(f32 *)(pvars + 0x8) + 0.6f;
        fx_quad_draw(&quad, &quad.r[0], 1);
    }
}
/* localdecomp:end func_L23_003A9D00 */

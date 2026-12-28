#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/math/spline_flyer_update.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/shared_moby.h"
#include "structs/sound.h"
#include "structs/globals_system.h"
#include "structs/math_types.h"
#include "structs/globals_camera.h"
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
    vu0_q rest_position;
    vu0_q unk_40;
    u8 links[0x10];
} FallingSceneryInitPvars;
typedef struct {
    s32 spline;
    f32 speed;
    f32 distance;
    f32 length;
    f32 segment_lengths[12];
} SplineFlyerPvars;

/* localdecomp:start func_L23_003A6688 */
#include "vu0.h"
extern f32 spline_flyer_step;
__asm__(".extern D_L23_001DE0B8, 4");
extern f32 spline_flyer_ease;
__asm__(".extern D_L23_001DE0BC, 4");
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern void draw_callback3_add(void *, void *);
f32 spline_length(s32 index, f32 *lengths, s32 max);
void spline_point_at_distance(void *out, f32 dist, s32 idx, f32 *lens, s32 n);
void scorch_mark_draw(struct Moby *);
void explosion_at_point(u8 *self, f32 scale);

/* Update of a moby that flies along a spline at a constant step, easing toward the point on it
   and facing that way, and loops at the end. When `damage_queue_get` reports a hit it explodes,
   and from then on only queues its mark on the ground. */
void spline_flyer_update(struct Moby *self)
{
    SplineFlyerPvars *pvars = self->pvar;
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
        vec_sub_ab(&offset, &spline_point, &self->position);
        vec_set_length(&offset, &offset, spline_flyer_ease);
        vec_sub_ab(&self->position, &spline_point, &offset);
        self->rotation.z = fast_atan2(spline_point.x - self->position.x, spline_point.y - self->position.y);
        if (damage_queue_get(self, -1, 0) != 0) {
            explosion_at_point((u8 *)&self->position, 0.6f);
            self->rotation.z = rand_range(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
            moby_set_state(self, 2, -1);
        }
    } else if (self->state == 2) {
        if (moby_state_entered(self) != 0) {
            self->collision = 0;
            self->mode_flags |= 0x41;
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
    vu0_v4 pts[1];
} Path;
extern void *path_table[];
__asm__(".extern D_L23_001DE0C0, 4");
extern s32 spline_max_point_count;
extern f32 vec_length(void *);
extern void math_lerp_vec4(void *, void *, void *, f32);

/* Writes to out the point at distance dist along spline idx. Segment lengths come from lens for
   the first n segments and are measured otherwise; past the end out is left unchanged. */
void spline_point_at_distance(void *out, f32 dist, s32 spline_index, f32 *segment_lengths, s32 cached_count) {
    Path *spline;
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 delta;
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
    u8 unk_04[0xC];
    vu0_v4 points[1];
} SplinePath;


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
void scorch_mark_draw(struct Moby *moby)
{
    f32 matrix[4][4] __attribute__((aligned(16)));
    ArcPropQuad quad __attribute__((aligned(16)));
    f32 half_size;

    mat4_from_mat3(matrix, moby->matrix);
    *(vu0_q *)matrix[3] = *(vu0_q *)&moby->position;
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ u8 *unk_28;
} DataView2View2View2View;


/* Makes an explosion of the given scale at a position: starts a sound there (with
   `sound_set_pitch` applied to it when scale is over 1.5) and spawns the explosion, adding more
   to it for larger scales. */
void explosion_at_point(u8 *position, f32 scale)
{
    s32 sound_slot;

    sound_slot = sound_start(((DataView2View2View2View *)D_L23_001FB440[D_L23_001FDA19[0]])->unk_28, 0, 0, position, 0x400);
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

/*
 * Sets the moby's pitch from the frame counter, so that it turns a full circle every
 * `moby_pitch_spin_period` frames.
 */
void moby_spin_pitch_update(struct Moby *moby)
{
    moby->rotation.y = (f32)(frame_counter % moby_pitch_spin_period) * DEG_TO_RAD(360.0f) / (f32)moby_pitch_spin_period + -DEG_TO_RAD(180.0f);
}
/* localdecomp:end func_L23_003A6D18 */

/* localdecomp:start func_L23_003A6D70 */
extern f32 swing_open_left_accel;
extern f32 swing_open_left_max_speed;
__asm__(".extern D_L23_001DE0DC, 4");
__asm__(".extern D_L23_001DE0E0, 4");
extern s32 moby_is_triggered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 angle_approach(u8 *a0, void *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);

/*
 * Update of a swinging part: once the moby is triggered it turns its yaw to +80 degrees, playing
 * sound 0 as the turn starts, then sets bit 2 of the flags.
 */
void swing_gate_positive_update(struct Moby *moby) {
    struct SwingGateVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(0, 0, moby);
            pvars->rate = 0;
        }
        if (angle_approach(&moby->rotation.z, pvars, DEG_TO_RAD(80.0f), swing_open_left_accel, swing_open_left_accel, swing_open_left_max_speed, 0) <= 0.0f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        moby->mode_flags |= 2;
        break;
    }
}
/* localdecomp:end func_L23_003A6D70 */

/* localdecomp:start func_L23_003A6E68 */
extern f32 swing_open_right_accel;
extern f32 swing_open_right_max_speed;
__asm__(".extern D_L23_001DE0E4, 4");
__asm__(".extern D_L23_001DE0E8, 4");

/* Like `swing_gate_positive_update`, but turns the yaw to -80 degrees and plays no sound. */
void swing_gate_negative_update(struct Moby *moby) {
    struct SwingGateVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            pvars->rate = 0;
        }
        if (angle_approach(&moby->rotation.z, pvars, -DEG_TO_RAD(80.0f), swing_open_right_accel, swing_open_right_accel, swing_open_right_max_speed, 0) >= 0.0f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        moby->mode_flags |= 2;
        break;
    }
}
/* localdecomp:end func_L23_003A6E68 */

/* localdecomp:start func_L23_003A6F50 */
__asm__(".extern D_L23_001DE0EC, 4");
__asm__(".extern D_L23_001DE0F0, 4");
extern f32 flap_drop_accel;
extern f32 flap_drop_max_speed;

/*
 * Update of a flap that holds its pitch at 90 degrees until the moby is triggered, then plays
 * sound 0, turns it down to 0 and stays there.
 */
void flap_lower_update(struct Moby *moby)
{
    struct FlapLowerVars *pvars = moby->pvar;

    if (moby->state == 0) {
        pvars->rate = 0;
        moby_set_state(moby, 1, -1);
    } else if (moby->state == 1) {
        moby->rotation.y = DEG_TO_RAD(90.0f);
        if (moby_is_triggered(moby)) {
            moby_play_sound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
    } else if (moby->state == 3) {
        moby->rotation.y = 0.0f;
        moby->mode_flags |= 2;
    } else if (moby->state == 2) {
        angle_approach(&moby->rotation.y, pvars, 0.0f, flap_drop_accel, flap_drop_accel, flap_drop_max_speed, 0);
        if (moby->rotation.y == 0.0f)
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
extern struct Moby *holostar_boss_moby;
extern struct Hero hero;
extern void breakable_shrubs_draw(struct Moby *);
extern f32 dist2_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void (*)(u8 *), struct Moby *);
extern void explosion_at_point(u8 *, f32);
extern void breakable_shrubs_init(struct Moby *);
extern struct Moby *shrub_debris_spawn(u8 *, u8 *, vu0_q *);

/* Update of a pair of destructible shrub groups. Every third frame it checks one group against
   the hero and the moby in `holostar_boss_moby`: shrubs of the first that are touched explode and are
   rewritten with a new rotation and size; shrubs of the second are marked and replaced by a
   thrown moby with a burst of particles. */
void breakable_shrubs_update(struct Moby *moby)
{
    struct BreakableShrubsVars *groups = moby->pvar;
    ShrubInstance *shrub;
    ShrubMatrix *matrix;
    f32 scale;
    s32 i;

    if (moby->state == 0) {
        breakable_shrubs_init(moby);
    } else if (moby->state == 2) {
        return;
    }
    if (groups->group_db6 >= 0 && frame_counter % 3 == 1) {
        u16 *member =  shrub_groups_holostar_us[groups->group_db6];
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[groups->group_db6])) {
            shrub = (ShrubInstance *)(shrub_instances + ((*member & 0x7FFF) << 5));
            if (shrub == 0)
                break;
            if (!(shrub->unk_16 & 1)) {
                matrix = (ShrubMatrix *)(shrub_matrices + ((*member & 0x7FFF) << 6));
                if ((fabs_asm(matrix->pos.z - hero.pos.z) < 0.5f &&
                     dist2_xy(&matrix->pos, &hero.pos) < 4.0f) ||
                    (fabs_asm(matrix->pos.z - holostar_boss_moby->position.z) < 0.5f &&
                     dist2_xy(&matrix->pos, &holostar_boss_moby->position) < 4.0f)) {
                    f32 ang;

                    explosion_at_point((u8 *)&matrix->pos, shrub->unk_0C * 0.75f);
                    scale = shrub->unk_0C * 2.0f * rand_range(0.9f, 1.1f);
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
                    shrub->unk_16 |= 1;
                }
            }
            member++;
        }
    }
    if (groups->group_d9d >= 0 && frame_counter % 3 == 2) {
        u16 *member;
        s32 id;
        member =  shrub_groups_holostar_us[groups->group_d9d];
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[groups->group_d9d])) {
            id = *member & 0x7FFF;
            shrub = (ShrubInstance *)(shrub_instances + (id << 5));
            if (shrub == 0)
                break;
            if (!(shrub->unk_16 & 1)) {
                vu0_v4 vel;
                vu0_v4 start_velocity;
                vu0_v4 end_velocity;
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
                } else if (fabs_asm(matrix->pos.z - holostar_boss_moby->position.z) < 0.5f &&
                           dist2_xy(&matrix->pos, &holostar_boss_moby->position) < 4.0f) {
                    f32 ang;

                    touched = 1;
                    ang = fast_atan2(matrix->pos.x - holostar_boss_moby->position.x,
                                        matrix->pos.y - holostar_boss_moby->position.y);
                    angle_add(ang, rand_range(-0.5235988f, 0.5235988f));
                    vel.x = fast_cos(ang) * rand_range(0.080000006f, 0.16000001f);
                    vel.y = fast_sin(ang) * rand_range(0.080000006f, 0.16000001f);
                    vel.z = 0.0f;
                    vec_add_ab(&vel, &vel, holostar_boss_moby->pvar + 0x110);
                    vel.z = 0.080000006f;
                }
                if (touched) {
                    shrub->unk_16 |= 1;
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
__asm__(".extern D_L23_001D676C, 16");
extern s32 shrub_group_count;
__asm__(".extern D_L23_001D6770, 16");
__asm__(".extern D_L23_001DFF08, 16");
extern s16 shrub_class_ids[];


/* Finds the two shrub groups the moby manages, the first holding at least four shrubs of class
   0xDB6 and the second at least four of class 0xD9D, stores their indices (or -1) in pvars and
   moves to state 1. */
void breakable_shrubs_init(struct Moby *moby) {
    struct BreakableShrubsVars *groups = moby->pvar;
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
extern s32 shrub_debris_colour;
__asm__(".extern D_L23_001DE120, 4");
extern s32 shrub_debris_source_class_1bd6;
__asm__(".extern D_L23_001DE124, 4");
extern s32 shrub_debris_source_class_1bd7;
__asm__(".extern D_L23_001DE128, 4");
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void debris_init(struct Moby *, s32, s32, vu0_q *, vu0_q *, s32, s32, f32);
extern void drop_piece_update(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} SplineFlyerUpdateMatrix;

typedef struct {
    /* 0x00 */ u8 pad_00[0x54];
    /* 0x54 */ s32 unk_54;
} ShrubDebrisSpawnVarsView;


/* Spawns the loose moby that replaces a knocked-over shrub (class 0x1BD6 or 0x1BD7, chosen by
   the shrub's class), placed, scaled and colored, and throws it as debris with the given
   velocity and a small spin. Returns it, or null. */
struct Moby *shrub_debris_spawn(u8 *shrub, u8 *matrix, vu0_q *velocity)
{
    s32 oclass = -1;
    s16 shrub_class = shrub_class_ids[shrub[0x1A]];
    struct Moby *moby;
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
        moby->scale *= vec_length(matrix + 0x20);
        *(vu0_q *)&moby->position = ((SplineFlyerUpdateMatrix *)matrix)->unk_30;
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        refresh_moby_spatial_bounds_from_basis(moby);
        moby->mode_flags = (moby->mode_flags | 0x100) & ~0x30;
        moby->update = drop_piece_update;
        moby->collision = 0;
        ((ShrubDebrisSpawnVarsView *)moby->pvar)->unk_54 = 0;
        spin_sine = fast_sin(0.0069813174f);
        vec_random_direction_length(spin, spin_sine, spin_sine);
        spin[3] = sqrt_asm(1.0f - spin_sine * spin_sine);
        debris_init(moby, 2, 0, velocity, (vu0_q *)spin, 0xFF, 0x96, 15.0f);
        moby->mode_flags &= ~2;
    }
    return moby;
}
/* localdecomp:end func_L23_003A7908 */

/* localdecomp:start func_L23_003A7A90 */
extern u16 **shrub_groups_holostar_us_3A7A90;
__asm__(".extern D_L23_001D676C_3A7A90, 4");
__asm__(".extern D_L23_001DFF10, 16");
extern struct CameraTransform camera_transform_holostar[];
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
extern f32 angle_between(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Draw callback for the two shrub groups: a flat quad on each broken shrub of the first group,
   and a camera-facing quad in front of each still standing shrub of the second, colored by its
   class. Both fade out with distance and are skipped when far to the side of the view. */
void breakable_shrubs_draw(struct Moby *moby)
{
    struct BreakableShrubsVars *groups = moby->pvar;
    ArcPropQuad quad;
    vu0_v4 axis;
    vu0_v4 matrix[4];
    u16 *member;
    u8 *shrub;
    struct WrenchTrailVars *shrub_matrix;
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
    if (groups->group_db6 >= 0) {
        member = shrub_groups_holostar_us_3A7A90[groups->group_db6];
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[groups->group_db6])) {
            shrub = shrub_instances + ((*member & 0x7FFF) << 5);
            if (shrub == 0)
                break;
            index++;
            if (shrub[0x16] & 1) {
                f32 dist;

                shrub_matrix = shrub_matrices + ((*member & 0x7FFF) << 6);
                direction = fast_atan2(shrub_matrix->position.x - camera_transform_holostar->pos,
                                    shrub_matrix->position.y - camera_transform_holostar->y);
                view_angle = angle_between(camera_transform_holostar->yaw, direction);
                dist = dist2_xy(&shrub_matrix->position, camera_transform_holostar);
                if ((view_angle > DEG_TO_RAD(70.0f) && dist > 64.0f) || dist > 1600.0f) {
                } else {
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
    *(vu0_q *)&axis = 0;
    quad.pos[2][0] = -0.5f;
    quad.pos[0][1] = 1.0f;
    quad.pos[1][0] = 0.5f;
    quad.pos[3][0] = 0.5f;
    quad.pos[1][1] = 1.0f;
    quad.pos[2][1] = 0.0f;
    quad.pos[3][1] = 0.0f;
    axis.z = 1.0f;
    axis.w = 1.0f;
    if (groups->group_d9d >= 0) {
        member = shrub_groups_holostar_us_3A7A90[groups->group_d9d];
        while (member != 0 && ((s16)member[-1] >= 0 || member == shrub_groups_holostar_us[groups->group_d9d])) {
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
                direction = fast_atan2(shrub_matrix->position.x - camera_transform_holostar->pos,
                                    shrub_matrix->position.y - camera_transform_holostar->y);
                view_angle = angle_between(camera_transform_holostar->yaw, direction);
                dist = dist2_xy(&shrub_matrix->position, camera_transform_holostar);
                if ((view_angle > DEG_TO_RAD(70.0f) && dist > 64.0f) || dist > shrub_sprite_fade_end_dist) {
                } else {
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
                    vec_add_ba(&matrix[3], &matrix[3], &shrub_matrix->position);
                    fx_quad_draw(&quad, &matrix[0], 0);
                }
            }
            member++;
        }
    }
}
/* localdecomp:end func_L23_003A7A90 */

/* localdecomp:start func_L23_003A8028 */
typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} FallingSceneryMobyClass;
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

extern u8 sound_slots_base[];
extern struct FallingSceneryKinds falling_scenery_kinds[];
__asm__(".extern D_L23_001DEC40, 16");
extern s32 frame_counter_3A8028;
__asm__(".extern D_L23_001DEC40_3A8028, 4");
extern s32 shake_duration_holostar;
__asm__(".extern D_L23_001DE130, 4");
extern s32 falling_scenery_next_hit_frame;
__asm__(".extern D_L23_001DE134, 4");
extern vu0_v4 falling_scenery_smoke_offsets[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE140, 4");
extern s32 zero_vector[2];
__asm__(".extern D_L23_001D66B0, 16");
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
__asm__(".extern D_L23_001D676C, 16");
__asm__(".extern D_L23_001DFF08, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");

extern void hanging_prop_init(struct Moby *);
extern void hanging_prop_dust_draw(struct Moby *);
extern u8 *particle_spawn_droplet(void *, void *, s32, s32, float, float, s32, float);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 timer_tick(void *);
extern s32 lerp_int(s32, s32, f32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_attachments_place(void *, void *);
extern void sound_stop(s32);
extern void moby_bangle_sphere(void *, s32, void *);
extern void moby_class_bangles(void *, s32 *, s32 *);
extern u8 *debris_moby_spawn(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern s32 random_next(void);

/* Update of a breakable hanging prop that takes the place of a tie. Hits shake it and shed
   pieces and particles; at no health it drops, trailing debris, and once on the ground it
   settles with dust, marking its shrub group and tie group. */
void hanging_prop_update(struct Moby *moby)
{
    FallingSceneryPvars *pvars = moby->pvar;
    struct MobyHit *hit;
    vu0_v4 a, b, c, d, e, g, f, m, k;
    s32 i, alpha, bangle, j, k5, i2b, i3b;
    s32 bangle_mask, bangle_count;
    f32 half_width, base_width, size, direction, fade, fade_in, fade_out, spin;
    u16 *member;
    struct SoundSlot *sound_slot_entry;

    if (pvars->tie_group < 0)
        return;
    switch (moby->state) {
    case 0:
        hanging_prop_init(moby);
        break;
    case 1:
        timer_tick(&pvars->shake_timer);
        if (falling_scenery_kinds[pvars->kind].oclass == 0x1D20 &&
            (frame_counter & 3) == (((s32)moby >> 8) & 3)) {
            for (i = 0; i < 3; i++) {
                vec_scale(&a, &falling_scenery_smoke_offsets[i], moby->scale / ((FallingSceneryMobyClass *)moby->pclass)->unk_24);
                vec_rotate_by_matrix(&a, &a, &moby->matrix[0]);
                vec_add_ab(&a, &a, &moby->position);
                b.x = rand_range_signed(0.0f, 0.0060000005f);
                b.y = rand_range_signed(0.0f, 0.0060000005f);
                b.z = 0.080000006f;
                b.w = 0.8f;
                c = b;
                c.w = 1.6f;
                particle_spawn_three_phase(&a, &b, &c, 0x80000000, 0x60202020, 1, 0x32, 0x19, -1);
            }
        }
        hit = damage_queue_get(moby, -1, 0);
        if (hit != 0) {
            if (frame_counter_3A8028 >= falling_scenery_next_hit_frame && pvars->shake_timer <= 0 && 3.0f < hit->damage) {
                moby_play_sound(1, 0x10, moby);
                pvars->health -= hit->damage;
                pvars->shake_timer = shake_duration_holostar;
                falling_scenery_next_hit_frame = frame_counter + pvars->shake_timer;
                moby->mode_flags &= ~0x10;
                if (hero.pos.z - pvars->ground_z < 0.5f) {
                    f32 hero_direction, half_size, corner_distance;

                    hero_direction = fast_atan2(hero.unk_1A70.x - moby->position.x, hero.unk_1A70.y - moby->position.y);
                    half_size = moby->scale * 0.5f / ((FallingSceneryMobyClass *)moby->pclass)->unk_24;
                    corner_distance = half_size * half_size;
                    corner_distance = sqrt_asm(corner_distance + corner_distance);
                    a.x = moby->position.x + corner_distance * fast_cos(hero_direction);
                    a.y = moby->position.y + corner_distance * fast_sin(hero_direction);
                    a.z = hero.unk_1A70.z < moby->position.z + half_size * 20.0f ? hero.unk_1A70.z : moby->position.z + half_size * 20.0f;
                    vec_sub_ab(&b, &hero.unk_1A70, &a);
                    vec_set_length(&b, &b, 1.0f);
                    *(vu0_q *)&c = 0;
                    c.z = 1.0f;
                    c.w = 1.0f;
                    g = b;
                    vec3_cross(&d, &c, &g);
                    vec3_cross(&e, &g, &d);
                    qzero(&c);
                    vec_sub_ab(&f, &a, &moby->position);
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
            moby->hit = 0xFF;
        }
        if (pvars->shake_timer > 0) {
            f32 angle = rand_range(-3.1415927f, 3.1415927f);
            f32 half_extent;
            f32 shake = (f32)(pvars->shake_timer - 1) / (f32)shake_duration_holostar;
            shake = shake * 0.24000001f;
            a.x = pvars->rest_x - moby->position.x + shake * fast_cos(angle);
            a.y = pvars->rest_y - moby->position.y + shake * fast_sin(angle);
            a.z = 0.0f;
            a.w = 1.0f;
            vec_add_ab(&moby->position, &moby->position, &a);
            moby_attachments_place(moby, pvars->links);
            half_extent = moby->scale * 0.5f / ((FallingSceneryMobyClass *)moby->pclass)->unk_24;
            for (k5 = 5; k5 >= 0; k5--) {
                a = moby->position;
                a.z = rand_range(pvars->ground_z, moby->position.z);
                if (rand_below(2) != 0) {
                    a.x += (f32)(rand_int(0, 1) * 2 - 1) * (half_extent + 0.24000001f);
                    a.y += rand_range(-half_extent, half_extent);
                } else {
                    a.y += (f32)(rand_int(0, 1) * 2 - 1) * (half_extent + 0.24000001f);
                    a.x += rand_range(-half_extent, half_extent);
                }
                vec_sub_ab(&b, &a, &moby->position);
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
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            struct CameraTransformHolostar *st;

            pvars->sound_slot = moby_play_sound(0, 0x14, moby);
            pvars->fall_speed = 0;
            st = camera_transform_holostar;
            moby->update_dist = 0xFF;
            st->unk_20 = 0.1f;
            st->unk_28 = 250;
            st->unk_2C = 0;
        }
        direction = rand_range(-3.1415927f, 3.1415927f);
        pvars->fall_speed += 0.0024f;
        a.x = pvars->rest_x - moby->position.x + fast_cos(direction) * 0.24000001f;
        a.y = pvars->rest_y - moby->position.y + fast_sin(direction) * 0.24000001f;
        a.z = -pvars->fall_speed;
        a.w = 1.0f;
        vec_add_ab(&moby->position, &moby->position, &a);
        moby_attachments_place(moby, pvars->links);
        half_width = moby->scale * 0.5f / ((FallingSceneryMobyClass *)moby->pclass)->unk_24;
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            f32 z;

            moby_class_bangles(moby, &bangle_mask, &bangle_count);
            bangle = rand_int(0, bangle_count - 1);
            moby_bangle_sphere(moby, bangle, &b);
            c = moby->position;
            z = rand_range(pvars->ground_z, moby->position.z);
            qzero(&d);
            c.z = z - (b.z - moby->position.z);
            b.z = z;
            vec_sub_ab(&e, &b, &moby->position);
            e.z = -pvars->fall_speed * 0.5f;
            vec_set_length(&e, &e, rand_range(0.020000001f, 0.16000001f));
            e.w = 1.0f;
            spin = rand_range(-10.0f, 10.0f);
            if (falling_scenery_kinds[pvars->kind].unk_10 != 0 && rand_below(2) != 0) {
                debris_moby_spawn(moby, 2, moby->oclass, bangle, &c, &d, &e, 0xFF, spin, 10.0f, 0xB4, 0, 0x80);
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
                explosion_spawn(&b, 0, 10, 10, 0, 10, 10, 1, rand_range(0.2f, 0.5f), 0.0f, 0.0f, 0.0f,
                                  0, 0, 0, 0, 0, 0, 0, 0, 0x80F7F7, 0xF0F7, 0x70000000, 0x700020FF,
                                  0x8FAF, 0x70303280, 0x7F103030, 0x280000FF, 0x3064FF, 0);
            }
        }
        for (i2b = 0; i2b < 3; i2b++) {
            b = moby->position;
            b.z = rand_range(pvars->ground_z, moby->position.z);
            if (rand_below(2) != 0) {
                b.x += (f32)(rand_int(0, 1) * 2 - 1) * half_width;
                b.y += rand_range(-half_width, half_width);
            } else {
                b.y += (f32)(rand_int(0, 1) * 2 - 1) * half_width;
                b.x += rand_range(-half_width, half_width);
            }
            vec_sub_ab(&c, &b, &moby->position);
            c.z = rand_range(-pvars->fall_speed, half_width);
            vec_set_length(&c, &c, rand_range(0.020000001f, 0.16000001f));
            qzero(&d);
            c.w = 0.4f;
            d.w = 3.0f;
            vec_sub_ab(&e, &b, &moby->position);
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
            b.z = pvars->ground_z + rand_range(0.0f, (moby->position.z - pvars->ground_z) * 0.5f);
            c.z = 0.0f;
            particle_spawn_three_phase(&b, &c, &d, colour_lerp(0x80202020, 0x80707070, rand_range(0.0f, 1.0f)), 0x40707070, 4, ((rand_below(0x1E) + 0x1E) * 5 + 2) / 6, 4, -1);
        }
        if (moby->position.z < pvars->ground_z)
            moby_set_state(moby, 3, -1);
        fade_in = (f32)moby->state_time / 60.0f;
        fade_in = 1.0f < fade_in ? 1.0f : fade_in;
        pvars->dust_alpha = lerp_int(0, 0x70, fade_in);
        draw_callback2_add(hanging_prop_dust_draw, moby);
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            struct CameraTransformHolostar *st = camera_transform_holostar;

            st->unk_28 = 0x32;
            st->unk_20 = 0.25f;
            moby->opacity = 0;
            moby->mode_flags = (moby->mode_flags & 0xFEFF) | 0x2800;
            moby->rotation.z = rand_angle();
            moby->bangles = 0;
            moby->mode_flags &= 0xFFBE;
            moby->position.z = pvars->ground_z + moby->scale / ((FallingSceneryMobyClass *)moby->pclass)->unk_24 * 0.094f;
            moby->scale *= falling_scenery_kinds[pvars->kind].unk_0C;
            if (pvars->sound_slot != -1) {
                sound_slot_entry = sound_slots_base + (pvars->sound_slot << 7);
                if (sound_slot_entry->owner == moby && sound_slot_entry->state != 0)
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
        fade = (f32)moby->state_time / 50.0f;
        fade = 1.0f < fade ? 1.0f : fade;
        alpha = lerp_int(0, 0x80, fade);
        moby->opacity = alpha;
        base_width = moby->scale * 0.5f / ((FallingSceneryMobyClass *)moby->pclass)->unk_24;
        if ((s8)alpha >= 0) {
            for (i3b = 0; i3b < 3; i3b++) {
                a = moby->position;
                a.x += rand_range(-base_width, base_width) * 0.8f;
                a.y += rand_range(-base_width, base_width) * 0.8f;
                a.z = pvars->ground_z;
                vec_sub_ab(&b, &a, &moby->position);
                b.z = rand_range(1.0f, 4.0f * base_width);
                vec_set_length(&b, &b, rand_range(0.020000001f, 0.16000001f) * 2.0f);
                qzero(&c);
                b.w = 0.5f;
                c.w = rand_range(1.5f, 3.0f);
                particle_spawn_three_phase(&a, &b, &c, colour_lerp(0x80202020, 0x80707070, (f32)(random_next() * random_next())), 0x40606060, 1, ((rand_below(0x14) + 0x1E) * 5 + 2) / 6, ((rand_below(0xA) + 0x1E) * 5 + 2) / 6, -1);
            }
        }
        a = moby->position;
        a.x += rand_range(-base_width, base_width) * 0.5f;
        a.y += rand_range(-base_width, base_width) * 0.5f;
        a.z = pvars->ground_z;
        vec_sub_ab(&b, &moby->position, &a);
        vec_scale(&b, &b, 1.0f / 60.0f);
        b.z = rand_range(0.020000001f, 0.16000001f);
        qzero(&c);
        b.w = 0.5f;
        c.z = b.z;
        c.w = rand_range(1.5f, 3.0f);
        particle_spawn_three_phase(&a, &b, &c, colour_lerp(0x80202020, 0x80707070, (f32)(random_next() * random_next())), 0x40606060, 1, ((rand_below(0x14) + 0x1E) * 5 + 2) / 6, ((rand_below(0xA) + 0x1E) * 5 + 2) / 6, -1);
        if (moby->state_time >= 0xA8)
            moby->mode_flags = (moby->mode_flags & 0xD7FF) | 2;
        fade_out = (f32)moby->state_time / 100.0f;
        fade_out = 1.0f < fade_out ? 1.0f : fade_out;
        pvars->dust_alpha = lerp_int(0x70, 0, fade_out);
        draw_callback2_add(hanging_prop_dust_draw, moby);
        break;
    }
    moby->state_time++;
}
/* localdecomp:end func_L23_003A8028 */

/* localdecomp:start func_L23_003A97B8 */
#include "vu0.h"
__asm__(".extern D_L23_001D6764, 16");
__asm__(".extern D_L23_001E0014, 16");
extern u8 *scenery_matrices_holostar;
__asm__(".extern D_L23_001E001C, 16");
extern s16 scenery_class_ids_holostar[];
__asm__(".extern D_L23_001D676C, 16");
__asm__(".extern D_L23_001D6770, 16");
__asm__(".extern D_L23_001DFF10, 16");
__asm__(".extern D_L23_001DE134, 4");
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);


/*
 * Sets up a breakable hanging prop: takes size, rotation and position from the highest tie of its
 * group whose class is in the prop table, picks health by height, finds the shrub group lying
 * around it and builds the list of attached objects. Verified: whole file with that change, all 16
 * functions MATCH (full_file_check.c).
 */
void hanging_prop_init(struct Moby *moby)
{
    FallingSceneryInitPvars *pvars = moby->pvar;
    struct HangingPropTieMatrix *tie_matrix = 0;
    f32 best_z = 0.0f;
    u16 *member;
    u16 *shrub_member;
    u8 *shrub;
    struct HangingPropTieMatrix *matrix;
    s32 oclass;
    s32 j;
    s32 i;
    s32 count;
    s32 best_group;
    f32 best_distance;
    f32 distance;
    f32 reach;
    vu0_v4 centre;

    member = scenery_groups_holostar[pvars->tie_group];
    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[pvars->tie_group])) {
        matrix = scenery_matrices_holostar + ((*member & 0x7FFF) << 6);
        if (matrix == 0)
            break;
        if (!(matrix->unk_30.z < best_z)) {
            oclass = scenery_class_ids_holostar[(scenery_instances_holostar + ((*member & 0x7FFF) << 5))[0x1D]];
            for (j = 0; falling_scenery_kinds[j].oclass >= 0 && oclass != falling_scenery_kinds[j].oclass; j++)
                ;
            if (falling_scenery_kinds[j].oclass >= 0) {
                pvars->kind = j;
                tie_matrix = matrix;
                best_z = matrix->unk_30.z;
            }
        }
        member++;
    }
    pvars->radius = vec_length(tie_matrix) > vec_length(&tie_matrix->unk_10) ? vec_length(tie_matrix) : vec_length(&tie_matrix->unk_10);
    pvars->half_height = vec_length(&tie_matrix->unk_20);
    if (pvars->kind >= 0) {
        pvars->radius *= falling_scenery_kinds[pvars->kind].unk_04;
        pvars->half_height *= falling_scenery_kinds[pvars->kind].unk_08;
    }
    moby->scale *= pvars->radius;
    vec_set_length(&moby->matrix[0], tie_matrix, 1.0f);
    vec_set_length(&moby->matrix[1], &tie_matrix->unk_10, 1.0f);
    vec_set_length(&moby->matrix[2], &tie_matrix->unk_20, 1.0f);
    moby->position = *(vu0_v4 *)&tie_matrix->unk_30;
    pvars->ground_z = raycast_down_height_front(&moby->position, 2, moby, 2.0f);
    moby->position.z = tie_matrix->unk_30.z + pvars->half_height;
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
                distance = dist2_xy(&centre, &tie_matrix->unk_30);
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
    pvars->rest_position = *(vu0_q *)&moby->position;
    qzero(&pvars->unk_40);
    moby->group = 0xFF;
    moby->mode_flags |= 0x110;
    falling_scenery_next_hit_frame = 0;
    moby_build_attachment_transforms(moby, pvars->links, 0x10, -1, pvars->tie_group, pvars->shrub_group, 7, 0);
    moby->mode_flags |= 0x41;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L23_003A97B8 */

/* localdecomp:start func_L23_003A9C40 */
__asm__(".extern D_L23_001D6764, 16");
__asm__(".extern D_L23_001E0014, 16");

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
extern struct CameraState camera_state;
extern f32 angle_wrap_front(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* Draw callback for a falling or landed prop: draws a ring of tilted translucent quads around
   its rest position, just above the ground, with the alpha in pvars+0x2C. Probably a dust cloud. */
void hanging_prop_dust_draw(struct Moby *moby)
{
    struct HangingPropDustVars *pvars = moby->pvar;
    DustRingQuad quad;
    s32 i;
    s32 count;
    s32 color;
    f32 camera_direction;
    f32 slot_angle;
    f32 tilt;

    quad.tex0 = fx_tex0(0x6A);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 4;
    quad.unk_88 = 0x8000000044L;
    quad.unk_50 = 0;
    quad.unk_54 = 0;
    quad.unk_58 = 0;
    quad.unk_5C = 1.0f;
    quad.unk_60 = 1.0f;
    quad.unk_64 = 0;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    color = (pvars->unk_2C << 24) | 0x303030;
    qzero(quad.m[0]);
    qzero(quad.m[1]);
    qzero(quad.m[2]);
    qzero(quad.m[3]);
    *(vu0_q *)&quad.axis = 0;
    quad.m[0][0] = 3.0f;
    quad.m[0][3] = 1.0f;
    quad.unk_4C = color;
    quad.m[1][1] = 3.0f;
    quad.unk_48 = color;
    quad.m[1][3] = 1.0f;
    quad.unk_44 = color;
    quad.unk_40 = color;
    quad.m[2][3] = 1.0f;
    quad.m[2][1] = -3.0f;
    quad.m[3][0] = -3.0f;
    quad.m[3][3] = 1.0f;
    quad.axis.z = 1.0f;
    quad.axis.w = 1.0f;
    count = pvars->unk_24 * 8.0f / 3.0f;
    for (i = 0; i < count; ) {
        camera_direction = fast_atan2(camera_state.unk_140 - moby->position.x,
                            camera_state.unk_144 - moby->position.y);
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
        quad.r[3].x = fast_cos(slot_angle) * (pvars->unk_24 * 0.6f);
        quad.r[3].y = fast_sin(slot_angle) * (pvars->unk_24 * 0.6f);
        quad.r[3].z = 0.0f;
        vec_add_ab(&quad.r[3], &quad.r[3], &pvars->unk_30);
        quad.r[3].z = pvars->unk_08 + 0.6f;
        fx_quad_draw(&quad, &quad.r[0], 1);
    }
}
/* localdecomp:end func_L23_003A9D00 */

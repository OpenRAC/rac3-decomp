#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "names/variants/levels/04_marcadia/render/light_bridge_is_switched_on.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/marcadia_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/render_types.h"

/* localdecomp:start func_L04_003E51D0 */
typedef struct {
    /* 0x00 */ u8 pad_0[0x70];
    /* 0x70 */ s32 trigger_index;
} LightBridgeSwitchPvars;

extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 progress_flags[];
extern s32 level_current;
__asm__(".extern D_001D545C_sda, 4");
extern s32 moby_is_triggered(u8 *);

/* Returns 1 if the moby has been switched on: the level moby numbered in its pvars is triggered,
   or its progress flag for the current level is set. Otherwise returns 0. */
s32 light_bridge_is_switched_on(struct Moby *moby, LightBridgeSwitchPvars *pvars) {
    s32 trigger_index;

    trigger_index = pvars->trigger_index;
    if (trigger_index >= 0) {
        if (moby_is_triggered(moby_array + (trigger_index << 8)) != 0) {
            return 1;
        }
    }
    if (moby->mission != 0xFF) {
        if ((progress_flags[moby->mission + (level_current << 4)] & 0x80) != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_003E51D0 */

/* localdecomp:start func_L04_003E5250 */
typedef struct LightBridgeSequenceView {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ u8 unk_10;
} LightBridgeSequenceView;
typedef struct LightBridgeClassView {
    /* 0x00 */ u8 pad_0[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 pad_14[0x34];
    /* 0x48 */ LightBridgeSequenceView *unk_48;
} LightBridgeClassView;

extern struct Hero hero;
__asm__(".extern D_001A4BE0, 16");
extern u8 zero_vector[8];
extern f32 D_001DF1BC_sda;
__asm__(".extern D_001DF1BC_sda, 4");
extern f32 D_001DF1B8_sda;
__asm__(".extern D_001DF1B8_sda, 4");
extern f32 D_001DF1C0_sda;
__asm__(".extern D_001DF1C0_sda, 4");
extern s32 D_001DF1C4_sda;
__asm__(".extern D_001DF1C4_sda, 4");
extern s32 D_001DF1C8_sda;
__asm__(".extern D_001DF1C8_sda, 4");
extern f32 D_001DF1CC_sda;
__asm__(".extern D_001DF1CC_sda, 4");
extern f32 D_001DF1D0_sda;
__asm__(".extern D_001DF1D0_sda, 4");
extern f32 D_001DF1D4_sda;
__asm__(".extern D_001DF1D4_sda, 4");
extern u8 *moby_array_sda;
__asm__(".extern D_001DFD9C_sda, 4");

extern s32 light_bridge_segment_index(void *);
extern s32 moby_group_all_on_sequence(struct Moby *, s32);
extern void light_bridge_chime(struct Moby *);
extern void light_bridge_swing_step(struct Moby *, f32);
extern f32 light_bridge_target_angle(void *);
extern void light_bridge_draw();
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 timer_tick(void *);
extern void approach_float(f32, f32, void *);
extern void moby_record_motion(void *, void *, void *, void *);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern void draw_callback2_add(void *, void *);

/* Update for one segment of a chain of platforms, probably a light bridge. Once switched on, the
   segments unfold one after another and then stay solid, swaying together and chiming when the
   hero stands on them; if their trigger moby stops being triggered they can fold away again. */
void light_bridge_segment_update(struct Moby *moby) {
    LightBridgeSegmentPvars *pvars;
    vu0_v4 old_position;
    s32 random_value;
    f32 swing;
    vu0_v4 *position;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->collision = 0;
        pvars->unk_74 = light_bridge_segment_index(moby);
        random_value = rand_below(((struct LightBridgeClassView *)moby->pclass)->unk_48->unk_10);
        moby_anim_blend(moby, 0, random_value, 1);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (light_bridge_is_switched_on(moby, pvars) == 0) break;
        if (moby_group_all_on_sequence(moby, 0) == 0) break;
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        /* Each segment waits 12 frames longer than the one before it. */
        if (moby->cur_seq == 0) {
            s32 timer = moby->state_time;
            moby->state_time = timer + 1;
            if ((pvars->unk_74 + 1) * 12 < timer) {
                if (pvars->unk_74 == 0) moby_play_sound(1, 4, moby);
                if (moby->cur_seq == 1) break;
                moby_anim_blend(moby, 1, 0, 4);
                break;
            }
        }
        if (moby->prev_seq != 1) break;
        if ((moby->anim_flags & 2) == 0) break;
        moby_set_state(moby, 3, -1);
        if (moby->cur_seq == 2) break;
        moby_anim_blend(moby, 2, 0, 4);
        break;
    case 3:
        moby->anim_speed = 0.0f;
        if (moby_group_all_on_sequence(moby, 2) == 0) break;
        moby_set_state(moby, 4, -1);
        if (pvars->unk_74 == 0) {
            moby->anim_speed = D_001DF1BC_sda + 0.01f;
        } else {
            moby->anim_speed = rand_range(D_001DF1B8_sda, D_001DF1BC_sda);
        }
        break;
    case 4:
        if (moby->prev_seq != moby->cur_seq) break;
        if (54.0f < moby_anim_frame_number(moby)) {
            swing = rand_range_signed(0.0f, D_001DF1C0_sda) * 0.0174532924f;
            pvars->unk_7C = 1.0f;
            pvars->unk_78 = swing * 0.0200000014f;
            if (pvars->moby_index != -1 && moby_is_triggered(moby_array + (pvars->moby_index << 8)) != 0) {
                pvars->unk_8C = 0.0f;
            } else {
                pvars->unk_8C = 1.0f;
            }
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 1);
            moby->collision = ((struct LightBridgeClassView *)moby->pclass)->collision;
            moby_set_state(moby, 5, -1);
            light_bridge_chime(moby);
        }
        break;
    /* Solid. The first segment of the chain queues the drawing for all of them. */
    case 5:
        if (pvars->unk_74 == 0) draw_callback2_add(light_bridge_draw, moby);
        if (hero.ground_moby == moby && hero.ground_frames != 0) {
            if (pvars->unk_84 == 0) {
                light_bridge_chime(moby);
                pvars->unk_84 = 1;
            }
        } else {
            pvars->unk_84 = 0;
        }
        if (timer_tick(&pvars->timer) != 0 && hero.ground_moby == moby && hero.ground_frames != 0) {
            pvars->unk_7C = 1.0f;
            random_value = rand_int(D_001DF1C4_sda, D_001DF1C8_sda);
            pvars->timer = (random_value * 5 + 2) / 6;
        } else {
            approach_float(0.0f, D_001DF1CC_sda * 0.0200000014f, &pvars->unk_7C);
        }
        position = &moby->rotation;
        old_position = *position;
        swing = light_bridge_target_angle(moby);
        light_bridge_swing_step(moby, swing);
        moby_record_motion(pvars->unk_30, zero_vector, &old_position, position);
        if (pvars->moby_index != -1 && moby_is_triggered(moby_array_sda + (pvars->moby_index << 8)) == 0) {
            approach_float(1.0f, D_001DF1D4_sda * 0.0200000014f, &pvars->unk_8C);
            if (pvars->unk_88 != 0 && moby_group_all_on_sequence(moby, 3) != 0) {
                moby_set_state(moby, 6, -1);
                moby->collision = 0;
            }
        } else {
            approach_float(0.0f, D_001DF1D0_sda * 0.0200000014f, &pvars->unk_8C);
        }
        break;
    case 6:
        StepAngleTowardTarget(&moby->rotation, 0, 0.0f, 0.0209439527f);
        if (moby->cur_seq == 3) {
            s32 timer = moby->state_time++;
            if (pvars->unk_74 * 12 < timer) moby_anim_blend(moby, 4, 0, 4);
        } else if (moby->prev_seq == 4 && (moby->anim_flags & 2) != 0) {
            moby_set_state(moby, 1, -1);
            if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 4);
        }
        break;
    }
}
/* localdecomp:end func_L04_003E5250 */

/* localdecomp:start func_L04_003E5788 */
extern u16 *moby_group_table[];
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 moby_group_last_index;
extern void vec_to_moby_space(void *, void *, void *, void *);

/* Returns how many other mobys of the moby's group lie on the negative side of its own x axis,
   which gives its place in the chain. */
s32 light_bridge_segment_index(void *moby) {
    struct LightBridgeSegmentMobyBytes *moby_bytes = moby;
    u16 *member;
    u8 *other;
    s32 count = 0;
    vu0_v4 offset;
    for (member = moby_group_table[moby_bytes->moby_group_index];
         moby_bytes->moby_group_index != 0xFF && moby_bytes->moby_group_index <= moby_group_last_index && member != 0 &&
         ((s16)member[-1] >= 0 || member == moby_group_table[moby_bytes->moby_group_index]);
         member++) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            return count;
        if (other != moby_bytes) {
            vec_sub_ab(&offset, other + 0x10, &moby_bytes->unk_10);
            vec_to_moby_space(moby_bytes, &offset, &offset, 0);
            if (offset.x < 0.0f)
                count++;
        }
    }
    return count;
}
/* localdecomp:end func_L04_003E5788 */

/* localdecomp:start func_L04_003E5898 */
__asm__(".extern D_L04_001DFD9C, 16");

/*
 * Returns 1 if every moby of the moby's group is on the animation sequence given (the byte), and 0
 * as soon as one is not.
 */
s32 moby_group_all_on_sequence(struct Moby *moby, s32 sequence) {
    u16 *member;
    struct Moby *other;
    member = moby_group_table[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_group_table[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (other->cur_seq != sequence) return 0;
    }
    return 1;
}
/* localdecomp:end func_L04_003E5898 */

/* localdecomp:start func_L04_003E5940 */
typedef struct {
    vu0_v4 corners[4];
    s32 colors[4];
    f32 uv[4][2];
    long gif[4];
} LightBridgeQuadPacket;
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 view_position[];
__asm__(".extern D_L04_001DF1D8, 4");
__asm__(".extern D_L04_001DF1DC, 4");
__asm__(".extern D_L04_001DF1E0, 4");
__asm__(".extern D_L04_001DF1E8, 4");
__asm__(".extern D_L04_001DF1F0, 4");
__asm__(".extern D_L04_001DF1F8, 4");
__asm__(".extern D_L04_001DF200, 4");
__asm__(".extern D_L04_001DF208, 4");
__asm__(".extern D_L04_001DF20C, 4");
__asm__(".extern D_L04_001DF210, 4");
__asm__(".extern D_L04_001DF230, 4");
extern s32 light_bridge_quad_texture;
extern s32 light_bridge_beam_texture;
extern f32 light_bridge_beam_width;
extern s32 light_bridge_face_color;
__asm__(".extern D_L04_001DF1EC, 16");
extern s32 light_bridge_face_flash_color;
extern s32 light_bridge_edge_color;
__asm__(".extern D_L04_001DF1F4, 16");
extern s32 light_bridge_edge_flash_color;
extern s32 light_bridge_off_face_color;
__asm__(".extern D_L04_001DF1FC, 16");
extern s32 light_bridge_off_face_flash_color;
extern s32 light_bridge_off_edge_color;
__asm__(".extern D_L04_001DF204, 16");
extern s32 light_bridge_off_edge_flash_color;
extern s32 light_bridge_alpha_blend_b;
extern s32 light_bridge_alpha_blend_d;
extern f32 light_bridge_quad_uvs[8] __attribute__((section(".sdata")));
extern f32 light_bridge_quad_uvs_v[] __attribute__((section(".sdata")));
extern vu0_v4 light_bridge_quad_corners[4] __attribute__((section(".sdata")));
extern long fx_tex0(s32);
extern void mat4_from_mat3(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void fx_quad_draw(void *, void *, s32);
extern void vec_scale(f32 *, void *, f32);

/* Draw callback for the whole chain. For every segment whose previous animation sequence is 3 it
   draws a textured quad and four beams along its edges, then the same mirrored across the
   segment's y axis. The colors brighten with the flash value and shift when the chain is
   switching off. */
void light_bridge_draw(struct Moby *moby) {
    LightBridgeQuadPacket quad;
    vu0_v4 matrix[4];
    Vec2f uv_offset;
    u16 *member;
    struct LightBridgeSegment *segment;
    struct LightBridgeVars *pvars;
    struct LightBridgeView *view;
    s32 i;
    s32 j;
    s32 k;
    s32 next_corner;
#ifdef VERSION_KR
    s32 edge_color;
    s32 off_edge_color;
#endif
    s32 face_color;
#ifndef VERSION_KR
    s32 edge_color;
#endif
    s32 off_face_color;
#ifndef VERSION_KR
    s32 off_edge_color;
#endif

    quad.gif[1] = fx_tex0(light_bridge_quad_texture);
#ifdef VERSION_KR
    quad.gif[2] = 0xFF9000000260L;
    quad.gif[3] = ((long)light_bridge_alpha_blend_b << 2) | ((long)light_bridge_alpha_blend_d << 6) | 0x8000000000L;
    quad.gif[0] = 0;
#endif
    view = view_position;
#ifndef VERSION_KR
    quad.gif[2] = 0xFF9000000260L;
    quad.gif[0] = 0;
    quad.gif[3] = ((long)light_bridge_alpha_blend_b << 2) | ((long)light_bridge_alpha_blend_d << 6) | 0x8000000000L;
#endif
    uv_offset = (Vec2f){ view->unk_154 / 3.14159f, view->unk_158 / 3.14159f };
    for (i = 0; i < 4; i++) {
        quad.corners[i] = light_bridge_quad_corners[i];
        quad.uv[i][0] = light_bridge_quad_uvs[i * 2] + uv_offset.x;
        quad.uv[i][1] = light_bridge_quad_uvs_v[i * 2] + uv_offset.y;
    }
    for (member = moby_group_table[moby->group];
         moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
         ((s16)member[-1] >= 0 || member == moby_group_table[moby->group]);
         member++) {
        segment = moby_array + ((*member & 0x7FFF) << 8);
        if (segment == 0)
            return;
        if (segment->unk_42 != 3)
            continue;
        mat4_from_mat3(matrix, &segment->unk_C0);
        matrix[3] = segment->unk_10;
        matrix[3].w = 1.0f;
        pvars = segment->pvars;
        face_color = colour_lerp(light_bridge_face_color, light_bridge_face_flash_color, pvars->unk_7C);
        edge_color = colour_lerp(light_bridge_edge_color, light_bridge_edge_flash_color, pvars->unk_7C);
        if (pvars->unk_8C != 0.0f) {
            off_face_color = colour_lerp(light_bridge_off_face_color, light_bridge_off_face_flash_color, pvars->unk_7C);
            off_edge_color = colour_lerp(light_bridge_off_edge_color, light_bridge_off_edge_flash_color, pvars->unk_7C);
            face_color = colour_lerp(face_color, off_face_color, pvars->unk_8C);
            edge_color = colour_lerp(edge_color, off_edge_color, pvars->unk_8C);
        }
        for (j = 0; j < 4; j++)
            quad.colors[j] = face_color;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 4; k++) {
                vu0_v4 edge_start;
                vu0_v4 edge_end;
                switch (k) {
                case 0:
                    next_corner = 1;
                    break;
                case 1:
                    next_corner = 3;
                    break;
                case 2:
                    next_corner = 0;
                    break;
                case 3:
                    next_corner = 2;
                    break;
                }
                vec4_transform(&edge_start, &quad.corners[k], matrix);
                vec4_transform(&edge_end, &quad.corners[next_corner], matrix);
                fx_beam(&edge_start, &edge_end, light_bridge_beam_texture, 1, edge_color, edge_color, edge_color, edge_color, light_bridge_beam_width, 1.0f, 0.0f);
            }
            fx_quad_draw(&quad, matrix, 1);
            vec_scale(&matrix[1].x, &matrix[1], -1.0f);
        }
    }
}
/* localdecomp:end func_L04_003E5940 */

/* localdecomp:start func_L04_003E5D88 */
typedef struct {
    /* 0x00 */ f32 f[6];
} LightBridgeChimePitches;

extern u8 light_bridge_chime_pitches[];
extern s32 D_001DF270_sda;
__asm__(".extern D_001DF270_sda, 4");
extern s32 sound_set_pitch(s32, s32);

/* Plays the segment's sound 0 at one of six pitches picked at random, never the same one twice
   in a row; the pitch is halved in scale while the switched-off blend is non-zero. */
void light_bridge_chime(struct Moby *moby) {
    struct LightBridgeChimeVars *pvars;
    LightBridgeChimePitches pitches;
    s32 pitch_index;
    s32 sound_slot;
    f32 pitch_scale;
    f32 off_blend;

    pvars = moby->pvar;
    pitches = *(LightBridgeChimePitches *)light_bridge_chime_pitches;
    pitch_index = rand_below(5);
    pitch_scale = 1024.0f;
    off_blend = pvars->off_blend;
    if (pitch_index == D_001DF270_sda) {
        pitch_index++;
    }
    D_001DF270_sda = pitch_index;
    if (off_blend != 0.0f) {
        pitch_scale = 512.0f;
    }

    sound_slot = moby_play_sound(0, 0, moby);
    if (sound_slot != -1) {
        sound_set_pitch(sound_slot, (s32)(pitch_scale * pitches.f[pitch_index]));
    }
}
/* localdecomp:end func_L04_003E5D88 */

/* localdecomp:start func_L04_003E5E78 */
__asm__(".extern D_L04_001DFD9C, 16");
__asm__(".extern D_L04_001DF290, 4");
extern f32 light_bridge_hero_lean_gain;

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ s32 unk_74;
} LightBridgeIsSwitchedOnPvars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ s32 unk_74;
} LightBridgeTargetAngleVars;


/* Returns the angle this segment should lean to: the average of the x angles of the segments
   before and after it (0 for a missing one), plus, while the hero stands on this segment, an
   amount proportional to how far to the side he is. */
f32 light_bridge_target_angle(void *moby) {
    struct Moby *moby_bytes = moby;
    LightBridgeIsSwitchedOnPvars *pvars = moby_bytes->pvar;
    u16 *member;
    struct Moby *other;
    f32 next_angle = 0.0f;
    f32 prev_angle = next_angle;
    f32 target_angle;
    vu0_v4 hero_offset;

    for (member = moby_group_table[moby_bytes->group];
         moby_bytes->group != 0xFF && moby_bytes->group <= moby_group_last_index && member != 0 &&
         ((s16)member[-1] >= 0 || member == moby_group_table[moby_bytes->group]);
         member++) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (((LightBridgeTargetAngleVars *)other->pvar)->unk_74 == pvars->unk_74 - 1) {
            prev_angle = other->rotation.x;
        } else if (((LightBridgeTargetAngleVars *)other->pvar)->unk_74 == pvars->unk_74 + 1) {
            next_angle = other->rotation.x;
        }
    }
    target_angle = (prev_angle + next_angle) * 0.5f;
    if (hero.ground_frames != 0) {
        if (hero.ground_moby != moby_bytes)
            return target_angle;
        vec_sub_ba(&hero_offset, &hero.pos, &moby_bytes->position);
        vec_to_moby_space(moby_bytes, &hero_offset, &hero_offset, 0);
        target_angle += hero_offset.y * light_bridge_hero_lean_gain;
    }
    return target_angle;
}
/* localdecomp:end func_L04_003E5E78 */

/* localdecomp:start func_L04_003E5FB8 */
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 D_001DF294_sda;
__asm__(".extern D_001DF294_sda, 4");
extern f32 D_001DF298_sda;
__asm__(".extern D_001DF298_sda, 4");

/* Advances the segment's swing by one frame: a damped spring turns its x angle towards the
   target angle. */
void light_bridge_swing_step(struct Moby *moby, f32 target_angle) {
    struct LightBridgeSwingStepVars *pvars;
    f32 angle_error;
    f32 swing_speed;

    pvars = moby->pvar;
    angle_error = angle_sub(target_angle, moby->rotation.x);
    swing_speed = pvars->swing_speed;
    pvars->swing_speed = swing_speed + (angle_error * D_001DF294_sda + swing_speed * D_001DF298_sda);
    moby->rotation.x = angle_add(moby->rotation.x, pvars->swing_speed);
}
/* localdecomp:end func_L04_003E5FB8 */

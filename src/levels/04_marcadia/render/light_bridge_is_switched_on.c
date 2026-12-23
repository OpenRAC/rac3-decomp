#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "names/variants/levels/04_marcadia/render/light_bridge_is_switched_on.h"
#include "vu0.h"

/* localdecomp:start func_L04_003E51D0 */
typedef struct { u8 pad_0[0xB0]; u8 progress_flag; } LightBridgeSwitchMoby;
typedef struct { u8 pad_0[0x70]; s32 trigger_index; } LightBridgeSwitchPvars;

extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 progress_flags[];
extern s32 level_current;
__asm__(".extern D_001D545C_sda, 4");
extern s32 moby_is_triggered(u8 *);

/* Returns 1 if the moby has been switched on: the level moby numbered in its pvars is triggered,
   or its progress flag for the current level is set. Otherwise returns 0. */
s32 light_bridge_is_switched_on(LightBridgeSwitchMoby *moby, LightBridgeSwitchPvars *pvars) {
    s32 trigger_index;

    trigger_index = pvars->trigger_index;
    if (trigger_index >= 0) {
        if (moby_is_triggered(moby_array + (trigger_index << 8)) != 0) {
            return 1;
        }
    }
    if (moby->progress_flag != 0xFF) {
        if ((progress_flags[moby->progress_flag + (level_current << 4)] & 0x80) != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_003E51D0 */

/* localdecomp:start func_L04_003E5250 */
typedef struct LightBridgeSequenceView { u8 pad_0[0x10]; u8 f10; } LightBridgeSequenceView;
typedef struct LightBridgeClassView { u8 pad_0[0x10]; s32 f10; u8 pad_14[0x34]; LightBridgeSequenceView *f48; } LightBridgeClassView;
typedef struct LightBridgeVec4 { f32 x, y, z, w; } __attribute__((aligned(16))) LightBridgeVec4;
typedef struct LightBridgeSegmentPvars {
    u8 pad_0[0x30];
    u8 f30[0x40];
    s32 f70;
    s32 f74;
    f32 f78;
    f32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    f32 f8C;
} LightBridgeSegmentPvars;
typedef struct LightBridgeSegmentMoby {
    u8 pad_0[0x20];
    u8 f20;
    u8 pad_21[0x3];
    LightBridgeClassView *f24;
    u8 pad_28[0x1A];
    u8 f42;
    u8 f43;
    u8 pad_44[0x4];
    f32 f48;
    u8 pad_4c[0x14];
    u8 f60;
    u8 pad_61[0x7];
    LightBridgeSegmentPvars *f68;
    u8 pad_6c[0x2A];
    u16 f96;
    s32 f98;
    u8 pad_9c[0x54];
    LightBridgeVec4 vec;
} LightBridgeSegmentMoby;
typedef struct LightBridgeHeroView { u8 pad_0[0x35C]; void *f35C; s32 f360; } LightBridgeHeroView;

extern LightBridgeHeroView hero;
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
extern s32 moby_group_all_on_sequence(u8 *, s32);
extern void light_bridge_chime(void *);
extern void light_bridge_swing_step(u8 *, f32);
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
void light_bridge_segment_update(LightBridgeSegmentMoby *moby) {
    LightBridgeSegmentPvars *pvars;
    LightBridgeVec4 old_position;
    s32 random_value;
    f32 swing;
    LightBridgeVec4 *position;

    pvars = moby->f68;
    switch (moby->f20) {
    case 0:
        moby->f98 = 0;
        pvars->f74 = light_bridge_segment_index(moby);
        random_value = rand_below(moby->f24->f48->f10);
        moby_anim_blend(moby, 0, random_value, 1);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (light_bridge_is_switched_on((LightBridgeSwitchMoby *)moby, (LightBridgeSwitchPvars *)pvars) == 0) break;
        if (moby_group_all_on_sequence((u8 *)moby, 0) == 0) break;
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        /* Each segment waits 12 frames longer than the one before it. */
        if (moby->f43 == 0) {
            s32 timer = moby->f96;
            moby->f96 = timer + 1;
            if ((pvars->f74 + 1) * 12 < timer) {
                if (pvars->f74 == 0) moby_play_sound(1, 4, moby);
                if (moby->f43 == 1) break;
                moby_anim_blend(moby, 1, 0, 4);
                break;
            }
        }
        if (moby->f42 != 1) break;
        if ((moby->f60 & 2) == 0) break;
        moby_set_state(moby, 3, -1);
        if (moby->f43 == 2) break;
        moby_anim_blend(moby, 2, 0, 4);
        break;
    case 3:
        moby->f48 = 0.0f;
        if (moby_group_all_on_sequence((u8 *)moby, 2) == 0) break;
        moby_set_state(moby, 4, -1);
        if (pvars->f74 == 0) {
            moby->f48 = D_001DF1BC_sda + 0.01f;
        } else {
            moby->f48 = rand_range(D_001DF1B8_sda, D_001DF1BC_sda);
        }
        break;
    case 4:
        if (moby->f42 != moby->f43) break;
        if (54.0f < moby_anim_frame_number(moby)) {
            swing = rand_range_signed(0.0f, D_001DF1C0_sda) * 0.0174532924f;
            pvars->f7C = 1.0f;
            pvars->f78 = swing * 0.0200000014f;
            if (pvars->f70 != -1 && moby_is_triggered(moby_array + (pvars->f70 << 8)) != 0) {
                pvars->f8C = 0.0f;
            } else {
                pvars->f8C = 1.0f;
            }
            if (moby->f43 != 3) moby_anim_blend(moby, 3, 0, 1);
            moby->f98 = moby->f24->f10;
            moby_set_state(moby, 5, -1);
            light_bridge_chime(moby);
        }
        break;
    /* Solid. The first segment of the chain queues the drawing for all of them. */
    case 5:
        if (pvars->f74 == 0) draw_callback2_add((void *)light_bridge_draw, moby);
        if (hero.f35C == moby && hero.f360 != 0) {
            if (pvars->f84 == 0) {
                light_bridge_chime(moby);
                pvars->f84 = 1;
            }
        } else {
            pvars->f84 = 0;
        }
        if (timer_tick(&pvars->f80) != 0 && hero.f35C == moby && hero.f360 != 0) {
            pvars->f7C = 1.0f;
            random_value = rand_int(D_001DF1C4_sda, D_001DF1C8_sda);
            pvars->f80 = (random_value * 5 + 2) / 6;
        } else {
            approach_float(0.0f, D_001DF1CC_sda * 0.0200000014f, &pvars->f7C);
        }
        position = &moby->vec;
        old_position = *position;
        swing = light_bridge_target_angle(moby);
        light_bridge_swing_step((u8 *)moby, swing);
        moby_record_motion(pvars->f30, zero_vector, &old_position, position);
        if (pvars->f70 != -1 && moby_is_triggered(moby_array_sda + (pvars->f70 << 8)) == 0) {
            approach_float(1.0f, D_001DF1D4_sda * 0.0200000014f, &pvars->f8C);
            if (pvars->f88 != 0 && moby_group_all_on_sequence((u8 *)moby, 3) != 0) {
                moby_set_state(moby, 6, -1);
                moby->f98 = 0;
            }
        } else {
            approach_float(0.0f, D_001DF1D0_sda * 0.0200000014f, &pvars->f8C);
        }
        break;
    case 6:
        StepAngleTowardTarget(&moby->vec, 0, 0.0f, 0.0209439527f);
        if (moby->f43 == 3) {
            s32 timer = moby->f96++;
            if (pvars->f74 * 12 < timer) moby_anim_blend(moby, 4, 0, 4);
        } else if (moby->f42 == 4 && (moby->f60 & 2) != 0) {
            moby_set_state(moby, 1, -1);
            if (moby->f43 != 0) moby_anim_blend(moby, 0, 0, 4);
        }
        break;
    }
}
/* localdecomp:end func_L04_003E5250 */

/* localdecomp:start func_L04_003E5788 */
extern u16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 moby_group_last_index;
extern void vec_to_moby_space(u8 *, void *, void *, void *);

/* Returns how many other mobys of the moby's group lie on the negative side of its own x axis,
   which gives its place in the chain. */
s32 light_bridge_segment_index(void *moby) {
    u8 *moby_bytes = moby;
    u16 *member;
    u8 *other;
    s32 count = 0;
    vu0_v4 offset;
    for (member = moby_group_table[moby_bytes[0x21]];
         moby_bytes[0x21] != 0xFF && moby_bytes[0x21] <= moby_group_last_index && member != 0 &&
         ((s16)member[-1] >= 0 || member == moby_group_table[moby_bytes[0x21]]);
         member++) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            return count;
        if (other != moby_bytes) {
            vec_sub_ab(&offset, other + 0x10, moby_bytes + 0x10);
            vec_to_moby_space(moby_bytes, &offset, &offset, 0);
            if (offset.x < 0.0f)
                count++;
        }
    }
    return count;
}
/* localdecomp:end func_L04_003E5788 */

/* localdecomp:start func_L04_003E5898 */
extern u16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 moby_group_last_index;

/* Returns 1 if every moby of the moby's group is on the animation sequence given (the byte at
   +0x43), and 0 as soon as one is not. */
s32 moby_group_all_on_sequence(u8 *moby, s32 sequence) {
    u16 *member;
    u8 *other;
    member = moby_group_table[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_group_table[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (other[0x43] != sequence) return 0;
    }
    return 1;
}
/* localdecomp:end func_L04_003E5898 */

/* localdecomp:start func_L04_003E5940 */
typedef int u128_t_3E5940 __attribute__((mode(TI)));
typedef struct { f32 x, y; } LightBridgeUvOffset;
typedef struct {
    vu0_v4 corners[4];
    s32 colors[4];
    f32 uv[4][2];
    long gif[4];
} LightBridgeQuadPacket;
extern u16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 moby_group_last_index;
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
void light_bridge_draw(u8 *moby) {
    LightBridgeQuadPacket quad;
    vu0_v4 matrix[4];
    LightBridgeUvOffset uv_offset;
    u16 *member;
    u8 *segment;
    u8 *pvars;
    u8 *view;
    s32 i;
    s32 j;
    s32 k;
    s32 next_corner;
    s32 face_color;
    s32 edge_color;
    s32 off_face_color;
    s32 off_edge_color;

    quad.gif[1] = fx_tex0(light_bridge_quad_texture);
    view = view_position;
    quad.gif[2] = 0xFF9000000260L;
    quad.gif[0] = 0;
    quad.gif[3] = ((long)light_bridge_alpha_blend_b << 2) | ((long)light_bridge_alpha_blend_d << 6) | 0x8000000000L;
    uv_offset = (LightBridgeUvOffset){ *(f32 *)(view + 0x154) / 3.14159f, *(f32 *)(view + 0x158) / 3.14159f };
    for (i = 0; i < 4; i++) {
        *(u128_t_3E5940 *)&quad.corners[i] = *(u128_t_3E5940 *)&light_bridge_quad_corners[i];
        quad.uv[i][0] = light_bridge_quad_uvs[i * 2] + uv_offset.x;
        quad.uv[i][1] = light_bridge_quad_uvs_v[i * 2] + uv_offset.y;
    }
    for (member = moby_group_table[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
         ((s16)member[-1] >= 0 || member == moby_group_table[moby[0x21]]);
         member++) {
        segment = moby_array + ((*member & 0x7FFF) << 8);
        if (segment == 0)
            return;
        if (segment[0x42] != 3)
            continue;
        mat4_from_mat3(matrix, segment + 0xC0);
        *(u128_t_3E5940 *)&matrix[3] = *(u128_t_3E5940 *)(segment + 0x10);
        matrix[3].w = 1.0f;
        pvars = *(u8 **)(segment + 0x68);
        face_color = colour_lerp(light_bridge_face_color, light_bridge_face_flash_color, *(f32 *)(pvars + 0x7C));
        edge_color = colour_lerp(light_bridge_edge_color, light_bridge_edge_flash_color, *(f32 *)(pvars + 0x7C));
        if (*(f32 *)(pvars + 0x8C) != 0.0f) {
            off_face_color = colour_lerp(light_bridge_off_face_color, light_bridge_off_face_flash_color, *(f32 *)(pvars + 0x7C));
            off_edge_color = colour_lerp(light_bridge_off_edge_color, light_bridge_off_edge_flash_color, *(f32 *)(pvars + 0x7C));
            face_color = colour_lerp(face_color, off_face_color, *(f32 *)(pvars + 0x8C));
            edge_color = colour_lerp(edge_color, off_edge_color, *(f32 *)(pvars + 0x8C));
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
typedef struct { f32 f[6]; } LightBridgeChimePitches;

extern u8 light_bridge_chime_pitches[];
extern s32 D_001DF270_sda;
__asm__(".extern D_001DF270_sda, 4");
extern s32 rand_below(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 sound_set_pitch(s32, s32);

/* Plays the segment's sound 0 at one of six pitches picked at random, never the same one twice
   in a row; the pitch is halved in scale while the switched-off blend is non-zero. */
void light_bridge_chime(void *moby) {
    u8 *pvars;
    LightBridgeChimePitches pitches;
    s32 pitch_index;
    s32 sound_slot;
    f32 pitch_scale;
    f32 off_blend;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    pitches = *(LightBridgeChimePitches *)light_bridge_chime_pitches;
    pitch_index = rand_below(5);
    pitch_scale = 1024.0f;
    off_blend = *(f32 *)(pvars + 0x8C);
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
extern u16 *moby_group_table[];
extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 moby_group_last_index;
extern LightBridgeHeroView hero;
__asm__(".extern D_L04_001DF290, 4");
extern f32 light_bridge_hero_lean_gain;
extern void vec_to_moby_space(u8 *, void *, void *, void *);

/* Returns the angle this segment should lean to: the average of the x angles of the segments
   before and after it (0 for a missing one), plus, while the hero stands on this segment, an
   amount proportional to how far to the side he is. */
f32 light_bridge_target_angle(void *moby) {
    u8 *moby_bytes = moby;
    u8 *pvars = *(u8 **)(moby_bytes + 0x68);
    u16 *member;
    u8 *other;
    f32 next_angle = 0.0f;
    f32 prev_angle = next_angle;
    f32 target_angle;
    vu0_v4 hero_offset;

    for (member = moby_group_table[moby_bytes[0x21]];
         moby_bytes[0x21] != 0xFF && moby_bytes[0x21] <= moby_group_last_index && member != 0 &&
         ((s16)member[-1] >= 0 || member == moby_group_table[moby_bytes[0x21]]);
         member++) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s32 *)(*(u8 **)(other + 0x68) + 0x74) == *(s32 *)(pvars + 0x74) - 1) {
            prev_angle = *(f32 *)(other + 0xF0);
        } else if (*(s32 *)(*(u8 **)(other + 0x68) + 0x74) == *(s32 *)(pvars + 0x74) + 1) {
            next_angle = *(f32 *)(other + 0xF0);
        }
    }
    target_angle = (prev_angle + next_angle) * 0.5f;
    if (hero.f360 != 0) {
        if (hero.f35C != moby_bytes)
            return target_angle;
        vec_sub_ba(&hero_offset, (u8 *)&hero + 0x80, moby_bytes + 0x10);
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
void light_bridge_swing_step(u8 *moby, f32 target_angle) {
    u8 *pvars;
    f32 angle_error;
    f32 swing_speed;

    pvars = *(u8 **)(moby + 0x68);
    angle_error = angle_sub(target_angle, *(f32 *)(moby + 0xF0));
    swing_speed = *(f32 *)(pvars + 0x78);
    *(f32 *)(pvars + 0x78) = swing_speed + (angle_error * D_001DF294_sda + swing_speed * D_001DF298_sda);
    *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x78));
}
/* localdecomp:end func_L04_003E5FB8 */

#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/variants/levels/14_koros/weapons/beam_cannon_beam_draw.h"
#include "vu0.h"

/* localdecomp:start func_L14_003622D0 */
typedef struct {
    u8 pad[0x30];
    s32 f30;
    s32 f34;
} CutscenePlaybackState;
extern CutscenePlaybackState cutscene_playback_koros;
__asm__(".extern D_L14_001DD8CC, 4");
__asm__(".extern D_L14_001DD8D0, 4");
__asm__(".extern D_L14_001DD8D4, 4");
__asm__(".extern D_L14_001DD8D8, 4");
extern s32 beam_cannon_cutscene_aim_frame;
extern s32 beam_cannon_cutscene_fire_frame;
extern f32 beam_cannon_cutscene_aim_offset_x;
extern f32 beam_cannon_cutscene_aim_offset_z;
extern s32 game_mode_in_cutscene(void);
extern u8 *scene_moby_by_class(s32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void beam_cannon_pick_random_aim(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
/* Mode handler of the beam cannon. In cutscenes it aims at the moby of class 0x1C93 on set
   frames or levels out; otherwise it starts a random aim from state 2 and returns from state 6
   to 1. Returns 1 when it changes state. */
s32 beam_cannon_mode_update(u8 *moby, u8 *pvars) {
    vu0_v4 to_target;
    u8 *target;
    f32 yaw;
    if (game_mode_in_cutscene() != 0) {
        if (cutscene_playback_koros.f30 == 1) {
            if (cutscene_playback_koros.f34 == (beam_cannon_cutscene_aim_frame * 5 + 2) / 6) {
                target = scene_moby_by_class(0x1C93);
                if (target == 0) {
                    goto state1;
                }
                vec_sub_ab(&to_target, target + 0x10, moby + 0x10);
                to_target.x += beam_cannon_cutscene_aim_offset_x;
                to_target.z += beam_cannon_cutscene_aim_offset_z;
                *(f32 *)(pvars + 0x18) = fast_atan2(vec_length_xy(&to_target), to_target.z);
                yaw = fast_atan2(to_target.x, to_target.y);
                *(f32 *)(pvars + 0x1C) = yaw;
                *(f32 *)(moby + 0xF8) = yaw;
                mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
                *(s32 *)(pvars + 0x24) = 0;
                *(f32 *)(pvars + 0x1F4) = *(f32 *)(pvars + 0x18);
                *(s32 *)(pvars + 0x20) = 0;
                *(f32 *)(pvars + 0x214) = *(f32 *)(pvars + 0x18);
                goto state1;
            }
            if (cutscene_playback_koros.f34 == (beam_cannon_cutscene_fire_frame * 5 + 2) / 6) {
                target = scene_moby_by_class(0x1C93);
                if (target != 0) {
                    vec_sub_ab(&to_target, target + 0x10, moby + 0x10);
                    *(f32 *)(pvars + 0x18) = fast_atan2(vec_length_xy(&to_target), to_target.z);
                    *(f32 *)(pvars + 0x1C) = fast_atan2(to_target.x, to_target.y);
                    moby_set_state(moby, 3, -1);
                return 1;
                }
            }
        } else {
            *(f32 *)(pvars + 0x18) = 0.0f;
            *(f32 *)(pvars + 0x1C) = 0.0f;
            if (moby[0x20] == 2) {
                moby_set_state(moby, 3, -1);
                return 1;
            }
            goto check6;
        }
    }
    if (moby[0x20] == 2) {
        beam_cannon_pick_random_aim(moby, pvars);
        moby_set_state(moby, 3, -1);
                return 1;
    }
check6:
    if (moby[0x20] == 6) {
        goto state1;
    }
    return 0;
state1:
    moby_set_state(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L14_003622D0 */

/* localdecomp:start func_L14_003624B0 */
extern s32 moby_state_entered(u8 *a0);
extern s32 rand_int(s32, s32);
extern s32 timer_tick(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 beam_cannon_idle_time_min;
extern s32 beam_cannon_idle_time_max;

/* Idle state of the cannon: on entry picks a random wait, and goes to state 2 when it runs out.
   Returns 1 on the change. */
s32 beam_cannon_idle(u8 *moby, u8 *pvars) {
    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 0x14) = rand_int(beam_cannon_idle_time_min, beam_cannon_idle_time_max);
    }
    if (timer_tick(pvars + 0x14)) {
        moby_set_state(moby, 2, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_003624B0 */

/* localdecomp:start func_L14_00362520 */
extern s32 D_001DD830;
extern s32 moby_state_entered(u8 *);
extern s32 beam_cannon_turn_to_aim(u8 *, u8 *);
extern s32 timer_tick(void *);
extern void moby_set_state(void *, s32, s32);

/* Turning state of the cannon: keeps aiming while a timer runs, then goes to state 4. Returns 1
   on the change. */
s32 beam_cannon_charge(u8 *moby, u8 *pvars) {
    if (moby_state_entered(moby) != 0) {
        *(s32 *)(pvars + 0x14) = D_001DD830;
    }
    beam_cannon_turn_to_aim(moby, pvars);
    if (timer_tick(pvars + 0x14) != 0) {
        moby_set_state(moby, 4, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_00362520 */

/* localdecomp:start func_L14_00362590 */
extern s32 moby_state_entered(u8 *);
extern s32 beam_cannon_turn_to_aim(u8 *, u8 *);
extern s32 timer_tick(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 D_001DD834;

/* Goes to state 5 (firing) once the cannon is aimed and then a timer has run out. Returns 1 on
   the change. */
s32 beam_cannon_hold(u8 *moby, u8 *pvars) {
    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 0x14) = D_001DD834;
    }
    if (beam_cannon_turn_to_aim(moby, pvars)) {
        if (timer_tick(pvars + 0x14)) {
            moby_set_state(moby, 5, -1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_00362590 */

/* localdecomp:start func_L14_00362608 */
__asm__(".extern D_L14_001DD838, 4");
__asm__(".extern D_L14_001DD83C, 4");
__asm__(".extern D_L14_001DD850, 4");
__asm__(".extern D_L14_001DD854, 4");
__asm__(".extern D_L14_001DD858, 4");
__asm__(".extern D_L14_001DD8E0, 4");
extern s32 beam_cannon_fire_time;
extern f32 beam_cannon_recoil_return_rate;
extern f32 beam_cannon_recoil_distance_0;
extern f32 beam_cannon_recoil_distance_1;
extern f32 beam_cannon_recoil_delay_degrees;
extern s32 D_L14_001DD8E0;
extern s32 moby_state_entered(u8 *);
extern void beam_cannon_find_beam_end(void *, u8 *);
extern void level_l01_sound_play(s32, s32, void *, s32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern void moby_set_state(void *, s32, s32);
/* Firing state: on entry finds the beam's end and starts the sounds, then recoils the two
   barrels, the second one later. Goes to state 6 and returns 1 when the recoil is over. */
s32 beam_cannon_fire(u8 *moby, u8 *pvars) {
    s32 frames_left;
    f32 progress;
    f32 angle;
    f32 recoil;
    if (moby_state_entered(moby) != 0) {
        *(s32 *)(pvars + 0x14) = beam_cannon_fire_time;
        beam_cannon_find_beam_end(moby, pvars);
        level_l01_sound_play(0x12, 0, moby, 0);
        level_l01_sound_play(0x11, 0, moby, 0);
        level_l01_sound_play(0x14, 0, moby, 0);
        level_l01_sound_play(0x13, 0, moby, D_L14_001DD8E0);
    }
    frames_left = *(s32 *)(pvars + 0x14) - 1;
    progress = 1.0f - (f32)frames_left / (f32)beam_cannon_fire_time;
    *(s32 *)(pvars + 0x14) = frames_left;
    if (0.5f < progress) {
        progress = (progress - 0.5f) * beam_cannon_recoil_return_rate + 0.5f;
    }
    angle = progress * 3.1415927f;
    recoil = fast_sin(angle);
    if (0.0f < recoil) {
        if (progress < 0.5f) {
            recoil = 1.0f - recoil * recoil;
            *(f32 *)(pvars + 0x200) = -beam_cannon_recoil_distance_0 + recoil * beam_cannon_recoil_distance_0;
        } else {
            *(f32 *)(pvars + 0x200) = recoil * -beam_cannon_recoil_distance_0;
        }
    } else {
        *(f32 *)(pvars + 0x200) = 0.0f;
    }
    recoil = fast_sin(angle_add(angle, -(beam_cannon_recoil_delay_degrees * 0.017453292f)));
    if (0.0f < recoil) {
        if (progress < 0.5f) {
            recoil = 1.0f - recoil * recoil;
            *(f32 *)(pvars + 0x220) = -beam_cannon_recoil_distance_1 + recoil * beam_cannon_recoil_distance_1;
        } else {
            *(f32 *)(pvars + 0x220) = recoil * -beam_cannon_recoil_distance_1;
        }
    } else {
        if (0.5f < progress) {
            *(f32 *)(pvars + 0x200) = 0.0f;
            *(f32 *)(pvars + 0x220) = 0.0f;
            moby_set_state(moby, 6, -1);
            return 1;
        }
        *(f32 *)(pvars + 0x220) = 0.0f;
    }
    return 0;
}
/* localdecomp:end func_L14_00362608 */

/* localdecomp:start func_L14_00362868 */
typedef s32 (*S_362868_fn)(u8 *, u8 *);
typedef struct {
    S_362868_fn f[7];
} S_362868_tab;
__asm__(".extern D_L14_001DD8E8, 8");
extern S_362868_fn beam_cannon_mode_handlers[2];
extern S_362868_tab beam_cannon_state_handlers;
/* Runs the cannon's state machine: first the mode handler picked by moby byte +0x95, then the
   handler for the current state, rerunning on request up to five times. Returns 0 only when a
   handler returns 5. */
s32 beam_cannon_run_states(u8 *moby, u8 *pvars) {
    S_362868_tab state_handlers;
    s32 reruns;
    s32 result;
    state_handlers = beam_cannon_state_handlers;
    reruns = 0;
    result = 0;
    do {
        if (beam_cannon_mode_handlers[moby[0x95]] != 0) {
            while (reruns < 5) {
                result = beam_cannon_mode_handlers[moby[0x95]](moby, pvars);
                switch (result) {
                case 4:
                    return 1;
                case 5:
                    return 0;
                case 2:
                    reruns++;
                    continue;
                }
                break;
            }
            if (result == 3) {
                reruns++;
                continue;
            }
        }
        if (state_handlers.f[moby[0x20]] == 0) {
            break;
        }
            if (reruns < 5) {
                do {
                result = state_handlers.f[moby[0x20]](moby, pvars);
                switch (result) {
                case 4:
                    return 1;
                case 5:
                    return 0;
                case 2:
                    reruns++;
                    continue;
                }
                break;
                } while (reruns < 5);
            }
        if (result != 3) {
            break;
        }
        reruns++;
    } while (reruns < 5);
    return 1;
}
/* localdecomp:end func_L14_00362868 */

/* localdecomp:start func_L14_00362A50 */
extern f32 beam_cannon_quad_positions[];
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern void vec_scale(f32 *, void *, f32);
/* Builds the four vertices of a tapered ribbon between two points. Each template pair gives the
   position along it and which side, and the width goes from the first value to the second. */
void beam_cannon_build_ribbon(f32 start_width, f32 end_width, s32 u0, s32 u1, f32 *side, f32 *start, f32 *end, f32 *corners) {
    f32 center[4];
    f32 offset[4];
    s32 i;
    f32 *out = beam_cannon_quad_positions;
    for (i = 3; i >= 0; i--) {
        vec3_lerp(center, start, end, corners[0]);
        vec_scale(offset, side, (start_width + (end_width - start_width) * corners[0]) * ((corners[1] - 0.5f) * 2.0f));
        corners += 2;
        out[0] = center[0] + offset[0];
        out[1] = center[1] + offset[1];
        out[2] = center[2] + offset[2];
        out += 3;
    }
}
/* localdecomp:end func_L14_00362A50 */

/* localdecomp:start func_L14_00362B68 */
__asm__(".extern D_L14_001DD988, 4");
extern f32 beam_cannon_uv_repeat_length;

extern f32 beam_cannon_quad_uvs[] __attribute__((section(".sdata")));
extern f32 beam_cannon_quad_uvs_v[] __attribute__((section(".sdata")));
/* Writes the texture coordinates of a beam quad from a scroll position advanced by the segment
   length, and keeps the scroll's fraction for next time. */
void beam_cannon_scroll_uvs(f32 length, s32 a0, s32 a1, f32 *scroll, f32 *uv_template) {
    f32 end_u;
    s32 i;
    end_u = *scroll + length * (1.0f / beam_cannon_uv_repeat_length);
    for (i = 0; i < 4; i++) {
        beam_cannon_quad_uvs[i * 2] = end_u + (*scroll - end_u) * uv_template[i * 2];
        beam_cannon_quad_uvs_v[i * 2] = uv_template[i * 2 + 1];
    }
    *scroll = end_u - (f32)(s32)end_u;
}
/* localdecomp:end func_L14_00362B68 */

/* localdecomp:start func_L14_00362BF8 */
extern int beam_cannon_quad_colors[] __attribute__((section(".sdata")));
/* Fills the four vertex colors of the beam quad with one value. */
void beam_cannon_set_quad_color(int a, int b, int color)
{
    int i;
    for (i = 3; i >= 0; i--)
        beam_cannon_quad_colors[i] = color;
}
/* localdecomp:end func_L14_00362BF8 */

/* localdecomp:start func_L14_00362C28 */
extern f32 beam_cannon_quad_positions[];
extern int beam_cannon_quad_colors[] __attribute__((section(".sdata")));
extern f32 beam_cannon_quad_uvs[] __attribute__((section(".sdata")));
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip(s32, void *, void *, void *, s32);
extern void beam_cannon_scroll_uvs(f32, s32, s32, f32 *, f32 *);
/* Draws the current beam quad twice with two GS blend settings, each pass with its own scrolling
   texture coordinates. */
void beam_cannon_draw_quad(s32 a0, s32 a1, s32 scroll_add, s32 scroll_blend, s32 uv_add, s32 uv_blend, f32 length) {
    packet_set_gs_register(0x42, 0x800000006AUL);
    beam_cannon_scroll_uvs(length, a0, a1, (f32 *)scroll_add, (f32 *)uv_add);
    fx_strip(4, beam_cannon_quad_positions, beam_cannon_quad_colors, beam_cannon_quad_uvs, 1);
    packet_set_gs_register(0x42, 0x8000000058UL);
    beam_cannon_scroll_uvs(length, a0, a1, (f32 *)scroll_blend, (f32 *)uv_blend);
    fx_strip(4, beam_cannon_quad_positions, beam_cannon_quad_colors, beam_cannon_quad_uvs, 1);
}
/* localdecomp:end func_L14_00362C28 */

/* localdecomp:start func_L14_00362D30 */
__asm__(".extern D_L14_001DD838, 4");
__asm__(".extern D_L14_001DD988, 4");
__asm__(".extern D_L14_001DD918, 4");
__asm__(".extern D_L14_001DD938, 4");
__asm__(".extern D_L14_001DD958, 4");
__asm__(".extern D_L14_001DD9A8, 4");
__asm__(".extern D_L14_001DD9AC, 4");
__asm__(".extern D_L14_001DD9B0, 4");
__asm__(".extern D_L14_001DD9B4, 4");
__asm__(".extern D_L14_001DD9B8, 4");
__asm__(".extern D_L14_001DD9BC, 4");
__asm__(".extern D_L14_001DD978, 4");
__asm__(".extern D_L14_001DD97C, 4");
__asm__(".extern D_L14_001DD9C0, 4");
__asm__(".extern D_L14_001DD9C4, 4");
__asm__(".extern D_L14_001DD9C8, 4");
__asm__(".extern D_L14_001DD9CC, 4");
__asm__(".extern D_L14_001DD9D0, 4");
__asm__(".extern D_L14_001DD9D4, 4");
__asm__(".extern D_L14_001DD9D8, 4");
__asm__(".extern D_L14_001DD9DC, 4");
__asm__(".extern D_L14_001DD9E0, 4");
__asm__(".extern D_L14_001DD9E4, 4");
__asm__(".extern D_L14_001DD9A0, 4");
__asm__(".extern D_L14_001DD9A4, 4");
__asm__(".extern D_L14_001DD990, 4");
__asm__(".extern D_L14_001DD994, 4");
__asm__(".extern D_L14_001DD998, 4");
__asm__(".extern D_L14_001DD984, 4");
__asm__(".extern D_L14_001DD98C, 4");
extern f32 beam_cannon_grow_fraction;
extern f32 beam_cannon_grow_width_start;
extern f32 beam_cannon_grow_width_end;
extern f32 beam_cannon_sustain_width_start;
extern f32 beam_cannon_sustain_width_end;
extern f32 beam_cannon_spark_start;
extern f32 beam_cannon_body_width_scale;
extern f32 beam_cannon_tip_width_scale;
extern s32 beam_cannon_spark_count;
extern f32 beam_cannon_spark_span;
extern f32 beam_cannon_spark_jitter;
extern f32 beam_cannon_spark_speed_min;
extern f32 beam_cannon_spark_speed_max;
extern s32 D_L14_001DD9D4;
extern s32 D_L14_001DD9D8;
extern s32 beam_cannon_spark_life_min;
extern s32 beam_cannon_spark_life_max;
extern f32 beam_cannon_spark_size;
extern s32 beam_cannon_color_0;
extern s32 beam_cannon_color_1;
extern f32 beam_cannon_scroll_speed_0;
extern f32 beam_cannon_scroll_speed_1;
extern f32 beam_cannon_scroll_speed_scale;
extern f32 beam_cannon_tip_length;
extern f32 beam_cannon_segment_repeats;
extern f32 D_L14_001DD918;
extern f32 D_L14_001DD938;
extern f32 D_L14_001DD958;
extern vu0_v4 camera_position;

/* Draw callback for the cannon's shot while it is firing: a camera-facing beam from the muzzle
   towards the hit point, built from a tapered tip and fixed-length segments with scrolling
   textures, plus sparks along it late in the shot. */
void beam_cannon_beam_draw(u8 *moby) {
    extern void beam_cannon_get_muzzle(u8 *, u8 *, void *, void *);
    extern f32 vec_distance(void *, void *);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
    extern unsigned long fx_tex0(s32);
    extern void fx_strip_vu1_setup(void);
    extern void beam_cannon_build_ribbon_00362D30(s32 u0, s32 u1, f32 *p6, f32 *p7, f32 *p8, f32 a, f32 b, f32 *p9);
    extern void beam_cannon_set_quad_color(int a, int b, int v);
    extern void beam_cannon_draw_quad_00362D30(s32 a0, s32 a1, f32 t, s32 a2, s32 a3, s32 a4, s32 a5);
    vu0_v4 muzzle;
    vu0_v4 dir;
    vu0_v4 to_camera;
    vu0_v4 side;
    vu0_v4 seg_start;
    vu0_v4 seg_end;
    vu0_v4 spark_pos;
    vu0_v4 spark_step;
    vu0_v4 spark_at;
    vu0_v4 spark_velocity;
    f32 u0, u1, u2, u3, u4, u5;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 t;
    f32 a;
    f32 b;
    f32 length;
    f32 covered;
    f32 segment_length;
    f32 scroll0;
    f32 scroll1;
    f32 scroll2;
    f32 scroll3;
    s32 spark_count;
    s32 i;

    if (moby[0x20] != 5) {
        return;
    }
    t = 1.0f - (f32)*(s32 *)(pvars + 0x14) / (f32)beam_cannon_fire_time;
    t = t * 0.75f;
    if (1.0f < t) {
        return;
    }
    covered = 0.0f;
    beam_cannon_get_muzzle(moby, pvars, &muzzle, &dir);
    length = vec_distance(&muzzle, pvars + 0x230);
    vec_sub_ba(&to_camera, &camera_position, &muzzle);
    vec3_cross(&side, &to_camera, &dir);
    vec_set_length(&side, &side, 1.0f);
    if (t < beam_cannon_grow_fraction) {
        t = t * (1.0f / beam_cannon_grow_fraction);
        a = beam_cannon_grow_width_start + (beam_cannon_grow_width_end - beam_cannon_grow_width_start) * t;
        b = a * beam_cannon_tip_width_scale;
        a = a * beam_cannon_body_width_scale;
    } else {
        t = (t - beam_cannon_grow_fraction) / (1.0f - beam_cannon_grow_fraction);
        a = beam_cannon_sustain_width_start + (beam_cannon_sustain_width_end - beam_cannon_sustain_width_start) * t;
        b = a * beam_cannon_tip_width_scale;
        a = a * beam_cannon_body_width_scale;
        if (beam_cannon_spark_start < t) {
            t = (t - beam_cannon_spark_start) / (1.0f - beam_cannon_spark_start);
            vec_sub_ab(&spark_step, pvars + 0x230, &muzzle);
            if (beam_cannon_spark_span < length) {
                vec_set_length(&spark_step, &spark_step, beam_cannon_spark_span);
                spark_count = beam_cannon_spark_count;
            } else {
                spark_count = (s32)((f32)beam_cannon_spark_count * (length / beam_cannon_spark_span));
            }
            vec_scale((f32 *)&spark_step, &spark_step, 1.0f / (f32)(beam_cannon_spark_count + 1));
            vec_scale((f32 *)&spark_pos, &spark_step, t);
            vec_add_ab(&spark_pos, &spark_pos, &muzzle);
            for (i = 0; i < spark_count; i++) {
                vec_scale((f32 *)&spark_at, &dir, rand_range(1.0f - beam_cannon_spark_jitter, beam_cannon_spark_jitter + 1.0f));
                vec_add_ab(&spark_at, &spark_at, &spark_pos);
                vec_scale((f32 *)&spark_velocity, &dir, rand_range(beam_cannon_spark_speed_min, beam_cannon_spark_speed_max) * 0.020000001f);
                particle_spawn_trailing_spark(&spark_at, &spark_velocity, D_L14_001DD9D4, D_L14_001DD9D8,
                                  rand_int(beam_cannon_spark_life_min, beam_cannon_spark_life_max), 1, beam_cannon_spark_size * 210000.0f);
                vec_add_ab(&spark_pos, &spark_pos, &spark_step);
            }
        }
    }
    beam_cannon_set_quad_color((s32)moby, (s32)pvars, beam_cannon_color_0);
    scroll0 = *(f32 *)(pvars + 0x38) + beam_cannon_scroll_speed_0;
    scroll1 = *(f32 *)(pvars + 0x3C) + beam_cannon_scroll_speed_1;
    scroll2 = *(f32 *)(pvars + 0x40) + beam_cannon_scroll_speed_0 * beam_cannon_scroll_speed_scale;
    scroll3 = *(f32 *)(pvars + 0x44) + beam_cannon_scroll_speed_1 * beam_cannon_scroll_speed_scale;
    scroll0 = scroll0 - (f32)(s32)scroll0;
    scroll1 = scroll1 - (f32)(s32)scroll1;
    scroll2 = scroll2 - (f32)(s32)scroll2;
    scroll3 = scroll3 - (f32)(s32)scroll3;
    *(f32 *)(pvars + 0x38) = scroll0;
    u1 = scroll0;
    *(f32 *)(pvars + 0x3C) = scroll1;
    u0 = scroll1;
    *(f32 *)(pvars + 0x40) = scroll2;
    u3 = scroll2;
    u5 = scroll2;
    *(f32 *)(pvars + 0x44) = scroll3;
    u2 = scroll3;
    u4 = scroll3;
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    packet_set_gs_register(6, fx_tex0(*(s32 *)(pvars + 0x34) + 0x64));
    fx_strip_vu1_setup();
    *(vu0_q *)&seg_start = *(vu0_q *)&muzzle;
    vec_scale((f32 *)&seg_end, &dir, beam_cannon_tip_length);
    vec_add_ab(&seg_end, &seg_end, &muzzle);
    t = beam_cannon_tip_length;
    beam_cannon_set_quad_color((s32)moby, (s32)pvars, beam_cannon_color_0);
    beam_cannon_build_ribbon_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, b, a, &D_L14_001DD938);
    beam_cannon_draw_quad_00362D30((s32)moby, (s32)pvars, t, (s32)&u0, (s32)&u1, (s32)&D_L14_001DD918, (s32)&D_L14_001DD938);
    beam_cannon_set_quad_color((s32)moby, (s32)pvars, beam_cannon_color_1);
    beam_cannon_build_ribbon_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, b, a, &D_L14_001DD958);
    beam_cannon_draw_quad_00362D30((s32)moby, (s32)pvars, t, (s32)&u2, (s32)&u3, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
    beam_cannon_build_ribbon_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, -b, -a, &D_L14_001DD958);
    beam_cannon_draw_quad_00362D30((s32)moby, (s32)pvars, t, (s32)&u4, (s32)&u5, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
    covered = covered + beam_cannon_tip_length;

    while (covered < length - 0.1f) {
        f32 next;
        segment_length = length - covered;
        if (beam_cannon_uv_repeat_length * beam_cannon_segment_repeats < segment_length) {
            segment_length = beam_cannon_uv_repeat_length * beam_cannon_segment_repeats;
        }
        vec_scale((f32 *)&seg_start, &dir, covered);
        next = covered + segment_length;
        vec_add_ab(&seg_start, &seg_start, &muzzle);
        vec_scale((f32 *)&seg_end, &dir, next);
        vec_add_ab(&seg_end, &seg_end, &muzzle);
        beam_cannon_set_quad_color((s32)moby, (s32)pvars, beam_cannon_color_0);
        beam_cannon_build_ribbon_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, a, a, &D_L14_001DD938);
        beam_cannon_draw_quad_00362D30((s32)moby, (s32)pvars, segment_length, (s32)&u0, (s32)&u1, (s32)&D_L14_001DD918, (s32)&D_L14_001DD938);
        beam_cannon_set_quad_color((s32)moby, (s32)pvars, beam_cannon_color_1);
        beam_cannon_build_ribbon_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, a, a, &D_L14_001DD958);
        beam_cannon_draw_quad_00362D30((s32)moby, (s32)pvars, segment_length, (s32)&u2, (s32)&u3, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
        beam_cannon_build_ribbon_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, -a, -a, &D_L14_001DD958);
        beam_cannon_draw_quad_00362D30((s32)moby, (s32)pvars, segment_length, (s32)&u4, (s32)&u5, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
        covered = next;
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L14_00362D30 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/globals_vehicles.h"
#include "structs/pad.h"
#include "structs/vehicles_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* The flight path: its points follow the count. Code also moves the pointer by one point at a time and then
   reads points[0]. The w of a point is the bank angle there. */
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ vu0_v4 points[2];
} ShipPath;

/* localdecomp:start func_L01_004A9F80 */
#include "vu0.h"

typedef struct {
    PlaybackMoby *object;
    u8 pad04[4];
    PlaybackMoby *extra;
    u8 pad0C[4];
    PlaybackMoby *hero;
    PlaybackMoby *companion;
    u8 pad18[8];
    s16 mode, frame;
    s16 unused24, skip;
    u8 pad28[0x18];
    s32 curveIndex, cameraStart, cameraEnd;
    f32 progress, speed, length, cameraBlend, cameraVelocity;
    u8 pad60[0xC];
    s32 fadeStart;
    u8 pad70[0x20];
    vu0_v4 startPosition, endPosition, startRotation, endRotation;
    vu0_v4 matrix[4];
} PlaybackState;

extern PlaybackState D_0016C580;
extern CutscenePlayback playing_scene_us;
extern struct ShipSequenceSkipFrames ship_sequence_skip_frames_us[][4];
extern s32 display_is_50hz_us[];
extern f32 screen_fade_level_us;
extern f32 D_L01_001DF9D8;
extern struct Pad *hero_pad_us;
extern StreamState sound_stream_state_us;
extern s32 level_current_us;
extern s32 D_00142C54[];
extern s32 D_00142C08[];
extern s32 popup_seen_bits_us[];
extern u8 story_flags_us[];
extern s32 ship_sequence_level19_end_frame_us, ship_sequence_level19_popup_queued_us, ship_sequence_level5_end_frame_us, ship_sequence_level5_popup_queued_us, ship_sequence_level1_end_frame_us;
extern s32 D_L01_001DFBD4;
extern s32 D_L01_001D6674_004A9F80;
extern s16 D_L01_001D6706_004A9F80;
extern struct FogFlashViewSettings fog_flash_view_settings_us;
extern PlaybackCamera game_camera_us;
extern PlaybackMoby *ship_part_mobys_l01_us[];
extern PlaybackMoby *D_L01_001E0EE8;
extern u8 popup_queue_us[];
extern u8 *level_cuboids_l01_us;
extern struct MapPathTable *map_path_table_veldin_us[];
extern u8 D_L01_001FDC5A[];
extern struct Hero hero_us;
extern u8 camera_setting_us[];
extern f32 D_L01_001D9A80_004A9F80[2] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9A80_004A9F80, 8");
extern f32 ship_sequence_companion_offset_us[2] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9A90, 8");
extern u8 hero_pose_buffer_us[];

extern void front_reset_frame_draw_counts_us();
extern void moby_update_all_us(void);
extern void sound_emitters_update(void);
extern void hero_tick_us(void);
extern void particle_update_all_us(void);
extern void front_scene_load_set_us(s32);
extern void fade_to_black_us(s32);
extern void packet_buffers_set_size_us(void);
extern void view_projection_setup_us(void);
extern void moby_remove_us(void *);
extern void whip_rope_set_hidden(s32);
extern void popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern void objectives_refresh_all_us(void);
extern void scene_start_fade_begin_us(void);
extern void level_travel_start(s32);
extern s32 game_mode_push_us(s32, s32, s32, s32, s32);
extern void game_mode_pop_us(s32, s32);
extern void matrix_unit_us(void *);
extern void func_00130088(void *, void *, f32);
extern void func_00130130(void *, void *, f32);
extern void func_0012FFE0(void *, void *, f32);
extern void matrix_multiply_us(void *, void *, void *);
extern void moby_anim_keys_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void copy_matrix_rows3_us(void *, void *);
extern void moby_update_bounds_us(void *);
extern void func_L01_00444318_004A9F80(void *);
extern void hero_moby_effects_us(void *);
extern void hero_model_setup(void *, s32);
extern void update_ship_moby_us(void *, s32);
extern void func_003A26D0();
extern void ship_shadow_draw_us();
extern void ship_engine_glow_draw();
extern void func_L01_004026A0_004A9F80(void *, void *);
extern void draw_callback2_add(void *, void *);
extern f32 fast_cos_us(f32);
extern void func_0039EE68(void);
extern void lights_update_us(void);
extern void gfx_compute_light_direction(void);
extern void level_frame_count_update_us(void);
extern void music_Pause(s32);
extern void disc_read_update_us(s32);
extern void stream_voice_request_us(s32, s32);
extern void sce_gs_sync_v(s32);
extern void stream_voice_play_preloaded_us(void);
extern PlaybackMoby *moby_spawn_us(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void approach_eased_us(void *, f32, f32, f32, f32, void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void matrix_from_angles_us(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern void ship_exhaust_spawn_us(void *, f32);
extern void spline_sample(void *, s32, void *, void *, s32, f32);
extern void anim_frame_unpack(void *, s32, void *, s32);
extern void camera_manager_update_us(void);
extern void ship_sequence_ship_draw(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ShipSequenceUpdateCurve;


#define sequence (&D_0016C580)
#define scene (&D_L01_001E6E00)
#define REC(n) ((PlaybackCamRecord *)(level_cuboids_l01_us + (n) * 128))

/* Per-frame update of the departure sequences. Modes 0 and 3 play a cutscene from keyframes
   (camera and actors, with skipping and fades); mode 1 flies the ship along its curve with the
   hero aboard, then loads the next level. Returns 0. */
s32 ship_sequence_update_us(void)
{
    f32 temp[16] __attribute__((aligned(16)));

    sequence->frame++;
    switch (sequence->mode) {
    case 0:
    case 3:
        front_reset_frame_draw_counts_us();
        moby_update_all_us();
        sound_emitters_update();
        hero_tick_us();
        particle_update_all_us();
        scene->chunk_frame++;
        scene->frame++;
        {
            s32 skipIndex, advance, chunkLength;
            for (skipIndex = 0; ship_sequence_skip_frames_us[scene->slot][skipIndex].unk_00 >= 0; skipIndex++) {
                if (scene->frame == ship_sequence_skip_frames_us[scene->slot][skipIndex].unk_00) {
                    advance = ship_sequence_skip_frames_us[scene->slot][skipIndex].advance;
                    chunkLength = display_is_50hz_us[0] ? 80 : 96;
                    scene->frame += advance;
                    scene->chunk_frame += advance;
                    if (scene->chunk_frame >= chunkLength) {
                        scene->chunk = scene->frame / chunkLength;
                        front_scene_load_set_us(scene->chunk);
                        scene->chunk_frame = scene->frame % chunkLength;
                    }
                    break;
                }
            }
        }
        screen_fade_level_us -= 0.125f;
        if (screen_fade_level_us < 0.0f) screen_fade_level_us = 0.0f;
        {
            s32 limit, skip;
            limit = display_is_50hz_us[0] ? 80 : 96;
            skip = sequence->skip;
            if ((hero_pad_us->pressed & 0x9FF) && scene->frame >= 13 && screen_fade_level_us == 0.0f
                && scene->frame < scene->length - 30) skip = 1;
            if (skip) {
                if ((u16)(sound_stream_state_us.channels[1].state - 6) >= 2) sound_stream_state_us.channels[1].state = 5;
                if ((u16)(sound_stream_state_us.channels[2].state - 6) >= 2) sound_stream_state_us.channels[2].state = 5;
                if (sequence->mode == 0) {
                    scene->frame = scene->length - 30;
                    scene->chunk = scene->frame / limit;
                    front_scene_load_set_us(scene->chunk);
                    scene->chunk_frame = scene->frame % limit;
                    if (sequence->skip) sequence->skip = 0;
                    else fade_to_black_us(4);
                    screen_fade_level_us = 1.0f;
                } else {
                    if (sequence->skip) sequence->skip = 0;
                    if (scene->frame < 5) sequence->fadeStart = -5;
                    else sequence->fadeStart = scene->frame - 1;
                }
            }
        }
        if (sequence->mode == 3) {
            s32 j;
            j = sequence->fadeStart;
            if (j == 0) j = scene->length - 6;
            if (scene->frame >= j) {
                screen_fade_level_us = (scene->frame - j) * 0.2f;
                if (screen_fade_level_us > 1.0f) scene->frame = scene->length;
                if (screen_fade_level_us > 1.0f) screen_fade_level_us = 1.0f;
            }
        }
        {
            s32 endFrame, flagA, flagB, flagC;
            endFrame = scene->length;
            flagA = 0;
            if (level_current_us == 0x13 && sequence->mode == 0 && (D_00142C54[0] & 0x200000))
                if (!(D_00142C54[0] & 0x400000)) flagA = 1;
            flagB = 0;
            if (level_current_us == 5 && sequence->mode == 0 && (popup_seen_bits_us[0x88 / 4] & 0x800))
                if (!(popup_seen_bits_us[0x8C / 4] & 0x1000)) flagB = 1;
            flagC = 0;
            if (level_current_us == 1 && sequence->mode == 0 && (D_00142C08[0] & 0x400))
                flagC = level_current_us;
            if (flagA) endFrame = ship_sequence_level19_end_frame_us;
            else if (flagB) endFrame = ship_sequence_level5_end_frame_us;
            else if (flagC) endFrame = ship_sequence_level1_end_frame_us;
            if (scene->frame >= endFrame) {
                s32 i;
                if ((u16)(sound_stream_state_us.channels[1].state - 6) >= 2) sound_stream_state_us.channels[1].state = 5;
                if ((u16)(sound_stream_state_us.channels[2].state - 6) >= 2) sound_stream_state_us.channels[2].state = 5;
                packet_buffers_set_size_us();
                fog_flash_view_settings_us.unk_B0 = 0.62f;
                view_projection_setup_us();
                for (i = 0; i < scene->actor_count; i++) {
                    struct Moby *object = scene->actors[i];
                    if (object) {
                        object->pclass->seq_count--;
                        object->pclass->sequences[object->pclass->seq_count] = 0;
                        moby_remove_us(object);
                        scene->actors[i] = 0;
                    }
                    if (sequence->extra) moby_remove_us(sequence->extra);
                }
                sequence->object->flags &= 0xFFFE;
                {
                    s32 k;
                    for (k = 0; ship_part_mobys_l01_us[k]; k++)
                        if (ship_part_mobys_l01_us[k]->mobyState) ship_part_mobys_l01_us[k]->mobyState = 8;
                }
                whip_rope_set_hidden(0);
                if (flagA) {
                    popup_queue_push_us(popup_queue_us, 0xB6);
                    popup_queue_show_next_us(popup_queue_us);
                    ship_sequence_level19_popup_queued_us = 1;
                    fade_to_black_us(6);
                    story_flags_us[0x82] |= 1;
                    objectives_refresh_all_us();
                    scene_start_fade_begin_us();
                } else if (flagB) {
                    popup_queue_push_us(popup_queue_us, 0x8C);
                    popup_queue_show_next_us(popup_queue_us);
                    ship_sequence_level5_popup_queued_us = 1;
                    fade_to_black_us(6);
                    scene_start_fade_begin_us();
                } else if (flagC) {
                    level_travel_start(2);
                } else if (sequence->mode == 0) {
                    if (!game_mode_push_us(3, 1, 4, 0, 0)) {
                        fade_to_black_us(2);
                        D_L01_001DFBD4 = 1;
                    }
                } else {
                    game_mode_pop_us(0, 0);
                }
            } else {
                struct ShipSequenceKey *key;
                u8 *rotation;
                s32 last, i;
                {
                    s32 chunkLength = display_is_50hz_us[0] ? 80 : 96;
                    if (scene->chunk_frame >= chunkLength) {
                        scene->chunk++;
                        front_scene_load_set_us(scene->chunk);
                    }
                }
                key = scene->camera_keys + scene->chunk_frame * 32;
                last = *(u8 *)&key->unk_00.w;
                rotation = &key->rotation_x;
                fog_flash_view_settings_us.unk_B0 = ((vu0_v4 *) rotation)->w;
                view_projection_setup_us();
                *(vu0_q *)&game_camera_us.position = *(vu0_q *)&key->unk_00;
                vec_rotate_by_matrix_us(&game_camera_us.position, &game_camera_us.position, sequence->matrix);
                vec_add_ba(&game_camera_us.position, &game_camera_us.position, &sequence->matrix[3]);
                matrix_unit_us(temp);
                func_00130088(temp, temp, key->rotation_x);
                func_00130130(temp, temp, ((vu0_v4 *) rotation)->y);
                func_0012FFE0(temp, temp, ((vu0_v4 *) rotation)->z);
                game_camera_us.forward[0] = -temp[8]; game_camera_us.right[0] = -temp[0]; game_camera_us.up[0] = temp[4];
                game_camera_us.forward[1] = -temp[9]; game_camera_us.right[1] = -temp[1]; game_camera_us.up[1] = temp[5];
                game_camera_us.forward[2] = -temp[10]; game_camera_us.right[2] = -temp[2]; game_camera_us.up[2] = temp[6];
                matrix_multiply_us(game_camera_us.forward, sequence->matrix, game_camera_us.forward);
                for (i = 0; i < scene->actor_count; i++) {
                    struct Moby *object = scene->actors[i];
                    u8 *keys;
                    s32 half = scene->chunk_frame >> 1;
                    object->prev_key = half;
                    object->cur_key = half + 1;
                    moby_anim_keys_us(object);
                    object->anim_time = (f32)(scene->chunk_frame & 1) * 0.5f;
                    if (last && (scene->chunk_frame & 1)) object->anim_time = 1.0f;
                    keys = object->pvar;
                    vec_scale_us(temp, keys + object->prev_key * 16, 1.0f - object->anim_time);
                    vec_scale_us(temp + 4, keys + object->cur_key * 16, object->anim_time);
                    vec_add_ba(&object->position, temp, temp + 4);
                    vec_rotate_by_matrix_us(&object->position, &object->position, sequence->matrix);
                    vec_add_ab(&object->position, &object->position, &sequence->matrix[3]);
                    copy_matrix_rows3_us(&object->matrix[0].x, sequence->matrix);
                    object->bounds_seq = 255;
                    object->mode_flags |= 0x100;
                    moby_update_bounds_us(object);
                    if (object->oclass == 0) {
                        object->shadow_range = 0;
                        if (sequence->mode == 0) {
                            if (scene->frame < 0x57) object->shadow_range = 24;
                        } else {
                            if (scene->frame >= 0xB3) object->shadow_range = 24;
                        }
                    }
                    if (object->shadow_range) func_L01_00444318_004A9F80(object);
                    if (object->oclass == 0x259) hero_moby_effects_us(object);
                    if (object->oclass == 0) hero_model_setup(object, 0);
                    if (object->oclass == 0xD54) {
                        struct Moby *cast_moby;
                        s32 cast;
                        object->metal_dist = 8;
                        update_ship_moby_us(object, 0);
                        if (!D_L01_001E0EE8 || D_L01_001E0EE8->classId == 0xD54)
                            func_L01_004026A0_004A9F80(func_003A26D0, object);
                        draw_callback2_add(ship_shadow_draw_us, object);
                        cast_moby = 0;
                        for (cast = 0; ship_part_mobys_l01_us[cast]; cast++) {
                            if (ship_part_mobys_l01_us[cast]->classId == D_L01_001D6706_004A9F80) {
                                cast_moby = ship_part_mobys_l01_us[cast];
                                break;
                            }
                        }
                        if (cast_moby) {
                            if (sequence->mode == 0) {
                                if (scene->frame < 0x1AC) {
                                    s32 color = (s32)((scene->frame - 284.0f) * 1.5f);
                                    if (color > 255) color = 255;
                                    if (color < 0) color = 0;
                                    cast_moby->glow_color = color | (color << 8) | (color << 16);
                                    if (scene->frame >= 0x159) {
                                        object->class_byte = (s32)((scene->frame - 344.0f) * 1.2f);
                                        object->uid = 0;
                                        draw_callback2_add(ship_engine_glow_draw, object);
                                    }
                                    if (scene->frame >= 0x185) {
                                        D_L01_001DF9D8 += 0.027f;
                                        if (D_L01_001DF9D8 > 1.0f) D_L01_001DF9D8 = 1.0f;
                                    }
                                } else {
                                    *(u32 *)&cast_moby->glow_color = 0xA0A0A0;
                                    D_L01_001DF9D8 -= 0.027f;
                                    if (D_L01_001DF9D8 < 0.0f) D_L01_001DF9D8 = 0.0f;
                                }
                            } else {
                                if (scene->frame < 0x82) {
                                    s32 color = ((0x82 - scene->frame) * 255) / 0x82;
                                    cast_moby->glow_color = color | (color << 8) | (color << 16);
                                    if (scene->frame < 0x46) object->class_byte = ((0x46 - scene->frame) * 100) / 0x46;
                                    object->uid = 0;
                                    draw_callback2_add(ship_engine_glow_draw, object);
                                } else {
                                    s32 color = (s32)(fast_cos_us((f32)((scene->frame & 63) - 32) * 0.09817477f) * 80.0f) + 120;
                                    cast_moby->glow_color = color | (color << 8) | (color << 16);
                                }
                            }
                        }
                    }
                }
                func_0039EE68();
                lights_update_us();
                gfx_compute_light_direction();
                level_frame_count_update_us();
            }
        }
        break;
    case 1:
        { struct Hero *h = &hero_us; h->look_cam_mode = 0; }
        front_reset_frame_draw_counts_us();
        moby_update_all_us();
        sound_emitters_update();
        hero_tick_us();
        particle_update_all_us();
        if (sequence->frame == 0) {
            music_Pause(0);
            disc_read_update_us(0);
            stream_voice_request_us(0x138E, 0);
            while (sound_stream_state_us.channels[1].state != 0 || sound_stream_state_us.channels[2].state != 3 || sound_stream_state_us.channels[2].track >= 7000) {
                func_0039EE68();
                sce_gs_sync_v(0);
            }
            stream_voice_play_preloaded_us();
            sequence->object->opacity = 255;
            sequence->object->updateState = 0;
            if (sequence->curveIndex >= 0) {
                struct Hero *global;
                sequence->hero = moby_spawn_us(0, 0x80);
                global = &hero_us;
                sequence->hero->drawDistance = 0x1FF;
                sequence->hero->opacity = 255;
                sequence->hero->updateState = 0;
                sequence->hero->flags |= 6;
                sequence->hero->colorData = global->body_moby->light;
                if (D_L01_001FDC5A[0] != 255 && global->pack_moves_locked == 0) {
                    sequence->companion = moby_spawn_us(10, 0x80);
                    sequence->companion->drawDistance = 0x1FF;
                    sequence->companion->opacity = 255;
                    sequence->companion->updateState = 0;
                    sequence->companion->flags |= 6;
                    sequence->companion->colorData = global->body_moby->light;
                } else sequence->companion = 0;
            }
            camera_scripted_set(0, &game_camera_us.position, &game_camera_us.rotation, 4, 0, 0);
            sequence->cameraBlend = 0;
            sequence->cameraVelocity = 0;
            if (sequence->curveIndex >= 0) {
                u8 *curve;
                f32 maximum, angle, factor;
                curve = (u8 *)map_path_table_veldin_us[sequence->curveIndex];
                maximum = sequence->cameraBlend;
                {
                    s32 pathIndex;
                    for (pathIndex = 1; pathIndex < ((ShipPath *)curve)->count - 1; pathIndex++) {
                        u8 *point = curve + pathIndex * 16;
                        {
                            u8 *previous = curve + (pathIndex - 1) * 16;
                            angle = fast_atan2_us(((ShipPath *)point)->points[0].x - ((ShipPath *)previous)->points[0].x, ((ShipPath *)point)->points[0].y - ((ShipPath *)previous)->points[0].y);
                        }
                        {
                            u8 *next = curve + (pathIndex + 1) * 16;
                            factor = fast_atan2_us(((ShipPath *)next)->points[0].x - ((ShipPath *)point)->points[0].x, ((ShipPath *)next)->points[0].y - ((ShipPath *)point)->points[0].y);
                        }
                        ((ShipPath *)point)->points[0].w = angle_sub_us(angle, factor);
                        if (maximum < fabs_asm(((ShipPath *)point)->points[0].w)) maximum = fabs_asm(((ShipPath *)point)->points[0].w);
                    }
                }
                ((ShipPath *)curve)->points[0].w = ((ShipPath *)curve)->points[1].w;
                {
                    u8 *last = curve + (((ShipPath *)curve)->count - 1) * 16;
                    u8 *previous = curve + (((ShipPath *)curve)->count - 2) * 16;
                    angle = fast_atan2_us(((ShipPath *)last)->points[0].x - ((ShipPath *)previous)->points[0].x, ((ShipPath *)last)->points[0].y - ((ShipPath *)previous)->points[0].y);
                }
                {
                    u8 *last = curve + (((ShipPath *)curve)->count - 1) * 16;
                    factor = fast_atan2_us(((ShipPath *)curve)->points[0].x - ((ShipPath *)last)->points[0].x, ((ShipPath *)curve)->points[0].y - ((ShipPath *)last)->points[0].y);
                }
                angle = angle_sub_us(factor, angle);
                factor = DEG_TO_RAD(13.0f) / maximum;
                {
                    u8 *last = curve + (((ShipPath *)curve)->count - 1) * 16;
                    ((ShipPath *)last)->points[0].w = angle;
                }
                {
                    s32 scaleIndex;
                    for (scaleIndex = 0; scaleIndex < ((ShipPath *)curve)->count; scaleIndex++) ((ShipPath *)(curve + scaleIndex * 16))->points[0].w *= factor;
                }
                {
                    s32 rampIndex;
                    for (rampIndex = 0; rampIndex < 20; rampIndex++)
                        ((ShipPath *)(curve + rampIndex * 16))->points[0].w = ((ShipPath *)(curve + rampIndex * 16))->points[0].w * (rampIndex * 0.05f);
                }
                sequence->length = vec_distance_us(curve + 0x10, curve + 0x20);
                sequence->progress = 0;
                sequence->speed = 0;
                *(vu0_q *)&sequence->startPosition = *(vu0_q *)&sequence->object->position;
                *(vu0_q *)&sequence->endPosition = ((ShipSequenceUpdateCurve *)curve)->unk_10;
                *(vu0_q *)&sequence->startRotation = *(vu0_q *)&sequence->object->rotation;
                sequence->endRotation.x = ((ShipPath *)curve)->points[0].w;
                angle = vec_distance_xy_us(curve + 0x20, curve + 0x10);
                sequence->endRotation.y = fast_atan2_us(angle, ((ShipPath *)curve)->points[0].z - ((ShipPath *)curve)->points[1].z);
                sequence->endRotation.z = fast_atan2_us(((ShipPath *)curve)->points[1].x - ((ShipPath *)curve)->points[0].x, ((ShipPath *)curve)->points[1].y - ((ShipPath *)curve)->points[0].y);
            }
        }
        if (sequence->cameraStart >= 0 && sequence->cameraEnd >= 0) {
            f32 angle;
            approach_eased_us(&sequence->cameraBlend, 1.0f, 0.00018500001f, 0.00018500001f, 0.008333334f, &sequence->cameraVelocity);
            vec3_lerp_us(temp, level_cuboids_l01_us + sequence->cameraStart * 128 + 0x30, level_cuboids_l01_us + sequence->cameraEnd * 128 + 0x30, sequence->cameraBlend);
            angle = angle_sub_us(REC(sequence->cameraEnd)->angles[0], REC(sequence->cameraStart)->angles[0]);
            temp[4] = angle * sequence->cameraBlend;
            temp[4] = angle_add_us(REC(sequence->cameraStart)->angles[0], temp[4]);
            angle = angle_sub_us(REC(sequence->cameraEnd)->angles[1], REC(sequence->cameraStart)->angles[1]);
            temp[5] = angle * sequence->cameraBlend;
            temp[5] = angle_add_us(REC(sequence->cameraStart)->angles[1], temp[5]);
            angle = angle_sub_us(REC(sequence->cameraEnd)->angles[2], REC(sequence->cameraStart)->angles[2]);
            temp[6] = angle * sequence->cameraBlend;
            temp[6] = angle_add_us(REC(sequence->cameraStart)->angles[2], temp[6]);
            camera_scripted_set_position(0, temp);
            camera_scripted_set_angles(0, temp + 4);
        }
        if (sequence->curveIndex >= 0) {
            struct ShipSequenceClassData *classData;
            PlaybackBones *bones;
            s32 *table;
            if (sequence->frame < 120) {
                f32 blend;
                blend = (1.0f - fast_cos_us(sequence->frame * DEG_TO_RAD(2.0f))) * 0.5f;
                if (sequence->frame >= 90) blend = 1.0f;
                vec3_lerp_us(&sequence->object->position, &sequence->startPosition, &sequence->endPosition, blend);
                sequence->object->rotation.x = sequence->endRotation.x * blend;
                sequence->object->rotation.y = angle_add_us(sequence->startRotation.y, angle_sub_us(sequence->endRotation.y, sequence->startRotation.y) * blend);
                sequence->object->rotation.z = angle_add_us(sequence->startRotation.z, angle_sub_us(sequence->endRotation.z, sequence->startRotation.z) * blend);
                matrix_from_angles_us(temp, &sequence->object->rotation);
                copy_matrix_rows3_us(sequence->object->matrix, temp);
                refresh_moby_spatial_bounds_from_basis_us(sequence->object);
                if (screen_fade_level_us > 0.0f) {
                    screen_fade_level_us -= 0.125f;
                    if (screen_fade_level_us < 0.0f) screen_fade_level_us = 0.0f;
                }
                sequence->object->effectOpacity = (u16)sequence->frame >> 2;
                if (blend < 1.0f) ship_exhaust_spawn_us(sequence->object, -0.0625f);
            } else {
                struct MapPathTable *curve;
                f32 step;
                curve = map_path_table_veldin_us[sequence->curveIndex];
                sequence->speed += 0.8f;
                if (sequence->speed > 100.0f) sequence->speed = 100.0f;
                if ((hero_pad_us->pressed & 0x50) && screen_fade_level_us < 0.1f) screen_fade_level_us = 0.1f;
                step = sequence->speed * NTSC_FRAME_TIME / sequence->length;
                if ((f32)curve->count - step * 12.0f < sequence->progress && screen_fade_level_us < 0.1f) screen_fade_level_us = 0.1f;
                if (screen_fade_level_us > 0.0f) {
                    screen_fade_level_us += 0.1f;
                    if (screen_fade_level_us > 1.0f) screen_fade_level_us = 1.0f;
                }
                if (sequence->object->effectOpacity < 200) sequence->object->effectOpacity += 6;
                sequence->progress += step;
                if (sequence->progress > (f32)(curve->count - 1) || screen_fade_level_us >= 1.0f) {
                    { struct Hero *h = &hero_us; h->look_cam_mode = camera_setting_us[0]; }
                    fade_to_black_us(2);
                    D_L01_001D6674_004A9F80 = 1;
                } else {
                    spline_sample(curve, 1, &sequence->object->position, &sequence->object->rotation, 0, sequence->progress);
                    sequence->object->rotation.x = sequence->object->rotation.w;
                    matrix_from_angles_us(temp, &sequence->object->rotation);
                    copy_matrix_rows3_us(sequence->object->matrix, temp);
                    refresh_moby_spatial_bounds_from_basis_us(sequence->object);
                }
            }
            *(vu0_q *)&sequence->hero->rotation = *(vu0_q *)&sequence->object->rotation;
            vec_rotate_by_matrix_us(&sequence->hero->position, D_L01_001D9A80_004A9F80, sequence->object->matrix);
            vec_add_ab(&sequence->hero->position, &sequence->hero->position, &sequence->object->position);
            moby_update_bounds_us(sequence->hero);
            classData = (struct ShipSequenceClassData *)sequence->hero->classData;
            bones = classData->bones;
            table = &bones->unk_1C[bones->unk_10];
            anim_frame_unpack(table + bones->unk_13, bones->unk_1C[0], hero_pose_buffer_us, classData->unk_08);
            sequence->hero->joints = hero_pose_buffer_us;
            sequence->hero->previousJoints = hero_pose_buffer_us;
            if (sequence->companion) {
                *(vu0_q *)&sequence->companion->rotation = *(vu0_q *)&sequence->object->rotation;
                vec_rotate_by_matrix_us(&sequence->companion->position, ship_sequence_companion_offset_us, sequence->object->matrix);
                vec_add_ab(&sequence->companion->position, &sequence->companion->position, &sequence->object->position);
                moby_update_bounds_us(sequence->companion);
            }
        } else {
            screen_fade_level_us = 1.0f;
            { struct Hero *h = &hero_us; h->look_cam_mode = camera_setting_us[0]; }
            D_L01_001D6674_004A9F80 = 1;
        }
        update_ship_moby_us(sequence->object, 0);
        func_L01_004026A0_004A9F80(ship_sequence_ship_draw, sequence->object);
        camera_manager_update_us();
        func_0039EE68();
        lights_update_us();
        gfx_compute_light_direction();
        level_frame_count_update_us();
        break;
    }
    return 0;
}
#undef sequence
#undef scene
#undef REC
/* localdecomp:end func_L01_004A9F80 */

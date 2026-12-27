#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/vehicles/ship_exhaust_spawn.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/globals_vehicles.h"
#include "structs/pad.h"
#include "structs/vehicles_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"

/* The flight path: its points follow the count. Code also moves the pointer by one point at a time and then
   reads points[0]. The w of a point is the bank angle there. */
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ vu0_v4 points[2];
} ShipPath;

/* localdecomp:start func_L01_004AD7A8 */
extern void emit_thruster_flame(s32, s32, s32);
extern void draw_particles(void);
/* Draw callback of the object flown in the departure sequence: calls `emit_thruster_flame` for parts 1
   and 2, then `draw_particles`. */
void ship_sequence_ship_draw(s32 moby) {
    emit_thruster_flame(moby, 1, 1);
    emit_thruster_flame(moby, 2, 1);
    draw_particles();
}
/* localdecomp:end func_L01_004AD7A8 */

LINKER_REMNANT("asm/levels", func_L01_004AD7F0);

/* localdecomp:start func_L01_004AD808 */
#include "vu0.h"


extern vu0_q ship_exhaust_offsets[];
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns six particles at fixed points of the object, with small random velocities around
   vertical speed `z_speed`; probably the engine exhaust. */
void ship_exhaust_spawn(void *object, f32 z_speed) {
    struct Moby *moby = object;
    vu0_v4 velocity;
    vu0_v4 velocity_b;
    vu0_v4 position;
    vu0_v4 *velocity_ptr = &velocity;
    vu0_q *offset;
    s32 i;

    for (i = 0; i < 6; i++) {
        velocity.x = rand_range(-0.020000001f, 0.020000001f);
        velocity.y = rand_range(-0.020000001f, 0.020000001f);
        velocity.z = z_speed + rand_range(-0.0050000004f, 0.0050000004f);
        velocity.w = 0.4f;
        velocity_b = velocity;
        velocity_b.w = 0.6f;
        offset = &ship_exhaust_offsets[i];
        *(vu0_q *)&position = *offset;
        vec_rotate_by_matrix(&position, &position, moby->matrix);
        vec_add_ab(&position, &position, &moby->position);
        particle_spawn_three_phase(&position, velocity_ptr, &velocity_b, 0x30F0F0F0, 0x14F0F0F0, 3, 3, rand_below(3) + 3, 0x17);
    }
}
/* localdecomp:end func_L01_004AD808 */

/* localdecomp:start func_L01_004AD9A0 */
#include "vu0.h"

typedef struct {
    PlaybackMoby *object;
    u8 pad04[4];
    PlaybackMoby *extra;
    u8 pad0C[4];
    PlaybackMoby *body_moby;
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
extern CutscenePlayback playing_scene;
extern struct ShipSequenceSkipFrames ship_sequence_skip_frames[][4];
extern s32 display_is_50hz[];
extern f32 screen_fade_level;
extern f32 D_L01_001DF958;
extern struct Pad *hero_pad;
extern StreamState sound_stream_state;
extern s32 level_current;
extern s32 D_00142C54[];
extern s32 D_00142C08[];
extern s32 popup_seen_bits[];
extern u8 story_flags[];
extern s32 ship_sequence_level19_end_frame, ship_sequence_level19_popup_queued, ship_sequence_level5_end_frame, ship_sequence_level5_popup_queued, ship_sequence_level1_end_frame;
extern s32 D_L01_001DFB54;
extern s32 level_exit_requested;
extern s16 D_L01_001D6706;
extern struct FogFlashViewSettings fog_flash_view_settings;
extern PlaybackCamera game_camera;
extern PlaybackMoby *ship_part_mobys_l01[];
extern PlaybackMoby *D_L01_001E0E68;
extern u8 popup_queue[];
extern u8 *level_cuboids_l01;
extern struct MapPathTable *map_path_table[];
extern u8 D_L01_001FDBDA[];
extern struct Hero hero;
extern u8 camera_setting[];
extern f32 ship_sequence_hero_offset[2] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9A50, 8");
extern f32 ship_sequence_companion_offset[2] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9A60, 8");
extern u8 hero_pose_buffer[];

extern void front_reset_frame_draw_counts();
extern void moby_update_all(void);
extern void sound_emitters_update(void);
extern void hero_tick(void);
extern void particle_update_all(void);
extern void front_scene_load_set(s32);
extern void fade_to_black(s32);
extern void packet_buffers_set_size(void);
extern void view_projection_setup(void);
extern void moby_remove(void *);
extern void whip_rope_set_hidden(s32);
extern void popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern void objectives_refresh_all(void);
extern void scene_start_fade_begin(void);
extern void level_travel_start(s32);
extern s32 game_mode_push(s32, s32, s32, s32, s32);
extern void game_mode_pop(s32, s32);
extern void func_0012FF40(void *);
extern void func_00130088(void *, void *, f32);
extern void func_00130130(void *, void *, f32);
extern void func_0012FFE0(void *, void *, f32);
extern void matrix_multiply(void *, void *, void *);
extern void moby_anim_keys(void *);
extern void vec_scale(void *, void *, f32);
extern void copy_matrix_rows3(void *, void *);
extern void moby_update_bounds(void *);
extern void moby_ground_probe_thunk(void *);
extern void hero_moby_effects(void *);
extern void hero_model_setup(void *, s32);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass();
extern void ship_shadow_draw();
extern void ship_engine_glow_draw();
extern void draw_callback_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern f32 fast_cos(f32);
extern void front_sound_update(void);
extern void lights_update(void);
extern void gfx_compute_light_direction(void);
extern void level_frame_count_update(void);
extern void music_Pause(s32);
extern void disc_read_update(s32);
extern void stream_voice_request(s32, s32);
extern void sce_gs_sync_v(s32);
extern void stream_voice_play_preloaded(void);
extern PlaybackMoby *moby_spawn(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void matrix_from_angles(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void ship_exhaust_spawn(void *, f32);
extern void spline_sample(void *, s32, void *, void *, s32, f32);
extern void anim_frame_unpack(void *, s32, void *, s32);
extern void camera_manager_update(void);
extern void ship_sequence_ship_draw(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ShipExhaustSpawnCurve;


#define sequence (&D_0016C580)
#define scene (&D_L01_001E6D80)
#define REC(n) ((PlaybackCamRecord *)(D_L01_001E0100 + (n) * 128))

/* Per-frame update of the departure sequences. Modes 0 and 3 play a cutscene from keyframes
   (camera and actors, with skipping and fades); mode 1 flies the ship along its curve with the
   hero aboard, then loads the next level. Returns 0. */
s32 ship_sequence_update(void)
{
    f32 scratch[16] __attribute__((aligned(16)));

    sequence->frame++;
    switch (sequence->mode) {
    case 0:
    case 3:
        front_reset_frame_draw_counts();
        moby_update_all();
        sound_emitters_update();
        hero_tick();
        particle_update_all();
        scene->chunk_frame++;
        scene->frame++;
        {
            s32 skipIndex, advance, chunkLength;
            for (skipIndex = 0; ship_sequence_skip_frames[scene->slot][skipIndex].unk_00 >= 0; skipIndex++) {
                if (scene->frame == (ship_sequence_skip_frames[scene->slot][skipIndex].unk_00 * 5 + 2) / 6) {
                    advance = (ship_sequence_skip_frames[scene->slot][skipIndex].advance * 5 + 2) / 6;
                    chunkLength = display_is_50hz[0] ? 80 : 96;
                    scene->frame += advance;
                    scene->chunk_frame += advance;
                    if (scene->chunk_frame >= chunkLength) {
                        scene->chunk = scene->frame / chunkLength;
                        front_scene_load_set(scene->chunk);
                        scene->chunk_frame = scene->frame % chunkLength;
                    }
                    break;
                }
            }
        }
        screen_fade_level -= 0.125f;
        if (screen_fade_level < 0.0f) screen_fade_level = 0.0f;
        {
            s32 limit, skip;
            limit = display_is_50hz[0] ? 80 : 96;
            skip = sequence->skip;
            if ((hero_pad->pressed & 0x9FF) && scene->frame >= 11 && screen_fade_level == 0.0f
                && scene->frame < scene->length - 25) skip = 1;
            if (skip) {
                if ((u16)(sound_stream_state.channels[1].state - 6) >= 2) sound_stream_state.channels[1].state = 5;
                if ((u16)(sound_stream_state.channels[2].state - 6) >= 2) sound_stream_state.channels[2].state = 5;
                if (sequence->mode == 0) {
                    scene->frame = scene->length - 25;
                    scene->chunk = scene->frame / limit;
                    front_scene_load_set(scene->chunk);
                    scene->chunk_frame = scene->frame % limit;
                    if (sequence->skip) sequence->skip = 0;
                    else fade_to_black(4);
                    screen_fade_level = 1.0f;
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
                screen_fade_level = (scene->frame - j) * 0.2f;
                if (screen_fade_level > 1.0f) scene->frame = scene->length;
                if (screen_fade_level > 1.0f) screen_fade_level = 1.0f;
            }
        }
        {
            s32 endFrame, flagA, flagB, flagC;
            endFrame = scene->length;
            flagA = 0;
            if (level_current == 0x13 && sequence->mode == 0 && (D_00142C54[0] & 0x200000))
                if (!(D_00142C54[0] & 0x400000)) flagA = 1;
            flagB = 0;
            if (level_current == 5 && sequence->mode == 0 && (popup_seen_bits[0x88 / 4] & 0x800))
                if (!(popup_seen_bits[0x8C / 4] & 0x1000)) flagB = 1;
            flagC = 0;
            if (level_current == 1 && sequence->mode == 0 && (D_00142C08[0] & 0x400))
                flagC = level_current;
            if (flagA) endFrame = (ship_sequence_level19_end_frame * 5 + 2) / 6;
            else if (flagB) endFrame = (ship_sequence_level5_end_frame * 5 + 2) / 6;
            else if (flagC) endFrame = (ship_sequence_level1_end_frame * 5 + 2) / 6;
            if (scene->frame >= endFrame) {
                s32 i;
                if ((u16)(sound_stream_state.channels[1].state - 6) >= 2) sound_stream_state.channels[1].state = 5;
                if ((u16)(sound_stream_state.channels[2].state - 6) >= 2) sound_stream_state.channels[2].state = 5;
                packet_buffers_set_size();
                fog_flash_view_settings.unk_B0 = 0.62f;
                view_projection_setup();
                for (i = 0; i < scene->actor_count; i++) {
                    struct Moby *object = scene->actors[i];
                    if (object) {
                        object->pclass->seq_count--;
                        object->pclass->sequences[object->pclass->seq_count] = 0;
                        moby_remove(object);
                        scene->actors[i] = 0;
                    }
                    if (sequence->extra) moby_remove(sequence->extra);
                }
                sequence->object->flags &= 0xFFFE;
                {
                    s32 k;
                    for (k = 0; ship_part_mobys_l01[k]; k++)
                        if (ship_part_mobys_l01[k]->mobyState) ship_part_mobys_l01[k]->mobyState = 8;
                }
                whip_rope_set_hidden(0);
                if (flagA) {
                    popup_queue_push(popup_queue, 0xB6);
                    popup_queue_show_next(popup_queue);
                    ship_sequence_level19_popup_queued = 1;
                    fade_to_black(6);
                    story_flags[0x82] |= 1;
                    objectives_refresh_all();
                    scene_start_fade_begin();
                } else if (flagB) {
                    popup_queue_push(popup_queue, 0x8C);
                    popup_queue_show_next(popup_queue);
                    ship_sequence_level5_popup_queued = 1;
                    fade_to_black(6);
                    scene_start_fade_begin();
                } else if (flagC) {
                    level_travel_start(2);
                } else if (sequence->mode == 0) {
                    if (!game_mode_push(3, 1, 4, 0, 0)) {
                        fade_to_black(2);
                        D_L01_001DFB54 = 1;
                    }
                } else {
                    game_mode_pop(0, 0);
                }
            } else {
                struct ShipSequenceKey *key;
                u8 *rotation;
                s32 last, i;
                {
                    s32 chunkLength = display_is_50hz[0] ? 80 : 96;
                    if (scene->chunk_frame >= chunkLength) {
                        scene->chunk++;
                        front_scene_load_set(scene->chunk);
                    }
                }
                key = scene->camera_keys + scene->chunk_frame * 32;
                last = *(u8 *)&key->unk_00.w;
                rotation = &key->rotation_x;
                fog_flash_view_settings.unk_B0 = ((vu0_v4 *) rotation)->w;
                view_projection_setup();
                *(vu0_q *)&game_camera.position = *(vu0_q *)&key->unk_00;
                vec_rotate_by_matrix(&game_camera.position, &game_camera.position, sequence->matrix);
                vec_add_ba(&game_camera.position, &game_camera.position, &sequence->matrix[3]);
                func_0012FF40(scratch);
                func_00130088(scratch, scratch, key->rotation_x);
                func_00130130(scratch, scratch, ((vu0_v4 *) rotation)->y);
                func_0012FFE0(scratch, scratch, ((vu0_v4 *) rotation)->z);
                game_camera.forward[0] = -scratch[8]; game_camera.right[0] = -scratch[0]; game_camera.up[0] = scratch[4];
                game_camera.forward[1] = -scratch[9]; game_camera.right[1] = -scratch[1]; game_camera.up[1] = scratch[5];
                game_camera.forward[2] = -scratch[10]; game_camera.right[2] = -scratch[2]; game_camera.up[2] = scratch[6];
                matrix_multiply(game_camera.forward, sequence->matrix, game_camera.forward);
                for (i = 0; i < scene->actor_count; i++) {
                    struct Moby *object = scene->actors[i];
                    u8 *keys;
                    s32 half = scene->chunk_frame >> 1;
                    object->prev_key = half;
                    object->cur_key = half + 1;
                    moby_anim_keys(object);
                    object->anim_time = (f32)(scene->chunk_frame & 1) * 0.5f;
                    if (last && (scene->chunk_frame & 1)) object->anim_time = 1.0f;
                    keys = object->pvar;
                    vec_scale(scratch, keys + object->prev_key * 16, 1.0f - object->anim_time);
                    vec_scale(scratch + 4, keys + object->cur_key * 16, object->anim_time);
                    vec_add_ba(&object->position, scratch, scratch + 4);
                    vec_rotate_by_matrix(&object->position, &object->position, sequence->matrix);
                    vec_add_ab(&object->position, &object->position, &sequence->matrix[3]);
                    copy_matrix_rows3(&object->matrix[0].x, sequence->matrix);
                    object->bounds_seq = 255;
                    object->mode_flags |= 0x100;
                    moby_update_bounds(object);
                    if (object->oclass == 0) {
                        object->shadow_range = 0;
                        if (sequence->mode == 0) {
                            if (scene->frame < 0x49) object->shadow_range = 24;
                        } else {
                            if (scene->frame >= 0x95) object->shadow_range = 24;
                        }
                    }
                    if (object->shadow_range) moby_ground_probe_thunk(object);
                    if (object->oclass == 0x259) hero_moby_effects(object);
                    if (object->oclass == 0) hero_model_setup(object, 0);
                    if (object->oclass == 0xD54) {
                        struct Moby *cast_moby;
                        s32 cast;
                        object->metal_dist = 8;
                        update_ship_moby(object, 0);
                        if (!D_L01_001E0E68 || D_L01_001E0E68->classId == 0xD54)
                            draw_callback_add(draw_ship_glass, object);
                        draw_callback2_add(ship_shadow_draw, object);
                        cast_moby = 0;
                        for (cast = 0; ship_part_mobys_l01[cast]; cast++) {
                            if (ship_part_mobys_l01[cast]->classId == D_L01_001D6706) {
                                cast_moby = ship_part_mobys_l01[cast];
                                break;
                            }
                        }
                        if (cast_moby) {
                            if (sequence->mode == 0) {
                                if (scene->frame < 0x165) {
                                    s32 color = (s32)((scene->frame - 237.0f) * 1.8000001f);
                                    if (color > 255) color = 255;
                                    if (color < 0) color = 0;
                                    cast_moby->glow_color = color | (color << 8) | (color << 16);
                                    if (scene->frame >= 0x120) {
                                        object->class_byte = (s32)((scene->frame - 287.0f) * 1.44f);
                                        object->uid = 0;
                                        draw_callback2_add(ship_engine_glow_draw, object);
                                    }
                                    if (scene->frame >= 0x144) {
                                        D_L01_001DF958 += 0.0324f;
                                        if (D_L01_001DF958 > 1.0f) D_L01_001DF958 = 1.0f;
                                    }
                                } else {
                                    *(u32 *)&cast_moby->glow_color = 0xA0A0A0;
                                    D_L01_001DF958 -= 0.0324f;
                                    if (D_L01_001DF958 < 0.0f) D_L01_001DF958 = 0.0f;
                                }
                            } else {
                                if (scene->frame < 0x6C) {
                                    s32 color = ((0x6C - scene->frame) * 255) / 0x6C;
                                    cast_moby->glow_color = color | (color << 8) | (color << 16);
                                    if (scene->frame < 0x3A) object->class_byte = ((0x3A - scene->frame) * 100) / 0x3A;
                                    object->uid = 0;
                                    draw_callback2_add(ship_engine_glow_draw, object);
                                } else {
                                    s32 color = (s32)(fast_cos((f32)((scene->frame & 63) - 32) * 0.09817477f) * 80.0f) + 120;
                                    cast_moby->glow_color = color | (color << 8) | (color << 16);
                                }
                            }
                        }
                    }
                }
                front_sound_update();
                lights_update();
                gfx_compute_light_direction();
                level_frame_count_update();
            }
        }
        break;
    case 1:
        { struct Hero *h = &hero; h->look_cam_mode = 0; }
        front_reset_frame_draw_counts();
        moby_update_all();
        sound_emitters_update();
        hero_tick();
        particle_update_all();
        if (sequence->frame == 0) {
            music_Pause(0);
            disc_read_update(0);
            stream_voice_request(0x138E, 0);
            while (sound_stream_state.channels[1].state != 0 || sound_stream_state.channels[2].state != 3 || sound_stream_state.channels[2].track >= 7000) {
                front_sound_update();
                sce_gs_sync_v(0);
            }
            stream_voice_play_preloaded();
            sequence->object->opacity = 255;
            sequence->object->updateState = 0;
            if (sequence->curveIndex >= 0) {
                struct Hero *global;
                sequence->body_moby = moby_spawn(0, 0x80);
                global = &hero;
                sequence->body_moby->drawDistance = 0x1FF;
                sequence->body_moby->opacity = 255;
                sequence->body_moby->updateState = 0;
                sequence->body_moby->flags |= 6;
                sequence->body_moby->colorData = global->body_moby->light;
                if (D_L01_001FDBDA[0] != 255 && global->pack_moves_locked == 0) {
                    sequence->companion = moby_spawn(10, 0x80);
                    sequence->companion->drawDistance = 0x1FF;
                    sequence->companion->opacity = 255;
                    sequence->companion->updateState = 0;
                    sequence->companion->flags |= 6;
                    sequence->companion->colorData = global->body_moby->light;
                } else sequence->companion = 0;
            }
            camera_scripted_set(0, &game_camera.position, &game_camera.rotation, 4, 0, 0);
            sequence->cameraBlend = 0;
            sequence->cameraVelocity = 0;
            if (sequence->curveIndex >= 0) {
                u8 *curve;
                f32 maximum, angle, factor;
                curve = (u8 *)map_path_table[sequence->curveIndex];
                maximum = sequence->cameraBlend;
                {
                    s32 pathIndex;
                    for (pathIndex = 1; pathIndex < ((ShipPath *)curve)->count - 1; pathIndex++) {
                        u8 *point = curve + pathIndex * 16;
                        {
                            u8 *previous = curve + (pathIndex - 1) * 16;
                            angle = fast_atan2(((ShipPath *)point)->points[0].x - ((ShipPath *)previous)->points[0].x, ((ShipPath *)point)->points[0].y - ((ShipPath *)previous)->points[0].y);
                        }
                        {
                            u8 *next = curve + (pathIndex + 1) * 16;
                            factor = fast_atan2(((ShipPath *)next)->points[0].x - ((ShipPath *)point)->points[0].x, ((ShipPath *)next)->points[0].y - ((ShipPath *)point)->points[0].y);
                        }
                        ((ShipPath *)point)->points[0].w = angle_sub(angle, factor);
                        if (maximum < fabs_asm(((ShipPath *)point)->points[0].w)) maximum = fabs_asm(((ShipPath *)point)->points[0].w);
                    }
                }
                ((ShipPath *)curve)->points[0].w = ((ShipPath *)curve)->points[1].w;
                {
                    u8 *last = curve + (((ShipPath *)curve)->count - 1) * 16;
                    u8 *previous = curve + (((ShipPath *)curve)->count - 2) * 16;
                    angle = fast_atan2(((ShipPath *)last)->points[0].x - ((ShipPath *)previous)->points[0].x, ((ShipPath *)last)->points[0].y - ((ShipPath *)previous)->points[0].y);
                }
                {
                    u8 *last = curve + (((ShipPath *)curve)->count - 1) * 16;
                    factor = fast_atan2(((ShipPath *)curve)->points[0].x - ((ShipPath *)last)->points[0].x, ((ShipPath *)curve)->points[0].y - ((ShipPath *)last)->points[0].y);
                }
                angle = angle_sub(factor, angle);
                factor = 0.2268928f / maximum;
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
                sequence->length = vec_distance(curve + 0x10, curve + 0x20);
                sequence->progress = 0;
                sequence->speed = 0;
                *(vu0_q *)&sequence->startPosition = *(vu0_q *)&sequence->object->position;
                *(vu0_q *)&sequence->endPosition = ((ShipExhaustSpawnCurve *)curve)->unk_10;
                *(vu0_q *)&sequence->startRotation = *(vu0_q *)&sequence->object->rotation;
                sequence->endRotation.x = ((ShipPath *)curve)->points[0].w;
                angle = vec_distance_xy(curve + 0x20, curve + 0x10);
                sequence->endRotation.y = fast_atan2(angle, ((ShipPath *)curve)->points[0].z - ((ShipPath *)curve)->points[1].z);
                sequence->endRotation.z = fast_atan2(((ShipPath *)curve)->points[1].x - ((ShipPath *)curve)->points[0].x, ((ShipPath *)curve)->points[1].y - ((ShipPath *)curve)->points[0].y);
            }
        }
        if (sequence->cameraStart >= 0 && sequence->cameraEnd >= 0) {
            f32 angle;
            approach_eased(&sequence->cameraBlend, 1.0f, 0.00026640002f, 0.00026640002f, 0.010000001f, &sequence->cameraVelocity);
            vec3_lerp(scratch, level_cuboids_l01 + sequence->cameraStart * 128 + 0x30, level_cuboids_l01 + sequence->cameraEnd * 128 + 0x30, sequence->cameraBlend);
            angle = angle_sub(REC(sequence->cameraEnd)->angles[0], REC(sequence->cameraStart)->angles[0]);
            scratch[4] = angle * sequence->cameraBlend;
            scratch[4] = angle_add(REC(sequence->cameraStart)->angles[0], scratch[4]);
            angle = angle_sub(REC(sequence->cameraEnd)->angles[1], REC(sequence->cameraStart)->angles[1]);
            scratch[5] = angle * sequence->cameraBlend;
            scratch[5] = angle_add(REC(sequence->cameraStart)->angles[1], scratch[5]);
            angle = angle_sub(REC(sequence->cameraEnd)->angles[2], REC(sequence->cameraStart)->angles[2]);
            scratch[6] = angle * sequence->cameraBlend;
            scratch[6] = angle_add(REC(sequence->cameraStart)->angles[2], scratch[6]);
            camera_scripted_set_position(0, scratch);
            camera_scripted_set_angles(0, scratch + 4);
        }
        if (sequence->curveIndex >= 0) {
            struct ShipSequenceClassData *classData;
            PlaybackBones *bones;
            s32 *table;
            if (sequence->frame < 100) {
                f32 blend;
                blend = (1.0f - fast_cos(sequence->frame * 0.041887902f)) * 0.5f;
                if (sequence->frame >= 75) blend = 1.0f;
                vec3_lerp(&sequence->object->position, &sequence->startPosition, &sequence->endPosition, blend);
                sequence->object->rotation.x = sequence->endRotation.x * blend;
                sequence->object->rotation.y = angle_add(sequence->startRotation.y, angle_sub(sequence->endRotation.y, sequence->startRotation.y) * blend);
                sequence->object->rotation.z = angle_add(sequence->startRotation.z, angle_sub(sequence->endRotation.z, sequence->startRotation.z) * blend);
                matrix_from_angles(scratch, &sequence->object->rotation);
                copy_matrix_rows3(sequence->object->matrix, scratch);
                refresh_moby_spatial_bounds_from_basis(sequence->object);
                if (screen_fade_level > 0.0f) {
                    screen_fade_level -= 0.125f;
                    if (screen_fade_level < 0.0f) screen_fade_level = 0.0f;
                }
                sequence->object->effectOpacity = (u16)sequence->frame >> 2;
                if (blend < 1.0f) ship_exhaust_spawn(sequence->object, -0.075f);
            } else {
                struct MapPathTable *curve;
                f32 step;
                curve = map_path_table[sequence->curveIndex];
                sequence->speed += 0.8f;
                if (sequence->speed > 100.0f) sequence->speed = 100.0f;
                if ((hero_pad->pressed & 0x50) && screen_fade_level < 0.1f) screen_fade_level = 0.1f;
                step = sequence->speed * 0.020000001f / sequence->length;
                if ((f32)curve->count - step * 12.0f < sequence->progress && screen_fade_level < 0.1f) screen_fade_level = 0.1f;
                if (screen_fade_level > 0.0f) {
                    screen_fade_level += 0.1f;
                    if (screen_fade_level > 1.0f) screen_fade_level = 1.0f;
                }
                if (sequence->object->effectOpacity < 200) sequence->object->effectOpacity += 6;
                sequence->progress += step;
                if (sequence->progress > (f32)(curve->count - 1) || screen_fade_level >= 1.0f) {
                    { struct Hero *h = &hero; h->look_cam_mode = camera_setting[0]; }
                    fade_to_black(2);
                    level_exit_requested = 1;
                } else {
                    spline_sample(curve, 1, &sequence->object->position, &sequence->object->rotation, 0, sequence->progress);
                    sequence->object->rotation.x = sequence->object->rotation.w;
                    matrix_from_angles(scratch, &sequence->object->rotation);
                    copy_matrix_rows3(sequence->object->matrix, scratch);
                    refresh_moby_spatial_bounds_from_basis(sequence->object);
                }
            }
            *(vu0_q *)&sequence->body_moby->rotation = *(vu0_q *)&sequence->object->rotation;
            vec_rotate_by_matrix(&sequence->body_moby->position, ship_sequence_hero_offset, sequence->object->matrix);
            vec_add_ab(&sequence->body_moby->position, &sequence->body_moby->position, &sequence->object->position);
            moby_update_bounds(sequence->body_moby);
            classData = (struct ShipSequenceClassData *)sequence->body_moby->classData;
            bones = classData->bones;
            table = &bones->unk_1C[bones->unk_10];
            anim_frame_unpack(table + bones->unk_13, bones->unk_1C[0], hero_pose_buffer, classData->unk_08);
            sequence->body_moby->joints = hero_pose_buffer;
            sequence->body_moby->previousJoints = hero_pose_buffer;
            if (sequence->companion) {
                *(vu0_q *)&sequence->companion->rotation = *(vu0_q *)&sequence->object->rotation;
                vec_rotate_by_matrix(&sequence->companion->position, ship_sequence_companion_offset, sequence->object->matrix);
                vec_add_ab(&sequence->companion->position, &sequence->companion->position, &sequence->object->position);
                moby_update_bounds(sequence->companion);
            }
        } else {
            screen_fade_level = 1.0f;
            { struct Hero *h = &hero; h->look_cam_mode = camera_setting[0]; }
            level_exit_requested = 1;
        }
        update_ship_moby(sequence->object, 0);
        draw_callback_add(ship_sequence_ship_draw, sequence->object);
        camera_manager_update();
        front_sound_update();
        lights_update();
        gfx_compute_light_direction();
        level_frame_count_update();
        break;
    }
    return 0;
}
#undef sequence
#undef scene
#undef REC
/* localdecomp:end func_L01_004AD9A0 */

/* localdecomp:start func_L01_004AF178 */
extern s16 ship_sequence_mode[];
extern s32 draw_layer_mask;
extern void draw_frame_layers_7f_cleared(void);
extern void draw_frame(s32);

/* Draws the current departure sequence: modes 0 and 3 call `draw_frame_layers_7f_cleared`; mode 1 sets
   `draw_layer_mask` to 127 and calls `draw_frame`. */
void ship_sequence_draw(void) {
    switch (ship_sequence_mode[0]) {
    case 0:
    case 3:
        draw_frame_layers_7f_cleared();
        break;
    case 1:
        draw_layer_mask = 127;
        draw_frame(0);
        break;
    }
}
/* localdecomp:end func_L01_004AF178 */

LINKER_REMNANT("asm/levels", func_L01_004AF1E0);

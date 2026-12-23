#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/vehicles/ship_exhaust_spawn.h"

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

typedef int u128_004AD808 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004AD808;
typedef struct { u8 pad0[0x10]; V_004AD808 pos; } ShipExhaustMoby;

extern u128_004AD808 ship_exhaust_offsets[];
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns six particles at fixed points of the object, with small random velocities around
   vertical speed `z_speed`; probably the engine exhaust. */
void ship_exhaust_spawn(void *object, f32 z_speed) {
    ShipExhaustMoby *moby = object;
    V_004AD808 velocity;
    V_004AD808 velocity_b;
    V_004AD808 position;
    V_004AD808 *velocity_ptr = &velocity;
    u128_004AD808 *offset;
    s32 i;

    for (i = 0; i < 6; i++) {
        velocity.x = rand_range(-0.020000001f, 0.020000001f);
        velocity.y = rand_range(-0.020000001f, 0.020000001f);
        velocity.z = z_speed + rand_range(-0.0050000004f, 0.0050000004f);
        velocity.w = 0.4f;
        *(u128_004AD808 *)&velocity_b = *(u128_004AD808 *)&velocity;
        velocity_b.w = 0.6f;
        offset = &ship_exhaust_offsets[i];
        *(u128_004AD808 *)&position = *offset;
        vec_rotate_by_matrix(&position, &position, (u8 *)moby + 0xC0);
        vec_add_ab(&position, &position, &moby->pos);
        particle_spawn_three_phase(&position, velocity_ptr, &velocity_b, 0x30F0F0F0, 0x14F0F0F0, 3, 3, rand_below(3) + 3, 0x17);
    }
}
/* localdecomp:end func_L01_004AD808 */

/* localdecomp:start func_L01_004AD9A0 */
#include "vu0.h"

typedef struct {
    u8 pad00[0xC];
    u8 count;
    u8 pad0D[0x3B];
    s32 slots[1];
} PlaybackClass;
typedef struct {
    u8 pad00[0x10];
    vu0_v4 position;
    u8 status;
    u8 pad21[3];
    PlaybackClass *classData;
    u8 pad28[0xA];
    s16 drawDistance;
    u16 flags;
    u8 pad36[2];
    unsigned long colorData;
    u8 frame, nextFrame;
    u8 pad42[2];
    f32 animTime;
    u8 pad48[0x10];
    u8 *joints, *previousJoints;
    u8 pad60, animId, opacity, mobyState;
    u8 pad64[4];
    u8 *keys;
    u8 pad6C[3];
    u8 shadowRange;
    u8 pad70[8];
    u32 color;
    u8 pad7C[0x19];
    u8 effectOpacity;
    u8 pad96[2];
    s32 updateState;
    u8 pad9C[0xE];
    s16 classId;
    u8 padAC[6];
    s16 partFlags;
    u8 padB4[8];
    u8 effectScale;
    u8 padBD[3];
    f32 matrix[12];
    vu0_v4 rotation;
} PlaybackMoby;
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
typedef struct {
    u8 pad00[0x30];
    s32 selected, frame, streamFrame, chunk;
    s16 endFrame, unused42, objectCount;
    u8 pad46[0x1E];
    u8 *keys;
    u8 pad68[0x138];
    PlaybackMoby *objects[1];
} PlaybackScene;
typedef struct { s32 at, advance; } PlaybackSkip;
typedef struct { u8 pad[0x1A4]; u32 pressed; } PlaybackPad;
typedef struct { u8 pad[0x76]; s16 mode0; u8 pad78[0x20]; s16 position; u8 pad9A[4]; s16 mode1; } PlaybackStream;
typedef struct { u8 pad[0xB0]; f32 fieldOfView; } PlaybackScreen;
typedef struct {
    u8 pad00[0x140];
    vu0_v4 position, rotation;
    f32 forward[4], right[4], up[4];
} PlaybackCamera;
typedef struct { f32 x, y, z, rot; } PlaybackPoint;
typedef struct { s32 count; u8 pad04[0xC]; PlaybackPoint points[1]; } PlaybackCurve;
typedef struct { u8 pad00[0x10]; u8 n10; u8 pad11[2]; u8 n13; u8 pad14[8]; s32 a1C[1]; } PlaybackBones;
typedef struct { u8 pad[0x70]; f32 angles[4]; } PlaybackCamRecord;

extern PlaybackState D_0016C580;
extern PlaybackScene playing_scene;
extern PlaybackSkip ship_sequence_skip_frames[][4];
extern s32 display_is_50hz[];
extern f32 screen_fade_level;
extern f32 D_L01_001DF958;
extern PlaybackPad *hero_pad;
extern PlaybackStream sound_stream_state;
extern s32 level_current;
extern s32 D_00142C54[];
extern s32 D_00142C08[];
extern s32 popup_seen_bits[];
extern u8 story_flags[];
extern s32 ship_sequence_level19_end_frame, ship_sequence_level19_popup_queued, ship_sequence_level5_end_frame, ship_sequence_level5_popup_queued, ship_sequence_level1_end_frame;
extern s32 D_L01_001DFB54;
extern s32 level_exit_requested;
extern s16 D_L01_001D6706;
extern PlaybackScreen fog_flash_view_settings;
extern PlaybackCamera game_camera;
extern PlaybackMoby *ship_part_mobys_l01[];
extern PlaybackMoby *D_L01_001E0E68;
extern u8 popup_queue[];
extern u8 *level_cuboids_l01;
extern PlaybackCurve *map_path_table[];
extern u8 D_L01_001FDBDA[];
extern u8 hero[];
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
extern void vec_rotate_by_matrix(void *, void *, void *);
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
extern void func_L01_0043AB98(void);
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

#define state (&D_0016C580)
#define W(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))
#define scene (&D_L01_001E6D80)
#define REC(n) ((PlaybackCamRecord *)(D_L01_001E0100 + (n) * 128))

/* Per-frame update of the departure sequences. Modes 0 and 3 play a cutscene from keyframes
   (camera and actors, with skipping and fades); mode 1 flies the ship along its curve with the
   hero aboard, then loads the next level. Returns 0. */
s32 ship_sequence_update(void)
{
    f32 scratch[16] __attribute__((aligned(16)));

    state->frame++;
    switch (state->mode) {
    case 0:
    case 3:
        front_reset_frame_draw_counts();
        moby_update_all();
        sound_emitters_update();
        hero_tick();
        particle_update_all();
        scene->streamFrame++;
        scene->frame++;
        {
            s32 skipIndex, advance, chunkLength;
            for (skipIndex = 0; ship_sequence_skip_frames[scene->selected][skipIndex].at >= 0; skipIndex++) {
                if (scene->frame == (ship_sequence_skip_frames[scene->selected][skipIndex].at * 5 + 2) / 6) {
                    advance = (ship_sequence_skip_frames[scene->selected][skipIndex].advance * 5 + 2) / 6;
                    chunkLength = display_is_50hz[0] ? 80 : 96;
                    scene->frame += advance;
                    scene->streamFrame += advance;
                    if (scene->streamFrame >= chunkLength) {
                        scene->chunk = scene->frame / chunkLength;
                        front_scene_load_set(scene->chunk);
                        scene->streamFrame = scene->frame % chunkLength;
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
            skip = state->skip;
            if ((hero_pad->pressed & 0x9FF) && scene->frame >= 11 && screen_fade_level == 0.0f
                && scene->frame < scene->endFrame - 25) skip = 1;
            if (skip) {
                if ((u16)((u16)sound_stream_state.mode0 - 6) >= 2) sound_stream_state.mode0 = 5;
                if ((u16)((u16)sound_stream_state.mode1 - 6) >= 2) sound_stream_state.mode1 = 5;
                if (state->mode == 0) {
                    scene->frame = scene->endFrame - 25;
                    scene->chunk = scene->frame / limit;
                    front_scene_load_set(scene->chunk);
                    scene->streamFrame = scene->frame % limit;
                    if (state->skip) state->skip = 0;
                    else fade_to_black(4);
                    screen_fade_level = 1.0f;
                } else {
                    if (state->skip) state->skip = 0;
                    if (scene->frame < 5) state->fadeStart = -5;
                    else state->fadeStart = scene->frame - 1;
                }
            }
        }
        if (state->mode == 3) {
            s32 j;
            j = state->fadeStart;
            if (j == 0) j = scene->endFrame - 6;
            if (scene->frame >= j) {
                screen_fade_level = (scene->frame - j) * 0.2f;
                if (screen_fade_level > 1.0f) scene->frame = scene->endFrame;
                if (screen_fade_level > 1.0f) screen_fade_level = 1.0f;
            }
        }
        {
            s32 endFrame, flagA, flagB, flagC;
            endFrame = scene->endFrame;
            flagA = 0;
            if (level_current == 0x13 && state->mode == 0 && (D_00142C54[0] & 0x200000))
                if (!(D_00142C54[0] & 0x400000)) flagA = 1;
            flagB = 0;
            if (level_current == 5 && state->mode == 0 && (popup_seen_bits[0x88 / 4] & 0x800))
                if (!(popup_seen_bits[0x8C / 4] & 0x1000)) flagB = 1;
            flagC = 0;
            if (level_current == 1 && state->mode == 0 && (D_00142C08[0] & 0x400))
                flagC = level_current;
            if (flagA) endFrame = (ship_sequence_level19_end_frame * 5 + 2) / 6;
            else if (flagB) endFrame = (ship_sequence_level5_end_frame * 5 + 2) / 6;
            else if (flagC) endFrame = (ship_sequence_level1_end_frame * 5 + 2) / 6;
            if (scene->frame >= endFrame) {
                s32 i;
                if ((u16)((u16)sound_stream_state.mode0 - 6) >= 2) sound_stream_state.mode0 = 5;
                if ((u16)((u16)sound_stream_state.mode1 - 6) >= 2) sound_stream_state.mode1 = 5;
                packet_buffers_set_size();
                fog_flash_view_settings.fieldOfView = 0.62f;
                view_projection_setup();
                for (i = 0; i < scene->objectCount; i++) {
                    PlaybackMoby *object = scene->objects[i];
                    if (object) {
                        object->classData->count--;
                        object->classData->slots[object->classData->count] = 0;
                        moby_remove(object);
                        scene->objects[i] = 0;
                    }
                    if (state->extra) moby_remove(state->extra);
                }
                state->object->flags &= 0xFFFE;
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
                } else if (state->mode == 0) {
                    if (!game_mode_push(3, 1, 4, 0, 0)) {
                        fade_to_black(2);
                        D_L01_001DFB54 = 1;
                    }
                } else {
                    game_mode_pop(0, 0);
                }
            } else {
                u8 *key, *rotation;
                s32 last, i;
                {
                    s32 chunkLength = display_is_50hz[0] ? 80 : 96;
                    if (scene->streamFrame >= chunkLength) {
                        scene->chunk++;
                        front_scene_load_set(scene->chunk);
                    }
                }
                key = scene->keys + scene->streamFrame * 32;
                last = key[0xC];
                rotation = key + 0x10;
                fog_flash_view_settings.fieldOfView = ((f32 *)rotation)[3];
                view_projection_setup();
                *(vu0_q *)&game_camera.position = *(vu0_q *)key;
                vec_rotate_by_matrix(&game_camera.position, &game_camera.position, state->matrix);
                vec_add_ba(&game_camera.position, &game_camera.position, &state->matrix[3]);
                func_0012FF40(scratch);
                func_00130088(scratch, scratch, *(f32 *)(key + 0x10));
                func_00130130(scratch, scratch, ((f32 *)rotation)[1]);
                func_0012FFE0(scratch, scratch, ((f32 *)rotation)[2]);
                game_camera.forward[0] = -scratch[8]; game_camera.right[0] = -scratch[0]; game_camera.up[0] = scratch[4];
                game_camera.forward[1] = -scratch[9]; game_camera.right[1] = -scratch[1]; game_camera.up[1] = scratch[5];
                game_camera.forward[2] = -scratch[10]; game_camera.right[2] = -scratch[2]; game_camera.up[2] = scratch[6];
                matrix_multiply(game_camera.forward, state->matrix, game_camera.forward);
                for (i = 0; i < scene->objectCount; i++) {
                    PlaybackMoby *object = scene->objects[i];
                    u8 *keys;
                    s32 half = scene->streamFrame >> 1;
                    object->frame = half;
                    object->nextFrame = half + 1;
                    moby_anim_keys(object);
                    object->animTime = (f32)(scene->streamFrame & 1) * 0.5f;
                    if (last && (scene->streamFrame & 1)) object->animTime = 1.0f;
                    keys = object->keys;
                    vec_scale(scratch, keys + object->frame * 16, 1.0f - object->animTime);
                    vec_scale(scratch + 4, keys + object->nextFrame * 16, object->animTime);
                    vec_add_ba(&object->position, scratch, scratch + 4);
                    vec_rotate_by_matrix(&object->position, &object->position, state->matrix);
                    vec_add_ab(&object->position, &object->position, &state->matrix[3]);
                    copy_matrix_rows3(object->matrix, state->matrix);
                    object->animId = 255;
                    object->flags |= 0x100;
                    moby_update_bounds(object);
                    if (object->classId == 0) {
                        object->shadowRange = 0;
                        if (state->mode == 0) {
                            if (scene->frame < 0x49) object->shadowRange = 24;
                        } else {
                            if (scene->frame >= 0x95) object->shadowRange = 24;
                        }
                    }
                    if (object->shadowRange) moby_ground_probe_thunk(object);
                    if (object->classId == 0x259) hero_moby_effects(object);
                    if (object->classId == 0) hero_model_setup(object, 0);
                    if (object->classId == 0xD54) {
                        PlaybackMoby *cast_moby;
                        s32 cast;
                        object->mobyState = 8;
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
                            if (state->mode == 0) {
                                if (scene->frame < 0x165) {
                                    s32 color = (s32)((scene->frame - 237.0f) * 1.8000001f);
                                    if (color > 255) color = 255;
                                    if (color < 0) color = 0;
                                    cast_moby->color = color | (color << 8) | (color << 16);
                                    if (scene->frame >= 0x120) {
                                        object->effectScale = (s32)((scene->frame - 287.0f) * 1.44f);
                                        object->partFlags = 0;
                                        draw_callback2_add(ship_engine_glow_draw, object);
                                    }
                                    if (scene->frame >= 0x144) {
                                        D_L01_001DF958 += 0.0324f;
                                        if (D_L01_001DF958 > 1.0f) D_L01_001DF958 = 1.0f;
                                    }
                                } else {
                                    *(u32 *)((u8 *)cast_moby + 0x78) = 0xA0A0A0;
                                    D_L01_001DF958 -= 0.0324f;
                                    if (D_L01_001DF958 < 0.0f) D_L01_001DF958 = 0.0f;
                                }
                            } else {
                                if (scene->frame < 0x6C) {
                                    s32 color = ((0x6C - scene->frame) * 255) / 0x6C;
                                    cast_moby->color = color | (color << 8) | (color << 16);
                                    if (scene->frame < 0x3A) object->effectScale = ((0x3A - scene->frame) * 100) / 0x3A;
                                    object->partFlags = 0;
                                    draw_callback2_add(ship_engine_glow_draw, object);
                                } else {
                                    s32 color = (s32)(fast_cos((f32)((scene->frame & 63) - 32) * 0.09817477f) * 80.0f) + 120;
                                    cast_moby->color = color | (color << 8) | (color << 16);
                                }
                            }
                        }
                    }
                }
                front_sound_update();
                lights_update();
                func_L01_0043AB98();
                level_frame_count_update();
            }
        }
        break;
    case 1:
        { u8 *h = hero; *(s32 *)(h + 0x16B0) = 0; }
        front_reset_frame_draw_counts();
        moby_update_all();
        sound_emitters_update();
        hero_tick();
        particle_update_all();
        if (state->frame == 0) {
            music_Pause(0);
            disc_read_update(0);
            stream_voice_request(0x138E, 0);
            while (sound_stream_state.mode0 != 0 || sound_stream_state.mode1 != 3 || sound_stream_state.position >= 7000) {
                front_sound_update();
                sce_gs_sync_v(0);
            }
            stream_voice_play_preloaded();
            state->object->opacity = 255;
            state->object->updateState = 0;
            if (state->curveIndex >= 0) {
                u8 *global;
                state->body_moby = moby_spawn(0, 0x80);
                global = hero;
                state->body_moby->drawDistance = 0x1FF;
                state->body_moby->opacity = 255;
                state->body_moby->updateState = 0;
                state->body_moby->flags |= 6;
                state->body_moby->colorData = *(unsigned long *)(*(u8 **)(global + 0x25C0) + 0x38);
                if (D_L01_001FDBDA[0] != 255 && *(s16 *)(global + 0x2884) == 0) {
                    state->companion = moby_spawn(10, 0x80);
                    state->companion->drawDistance = 0x1FF;
                    state->companion->opacity = 255;
                    state->companion->updateState = 0;
                    state->companion->flags |= 6;
                    state->companion->colorData = *(unsigned long *)(*(u8 **)(global + 0x25C0) + 0x38);
                } else state->companion = 0;
            }
            camera_scripted_set(0, &game_camera.position, &game_camera.rotation, 4, 0, 0);
            state->cameraBlend = 0;
            state->cameraVelocity = 0;
            if (state->curveIndex >= 0) {
                u8 *curve;
                f32 maximum, angle, factor;
                curve = (u8 *)map_path_table[state->curveIndex];
                maximum = state->cameraBlend;
                {
                    s32 pathIndex;
                    for (pathIndex = 1; pathIndex < W(curve, 0) - 1; pathIndex++) {
                        u8 *point = curve + pathIndex * 16;
                        {
                            u8 *previous = curve + (pathIndex - 1) * 16;
                            angle = fast_atan2(F(point, 0x10) - F(previous, 0x10), F(point, 0x14) - F(previous, 0x14));
                        }
                        {
                            u8 *next = curve + (pathIndex + 1) * 16;
                            factor = fast_atan2(F(next, 0x10) - F(point, 0x10), F(next, 0x14) - F(point, 0x14));
                        }
                        F(point, 0x1C) = angle_sub(angle, factor);
                        if (maximum < fabs_asm(F(point, 0x1C))) maximum = fabs_asm(F(point, 0x1C));
                    }
                }
                F(curve, 0x1C) = F(curve, 0x2C);
                {
                    u8 *last = curve + (W(curve, 0) - 1) * 16;
                    u8 *previous = curve + (W(curve, 0) - 2) * 16;
                    angle = fast_atan2(F(last, 0x10) - F(previous, 0x10), F(last, 0x14) - F(previous, 0x14));
                }
                {
                    u8 *last = curve + (W(curve, 0) - 1) * 16;
                    factor = fast_atan2(F(curve, 0x10) - F(last, 0x10), F(curve, 0x14) - F(last, 0x14));
                }
                angle = angle_sub(factor, angle);
                factor = 0.2268928f / maximum;
                {
                    u8 *last = curve + (W(curve, 0) - 1) * 16;
                    F(last, 0x1C) = angle;
                }
                {
                    s32 scaleIndex;
                    for (scaleIndex = 0; scaleIndex < W(curve, 0); scaleIndex++) F(curve + scaleIndex * 16, 0x1C) *= factor;
                }
                {
                    s32 rampIndex;
                    for (rampIndex = 0; rampIndex < 20; rampIndex++)
                        F(curve + rampIndex * 16, 0x1C) = F(curve + rampIndex * 16, 0x1C) * (rampIndex * 0.05f);
                }
                state->length = vec_distance(curve + 0x10, curve + 0x20);
                state->progress = 0;
                state->speed = 0;
                *(vu0_q *)&state->startPosition = *(vu0_q *)&state->object->position;
                *(vu0_q *)&state->endPosition = *(vu0_q *)(curve + 0x10);
                *(vu0_q *)&state->startRotation = *(vu0_q *)&state->object->rotation;
                state->endRotation.x = F(curve, 0x1C);
                angle = vec_distance_xy(curve + 0x20, curve + 0x10);
                state->endRotation.y = fast_atan2(angle, F(curve, 0x18) - F(curve, 0x28));
                state->endRotation.z = fast_atan2(F(curve, 0x20) - F(curve, 0x10), F(curve, 0x24) - F(curve, 0x14));
            }
        }
        if (state->cameraStart >= 0 && state->cameraEnd >= 0) {
            f32 angle;
            approach_eased(&state->cameraBlend, 1.0f, 0.00026640002f, 0.00026640002f, 0.010000001f, &state->cameraVelocity);
            vec3_lerp(scratch, level_cuboids_l01 + state->cameraStart * 128 + 0x30, level_cuboids_l01 + state->cameraEnd * 128 + 0x30, state->cameraBlend);
            angle = angle_sub(REC(state->cameraEnd)->angles[0], REC(state->cameraStart)->angles[0]);
            scratch[4] = angle * state->cameraBlend;
            scratch[4] = angle_add(REC(state->cameraStart)->angles[0], scratch[4]);
            angle = angle_sub(REC(state->cameraEnd)->angles[1], REC(state->cameraStart)->angles[1]);
            scratch[5] = angle * state->cameraBlend;
            scratch[5] = angle_add(REC(state->cameraStart)->angles[1], scratch[5]);
            angle = angle_sub(REC(state->cameraEnd)->angles[2], REC(state->cameraStart)->angles[2]);
            scratch[6] = angle * state->cameraBlend;
            scratch[6] = angle_add(REC(state->cameraStart)->angles[2], scratch[6]);
            camera_scripted_set_position(0, scratch);
            camera_scripted_set_angles(0, scratch + 4);
        }
        if (state->curveIndex >= 0) {
            u8 *classData;
            PlaybackBones *bones;
            s32 *table;
            if (state->frame < 100) {
                f32 blend;
                blend = (1.0f - fast_cos(state->frame * 0.041887902f)) * 0.5f;
                if (state->frame >= 75) blend = 1.0f;
                vec3_lerp(&state->object->position, &state->startPosition, &state->endPosition, blend);
                state->object->rotation.x = state->endRotation.x * blend;
                state->object->rotation.y = angle_add(state->startRotation.y, angle_sub(state->endRotation.y, state->startRotation.y) * blend);
                state->object->rotation.z = angle_add(state->startRotation.z, angle_sub(state->endRotation.z, state->startRotation.z) * blend);
                matrix_from_angles(scratch, &state->object->rotation);
                copy_matrix_rows3(state->object->matrix, scratch);
                refresh_moby_spatial_bounds_from_basis(state->object);
                if (screen_fade_level > 0.0f) {
                    screen_fade_level -= 0.125f;
                    if (screen_fade_level < 0.0f) screen_fade_level = 0.0f;
                }
                state->object->effectOpacity = (u16)state->frame >> 2;
                if (blend < 1.0f) ship_exhaust_spawn(state->object, -0.075f);
            } else {
                PlaybackCurve *curve;
                f32 step;
                curve = map_path_table[state->curveIndex];
                state->speed += 0.8f;
                if (state->speed > 100.0f) state->speed = 100.0f;
                if ((hero_pad->pressed & 0x50) && screen_fade_level < 0.1f) screen_fade_level = 0.1f;
                step = state->speed * 0.020000001f / state->length;
                if ((f32)curve->count - step * 12.0f < state->progress && screen_fade_level < 0.1f) screen_fade_level = 0.1f;
                if (screen_fade_level > 0.0f) {
                    screen_fade_level += 0.1f;
                    if (screen_fade_level > 1.0f) screen_fade_level = 1.0f;
                }
                if (state->object->effectOpacity < 200) state->object->effectOpacity += 6;
                state->progress += step;
                if (state->progress > (f32)(curve->count - 1) || screen_fade_level >= 1.0f) {
                    { u8 *h = hero; *(s32 *)(h + 0x16B0) = camera_setting[0]; }
                    fade_to_black(2);
                    level_exit_requested = 1;
                } else {
                    spline_sample(curve, 1, &state->object->position, &state->object->rotation, 0, state->progress);
                    state->object->rotation.x = state->object->rotation.w;
                    matrix_from_angles(scratch, &state->object->rotation);
                    copy_matrix_rows3(state->object->matrix, scratch);
                    refresh_moby_spatial_bounds_from_basis(state->object);
                }
            }
            *(vu0_q *)&state->body_moby->rotation = *(vu0_q *)&state->object->rotation;
            vec_rotate_by_matrix(&state->body_moby->position, ship_sequence_hero_offset, state->object->matrix);
            vec_add_ab(&state->body_moby->position, &state->body_moby->position, &state->object->position);
            moby_update_bounds(state->body_moby);
            classData = (u8 *)state->body_moby->classData;
            bones = *(PlaybackBones **)(classData + 0x48);
            table = &bones->a1C[bones->n10];
            anim_frame_unpack(table + bones->n13, bones->a1C[0], hero_pose_buffer, classData[8]);
            state->body_moby->joints = hero_pose_buffer;
            state->body_moby->previousJoints = hero_pose_buffer;
            if (state->companion) {
                *(vu0_q *)&state->companion->rotation = *(vu0_q *)&state->object->rotation;
                vec_rotate_by_matrix(&state->companion->position, ship_sequence_companion_offset, state->object->matrix);
                vec_add_ab(&state->companion->position, &state->companion->position, &state->object->position);
                moby_update_bounds(state->companion);
            }
        } else {
            screen_fade_level = 1.0f;
            { u8 *h = hero; *(s32 *)(h + 0x16B0) = camera_setting[0]; }
            level_exit_requested = 1;
        }
        update_ship_moby(state->object, 0);
        draw_callback_add(ship_sequence_ship_draw, state->object);
        camera_manager_update();
        front_sound_update();
        lights_update();
        func_L01_0043AB98();
        level_frame_count_update();
        break;
    }
    return 0;
}
#undef state
#undef scene
#undef REC
#undef W
#undef F
/* localdecomp:end func_L01_004AD9A0 */

/* localdecomp:start func_L01_004AF178 */
extern s16 ship_sequence_mode[];
extern s32 draw_layer_mask;
extern void func_L01_00403BB8(void);
extern void draw_frame(s32);

/* Draws the current departure sequence: modes 0 and 3 call func_L01_00403BB8; mode 1 sets
   `draw_layer_mask` to 127 and calls `draw_frame`. */
void ship_sequence_draw(void) {
    switch (ship_sequence_mode[0]) {
    case 0:
    case 3:
        func_L01_00403BB8();
        break;
    case 1:
        draw_layer_mask = 127;
        draw_frame(0);
        break;
    }
}
/* localdecomp:end func_L01_004AF178 */

LINKER_REMNANT("asm/levels", func_L01_004AF1E0);

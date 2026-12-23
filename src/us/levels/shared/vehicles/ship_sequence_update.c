#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004AD9A0 (src/levels/shared/L01_004AD7A8.c) */
#include "vu0.h"
extern void func_003888C8(void *, void *, void *);

/* localdecomp:start func_L01_004A9F80 */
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
extern PlaybackScene playing_scene_us;
extern PlaybackSkip ship_sequence_skip_frames_us[][4];
extern s32 display_is_50hz_us[];
extern f32 screen_fade_level_us;
extern f32 D_L01_001DF9D8;
extern PlaybackPad *hero_pad_us;
extern PlaybackStream sound_stream_state_us;
extern s32 level_current_us;
extern s32 D_00142C54[];
extern s32 D_00142C08[];
extern s32 popup_seen_bits_us[];
extern u8 story_flags_us[];
extern s32 ship_sequence_level19_end_frame_us, ship_sequence_level19_popup_queued_us, ship_sequence_level5_end_frame_us, ship_sequence_level5_popup_queued_us, ship_sequence_level1_end_frame_us;
extern s32 D_L01_001DFBD4;
extern s32 D_L01_001D6674_004A9F80;
extern s16 D_L01_001D6706_004A9F80;
extern PlaybackScreen fog_flash_view_settings_us;
extern PlaybackCamera game_camera_us;
extern PlaybackMoby *ship_part_mobys_l01_us[];
extern PlaybackMoby *D_L01_001E0EE8;
extern u8 popup_queue_us[];
extern u8 *level_cuboids_l01_us;
extern PlaybackCurve *map_path_table_veldin_us[];
extern u8 D_L01_001FDC5A[];
extern u8 hero_us[];
extern u8 camera_setting_us[];
extern f32 D_L01_001D9A80_004A9F80[2] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9A80_004A9F80, 8");
extern f32 ship_sequence_companion_offset_us[2] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9A90, 8");
extern u8 hero_pose_buffer_us[];

extern void func_003DFFD0();
extern void func_003C7AE8(void);
extern void sound_emitters_update(void);
extern void hero_tick_us(void);
extern void func_003C7DE0(void);
extern void func_003958A0(s32);
extern void func_00385B60(s32);
extern void func_003A3B00(void);
extern void func_003830E8(void);
extern void func_003BD360(void *);
extern void whip_rope_set_hidden(s32);
extern void func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern void func_00399F90(void);
extern void scene_start_fade_begin_us(void);
extern void level_travel_start(s32);
extern s32 func_0039BEC0(s32, s32, s32, s32, s32);
extern void func_0039BF98(s32, s32);
extern void func_003888C8(void *, void *, void *);
extern void func_0012FF40(void *);
extern void func_00130088(void *, void *, f32);
extern void func_00130130(void *, void *, f32);
extern void func_0012FFE0(void *, void *, f32);
extern void func_00388EB8(void *, void *, void *);
extern void func_003BD490(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388E58(void *, void *);
extern void func_003C26C8(void *);
extern void func_L01_00444318_004A9F80(void *);
extern void hero_moby_effects_us(void *);
extern void hero_model_setup(void *, s32);
extern void func_003A04A0(void *, s32);
extern void func_003A26D0();
extern void ship_shadow_draw();
extern void ship_engine_glow_draw();
extern void func_L01_004026A0_004A9F80(void *, void *);
extern void draw_callback2_add(void *, void *);
extern f32 func_00388960(f32);
extern void func_0039EE68(void);
extern void func_003CB5B0(void);
extern void func_L01_00437AB8(void);
extern void func_003E0068(void);
extern void music_Pause(s32);
extern void func_0039D6C8(s32);
extern void func_0039DAE0(s32, s32);
extern void sce_gs_sync_v(s32);
extern void func_0039C710(void);
extern PlaybackMoby *func_003BCFB0(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388800(void *, void *);
extern void func_003BEC60(void *, f32, f32, f32, f32, void *);
extern void func_003886C0(void *, void *, void *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void func_00388BF0(void *, void *);
extern void func_003C2868(void *);
extern void ship_exhaust_spawn(void *, f32);
extern void spline_sample(void *, s32, void *, void *, s32, f32);
extern void anim_frame_unpack(void *, s32, void *, s32);
extern void func_00380AB0(void);
extern void ship_sequence_ship_draw(s32);

#define state (&D_0016C580)
#define W(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))
#define scene (&D_L01_001E6E00)
#define REC(n) ((PlaybackCamRecord *)(D_L01_001E0180 + (n) * 128))

s32 ship_sequence_update(void)
{
    f32 temp[16] __attribute__((aligned(16)));

    state->frame++;
    switch (state->mode) {
    case 0:
    case 3:
        func_003DFFD0();
        func_003C7AE8();
        sound_emitters_update();
        hero_tick_us();
        func_003C7DE0();
        scene->streamFrame++;
        scene->frame++;
        {
            s32 skipIndex, advance, chunkLength;
            for (skipIndex = 0; ship_sequence_skip_frames_us[scene->selected][skipIndex].at >= 0; skipIndex++) {
                if (scene->frame == ship_sequence_skip_frames_us[scene->selected][skipIndex].at) {
                    advance = ship_sequence_skip_frames_us[scene->selected][skipIndex].advance;
                    chunkLength = display_is_50hz_us[0] ? 80 : 96;
                    scene->frame += advance;
                    scene->streamFrame += advance;
                    if (scene->streamFrame >= chunkLength) {
                        scene->chunk = scene->frame / chunkLength;
                        func_003958A0(scene->chunk);
                        scene->streamFrame = scene->frame % chunkLength;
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
            skip = state->skip;
            if ((hero_pad_us->pressed & 0x9FF) && scene->frame >= 13 && screen_fade_level_us == 0.0f
                && scene->frame < scene->endFrame - 30) skip = 1;
            if (skip) {
                if ((u16)((u16)sound_stream_state_us.mode0 - 6) >= 2) sound_stream_state_us.mode0 = 5;
                if ((u16)((u16)sound_stream_state_us.mode1 - 6) >= 2) sound_stream_state_us.mode1 = 5;
                if (state->mode == 0) {
                    scene->frame = scene->endFrame - 30;
                    scene->chunk = scene->frame / limit;
                    func_003958A0(scene->chunk);
                    scene->streamFrame = scene->frame % limit;
                    if (state->skip) state->skip = 0;
                    else func_00385B60(4);
                    screen_fade_level_us = 1.0f;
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
                screen_fade_level_us = (scene->frame - j) * 0.2f;
                if (screen_fade_level_us > 1.0f) scene->frame = scene->endFrame;
                if (screen_fade_level_us > 1.0f) screen_fade_level_us = 1.0f;
            }
        }
        {
            s32 endFrame, flagA, flagB, flagC;
            endFrame = scene->endFrame;
            flagA = 0;
            if (level_current_us == 0x13 && state->mode == 0 && (D_00142C54[0] & 0x200000))
                if (!(D_00142C54[0] & 0x400000)) flagA = 1;
            flagB = 0;
            if (level_current_us == 5 && state->mode == 0 && (popup_seen_bits_us[0x88 / 4] & 0x800))
                if (!(popup_seen_bits_us[0x8C / 4] & 0x1000)) flagB = 1;
            flagC = 0;
            if (level_current_us == 1 && state->mode == 0 && (D_00142C08[0] & 0x400))
                flagC = level_current_us;
            if (flagA) endFrame = ship_sequence_level19_end_frame_us;
            else if (flagB) endFrame = ship_sequence_level5_end_frame_us;
            else if (flagC) endFrame = ship_sequence_level1_end_frame_us;
            if (scene->frame >= endFrame) {
                s32 i;
                if ((u16)((u16)sound_stream_state_us.mode0 - 6) >= 2) sound_stream_state_us.mode0 = 5;
                if ((u16)((u16)sound_stream_state_us.mode1 - 6) >= 2) sound_stream_state_us.mode1 = 5;
                func_003A3B00();
                fog_flash_view_settings_us.fieldOfView = 0.62f;
                func_003830E8();
                for (i = 0; i < scene->objectCount; i++) {
                    PlaybackMoby *object = scene->objects[i];
                    if (object) {
                        object->classData->count--;
                        object->classData->slots[object->classData->count] = 0;
                        func_003BD360(object);
                        scene->objects[i] = 0;
                    }
                    if (state->extra) func_003BD360(state->extra);
                }
                state->object->flags &= 0xFFFE;
                {
                    s32 k;
                    for (k = 0; ship_part_mobys_l01_us[k]; k++)
                        if (ship_part_mobys_l01_us[k]->mobyState) ship_part_mobys_l01_us[k]->mobyState = 8;
                }
                whip_rope_set_hidden(0);
                if (flagA) {
                    func_0038E2E8(popup_queue_us, 0xB6);
                    func_0038E440(popup_queue_us);
                    ship_sequence_level19_popup_queued_us = 1;
                    func_00385B60(6);
                    story_flags_us[0x82] |= 1;
                    func_00399F90();
                    scene_start_fade_begin_us();
                } else if (flagB) {
                    func_0038E2E8(popup_queue_us, 0x8C);
                    func_0038E440(popup_queue_us);
                    ship_sequence_level5_popup_queued_us = 1;
                    func_00385B60(6);
                    scene_start_fade_begin_us();
                } else if (flagC) {
                    level_travel_start(2);
                } else if (state->mode == 0) {
                    if (!func_0039BEC0(3, 1, 4, 0, 0)) {
                        func_00385B60(2);
                        D_L01_001DFBD4 = 1;
                    }
                } else {
                    func_0039BF98(0, 0);
                }
            } else {
                u8 *key, *rotation;
                s32 last, i;
                {
                    s32 chunkLength = display_is_50hz_us[0] ? 80 : 96;
                    if (scene->streamFrame >= chunkLength) {
                        scene->chunk++;
                        func_003958A0(scene->chunk);
                    }
                }
                key = scene->keys + scene->streamFrame * 32;
                last = key[0xC];
                rotation = key + 0x10;
                fog_flash_view_settings_us.fieldOfView = ((f32 *)rotation)[3];
                func_003830E8();
                *(vu0_q *)&game_camera_us.position = *(vu0_q *)key;
                func_003888C8(&game_camera_us.position, &game_camera_us.position, state->matrix);
                vec_add_ba(&game_camera_us.position, &game_camera_us.position, &state->matrix[3]);
                func_0012FF40(temp);
                func_00130088(temp, temp, *(f32 *)(key + 0x10));
                func_00130130(temp, temp, ((f32 *)rotation)[1]);
                func_0012FFE0(temp, temp, ((f32 *)rotation)[2]);
                game_camera_us.forward[0] = -temp[8]; game_camera_us.right[0] = -temp[0]; game_camera_us.up[0] = temp[4];
                game_camera_us.forward[1] = -temp[9]; game_camera_us.right[1] = -temp[1]; game_camera_us.up[1] = temp[5];
                game_camera_us.forward[2] = -temp[10]; game_camera_us.right[2] = -temp[2]; game_camera_us.up[2] = temp[6];
                func_00388EB8(game_camera_us.forward, state->matrix, game_camera_us.forward);
                for (i = 0; i < scene->objectCount; i++) {
                    PlaybackMoby *object = scene->objects[i];
                    u8 *keys;
                    s32 half = scene->streamFrame >> 1;
                    object->frame = half;
                    object->nextFrame = half + 1;
                    func_003BD490(object);
                    object->animTime = (f32)(scene->streamFrame & 1) * 0.5f;
                    if (last && (scene->streamFrame & 1)) object->animTime = 1.0f;
                    keys = object->keys;
                    func_003886E8(temp, keys + object->frame * 16, 1.0f - object->animTime);
                    func_003886E8(temp + 4, keys + object->nextFrame * 16, object->animTime);
                    vec_add_ba(&object->position, temp, temp + 4);
                    func_003888C8(&object->position, &object->position, state->matrix);
                    vec_add_ab(&object->position, &object->position, &state->matrix[3]);
                    func_00388E58(object->matrix, state->matrix);
                    object->animId = 255;
                    object->flags |= 0x100;
                    func_003C26C8(object);
                    if (object->classId == 0) {
                        object->shadowRange = 0;
                        if (state->mode == 0) {
                            if (scene->frame < 0x57) object->shadowRange = 24;
                        } else {
                            if (scene->frame >= 0xB3) object->shadowRange = 24;
                        }
                    }
                    if (object->shadowRange) func_L01_00444318_004A9F80(object);
                    if (object->classId == 0x259) hero_moby_effects_us(object);
                    if (object->classId == 0) hero_model_setup(object, 0);
                    if (object->classId == 0xD54) {
                        PlaybackMoby *cast_moby;
                        s32 cast;
                        object->mobyState = 8;
                        func_003A04A0(object, 0);
                        if (!D_L01_001E0EE8 || D_L01_001E0EE8->classId == 0xD54)
                            func_L01_004026A0_004A9F80(func_003A26D0, object);
                        draw_callback2_add(ship_shadow_draw, object);
                        cast_moby = 0;
                        for (cast = 0; ship_part_mobys_l01_us[cast]; cast++) {
                            if (ship_part_mobys_l01_us[cast]->classId == D_L01_001D6706_004A9F80) {
                                cast_moby = ship_part_mobys_l01_us[cast];
                                break;
                            }
                        }
                        if (cast_moby) {
                            if (state->mode == 0) {
                                if (scene->frame < 0x1AC) {
                                    s32 color = (s32)((scene->frame - 284.0f) * 1.5f);
                                    if (color > 255) color = 255;
                                    if (color < 0) color = 0;
                                    cast_moby->color = color | (color << 8) | (color << 16);
                                    if (scene->frame >= 0x159) {
                                        object->effectScale = (s32)((scene->frame - 344.0f) * 1.2f);
                                        object->partFlags = 0;
                                        draw_callback2_add(ship_engine_glow_draw, object);
                                    }
                                    if (scene->frame >= 0x185) {
                                        D_L01_001DF9D8 += 0.027f;
                                        if (D_L01_001DF9D8 > 1.0f) D_L01_001DF9D8 = 1.0f;
                                    }
                                } else {
                                    *(u32 *)((u8 *)cast_moby + 0x78) = 0xA0A0A0;
                                    D_L01_001DF9D8 -= 0.027f;
                                    if (D_L01_001DF9D8 < 0.0f) D_L01_001DF9D8 = 0.0f;
                                }
                            } else {
                                if (scene->frame < 0x82) {
                                    s32 color = ((0x82 - scene->frame) * 255) / 0x82;
                                    cast_moby->color = color | (color << 8) | (color << 16);
                                    if (scene->frame < 0x46) object->effectScale = ((0x46 - scene->frame) * 100) / 0x46;
                                    object->partFlags = 0;
                                    draw_callback2_add(ship_engine_glow_draw, object);
                                } else {
                                    s32 color = (s32)(func_00388960((f32)((scene->frame & 63) - 32) * 0.09817477f) * 80.0f) + 120;
                                    cast_moby->color = color | (color << 8) | (color << 16);
                                }
                            }
                        }
                    }
                }
                func_0039EE68();
                func_003CB5B0();
                func_L01_00437AB8();
                func_003E0068();
            }
        }
        break;
    case 1:
        { u8 *h = hero_us; *(s32 *)(h + 0x16B0) = 0; }
        func_003DFFD0();
        func_003C7AE8();
        sound_emitters_update();
        hero_tick_us();
        func_003C7DE0();
        if (state->frame == 0) {
            music_Pause(0);
            func_0039D6C8(0);
            func_0039DAE0(0x138E, 0);
            while (sound_stream_state_us.mode0 != 0 || sound_stream_state_us.mode1 != 3 || sound_stream_state_us.position >= 7000) {
                func_0039EE68();
                sce_gs_sync_v(0);
            }
            func_0039C710();
            state->object->opacity = 255;
            state->object->updateState = 0;
            if (state->curveIndex >= 0) {
                u8 *global;
                state->hero = func_003BCFB0(0, 0x80);
                global = hero_us;
                state->hero->drawDistance = 0x1FF;
                state->hero->opacity = 255;
                state->hero->updateState = 0;
                state->hero->flags |= 6;
                state->hero->colorData = *(unsigned long *)(*(u8 **)(global + 0x25C0) + 0x38);
                if (D_L01_001FDC5A[0] != 255 && *(s16 *)(global + 0x2884) == 0) {
                    state->companion = func_003BCFB0(10, 0x80);
                    state->companion->drawDistance = 0x1FF;
                    state->companion->opacity = 255;
                    state->companion->updateState = 0;
                    state->companion->flags |= 6;
                    state->companion->colorData = *(unsigned long *)(*(u8 **)(global + 0x25C0) + 0x38);
                } else state->companion = 0;
            }
            camera_scripted_set(0, &game_camera_us.position, &game_camera_us.rotation, 4, 0, 0);
            state->cameraBlend = 0;
            state->cameraVelocity = 0;
            if (state->curveIndex >= 0) {
                u8 *curve;
                f32 maximum, angle, factor;
                curve = (u8 *)map_path_table_veldin_us[state->curveIndex];
                maximum = state->cameraBlend;
                {
                    s32 pathIndex;
                    for (pathIndex = 1; pathIndex < W(curve, 0) - 1; pathIndex++) {
                        u8 *point = curve + pathIndex * 16;
                        {
                            u8 *previous = curve + (pathIndex - 1) * 16;
                            angle = func_00388A28(F(point, 0x10) - F(previous, 0x10), F(point, 0x14) - F(previous, 0x14));
                        }
                        {
                            u8 *next = curve + (pathIndex + 1) * 16;
                            factor = func_00388A28(F(next, 0x10) - F(point, 0x10), F(next, 0x14) - F(point, 0x14));
                        }
                        F(point, 0x1C) = func_003893C8(angle, factor);
                        if (maximum < fabs_asm(F(point, 0x1C))) maximum = fabs_asm(F(point, 0x1C));
                    }
                }
                F(curve, 0x1C) = F(curve, 0x2C);
                {
                    u8 *last = curve + (W(curve, 0) - 1) * 16;
                    u8 *previous = curve + (W(curve, 0) - 2) * 16;
                    angle = func_00388A28(F(last, 0x10) - F(previous, 0x10), F(last, 0x14) - F(previous, 0x14));
                }
                {
                    u8 *last = curve + (W(curve, 0) - 1) * 16;
                    factor = func_00388A28(F(curve, 0x10) - F(last, 0x10), F(curve, 0x14) - F(last, 0x14));
                }
                angle = func_003893C8(factor, angle);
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
                state->length = func_003887C8(curve + 0x10, curve + 0x20);
                state->progress = 0;
                state->speed = 0;
                *(vu0_q *)&state->startPosition = *(vu0_q *)&state->object->position;
                *(vu0_q *)&state->endPosition = *(vu0_q *)(curve + 0x10);
                *(vu0_q *)&state->startRotation = *(vu0_q *)&state->object->rotation;
                state->endRotation.x = F(curve, 0x1C);
                angle = func_00388800(curve + 0x20, curve + 0x10);
                state->endRotation.y = func_00388A28(angle, F(curve, 0x18) - F(curve, 0x28));
                state->endRotation.z = func_00388A28(F(curve, 0x20) - F(curve, 0x10), F(curve, 0x24) - F(curve, 0x14));
            }
        }
        if (state->cameraStart >= 0 && state->cameraEnd >= 0) {
            f32 angle;
            func_003BEC60(&state->cameraBlend, 1.0f, 0.00018500001f, 0.00018500001f, 0.008333334f, &state->cameraVelocity);
            func_003886C0(temp, level_cuboids_l01_us + state->cameraStart * 128 + 0x30, level_cuboids_l01_us + state->cameraEnd * 128 + 0x30, state->cameraBlend);
            angle = func_003893C8(REC(state->cameraEnd)->angles[0], REC(state->cameraStart)->angles[0]);
            temp[4] = angle * state->cameraBlend;
            temp[4] = func_00389380(REC(state->cameraStart)->angles[0], temp[4]);
            angle = func_003893C8(REC(state->cameraEnd)->angles[1], REC(state->cameraStart)->angles[1]);
            temp[5] = angle * state->cameraBlend;
            temp[5] = func_00389380(REC(state->cameraStart)->angles[1], temp[5]);
            angle = func_003893C8(REC(state->cameraEnd)->angles[2], REC(state->cameraStart)->angles[2]);
            temp[6] = angle * state->cameraBlend;
            temp[6] = func_00389380(REC(state->cameraStart)->angles[2], temp[6]);
            camera_scripted_set_position(0, temp);
            camera_scripted_set_angles(0, temp + 4);
        }
        if (state->curveIndex >= 0) {
            u8 *classData;
            PlaybackBones *bones;
            s32 *table;
            if (state->frame < 120) {
                f32 blend;
                blend = (1.0f - func_00388960(state->frame * 0.034906585f)) * 0.5f;
                if (state->frame >= 90) blend = 1.0f;
                func_003886C0(&state->object->position, &state->startPosition, &state->endPosition, blend);
                state->object->rotation.x = state->endRotation.x * blend;
                state->object->rotation.y = func_00389380(state->startRotation.y, func_003893C8(state->endRotation.y, state->startRotation.y) * blend);
                state->object->rotation.z = func_00389380(state->startRotation.z, func_003893C8(state->endRotation.z, state->startRotation.z) * blend);
                func_00388BF0(temp, &state->object->rotation);
                func_00388E58(state->object->matrix, temp);
                func_003C2868(state->object);
                if (screen_fade_level_us > 0.0f) {
                    screen_fade_level_us -= 0.125f;
                    if (screen_fade_level_us < 0.0f) screen_fade_level_us = 0.0f;
                }
                state->object->effectOpacity = (u16)state->frame >> 2;
                if (blend < 1.0f) ship_exhaust_spawn(state->object, -0.0625f);
            } else {
                PlaybackCurve *curve;
                f32 step;
                curve = map_path_table_veldin_us[state->curveIndex];
                state->speed += 0.8f;
                if (state->speed > 100.0f) state->speed = 100.0f;
                if ((hero_pad_us->pressed & 0x50) && screen_fade_level_us < 0.1f) screen_fade_level_us = 0.1f;
                step = state->speed * 0.016666668f / state->length;
                if ((f32)curve->count - step * 12.0f < state->progress && screen_fade_level_us < 0.1f) screen_fade_level_us = 0.1f;
                if (screen_fade_level_us > 0.0f) {
                    screen_fade_level_us += 0.1f;
                    if (screen_fade_level_us > 1.0f) screen_fade_level_us = 1.0f;
                }
                if (state->object->effectOpacity < 200) state->object->effectOpacity += 6;
                state->progress += step;
                if (state->progress > (f32)(curve->count - 1) || screen_fade_level_us >= 1.0f) {
                    { u8 *h = hero_us; *(s32 *)(h + 0x16B0) = camera_setting_us[0]; }
                    func_00385B60(2);
                    D_L01_001D6674_004A9F80 = 1;
                } else {
                    spline_sample(curve, 1, &state->object->position, &state->object->rotation, 0, state->progress);
                    state->object->rotation.x = state->object->rotation.w;
                    func_00388BF0(temp, &state->object->rotation);
                    func_00388E58(state->object->matrix, temp);
                    func_003C2868(state->object);
                }
            }
            *(vu0_q *)&state->hero->rotation = *(vu0_q *)&state->object->rotation;
            func_003888C8(&state->hero->position, D_L01_001D9A80_004A9F80, state->object->matrix);
            vec_add_ab(&state->hero->position, &state->hero->position, &state->object->position);
            func_003C26C8(state->hero);
            classData = (u8 *)state->hero->classData;
            bones = *(PlaybackBones **)(classData + 0x48);
            table = &bones->a1C[bones->n10];
            anim_frame_unpack(table + bones->n13, bones->a1C[0], hero_pose_buffer_us, classData[8]);
            state->hero->joints = hero_pose_buffer_us;
            state->hero->previousJoints = hero_pose_buffer_us;
            if (state->companion) {
                *(vu0_q *)&state->companion->rotation = *(vu0_q *)&state->object->rotation;
                func_003888C8(&state->companion->position, ship_sequence_companion_offset_us, state->object->matrix);
                vec_add_ab(&state->companion->position, &state->companion->position, &state->object->position);
                func_003C26C8(state->companion);
            }
        } else {
            screen_fade_level_us = 1.0f;
            { u8 *h = hero_us; *(s32 *)(h + 0x16B0) = camera_setting_us[0]; }
            D_L01_001D6674_004A9F80 = 1;
        }
        func_003A04A0(state->object, 0);
        func_L01_004026A0_004A9F80(ship_sequence_ship_draw, state->object);
        func_00380AB0();
        func_0039EE68();
        func_003CB5B0();
        func_L01_00437AB8();
        func_003E0068();
        break;
    }
    return 0;
}
#undef state
#undef scene
#undef REC
#undef W
#undef F
/* localdecomp:end func_L01_004A9F80 */

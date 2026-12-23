#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/variants/levels/shared/gameplay/scripted_scene_update.h"

typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} VendorPriceSlot;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    VendorPriceSlot slots[79];
    u8 pad76C[16];
    s32 unk77C;
} VendorScreenState;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPricedRow;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPriceRow;
typedef struct {
    u8 active;
    u8 pad[0xEF];
} Ent4B6DF8;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} Item_004B7420;
typedef struct {
    u8 pad0[320];
    Item_004B7420 items[96];
    s32 count;
} List_004B7420;
typedef struct {
    s32 v[5];
} Tbl_004B7420;
typedef struct { u8 p0[72]; s32 f72; } VendorSaveFlags;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} VendorFlagRow;
typedef struct {
    u8 p0[320];
    VendorFlagRow e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} VendorFlagScreen;
typedef struct {
    char pad[1916];
    s32 v;
} VendorDiscountScreen;
typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} Ent4BD808;

/* localdecomp:start func_L01_004BA278 */
#include "vu0.h"

typedef struct { u8 p0[0xC]; f32 fC; u8 p10[0x24]; u16 h34; u8 p36[0xA]; u8 b40; u8 b41; u8 p42[2]; f32 f44; u8 p48[0x19]; u8 b61; u8 p62; u8 b63; u8 p64[4]; u8 *w68; u8 p6C[3]; u8 b6F; u8 p70[0x3A]; s16 hAA; u8 pAC[8]; s16 hB4; } SceneObjectMoby;
typedef struct { u8 p0[0x34]; s32 frame; s32 chunk_frame; s32 chunk; s16 length; u8 p42[2]; s16 object_count; u8 p46[2]; s16 h48; u8 p4A[0x16]; s8 ended; u8 p61[0x13F]; SceneObjectMoby *objects[1]; } PlayingSceneState;
typedef struct { u8 p0[0x1A4]; s32 w1A4; } SceneSkipPad;

extern PlayingSceneState playing_scene;
extern u8 popup_queue[];
extern f32 screen_fade_level;
extern s32 D_L01_001D4D40;
extern SceneSkipPad *hero_pad_l01;
extern s32 display_is_50hz[];
extern s16 disc_read_state[];

extern void popup_queue_flush(void *);
extern s32 game_mode_pop(s32, s32);
extern void veldin_cutscene_screens_update(void);
extern void front_reset_frame_draw_counts(void);
extern void moby_update_all(void);
extern void sound_emitters_update(void);
extern void hero_model_setup(void *, s32);
extern void hero_tick(void);
extern void particle_update_all(void);
extern f32 approach_float(f32 *, f32, f32);
extern void stream_voice_play_preloaded(void);
extern s32 popup_queue_show_next(void *);
extern void disc_read_update(s32);
extern void front_scene_load(void);
extern s32 cutscene_chunk_read(s32);
extern s32 camera_track_apply(void);
extern void moby_anim_keys(void *);
extern void vec_scale(void *, void *, f32);
extern void moby_update_bounds(void *);
extern f32 vec_distance(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void moby_ground_probe(void *);
extern void hero_moby_effects(void *);
extern void veldin_scene_update(void);
extern void front_sound_update(void);
extern void lights_update(void);
extern void func_L01_0043AB98(void);
extern void level_frame_count_update(void);

/* Per-frame update of an in-engine scene: handles fading, skipping and the end, loads the next
   chunk, and poses every scene object from its keyframes. */
void scripted_scene_update(void) {
    s32 k;
    s32 chunk_length;
    s32 skipped;
    s32 finished;
    s32 r;
    s32 i;
    vu0_v4 key_from, key_to;

    if (playing_scene.ended != 0) {
        return;
    }
    if (playing_scene.length == 0) {
        popup_queue_flush(popup_queue);
        playing_scene.ended = 1;
        game_mode_pop(0, 0);
        return;
    }
    if (playing_scene.length < playing_scene.frame + 15) {
        k = playing_scene.length - 15;
        screen_fade_level = (f32)(playing_scene.frame - k) * 0.06666667f;
    }
    front_reset_frame_draw_counts();
    veldin_cutscene_screens_update();
    moby_update_all();
    sound_emitters_update();
    hero_tick();
    particle_update_all();
    playing_scene.chunk_frame++;
    playing_scene.frame++;
    if (playing_scene.frame < 25) {
        approach_float(&screen_fade_level, 0.0f, 0.048000004f);
        if (screen_fade_level > 1.0f) {
            screen_fade_level = 1.0f;
        }
    }
    if (playing_scene.frame >= playing_scene.h48) {
        stream_voice_play_preloaded();
    }
    skipped = 0;
    finished = playing_scene.frame >= playing_scene.length;
    if (playing_scene.frame >= 15 && screen_fade_level == 0.0f) {
        if (!(D_L01_001D4D40 & 0x80)) {
            s32 f = D_L01_001D4D40 & ~0xC0;
            if (f != 2) {
                if (f == 0 && (hero_pad_l01->w1A4 & 0x9FF)) {
                    skipped = 1;
                } else {
                    s32 m = hero_pad_l01->w1A4 & 0x800;
                    skipped = m != 0;
                }
            }
        }
    }
    if (skipped) {
        D_L01_001D4D40 &= ~0x80;
        popup_queue[0x64] = 1;
        popup_queue_flush(popup_queue);
        playing_scene.ended = 1;
        game_mode_pop(0, 0);
    } else if (finished) {
        D_L01_001D4D40 &= ~0x80;
        playing_scene.ended = 1;
        if (popup_queue_show_next(popup_queue) == 0) {
            game_mode_pop(0, 0);
        }
    } else {
        chunk_length = 0x60;
        if (display_is_50hz[0]) {
            chunk_length = 0x50;
        }
        if (playing_scene.chunk_frame >= chunk_length) {
            playing_scene.chunk++;
            if (disc_read_state[0] != 0) {
                disc_read_update(1);
            }
            front_scene_load();
            cutscene_chunk_read(playing_scene.chunk + 1);
        }
        r = camera_track_apply();
        for (i = 0; i < playing_scene.object_count; i++) {
            SceneObjectMoby *object = playing_scene.objects[i];
            u8 *keys;
            s32 half_frame = playing_scene.chunk_frame >> 1;
            object->b41 = half_frame + 1;
            object->b40 = half_frame;
            moby_anim_keys(object);
            object->f44 = (f32)(playing_scene.chunk_frame & 1) * 0.5f;
            if (r != 0 && (playing_scene.chunk_frame & 1) && object->hB4 == 0) {
                object->f44 = 1.0f;
            }
            keys = object->w68;
            vec_scale(&key_from, keys + object->b40 * 16, 1.0f - object->f44);
            vec_scale(&key_to, keys + object->b41 * 16, object->f44);
            vec_add_ab((u8 *)object + 0x10, &key_from, &key_to);
            object->b61 = 0xFF;
            moby_update_bounds(object);
            if (object->b63) {
                if (playing_scene.chunk != 0 && playing_scene.chunk_frame < 16) {
                    f32 distance = vec_distance(object, (u8 *)object + 0xF0);
                    if (distance < 20.0f) {
                        f32 blend = (f32)playing_scene.chunk_frame * 0.0625f;
                        vec3_lerp(object, (u8 *)object + 0xF0, object, blend);
                        object->fC += distance * (1.0f - blend);
                    }
                } else {
                    *(vu0_q *)((u8 *)object + 0xF0) = *(vu0_q *)object;
                    object->h34 |= 0x100;
                }
            }
            if (object->b6F) {
                moby_ground_probe(object);
            }
            if (object->hAA == 0 || object->hAA == 0xF6B) {
                hero_model_setup(object, 0);
            }
            if (object->hAA == 0xA || object->hAA == 0x19C9 || object->hAA == 0x1159 || object->hAA == 0x1F6B || object->hAA == 0x57 || object->hAA == 0x259 || object->hAA == 0x1F6B) {
                hero_moby_effects(object);
            }
        }
    }
    veldin_scene_update();
    front_sound_update();
    lights_update();
    func_L01_0043AB98();
    level_frame_count_update();
}
/* localdecomp:end func_L01_004BA278 */

/* localdecomp:start func_L01_004BA7B8 */
extern f32 screen_fade_level;
__asm__(".extern D_L01_001DF950, 16");
extern f32 scene_start_fade_level;
extern void fade_to_black(s32);

/* Sets `scene_start_fade_level` (the fade level before a scene starts) to 1.2, past its target, and starts
   a 5-frame fade to black unless the screen is already black. */
void scene_start_fade_begin(void) {
    scene_start_fade_level = 1.2f;
    if (screen_fade_level < 1.0f) {
        fade_to_black(5);
    }
}
/* localdecomp:end func_L01_004BA7B8 */

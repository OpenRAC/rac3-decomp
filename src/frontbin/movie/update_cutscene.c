#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/update_cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void level_change(void);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A1438;
typedef struct {
    u8 pad[0x10]; V4_3A1438 f10; u8 pad20[0x40 - 0x20]; u8 f40; u8 f41; u8 pad42[2]; f32 f44;
    u8 pad48[0x61 - 0x48]; u8 f61; u8 pad62; u8 f63; u8 pad64[4]; u8 *f68; u8 pad6C[0xAA - 0x6C]; s16 fAA;
} CutsceneActorPose;
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0x34 - 0x21]; u16 f34; u8 pad36[0xAA - 0x36]; s16 fAA; u8 padAC[0x100 - 0xAC]; } CutsceneSceneMoby;
typedef struct {
    u8 pad[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x60 - 0x4A]; s8 f60; u8 pad61[0x1A0 - 0x61]; CutsceneActorPose *f1A0[1];
} CutsceneFrameState;
typedef struct { u8 pad[0x1A0]; unsigned long f1A0; } CutscenePadButtons;
typedef struct { u8 pad[0x25C0]; CutsceneActorPose *f25C0; } CutsceneHeroLink;
extern CutsceneFrameState moby_display_holder_003A6890;
extern CutsceneHeroLink hero_003A6890;
extern f32 front_screen_black_fade_003A6890;
extern s32 game_mode_pending_003A6890;
extern CutscenePadButtons *pad_player;
extern s32 D_00142690_003A6890[];
extern s32 movie_play_flags;
extern s32 level_current_003A6890;
extern s32 game_settings_003A6890[];
extern s16 front_disc_read_state[];
extern CutsceneActorPose *D_001DA008;
extern s32 D_001D4B60_003A6890;
extern CutsceneSceneMoby *moby_array_begin_003A6890;
extern CutsceneSceneMoby *D_001DA4A4_003A6890;
extern void front_reset_frame_draw_counts(void);
extern s32 stream_voice_play_preloaded(void);
extern void moby_anim_keys(CutsceneActorPose *);
extern void vec_scale(void *, void *, f32);
extern void update_ship_moby(CutsceneActorPose *, s32);
extern void front_draw_callback2_add(void (*)(), CutsceneActorPose *);
extern void moby_update_bounds(CutsceneActorPose *);
extern void func_00381D68(CutsceneActorPose *, s32);
extern void func_00381C90(CutsceneActorPose *);
extern s32 skin_get(void);
extern void lights_update(void);
extern void load_cutscene_chunk(void);
extern s32 disc_read_update(s32);
extern void level_frame_count_update(void);
/* localdecomp:start func_003A6890 */
#include "vu0.h"
extern f32 front_screen_black_fade_003A6F28[1];
extern void update_cutscene_effect(void);
extern s32 camera_track_apply(void);
extern void draw_ship_glass(void *);
extern s32 read_cutscene_chunk(s32);
extern void front_sound_update();
/* Advances the running real-time cutscene by one frame: fades in, loads the next chunk when the
   current one runs out, poses every actor moby (positions are blended at half steps) and checks
   for a skip. Returns 1 when the player skips it. */
s32 update_cutscene(void) {
    s32 skipped;
    s32 finished;
    f32 fade;
    if (moby_display_holder_003A6890.f60 != 0) return 0;
    if (!(moby_display_holder_003A6890.f34 + 1 < moby_display_holder_003A6890.f40)) {
        game_mode_pending_003A6890 = 0;
        moby_display_holder_003A6890.f60 = 1;
        return 0;
    }
    front_reset_frame_draw_counts();
    update_cutscene_effect();
    fade = front_screen_black_fade_003A6F28[0] - 0.34f;
    moby_display_holder_003A6890.f38++;
    moby_display_holder_003A6890.f34++;
    front_screen_black_fade_003A6F28[0] = fade;
    if (fade < 0.0f) front_screen_black_fade_003A6F28[0] = 0.0f;
    if (!(moby_display_holder_003A6890.f34 < moby_display_holder_003A6890.f48)) stream_voice_play_preloaded();
    skipped = 0;
    finished = !(moby_display_holder_003A6890.f34 < moby_display_holder_003A6890.f40);
    if (moby_display_holder_003A6890.f34 >= 0xF && front_screen_black_fade_003A6F28[0] == 0.0f) {
        if (((D_00142690_003A6890[0] & 0xFFFF0000) != 0 || movie_play_flags != 0 || level_current_003A6890 <= 0)
            && (((s32 *)&pad_player->f1A0)[1] & 0x800)) {
            skipped = 1;
        } else {
            skipped = 1;
            if ((pad_player->f1A0 & 0x8000000000FUL) ^ 0x8000000000FUL) skipped = 0;
        }
    }
    if (skipped != 0 || finished) {
        moby_display_holder_003A6890.f60 = 1;
        game_mode_pending_003A6890 = 0;
    } else {
        s32 i;
        s32 full_blend;
        s32 chunk_frames = game_settings_003A6890[0] ? 0x50 : 0x60;
        if (moby_display_holder_003A6890.f38 >= chunk_frames) {
            moby_display_holder_003A6890.f3C++;
            if (front_disc_read_state[0] != 0) disc_read_update(1);
            load_cutscene_chunk();
            read_cutscene_chunk(moby_display_holder_003A6890.f3C + 1);
        }
        /* Each actor position is blended between two keys; the game advances one key every two
           frames. */
        full_blend = camera_track_apply();
        for (i = 0; i < moby_display_holder_003A6890.f44; i++) {
            CutsceneActorPose *actor = moby_display_holder_003A6890.f1A0[i];
            s32 key = moby_display_holder_003A6890.f38 >> 1;
            u8 *key_positions;
            V4_3A1438 point_a, point_b;
            actor->f41 = key + 1;
            actor->f40 = key;
            moby_anim_keys(actor);
            actor->f44 = (f32)(moby_display_holder_003A6890.f38 & 1) * 0.5f;
            if (full_blend != 0 && (moby_display_holder_003A6890.f38 & 1)) actor->f44 = 1.0f;
            key_positions = actor->f68;
            vec_scale(&point_a, key_positions + actor->f40 * 16, 1.0f - actor->f44);
            vec_scale(&point_b, key_positions + actor->f41 * 16, actor->f44);
            {
                vu0_q x, y;
                __asm__("lqc2 %0, %1" : "=j"(x) : "m"(point_a));
                __asm__("lqc2 %0, %1" : "=j"(y) : "m"(point_b));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                __asm__("sqc2 %1, %0" : "=m"(actor->f10) : "j"(x));
            }
            {
                s32 class_id = actor->fAA;
                if (class_id == 0xD54) {
                    actor->f63 = 8;
                    update_ship_moby(actor, 0);
                    if (D_001DA008 == 0 || D_001DA008->fAA == class_id) front_draw_callback2_add(draw_ship_glass, actor);
                }
            }
            actor->f61 = 0xFF;
            moby_update_bounds(actor);
            if (actor->fAA == 0) {
                hero_003A6890.f25C0 = actor;
                func_00381D68(actor, 1);
            }
            if (actor->fAA == 10) func_00381C90(actor);
        }
        if (D_001D4B60_003A6890 == 4 || skin_get() > 0) {
            CutsceneSceneMoby *moby;
            for (moby = moby_array_begin_003A6890; moby < D_001DA4A4_003A6890; moby++) {
                if (moby->f20 < 0xFE && moby->fAA == 0x50A) moby->f34 |= 1;
            }
        }
    }
    front_sound_update();
    lights_update();
    level_frame_count_update();
    return skipped;
}
/* localdecomp:end func_003A6890 */

typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } CutsceneActorClass;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } CutsceneAnimSequence;
typedef struct {
    u8 pad[0x24]; CutsceneActorClass *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} CutsceneActorSetup;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; CutsceneActorSetup *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; CutsceneActorSetup *f1A0[1];
} CutsceneChunkState;
extern CutsceneChunkState moby_display_holder_003A6CC8;
extern CutsceneActorSetup *cutscene_hero_moby;
extern void flush_cache_syscall(s32);
extern void wad_decompress(u8 *, u32);
extern CutsceneActorSetup *moby_spawn(s32, s32);
/* localdecomp:start func_003A6CC8 */
extern void moby_init(CutsceneActorSetup *, s32);
/* Unpacks the chunk just read and sets up its actors: reads the frame counts from the header,
   creates any actor moby not yet present (class 0 reuses `cutscene_hero_moby`, class 0x215 becomes the
   ship, 0xD54), and hooks up each actor's animation sequence and position keys. */
void load_cutscene_chunk(void) {
    s32 i;
    u8 *chunk;
    s32 *record_offsets;
    u8 *record;
    u8 *key_positions;
    s32 class_id;
    CutsceneActorSetup *actor;
    s32 sequence_slot;
    s32 j;
    flush_cache_syscall(0);
    wad_decompress((u8 *)moby_display_holder_003A6CC8.f6C, (u32)moby_display_holder_003A6CC8.f68);
    flush_cache_syscall(0);
    chunk = moby_display_holder_003A6CC8.f68;
    moby_display_holder_003A6CC8.f38 = 0;
    record_offsets = (s32 *)(chunk + 0x14);
    moby_display_holder_003A6CC8.f40 = *(u16 *)(chunk + 0);
    moby_display_holder_003A6CC8.f48 = *(u16 *)(chunk + 8);
    moby_display_holder_003A6CC8.f44 = *(u16 *)(chunk + 0xC);
    moby_display_holder_003A6CC8.f64 = chunk + *(s32 *)(chunk + 0x10);
    for (i = 0; i < moby_display_holder_003A6CC8.f44; i++) {
        record = chunk + *record_offsets++;
        class_id = *(s32 *)record;
        record += 0xC;
        actor = moby_display_holder_003A6CC8.f1A0[i];
        key_positions = chunk + *(s32 *)record;
        record += 4;
        if (class_id == 0x215) class_id = 0xD54;
        if (actor == 0) {
            if (class_id == 0) {
                actor = cutscene_hero_moby;
                moby_init(actor, 0);
            } else {
                actor = moby_spawn(class_id, 0x80);
            }
            actor->f32 = 0x1FF;
            actor->f34 |= 6;
            actor->f62 = 0xFF;
            actor->f38 = 0x20202000000000UL;
            actor->f98 = 0;
            if (actor->f24->f6 != 0) {
                if (actor->fAA == 0xD54) actor->f63 = 0;
                else actor->f63 = 8;
            }
            sequence_slot = actor->f24->fC;
            actor->f24->fC = sequence_slot + 1;
            actor->f42 = sequence_slot;
            actor->f43 = sequence_slot;
            moby_display_holder_003A6CC8.f1A0[i] = actor;
            if (actor->fAA == 0xD54) moby_display_holder_003A6CC8.f54 = actor;
        }
        actor->f68 = key_positions;
        actor->f24->f48[actor->f42] = record;
        for (j = 0; j < ((CutsceneAnimSequence *)record)->n; j++) {
            /* The sequence stores its frames as offsets from its own start; turn them into
               pointers. */
            ((CutsceneAnimSequence *)record)->a[j] = (s32)(record + ((CutsceneAnimSequence *)record)->a[j]);
        }
    }
}
/* localdecomp:end func_003A6CC8 */

/* localdecomp:start func_003A6EF8 */
__asm__(".extern D_001D6EF8, 8");
extern s32 realtime_cutscene_ids[2];
/* Returns the slot (0 or 1) of the given id in the table of real-time cutscenes, or -1 if it is
   not one of them. */
s32 find_cutscene_slot(s32 cutscene_id) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (realtime_cutscene_ids[i] == cutscene_id) return i;
    }
    return -1;
}
/* localdecomp:end func_003A6EF8 */

typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[4]; s32 f3C; u8 pad40[8]; s16 f48; u8 pad4A[2]; s32 f4C;
    u8 pad50[8]; s32 f58; u8 pad5C[0x68 - 0x5C]; s32 f68; s32 f6C; u8 pad70[0x1E0 - 0x70];
} CutsceneLoadState;
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad10[0x14C - 0x10]; } CutsceneTocEntry;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x1300 - 0x1288]; CutsceneTocEntry r[1]; } CutsceneTocView;
typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } CutsceneAudioState;
typedef struct { u8 pad[6]; u8 f6; u8 pad7[9]; } CutsceneOptionsView;
extern CutsceneLoadState moby_display_holder_003A6F28;
extern CutsceneTocView disc_toc_003A6F28;
extern CutsceneAudioState stream_state_003A6F28;
extern CutsceneOptionsView game_settings_003A6F28;
extern u32 movie_seen_flags_short[];
extern s32 free_memory_end[];
extern u8 hero_item_slots[];
extern u8 D_001D9960[8];
extern u8 D_001D98A0[8];
extern u8 D_001E2240[];
extern u8 D_001D98E0[8];
extern u8 D_001D9920[8];
extern f32 D_001D5BC8;
extern s32 D_001D5BCC;
extern s32 game_mode;
extern s32 front_letterbox_requested_003A6F28;
extern s32 front_letterbox_height_003A6F28;
extern f32 front_screen_black_fade_003A6F28[1];
extern s32 front_screen_white_flash[1];
extern void fill_words(void *, s32, s32);
extern void fade_to_black(s32);
extern void load_cutscene_chunk(void);
extern void stream_voice_request(s32, s32);
extern s32 sce_gs_sync_v(s32);
extern s32 stream_voice_play_preloaded(void);
/* localdecomp:start func_003A6F28 */
extern s32 read_cutscene_chunk(s32);
extern void init_cutscene_effect(void);
extern void front_sound_update(void);
extern s32 disc_read_start(s32, s32, s32);
/* Loads real-time cutscene lvl: marks its id as seen, clears the cutscene state and buffers,
   reads its extra data and first chunk, starts its audio stream and waits until that is ready.
   Returns 0 if the id has no cutscene, else 1. */
s32 load_cutscene(s32 cutscene_id) {
    s32 slot;
    s32 memory_top;
    s32 i;
    s32 extra_buffer;
    s32 extra_sectors;
    s32 extra_sector;
    CutsceneOptionsView *options;
    if (cutscene_id >= 0) { u32 *seen_word = &movie_seen_flags_short[(u32)cutscene_id >> 2]; *seen_word |= 1 << (cutscene_id & 0x1F); }
    slot = find_cutscene_slot(cutscene_id);
    if (slot < 0) return 0;
    fill_words(hero_item_slots, 0, 0x230);
    fill_words(&moby_display_holder_003A6F28, 0, 0x1E0);
    fill_words(D_001D9960, 0, 0x40);
    fill_words(D_001D98A0, 0, 0x40);
    fill_words(D_001E2240, 0, 0x40);
    fill_words(D_001E2240 + 0x40, 0, 0x40);
    fill_words(D_001D98E0, 0, 0x40);
    fill_words(D_001D9920, 0, 0x40);
    memory_top = free_memory_end[0];
    moby_display_holder_003A6F28.f30 = slot;
    moby_display_holder_003A6F28.f68 = memory_top - 0x82000;
    moby_display_holder_003A6F28.f6C = memory_top - 0x102000;
    D_001D5BC8 = 1.0f;
    D_001D5BCC = 0;
    moby_display_holder_003A6F28.f34 = 0;
    moby_display_holder_003A6F28.f3C = 0;
    moby_display_holder_003A6F28.f58 = memory_top - 0x90000;
    { s32 j; for (j = 0; j < 1; j++) { front_screen_black_fade_003A6F28[j] = 1.0f; front_screen_white_flash[j] = 0; } }
    game_mode = 2;
    front_letterbox_requested_003A6F28 = 1;
    front_letterbox_height_003A6F28 = 0x34;
    options = &game_settings_003A6F28;
    if (options->f6 != 0) {
        moby_display_holder_003A6F28.f4C = 0;
        extra_buffer = moby_display_holder_003A6F28.f58 + 0x8E000;
        extra_sectors = disc_toc_003A6F28.r[moby_display_holder_003A6F28.f30].fC;
        extra_sector = disc_toc_003A6F28.r[moby_display_holder_003A6F28.f30].f8;
        if (extra_sectors > 0) {
            disc_read_start(extra_buffer, extra_sector + disc_toc_003A6F28.f1284, extra_sectors);
            disc_read_update(1);
            moby_display_holder_003A6F28.f4C = extra_buffer;
        }
    }
    if (stream_state_003A6F28.f4 != 0) {
        fade_to_black(5);
        disc_read_update(1);
        read_cutscene_chunk(0);
    } else {
        read_cutscene_chunk(0);
        fade_to_black(5);
    }
    if (stream_state_003A6F28.f4 != 0) disc_read_update(1);
    load_cutscene_chunk();
    init_cutscene_effect();
    stream_voice_request(moby_display_holder_003A6F28.f30 + 4000, 0);
    while (stream_state_003A6F28.f76 != 0 || stream_state_003A6F28.f9E != 3 || stream_state_003A6F28.f98 >= 7000) {
        front_sound_update();
        sce_gs_sync_v(0);
    }
    moby_display_holder_003A6F28.f48 = -3;
    stream_voice_play_preloaded();
    read_cutscene_chunk(1);
    for (i = 0; moby_display_holder_003A6F28.f48 < i; i--) sce_gs_sync_v(0);
    return 1;
}
/* localdecomp:end func_003A6F28 */

typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[6]; u16 f76; u8 p78[0x1C]; s32 f94; u8 p98[6]; u16 f9E; } CutsceneStreamShutdown;
typedef struct { u8 p0[0xC]; u8 bC; u8 pD[0x3B]; s32 f48[1]; } CutsceneActorSequences;
typedef struct { u8 p0[0x24]; CutsceneActorSequences *f24; } CutsceneActorRef;
typedef struct { u8 p0[0x44]; s16 n44; u8 p46[0x15A]; CutsceneActorRef *e[1]; } CutsceneActorList;
typedef struct { u8 p0[0x34]; u16 h34; } S_3A1E48e;
extern CutsceneStreamShutdown stream_state_003A72A0;
extern u8 front_render_view_003A72A0[];
extern CutsceneActorList moby_display_holder_003A72A0;
extern u8 hero_003A72A0[];
extern S_3A1E48e *D_001D9DD8;
extern s32 front_letterbox_requested;
extern s32 front_letterbox_height;
extern s32 front_screen_black_fade[1];
extern void fade_to_black(s32);
extern s32 sce_gs_sync_v(s32);
extern void snd_Pump_003A72A0(void);
extern void view_projection_setup();
extern void moby_remove(s32 p);
/* localdecomp:start func_003A72A0 */
extern s32 snd_Pump(void);
extern S_3A1E48e *D_001D9DD4_003A72A0[2];
/* Ends a real-time cutscene: stops its audio, waits for disc and sound work to finish, removes
   the actor mobys it created and resets the fade values. */
void unload_cutscene(void) {
    s32 i;
    if ((u16)(stream_state_003A72A0.f76 - 6) >= 2) stream_state_003A72A0.f76 = 5;
    if ((u16)(stream_state_003A72A0.f9E - 6) >= 2) stream_state_003A72A0.f9E = 5;
    fade_to_black(0xC);
    while (stream_state_003A72A0.f6C != 0 || stream_state_003A72A0.f24 != -1 || stream_state_003A72A0.f94 != 0) {
        front_sound_update();
        sce_gs_sync_v(0);
    }
    while (snd_Pump() != 0) {
    }
    {
        s32 j;
        front_letterbox_requested = 0;
        front_letterbox_height = 0;
        for (j = 0; j >= 0; j--) front_screen_black_fade[j] = 0;
    }
    {
        u8 *q = front_render_view_003A72A0;
        *(f32 *)(q + 0xB0) = 0.63f;
    }
    view_projection_setup();
    for (i = 0; i < moby_display_holder_003A72A0.n44; i++) {
        CutsceneActorRef *actor = moby_display_holder_003A72A0.e[i];
        if (actor) {
            actor->f24->bC--;
            actor->f24->f48[actor->f24->bC] = 0;
            moby_remove((s32)actor);
            moby_display_holder_003A72A0.e[i] = 0;
        }
    }
    {
        u8 *q = hero_003A72A0;
        if (*(s32 *)(q + 0x12A0)) {
            moby_remove(*(s32 *)(q + 0x12A0));
            *(s32 *)(q + 0x12A0) = 0;
        }
    }
    if (D_001D9DD4_003A72A0[1]) D_001D9DD4_003A72A0[1]->h34 &= ~1;
}
/* localdecomp:end func_003A72A0 */

typedef struct { u8 pad[0x44]; s16 h44; u8 pad2[0x15A]; s32 tbl[1]; } CutsceneActorTable;
typedef struct { u8 pad[0x28]; s32 f28; } CutsceneActorLink;
extern CutsceneActorTable moby_display_holder_3A2028;
extern CutsceneActorLink *moby_array_begin_3A2028;
extern s32 game_mode;
extern s32 game_mode_pending;
extern s32 front_draw_layer_mask;
extern s32 frame_counter;
extern s32 loaded_vu1_program;
extern void packet_buffer_kick();
extern void packet_buffer_swap();
extern void gfx_queue_second_draw_env();
extern void gfx_queue_display_copy();
extern void gfx_put_draw_env();
extern void memcard_update();
extern void view_matrices_update();
extern void anim_pose_slots_update();
extern void queue_frame_setup();
extern void update_all_pads();
extern s32 update_cutscene();
extern void queue_clear_packet();
extern void draw_frame();
extern void unload_cutscene();
/* localdecomp:start func_003A7480 */
/* PAL candidate for `play_cutscene` (boot_elf): the US draft
   (rac3-uya-decomp func_003A7708) with the missing declaration of
   `load_cutscene_003A7480` added, so it builds with the flags of
   src/boot_elf/text/3A6C90.c. */

typedef struct { u8 pad[0x44]; s16 h44; u8 pad2[0x15A]; s32 tbl[1]; } S_225780_3A2028_003A7480;
typedef struct { u8 pad[0x28]; s32 f28; } E_3A2028_003A7480;
extern S_225780_3A2028_003A7480 moby_display_holder_3A7708;
extern E_3A2028_003A7480 *moby_array_begin_3A7708;
extern s32 game_mode_003A7480;
extern s32 game_mode_pending_003A7480;
extern s32 front_draw_layer_mask_003A7480;
extern s32 frame_counter_003A7480;
extern s32 loaded_vu1_program_003A7480;
extern void packet_buffer_kick_003A7480();
extern void packet_buffer_swap_003A7480();
extern void gfx_queue_second_draw_env_003A7480();
extern void gfx_queue_display_copy_003A7480();
extern void gfx_put_draw_env_003A7480();
extern void memcard_update_003A7480();
extern void view_matrices_update_003A7480();
extern void anim_pose_slots_update_003A7480();
extern void queue_frame_setup_003A7480();
extern void update_all_pads_003A7480();
extern s32 update_cutscene_003A7480();
extern void queue_clear_packet_003A7480();
extern void draw_frame_003A7480();
extern void packet_wait_flags_003A7480();
extern void unload_cutscene_003A7480();
extern s32 load_cutscene_003A7480();
/* Loads and plays a whole real-time cutscene, running its own frame loop until the game state
   leaves 2, then unloads it. Returns 1 if the cutscene could not be loaded or the player skipped
   it, else 0. */
s32 play_cutscene(void) {
    E_3A2028_003A7480 *list_head;
    E_3A2028_003A7480 *actor;
    s32 i;
    s32 skipped;
    s32 next_state;
    if (load_cutscene_003A7480() == 0) return 1;
    list_head = moby_array_begin_3A7708;
    /* Chain the actors through +0x28 in front of the level's first moby. */
    for (i = 0; i < moby_display_holder_3A7708.h44; i++) {
        do { actor = (E_3A2028_003A7480 *)moby_display_holder_3A7708.tbl[i]; } while (0);
        if (actor != 0 && list_head != actor) {
            do { actor->f28 = (s32)list_head; list_head = actor; } while (0);
        }
    }
    game_mode_003A7480 = 2;
    do {
        packet_buffer_kick_003A7480();
        packet_buffer_swap_003A7480();
        gfx_queue_second_draw_env_003A7480();
        gfx_queue_display_copy_003A7480(1);
        gfx_put_draw_env_003A7480();
        memcard_update_003A7480();
        view_matrices_update_003A7480();
        anim_pose_slots_update_003A7480();
        queue_frame_setup_003A7480();
        loaded_vu1_program_003A7480 = -1;
        update_all_pads_003A7480();
        skipped = update_cutscene_003A7480();
        queue_clear_packet_003A7480(0);
        front_draw_layer_mask_003A7480 = 0x131;
        draw_frame_003A7480(0);
        next_state = game_mode_pending_003A7480;
        if (next_state != -2) {
            game_mode_003A7480 = next_state;
            game_mode_pending_003A7480 = -2;
        }
        packet_wait_flags_003A7480(1);
        sce_gs_sync_v(0);
        frame_counter_003A7480 = frame_counter_003A7480 + 1;
    } while (game_mode_003A7480 == 2);
    game_mode_003A7480 = 0;
    unload_cutscene_003A7480();
    return skipped;
}
/* localdecomp:end func_003A7480 */

typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } MoviePlaybackState;
extern MoviePlaybackState moby_display_holder_003A7618;
extern u8 disc_toc_003A88B8[];
extern u8 movie_seen_flags[];
extern u8 sound_slots_base[];
extern u8 current_language[];
extern u8 disc_read_spindle_mode;
extern u8 game_vsync_callback[];
extern s32 free_memory_end[];
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern s32 game_mode;
extern s32 frame_counter;
extern void stream_stop_all(void);
extern s32 movie_table_index(s32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void fade_to_black(s32);
extern s32 sce_gs_sync_v(s32);
extern void queue_frame_setup();
extern void fonts_upload_forward(void);
extern void packet_buffer_kick();
extern void packet_buffer_swap();
extern void flush_cache_syscall(s32);
extern long snd_CheckLoadInProgress_003A7618(s32);
extern s32 cd_start_read(s32, s32, s32, void *);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern void sceGsSyncVCallback(u8 *);
extern void packet_buffers_reset(void);
/* localdecomp:start func_003A7618 */
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } S_225780_3A21C0_003A7618;
extern S_225780_3A21C0_003A7618 moby_display_holder_003A7618_003A7618;
extern u8 disc_toc_003A8C70[];
extern u8 movie_seen_flags_003A7618[];
extern u8 sound_slots_base_003A7618[];
extern u8 current_language_003A7618[];
extern u8 disc_read_spindle_mode_003A7618;
extern u8 game_vsync_callback_003A7618[];
extern s32 free_memory_end_003A7618[];
extern s32 front_vram_next_free_003A7618;
extern s32 front_vram_free_start_003A7618;
extern s32 game_mode_003A7618;
extern s32 frame_counter_003A7618;
extern void stream_stop_all_003A7618(void);
extern s32 movie_table_index_003A7618(s32);
extern void snd_queue_command_50_003A7618(s32, s32, s32, s32, s32);
extern void fade_to_black_003A7618(s32);
extern void packet_wait_flags_003A7618(s32);
extern s32 sce_gs_sync_v_003A7618(s32);
extern void queue_frame_setup_003A7618();
extern void fonts_upload_forward_003A7618(void);
extern void packet_buffer_kick_003A7618();
extern void packet_buffer_swap_003A7618();
extern void flush_cache_syscall_003A7618(s32);
extern void sound_reset_003A7618(void);
extern long snd_CheckLoadInProgress_003A7A18(s32);
extern s32 cd_start_read_003A7618(s32, s32, s32, void *);
extern void init_movie_buffers(s32, s32, s32, s32);
extern u32 movie_buffer_alloc(s32, u32);
extern s32 movie_play_003A7618(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 WaitGsPathsIdle_003A7618(s32, s32);
extern void sceGsSyncVCallback_003A7618(u8 *);
extern void packet_buffers_reset_003A7618(void);
/* Plays full-screen movie movie_id from disc: marks it as seen, stops sound, reads its 16-sector
   side file (probably subtitles) if it has one, sets up the stream buffers and runs the movie
   player in the current language. Returns 1 if the player returns nonzero. */
s32 play_movie(s32 movie_id) {
    s32 movie_index;
    u8 *toc;
    s32 movie_table;
    s32 entry_offset;
    s32 movie_sector;
    s32 movie_size;
    s32 *subtitle_sector;
    s32 buffer_a;
    s32 buffer_b;
    s32 subtitle_buffer;
    u8 read_mode[4];
    s32 one;
    front_vram_next_free_003A7618 = front_vram_free_start_003A7618;
    one = 1;
    stream_stop_all_003A7618();
    game_mode_003A7618 = one;
    if (movie_id >= 0) {
        u32 *seen_word = (u32 *)(movie_seen_flags_003A7618 + (((u32)movie_id >> 2) << 2));
        *seen_word |= one << (movie_id & 0x1F);
    }
    movie_index = movie_table_index_003A7618(movie_id);
    toc = disc_toc_003A8C70;
    movie_table = (s32)toc + 8;
    entry_offset = (movie_index * 4 + 2) << 2;
    sound_slots_base_003A7618[0x43] |= 8;
    movie_sector = *(s32 *)(entry_offset + movie_table) + *(s32 *)(toc + 4);
    movie_size = *(s32 *)(disc_toc_003A8C70 + entry_offset + 0xC);
    moby_display_holder_003A7618_003A7618.f4C = 0;
    moby_display_holder_003A7618_003A7618.f34 = 0;
    snd_queue_command_50_003A7618(2, 0, 0, 0, 0);
    fade_to_black_003A7618(4);
    packet_wait_flags_003A7618(1);
    sce_gs_sync_v_003A7618(0);
    frame_counter_003A7618 = frame_counter_003A7618 + 1;
    queue_frame_setup_003A7618();
    fonts_upload_forward_003A7618();
    packet_buffer_kick_003A7618();
    packet_buffer_swap_003A7618();
    flush_cache_syscall_003A7618(0);
    sound_reset_003A7618();
    stream_stop_all_003A7618();
    flush_cache_syscall_003A7618(0);
    sound_reset_003A7618();
    stream_stop_all_003A7618();
    snd_CheckLoadInProgress_003A7A18(0);
    subtitle_sector = (s32 *)((movie_index << 4) + movie_table);
    buffer_a = free_memory_end_003A7618[0] - 0x2C0000;
    buffer_b = buffer_a - 0x1E0000;
    subtitle_buffer = buffer_b - 0x8000;
    if (*subtitle_sector != 0) {
        read_mode[0] = 100;
        read_mode[1] = disc_read_spindle_mode_003A7618;
        read_mode[2] = 0;
        snd_CheckLoadInProgress_003A7A18(0);
        cd_start_read_003A7618(*subtitle_sector + *(s32 *)(toc + 4), 0x10, subtitle_buffer, read_mode);
        snd_CheckLoadInProgress_003A7A18(0);
        moby_display_holder_003A7618_003A7618.f4C = subtitle_buffer;
    } else {
        moby_display_holder_003A7618_003A7618.f4C = 0;
    }
    moby_display_holder_003A7618_003A7618.f34 = 0;
    init_movie_buffers(buffer_a, 0x2C0000, buffer_b, 0x1E0000);
    one = movie_play_003A7618(movie_sector, movie_size, (s32 (*)(s32, s32))movie_buffer_alloc, current_language_003A7618[0], 0) != 0;
    sce_gs_sync_v_003A7618(0);
    WaitGsPathsIdle_003A7618(0, 0);
    sceGsSyncVCallback_003A7618(game_vsync_callback_003A7618);
    packet_buffers_reset_003A7618();
    fade_to_black_003A7618(4);
    game_mode_003A7618 = 6;
    sound_slots_base_003A7618[0x43] |= 0x10;
    return one;
}
/* localdecomp:end func_003A7618 */

/* localdecomp:start func_003A78B8 */
typedef struct { u8 p0[0x228]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C; u8 p240[0x10]; s32 f250; s32 f254; s32 f258; } S_225900_003A78B8;
extern u8 stream_state_003A78B8[];
typedef struct { u8 pad[0x90]; s32 f90[6]; } LevelChangeSoundBanks;
extern LevelChangeSoundBanks sound_slots_base_003A78B8;
extern S_225900_003A78B8 front_render_view_003A78B8;
extern s32 level_requested;
extern s32 level_current_003A78B8;
extern s32 level_current_003A78B8_l;
__asm__(".extern D_001D545C_003A78B8_l, 16");
extern s32 transition_load_progress;
__asm__(".extern D_001D4B48_003A78B8, 16");
extern s32 sound_def_table;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern u8 front_end_image_buffer[];
__asm__(".extern D_001D9D04_003A78B8, 16");
__asm__(".extern D_001D9D2C_003A78B8, 16");
__asm__(".extern D_001D9C44_003A78B8, 16");
__asm__(".extern D_001D9C45_003A78B8, 16");
__asm__(".extern D_001D9C46_003A78B8, 16");
__asm__(".extern D_001D9C48_003A78B8, 16");
__asm__(".extern D_001D9C4C_003A78B8, 16");
__asm__(".extern D_001D9C50_003A78B8, 16");
__asm__(".extern D_001D9C54_003A78B8, 16");

extern s32 level_switch(void);
extern void fade_to_black_003A78B8(s32);
extern void flush_cache_syscall_003A78B8(s32);
extern void snd_queue_command_50_003A78B8(s32, s32, s32, s32, s32);
extern void func_13CA28_003A78B8(void);
extern s32 snd_Pump_003A78B8(void);
extern void sound_reset_003A78B8(void);
extern void stream_stop_all_003A78B8(void);
extern void snd_queue_command_06(s32);
extern void snd_queue_command_08(void);
extern void gfx_set_fill_color(s32, long, long);
extern void func_13D310_003A78B8(s32, u8 *);
extern s32 sce_gs_sync_v_003A78B8(s32);
extern void memcard_update_003A78B8(void);
extern void save_card_run_state(void);
extern s32 transition_load_step(void);
extern void CdSetReadCallback(s32);
extern long snd_CheckLoadInProgress_003A78B8(s32);
extern void remove_packet_dma_handlers(void);
/* Switches to the pending level (`level_requested`), unless `level_switch` returns nonzero: stops sound
   and the six sound banks, resets what are probably the fog settings, loads the level's table of
   contents and runs the loading loop until it reports done. */
void level_change(void) {
    s32 i;
    S_225900_003A78B8 *fog;
    if (level_switch() != 0) return;
    fade_to_black_003A78B8(5);
    level_current_003A78B8 = level_requested;
    transition_load_progress = 0;
    flush_cache_syscall_003A78B8(0);
    snd_queue_command_50_003A78B8(2, 0, 0, 0, 0);
    func_13CA28_003A78B8();
    snd_Pump_003A78B8();
    sound_reset_003A78B8();
    stream_stop_all_003A78B8();
    stream_state_003A78B8[7] = 1;
    for (i = 0; i < 6; i++) {
        if (sound_slots_base_003A78B8.f90[i] != 0) {
            snd_queue_command_06(sound_slots_base_003A78B8.f90[i]);
            snd_queue_command_08();
            sound_def_table = 0;
            sound_slots_base_003A78B8.f90[i] = 0;
        }
    }
    fog = &front_render_view_003A78B8;
    fog->f258 = 0x10;
    fog->f250 = 0;
    fog->f254 = 0;
    fog->f228 = 0;
    fog->f22C = 524288.0f;
    fog->f238 = 255.0f;
    fog->f23C = 128.0f;
    fog_color_r = fog->f250;
    fog_color_g = fog->f254;
    fog_color_b = fog->f258;
    fog_near_distance = fog->f228;
    fog_far_distance = fog->f22C;
    fog_near_intensity = fog->f238;
    fog_far_intensity = fog->f23C;
    gfx_set_fill_color(0, 0, 0);
    func_13D310_003A78B8(level_current_003A78B8_l, front_end_image_buffer);
    stream_state_003A78B8[7] = 1;
    do {
        flush_cache_syscall_003A78B8(0);
        sce_gs_sync_v_003A78B8(0);
        memcard_update_003A78B8();
        save_card_run_state();
    } while (transition_load_step() == 0);
    flush_cache_syscall_003A78B8(0);
    sce_gs_sync_v_003A78B8(0);
    memcard_update_003A78B8();
    save_card_run_state();
    while (snd_Pump_003A78B8() != 0);
    snd_queue_command_08();
    CdSetReadCallback(0);
    snd_CheckLoadInProgress_003A78B8(0);
    snd_CheckLoadInProgress_003A78B8(0);
    stream_state_003A78B8[7] = 0;
    remove_packet_dma_handlers();
}
/* localdecomp:end func_003A78B8 */

/* localdecomp:start func_003A7AF8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A7AF8;
typedef union { u128_t q; V_003A7AF8 v; } ShipGlassVertex;
typedef struct { f32 u, v; } ShipGlassUv;
typedef struct { ShipGlassVertex v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } ShipGlassQuad;
typedef struct { s16 i; s16 pad; } ShipGlassVertexRef;
typedef struct { u8 pad[0x140]; f32 x, y; } ShipGlassCameraView;
typedef struct { u8 pad[0x10]; f32 x, y; } ShipGlassShipView;
__asm__(".extern D_001D5B94_003A7AF8, 16");
extern s32 game_mode_003A7AF8;
__asm__(".extern D_001D6EE0, 4");
extern s32 D_001D6EE0;
__asm__(".extern D_001D6EE4, 4");
extern s32 ship_glass_reflection_live;
__asm__(".extern D_001D6EE8, 4");
extern s32 ship_glass_blend_frames;
extern s16 ship_sequence_mode[];
extern ShipGlassCameraView front_render_camera;
extern V_003A7AF8 front_published_camera;
extern ShipGlassVertex ship_glass_world_vertices[];
extern ShipGlassUv ship_glass_uvs[];
extern ShipGlassUv ship_glass_frozen_uvs[];
extern V_003A7AF8 ship_glass_vertices[];
extern V_003A7AF8 ship_glass_normals[];
extern ShipGlassVertexRef ship_glass_quads[][4];
extern long fx_tex0(s32);
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern s32 timer_tick(void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void fx_quad_draw(void *, s32, s32);
/* Draw callback for the ship: draws a translucent 38-quad mesh over it with environment-mapped
   texture coordinates, giving a reflective sheen (probably the cockpit glass). When the ship is
   far from the camera the reflection freezes, and it blends back over 50 frames. */
void draw_ship_glass(void *ship) {
    ShipGlassQuad quad;
    V_003A7AF8 matrix[4];
    V_003A7AF8 world_normal;
    V_003A7AF8 reflection;
    V_003A7AF8 view_dir;
    V_003A7AF8 *vertices;
    V_003A7AF8 *normals;
    ShipGlassVertexRef (*quads)[4];
    s32 vertex_count;
    s32 quad_count;
    s32 color;
    s32 live_reflection;
    s32 i;
    s32 j;
    f32 blend;
    f32 sphere_scale;
    f32 u;
    long texture;

    vertex_count = 43;
    quad_count = 38;
    vertices = ship_glass_vertices;
    normals = ship_glass_normals;
    quads = ship_glass_quads;
    texture = fx_tex0(0x15);
    color = 0x3CA5A281;
    if (game_mode_003A7AF8 == 2) color = 0x28A5A281;
    quad.f80 = 0xFF9000000260UL;
    quad.f78 = texture;
    quad.f88 = 0x8000000044UL;
    quad.f70 = 0;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;
    moby_joint_matrix(ship, 0, (u8 *)matrix);
    live_reflection = 0;
    if (game_mode_003A7AF8 == 0 || game_mode_003A7AF8 == 2) {
        if (fabs_asm(front_render_camera.x - ((ShipGlassShipView *)ship)->x) < 16.0f
            && fabs_asm(front_render_camera.y - ((ShipGlassShipView *)ship)->y) < 16.0f) live_reflection = 1;
    } else {
        live_reflection = 1;
    }
    if (game_mode == 6 && ship_sequence_mode[0] == 2) live_reflection = 0;
    if (live_reflection || D_001D6EE0 == 1) {
        ship_glass_reflection_live = 1;
        timer_tick(&ship_glass_blend_frames);
        blend = (f32)ship_glass_blend_frames / 50.0f;
        for (i = 0; i < vertex_count; i++) {
            vec4_transform(&ship_glass_world_vertices[i], &vertices[i], matrix);
            vec_sub_ab(&view_dir, &ship_glass_world_vertices[i], &front_published_camera);
            vec_set_length(&view_dir, &view_dir, 1.0f);
            vec4_transform(&world_normal, &normals[i], matrix);
            vec_set_length(&world_normal, &world_normal, 0.1f);
            /* Reflect the view direction about the normal, then map it to texture coordinates as
               a sphere map. */
            vec_scale(&reflection, &world_normal, vec3_dot(&world_normal, &view_dir) * 2.0f);
            vec_sub_ab(&reflection, &view_dir, &reflection);
            vec_set_length(&reflection, &reflection, 1.0f);
            reflection.z += 1.0f;
            sphere_scale = sqrt_asm(reflection.z + reflection.z) * 2.0f;
            if (D_001D6EE0 == 1 || ship_glass_blend_frames == 0) {
                ship_glass_uvs[i].u = reflection.x / sphere_scale + 0.5f;
                ship_glass_uvs[i].v = reflection.y / sphere_scale + 0.5f;
            } else {
                u = reflection.x / sphere_scale + 0.5f;
                ship_glass_uvs[i].u = u + (ship_glass_frozen_uvs[i].u - u) * blend;
                u = reflection.y / sphere_scale + 0.5f;
                ship_glass_uvs[i].v = u + (ship_glass_frozen_uvs[i].v - u) * blend;
            }
        }
        if (D_001D6EE0 == 1) D_001D6EE0 = 2;
    } else {
        if (ship_glass_reflection_live == 1) {
            ship_glass_reflection_live = 0;
            for (i = 0; i < vertex_count; i++) {
                ship_glass_frozen_uvs[i].u = ship_glass_uvs[i].u;
                ship_glass_frozen_uvs[i].v = ship_glass_uvs[i].v;
                vec4_transform(&ship_glass_world_vertices[i], &vertices[i], matrix);
            }
        } else {
            for (i = 0; i < vertex_count; i++) {
                vec4_transform(&ship_glass_world_vertices[i], &vertices[i], matrix);
            }
        }
        ship_glass_blend_frames = 50;
    }
    for (i = 0; i < quad_count; i++) {
        for (j = 0; j < 4; j++) {
            s32 k = quads[i][j].i;
            quad.v[j].q = ship_glass_world_vertices[k].q;
            quad.uv[j][0] = ship_glass_uvs[k].u;
            quad.uv[j][1] = ship_glass_uvs[k].v;
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_003A7AF8 */

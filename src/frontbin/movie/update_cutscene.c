#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/update_cutscene.h"
#include "structs/frontbin_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/movie_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void level_change(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


extern CutscenePlayback cutscene_playback_003A6890;
extern struct Hero hero_003A6890;
extern s32 game_mode_pending_003A6890;
extern struct PadPlayer *pad_player;
extern s32 D_00142690_003A6890[];
extern s32 movie_play_flags;
extern s32 level_current_003A6890;
extern s32 game_settings_003A6890[];
extern s16 front_disc_read_state[];
extern CutsceneActorPose *D_001DA008;
extern s32 D_001D4B60_003A6890;
extern struct Moby *moby_array_begin_003A6890;
extern struct Moby *D_001DA4A4_003A6890;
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
    if (cutscene_playback_003A6890.finished != 0) return 0;
    if (!(cutscene_playback_003A6890.frame + 1 < cutscene_playback_003A6890.length)) {
        game_mode_pending_003A6890 = 0;
        cutscene_playback_003A6890.finished = 1;
        return 0;
    }
    front_reset_frame_draw_counts();
    update_cutscene_effect();
    fade = front_screen_black_fade_003A6F28[0] - 0.34f;
    cutscene_playback_003A6890.chunk_frame++;
    cutscene_playback_003A6890.frame++;
    front_screen_black_fade_003A6F28[0] = fade;
    if (fade < 0.0f) front_screen_black_fade_003A6F28[0] = 0.0f;
    if (!(cutscene_playback_003A6890.frame < cutscene_playback_003A6890.voice_frame)) stream_voice_play_preloaded();
    skipped = 0;
    finished = !(cutscene_playback_003A6890.frame < cutscene_playback_003A6890.length);
    if (cutscene_playback_003A6890.frame >= 0xF && front_screen_black_fade_003A6F28[0] == 0.0f) {
        if (((D_00142690_003A6890[0] & 0xFFFF0000) != 0 || movie_play_flags != 0 || level_current_003A6890 <= 0)
            && (((s32 *)&*(unsigned long *)&pad_player->unk_1A0)[1] & 0x800)) {
            skipped = 1;
        } else {
            skipped = 1;
            if ((*(unsigned long *)&pad_player->unk_1A0 & 0x8000000000FUL) ^ 0x8000000000FUL) skipped = 0;
        }
    }
    if (skipped != 0 || finished) {
        cutscene_playback_003A6890.finished = 1;
        game_mode_pending_003A6890 = 0;
    } else {
        s32 i;
        s32 full_blend;
        s32 chunk_frames = game_settings_003A6890[0] ? 0x50 : 0x60;
        if (cutscene_playback_003A6890.chunk_frame >= chunk_frames) {
            cutscene_playback_003A6890.chunk++;
            if (front_disc_read_state[0] != 0) disc_read_update(1);
            load_cutscene_chunk();
            read_cutscene_chunk(cutscene_playback_003A6890.chunk + 1);
        }
        /* Each actor position is blended between two keys; the game advances one key every two
           frames. */
        full_blend = camera_track_apply();
        for (i = 0; i < cutscene_playback_003A6890.actor_count; i++) {
            struct Moby *actor = cutscene_playback_003A6890.actors[i];
            s32 key = cutscene_playback_003A6890.chunk_frame >> 1;
            u8 *key_positions;
            vu0_v4 point_a, point_b;
            actor->cur_key = key + 1;
            actor->prev_key = key;
            moby_anim_keys(actor);
            actor->anim_time = (f32)(cutscene_playback_003A6890.chunk_frame & 1) * 0.5f;
            if (full_blend != 0 && (cutscene_playback_003A6890.chunk_frame & 1)) actor->anim_time = 1.0f;
            key_positions = actor->pvar;
            vec_scale(&point_a, key_positions + actor->prev_key * 16, 1.0f - actor->anim_time);
            vec_scale(&point_b, key_positions + actor->cur_key * 16, actor->anim_time);
            {
                vu0_q x, y;
                __asm__("lqc2 %0, %1" : "=j"(x) : "m"(point_a));
                __asm__("lqc2 %0, %1" : "=j"(y) : "m"(point_b));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                __asm__("sqc2 %1, %0" : "=m"(actor->position) : "j"(x));
            }
            {
                s32 class_id = actor->oclass;
                if (class_id == 0xD54) {
                    actor->metal_dist = 8;
                    update_ship_moby(actor, 0);
                    if (D_001DA008 == 0 || D_001DA008->class_id == class_id) front_draw_callback2_add(draw_ship_glass, actor);
                }
            }
            actor->bounds_seq = 0xFF;
            moby_update_bounds(actor);
            if (actor->oclass == 0) {
                hero_003A6890.body_moby = actor;
                func_00381D68(actor, 1);
            }
            if (actor->oclass == 10) func_00381C90(actor);
        }
        if (D_001D4B60_003A6890 == 4 || skin_get() > 0) {
            struct Moby *moby;
            for (moby = moby_array_begin_003A6890; moby < D_001DA4A4_003A6890; moby++) {
                if (moby->state < 0xFE && moby->oclass == 0x50A) moby->mode_flags |= 1;
            }
        }
    }
    front_sound_update();
    lights_update();
    level_frame_count_update();
    return skipped;
}
/* localdecomp:end func_003A6890 */

extern CutscenePlayback cutscene_playback_003A6CC8;
extern struct CutsceneHeroMoby *cutscene_hero_moby;
extern void flush_cache_syscall(s32);
extern void wad_decompress(u8 *, u32);
extern struct CutsceneHeroMoby *moby_spawn(s32, s32);
/* localdecomp:start func_003A6CC8 */
extern void moby_init(struct CutsceneHeroMoby *, s32);
/* Unpacks the chunk just read and sets up its actors: reads the frame counts from the header,
   creates any actor moby not yet present (class 0 reuses `cutscene_hero_moby`, class 0x215 becomes the
   ship, 0xD54), and hooks up each actor's animation sequence and position keys. */
void load_cutscene_chunk(void) {
    s32 i;
    struct LoadCutsceneChunkRecord4 *chunk;
    s32 *record_offsets;
    u8 *record;
    u8 *key_positions;
    s32 class_id;
    struct Moby *actor;
    s32 sequence_slot;
    s32 j;
    flush_cache_syscall(0);
    wad_decompress((u8 *)cutscene_playback_003A6CC8.chunk_packed, (u32)cutscene_playback_003A6CC8.chunk_data);
    flush_cache_syscall(0);
    chunk = cutscene_playback_003A6CC8.chunk_data;
    cutscene_playback_003A6CC8.chunk_frame = 0;
    record_offsets = (s32 *)(chunk->unk_14);
    cutscene_playback_003A6CC8.length = chunk->unk_00;
    cutscene_playback_003A6CC8.voice_frame = chunk->unk_08;
    cutscene_playback_003A6CC8.actor_count = chunk->unk_0C;
    cutscene_playback_003A6CC8.camera_keys = (u8 *)chunk + chunk->unk_10;
    for (i = 0; i < cutscene_playback_003A6CC8.actor_count; i++) {
        record = (u8 *)chunk + *record_offsets++;
        class_id = *(s32 *)record;
        record += 0xC;
        actor = cutscene_playback_003A6CC8.actors[i];
        key_positions = (u8 *)chunk + *(s32 *)record;
        record += 4;
        if (class_id == 0x215) class_id = 0xD54;
        if (actor == 0) {
            if (class_id == 0) {
                actor = cutscene_hero_moby;
                moby_init(actor, 0);
            } else {
                actor = moby_spawn(class_id, 0x80);
            }
            actor->draw_dist = 0x1FF;
            actor->mode_flags |= 6;
            actor->lod_dist = 0xFF;
            actor->light = 0x20202000000000UL;
            actor->collision = 0;
            if (actor->pclass->metal_count != 0) {
                if (actor->oclass == 0xD54) actor->metal_dist = 0;
                else actor->metal_dist = 8;
            }
            sequence_slot = actor->pclass->seq_count;
            actor->pclass->seq_count = sequence_slot + 1;
            actor->prev_seq = sequence_slot;
            actor->cur_seq = sequence_slot;
            cutscene_playback_003A6CC8.actors[i] = actor;
            if (actor->oclass == 0xD54) cutscene_playback_003A6CC8.ship = actor;
        }
        actor->pvar = key_positions;
        ((void *)actor->pclass->sequences[actor->prev_seq]) = record;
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

extern CutscenePlayback cutscene_playback_003A6F28;
extern struct DiscToc disc_toc_003A6F28;
extern struct StreamState stream_state_003A6F28;
extern CutsceneOptionsView game_settings_003A6F28;
extern u32 movie_seen_flags[];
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
extern s32 front_screen_white_flash[1];
extern void fill_words(void *, s32, s32);
extern void fade_to_black(s32);
extern void stream_voice_request(s32, s32);
extern s32 sce_gs_sync_v(s32);
/* localdecomp:start func_003A6F28 */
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
    if (cutscene_id >= 0) { u32 *seen_word = &movie_seen_flags[(u32)cutscene_id >> 2]; *seen_word |= 1 << (cutscene_id & 0x1F); }
    slot = find_cutscene_slot(cutscene_id);
    if (slot < 0) return 0;
    fill_words(hero_item_slots, 0, 0x230);
    fill_words(&cutscene_playback_003A6F28, 0, 0x1E0);
    fill_words(D_001D9960, 0, 0x40);
    fill_words(D_001D98A0, 0, 0x40);
    fill_words(D_001E2240, 0, 0x40);
    fill_words(D_001E2240 + 0x40, 0, 0x40);
    fill_words(D_001D98E0, 0, 0x40);
    fill_words(D_001D9920, 0, 0x40);
    memory_top = free_memory_end[0];
    cutscene_playback_003A6F28.slot = slot;
    cutscene_playback_003A6F28.chunk_data = memory_top - 0x82000;
    cutscene_playback_003A6F28.chunk_packed = memory_top - 0x102000;
    D_001D5BC8 = 1.0f;
    D_001D5BCC = 0;
    cutscene_playback_003A6F28.frame = 0;
    cutscene_playback_003A6F28.chunk = 0;
    cutscene_playback_003A6F28.effect_buffer = memory_top - 0x90000;
    { s32 j; for (j = 0; j < 1; j++) { front_screen_black_fade_003A6F28[j] = 1.0f; front_screen_white_flash[j] = 0; } }
    game_mode = 2;
    front_letterbox_requested_003A6F28 = 1;
    front_letterbox_height_003A6F28 = 0x34;
    options = &game_settings_003A6F28;
    if (options->unk_06 != 0) {
        cutscene_playback_003A6F28.subtitles = 0;
        extra_buffer = cutscene_playback_003A6F28.effect_buffer + 0x8E000;
        extra_sectors = disc_toc_003A6F28.unk_1300[cutscene_playback_003A6F28.slot].extra_sectors;
        extra_sector = disc_toc_003A6F28.unk_1300[cutscene_playback_003A6F28.slot].extra_sector;
        if (extra_sectors > 0) {
            disc_read_start(extra_buffer, extra_sector + disc_toc_003A6F28.base_1284, extra_sectors);
            disc_read_update(1);
            cutscene_playback_003A6F28.subtitles = extra_buffer;
        }
    }
    if (stream_state_003A6F28.read_status != 0) {
        fade_to_black(5);
        disc_read_update(1);
        read_cutscene_chunk(0);
    } else {
        read_cutscene_chunk(0);
        fade_to_black(5);
    }
    if (stream_state_003A6F28.read_status != 0) disc_read_update(1);
    load_cutscene_chunk();
    init_cutscene_effect();
    stream_voice_request(cutscene_playback_003A6F28.slot + 4000, 0);
    while (stream_state_003A6F28.unk_76 != 0 || stream_state_003A6F28.unk_9E != 3 || stream_state_003A6F28.sound_id >= 7000) {
        front_sound_update();
        sce_gs_sync_v(0);
    }
    cutscene_playback_003A6F28.voice_frame = -3;
    stream_voice_play_preloaded();
    read_cutscene_chunk(1);
    for (i = 0; cutscene_playback_003A6F28.voice_frame < i; i--) sce_gs_sync_v(0);
    return 1;
}
/* localdecomp:end func_003A6F28 */

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
} S_3A1E48e;
extern StreamState stream_state_003A72A0;
extern u8 front_render_view_003A72A0[];
extern CutscenePlayback cutscene_playback_003A72A0;
extern struct Hero hero_003A72A0;
extern s32 front_letterbox_requested;
extern s32 front_letterbox_height;
extern s32 front_screen_black_fade[1];
extern void view_projection_setup();
extern void moby_remove(s32 p);
/* localdecomp:start func_003A72A0 */
extern s32 snd_Pump(void);
extern S_3A1E48e *D_001D9DD4_003A72A0[2];
/* Ends a real-time cutscene: stops its audio, waits for disc and sound work to finish, removes
   the actor mobys it created and resets the fade values. */
void unload_cutscene(void) {
    s32 i;
    if ((u16)(stream_state_003A72A0.channels[1].state - 6) >= 2) stream_state_003A72A0.channels[1].state = 5;
    if ((u16)(stream_state_003A72A0.channels[2].state - 6) >= 2) stream_state_003A72A0.channels[2].state = 5;
    fade_to_black(0xC);
    while (stream_state_003A72A0.channels[1].handle != 0 || stream_state_003A72A0.voice_request != -1 || stream_state_003A72A0.channels[2].handle != 0) {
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
        struct UnloadCutsceneRecord *q = (struct UnloadCutsceneRecord *)front_render_view_003A72A0;
        q->unk_B0 = 0.63f;
    }
    view_projection_setup();
    for (i = 0; i < cutscene_playback_003A72A0.actor_count; i++) {
        struct Moby *actor = cutscene_playback_003A72A0.actors[i];
        if (actor) {
            actor->pclass->seq_count--;
            actor->pclass->sequences[actor->pclass->seq_count] = 0;
            moby_remove((s32)actor);
            cutscene_playback_003A72A0.actors[i] = 0;
        }
    }
    {
        struct UnloadCutsceneRecord *q = (struct UnloadCutsceneRecord *)(&hero_003A72A0);
        if (q->unk_12A0) {
            moby_remove(q->unk_12A0);
            q->unk_12A0 = 0;
        }
    }
    if (D_001D9DD4_003A72A0[1]) D_001D9DD4_003A72A0[1]->unk_34 &= ~1;
}
/* localdecomp:end func_003A72A0 */

extern s32 update_cutscene();
extern void unload_cutscene();
/* localdecomp:start func_003A7480 */
extern CutscenePlayback cutscene_playback_3A7708;
extern struct Moby *moby_array_begin_3A7708;
extern s32 game_mode_003A7480;
extern s32 game_mode_pending_003A7480;
extern s32 front_draw_layer_mask;
extern s32 frame_counter_003A7480;
extern s32 loaded_vu1_program;
extern void packet_buffer_kick_003A7480();
extern void packet_buffer_swap_003A7480();
extern void gfx_queue_second_draw_env();
extern void gfx_queue_display_copy();
extern void gfx_put_draw_env();
extern void memcard_update_003A7480();
extern void view_matrices_update();
extern void anim_pose_slots_update();
extern void queue_frame_setup_003A7480();
extern void update_all_pads();
extern s32 update_cutscene_003A7480();
extern void queue_clear_packet();
extern void draw_frame();
extern void packet_wait_flags_003A7480();
extern void unload_cutscene_003A7480();
extern s32 load_cutscene_003A7480();
/* Loads and plays a whole real-time cutscene, running its own frame loop until the game state
   leaves 2, then unloads it. Returns 1 if the cutscene could not be loaded or the player skipped
   it, else 0. */
s32 play_cutscene(void) {
    struct Moby *list_head;
    struct Moby *actor;
    s32 i;
    s32 skipped;
    s32 next_state;
    if (load_cutscene_003A7480() == 0) return 1;
    list_head = moby_array_begin_3A7708;
    /* Chain the actors through +0x28 in front of the level's first moby. */
    for (i = 0; i < cutscene_playback_3A7708.actor_count; i++) {
        do { actor = (struct Moby *)cutscene_playback_3A7708.actors[i]; } while (0);
        if (actor != 0 && list_head != actor) {
            do { *(s32 *)&actor->next = (s32)list_head; list_head = actor; } while (0);
        }
    }
    game_mode_003A7480 = 2;
    do {
        packet_buffer_kick_003A7480();
        packet_buffer_swap_003A7480();
        gfx_queue_second_draw_env();
        gfx_queue_display_copy(1);
        gfx_put_draw_env();
        memcard_update_003A7480();
        view_matrices_update();
        anim_pose_slots_update();
        queue_frame_setup_003A7480();
        loaded_vu1_program = -1;
        update_all_pads();
        skipped = update_cutscene_003A7480();
        queue_clear_packet(0);
        front_draw_layer_mask = 0x131;
        draw_frame(0);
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

/* localdecomp:start func_003A7618 */
extern CutscenePlayback cutscene_playback_003A7618_003A7618;
extern u8 disc_toc_003A8C70[];
extern u8 movie_seen_flags_003A7618[];
extern u8 sound_slots_base_003A7618[];
extern u8 current_language[];
extern u8 disc_read_spindle_mode;
extern u8 game_vsync_callback[];
extern s32 free_memory_end_003A7618[];
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern s32 game_mode_003A7618;
extern s32 frame_counter_003A7618;
extern void stream_stop_all_003A7618(void);
extern s32 movie_table_index(s32);
extern void snd_queue_command_50_003A7618(s32, s32, s32, s32, s32);
extern void fade_to_black_003A7618(s32);
extern void packet_wait_flags_003A7618(s32);
extern s32 sce_gs_sync_v_003A7618(s32);
extern void queue_frame_setup_003A7618();
extern void fonts_upload_forward(void);
extern void packet_buffer_kick_003A7618();
extern void packet_buffer_swap_003A7618();
extern void flush_cache_syscall_003A7618(s32);
extern void sound_reset_003A7618(void);
extern long snd_CheckLoadInProgress_003A7A18(s32);
extern s32 cd_start_read(s32, s32, s32, void *);
extern void init_movie_buffers(s32, s32, s32, s32);
extern u32 movie_buffer_alloc(s32, u32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern void sceGsSyncVCallback(u8 *);
extern void packet_buffers_reset(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} UpdateCutsceneEntryOffsetView;

/* Plays full-screen movie movie_id from disc: marks it as seen, stops sound, reads its 16-sector
   side file (probably subtitles) if it has one, sets up the stream buffers and runs the movie
   player in the current language. Returns 1 if the player returns nonzero. */
s32 play_movie(s32 movie_id) {
    s32 movie_index;
    struct DiscToc2 *toc;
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
    front_vram_next_free = front_vram_free_start;
    one = 1;
    stream_stop_all_003A7618();
    game_mode_003A7618 = one;
    if (movie_id >= 0) {
        u32 *seen_word = (u32 *)(movie_seen_flags_003A7618 + (((u32)movie_id >> 2) << 2));
        *seen_word |= one << (movie_id & 0x1F);
    }
    movie_index = movie_table_index(movie_id);
    toc = disc_toc_003A8C70;
    movie_table = (s32)toc + 8;
    entry_offset = (movie_index * 4 + 2) << 2;
    sound_slots_base_003A7618[0x43] |= 8;
    movie_sector = *(s32 *)(entry_offset + movie_table) + toc->unk_04;
    movie_size = *(s32 *)&((UpdateCutsceneEntryOffsetView *)(disc_toc_003A8C70 + entry_offset))->unk_0C;
    cutscene_playback_003A7618_003A7618.subtitles = 0;
    cutscene_playback_003A7618_003A7618.frame = 0;
    snd_queue_command_50_003A7618(2, 0, 0, 0, 0);
    fade_to_black_003A7618(4);
    packet_wait_flags_003A7618(1);
    sce_gs_sync_v_003A7618(0);
    frame_counter_003A7618 = frame_counter_003A7618 + 1;
    queue_frame_setup_003A7618();
    fonts_upload_forward();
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
        read_mode[1] = disc_read_spindle_mode;
        read_mode[2] = 0;
        snd_CheckLoadInProgress_003A7A18(0);
        cd_start_read(*subtitle_sector + toc->unk_04, 0x10, subtitle_buffer, read_mode);
        snd_CheckLoadInProgress_003A7A18(0);
        cutscene_playback_003A7618_003A7618.subtitles = subtitle_buffer;
    } else {
        cutscene_playback_003A7618_003A7618.subtitles = 0;
    }
    cutscene_playback_003A7618_003A7618.frame = 0;
    init_movie_buffers(buffer_a, 0x2C0000, buffer_b, 0x1E0000);
    one = movie_play(movie_sector, movie_size, (s32 (*)(s32, s32))movie_buffer_alloc, current_language[0], 0) != 0;
    sce_gs_sync_v_003A7618(0);
    WaitGsPathsIdle(0, 0);
    sceGsSyncVCallback(game_vsync_callback);
    packet_buffers_reset();
    fade_to_black_003A7618(4);
    game_mode_003A7618 = 6;
    sound_slots_base_003A7618[0x43] |= 0x10;
    return one;
}
/* localdecomp:end func_003A7618 */

/* localdecomp:start func_003A78B8 */
extern u8 stream_state_003A78B8[];
extern LevelChangeSoundBanks sound_slots_base_003A78B8;
extern struct FrontRenderView front_render_view_003A78B8;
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
    struct FrontRenderView *fog;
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
        if (sound_slots_base_003A78B8.unk_90[i] != 0) {
            snd_queue_command_06(sound_slots_base_003A78B8.unk_90[i]);
            snd_queue_command_08();
            sound_def_table = 0;
            sound_slots_base_003A78B8.unk_90[i] = 0;
        }
    }
    fog = &front_render_view_003A78B8;
    fog->unk_258 = 0x10;
    fog->unk_250 = 0;
    fog->unk_254 = 0;
    fog->fog_near_dist = 0;
    fog->fog_far_dist = 524288.0f;
    fog->fog_near_int = 255.0f;
    fog->fog_far_int = 128.0f;
    fog_color_r = fog->unk_250;
    fog_color_g = fog->unk_254;
    fog_color_b = fog->unk_258;
    fog_near_distance = fog->fog_near_dist;
    fog_far_distance = fog->fog_far_dist;
    fog_near_intensity = fog->fog_near_int;
    fog_far_intensity = fog->fog_far_int;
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
__asm__(".extern D_001D5B94_003A7AF8, 16");
extern s32 game_mode_003A7AF8;
__asm__(".extern D_001D6EE0, 4");
extern s32 D_001D6EE0;
__asm__(".extern D_001D6EE4, 4");
extern s32 ship_glass_reflection_live;
__asm__(".extern D_001D6EE8, 4");
extern s32 ship_glass_blend_frames;
extern s16 ship_sequence_mode[];
extern struct FrontRenderCamera front_render_camera;
extern vu0_v4 front_published_camera;
extern ShipGlassVertex ship_glass_world_vertices[];
extern ShipGlassUv ship_glass_uvs[];
extern ShipGlassUv ship_glass_frozen_uvs[];
extern vu0_v4 ship_glass_vertices[];
extern vu0_v4 ship_glass_normals[];
extern ShipGlassIndex ship_glass_quads[][4];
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
    vu0_v4 matrix[4];
    vu0_v4 world_normal;
    vu0_v4 reflection;
    vu0_v4 view_dir;
    vu0_v4 *vertices;
    vu0_v4 *normals;
    ShipGlassIndex (*quads)[4];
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
    quad.unk_80 = 0xFF9000000260UL;
    quad.tex = texture;
    quad.unk_88 = 0x8000000044UL;
    quad.unk_70 = 0;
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

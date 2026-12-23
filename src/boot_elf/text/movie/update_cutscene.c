#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/update_cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void level_change(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
extern u8 sound_slots_base[];
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern s32 sound_stop_timeout;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void snd_queue_command_18(void);
extern s32 sce_gs_sync_v(s32);
extern void sound_records_reset_front(void);
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } S_3A0200;
extern S_3A0200 D_0022D430[];
extern s32 ship_part_mobys[];
extern void moby_remove(s32 p);
typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } O_3A02D8;
typedef struct { O_3A02D8 *f0; u8 pad[0x40]; } S_16C580_3A02D8;
extern S_16C580_3A02D8 D_0016C580_003A5AF8;
extern u32 ship_config;
extern s16 ship_body_classes[4];
extern s16 ship_single_part_class;
extern s16 ship_first_pair_class;
extern s16 ship_second_pair_class;
extern s16 ship_third_pair_class;
extern O_3A02D8 *moby_spawn_003A5AF8(s32, s32);
extern void ship_parts_remove_front(void);
typedef struct { u8 p0[0x20]; s16 f20; } S_16C580_3A0D58;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0D58;
extern S_16C580_3A0D58 D_16C580_003A6578;
extern f32 rand_angle(void);
extern void vec_jitter(f32 *v, f32 r);
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x38]; s32 f6C; } S_225780;
typedef struct { s32 v[0x53]; } E_160C40;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad2[0xB0]; E_160C40 e[1]; } S_160C40;
extern S_225780 moby_display_holder_003A6C08;
extern S_160C40 disc_toc_short;
extern s32 disc_read_start(s32, s32, s32);
extern s32 disc_read_update(s32);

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
extern CutsceneFrameState moby_display_holder_003A6C90;
extern CutsceneHeroLink hero_003A6C90;
extern f32 screen_fade_black_003A6C90;
extern s32 game_mode_pending_003A6C90;
extern CutscenePadButtons *hero_pad;
extern s32 D_00142690_003A6C90[];
extern s32 movie_play_flags;
extern s32 level_current;
extern s32 display_is_50hz_003A6C90[];
extern s16 disc_read_state[];
extern CutsceneActorPose *D_001DA008;
extern s32 D_001D4B60_003A6C90;
extern CutsceneSceneMoby *moby_table_start_003A6C90;
extern CutsceneSceneMoby *D_001DA4A4_003A6C90;
extern void front_reset_frame_draw_counts(void);
extern s32 stream_voice_play_preloaded(void);
extern void moby_anim_keys(CutsceneActorPose *);
extern void vec_scale(void *, void *, f32);
extern void update_ship_moby(CutsceneActorPose *, s32);
extern void front_draw_callback2_add(void (*)(), CutsceneActorPose *);
extern void moby_update_bounds(CutsceneActorPose *);
extern void func_00381C78(CutsceneActorPose *, s32);
extern void func_00381BA0(CutsceneActorPose *);
extern s32 skin_get(void);
extern void lights_update(void);
extern void load_cutscene_chunk(void);
extern s32 read_cutscene_chunk(s32);
extern s32 disc_read_update(s32);
extern void level_frame_count_update(void);
/* localdecomp:start func_003A6C90 */
#include "vu0.h"
extern f32 screen_fade_black_003A6C90_003A6C90[1];
extern void update_cutscene_effect(void);
extern s32 camera_track_apply(void);
extern void draw_ship_glass();
extern s32 front_sound_update(void);
/* Advances the running real-time cutscene by one frame: fades in, loads the next chunk when the
   current one runs out, poses every actor moby (positions are blended at half steps) and checks
   for a skip. Returns 1 when the player skips it. */
s32 update_cutscene(void) {
    s32 skipped;
    s32 finished;
    f32 fade;
    if (moby_display_holder_003A6C90.f60 != 0) return 0;
    if (!(moby_display_holder_003A6C90.f34 + 1 < moby_display_holder_003A6C90.f40)) {
        game_mode_pending_003A6C90 = 0;
        moby_display_holder_003A6C90.f60 = 1;
        return 0;
    }
    front_reset_frame_draw_counts();
    update_cutscene_effect();
    fade = screen_fade_black_003A6C90_003A6C90[0] - 0.34f;
    moby_display_holder_003A6C90.f38++;
    moby_display_holder_003A6C90.f34++;
    screen_fade_black_003A6C90_003A6C90[0] = fade;
    if (fade < 0.0f) screen_fade_black_003A6C90_003A6C90[0] = 0.0f;
    if (!(moby_display_holder_003A6C90.f34 < moby_display_holder_003A6C90.f48)) stream_voice_play_preloaded();
    skipped = 0;
    finished = !(moby_display_holder_003A6C90.f34 < moby_display_holder_003A6C90.f40);
    if (moby_display_holder_003A6C90.f34 >= 0xF && screen_fade_black_003A6C90_003A6C90[0] == 0.0f) {
        if (((D_00142690_003A6C90[0] & 0xFFFF0000) != 0 || movie_play_flags != 0 || level_current <= 0)
            && (((long)hero_pad->f1A0 >> 32) & 0x800)) {
            skipped = 1;
        } else if ((hero_pad->f1A0 & 0x8000000000FUL) == 0x8000000000FUL) {
            skipped = 1;
        }
    }
    if (skipped != 0 || finished) {
        moby_display_holder_003A6C90.f60 = 1;
        game_mode_pending_003A6C90 = 0;
    } else {
        s32 i;
        s32 full_blend;
        s32 chunk_frames = display_is_50hz_003A6C90[0] ? 0x50 : 0x60;
        if (moby_display_holder_003A6C90.f38 >= chunk_frames) {
            moby_display_holder_003A6C90.f3C++;
            if (disc_read_state[0] != 0) disc_read_update(1);
            load_cutscene_chunk();
            read_cutscene_chunk(moby_display_holder_003A6C90.f3C + 1);
        }
        /* Each actor position is blended between two keys; the game advances one key every two
           frames. */
        full_blend = camera_track_apply();
        for (i = 0; i < moby_display_holder_003A6C90.f44; i++) {
            CutsceneActorPose *actor = moby_display_holder_003A6C90.f1A0[i];
            s32 key = moby_display_holder_003A6C90.f38 >> 1;
            u8 *key_positions;
            V4_3A1438 point_a, point_b;
            actor->f41 = key + 1;
            actor->f40 = key;
            moby_anim_keys(actor);
            actor->f44 = (f32)(moby_display_holder_003A6C90.f38 & 1) * 0.5f;
            if (full_blend != 0 && (moby_display_holder_003A6C90.f38 & 1)) actor->f44 = 1.0f;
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
                hero_003A6C90.f25C0 = actor;
                func_00381C78(actor, 1);
            }
            if (actor->fAA == 10) func_00381BA0(actor);
        }
        if (D_001D4B60_003A6C90 == 4 || skin_get() > 0) {
            CutsceneSceneMoby *moby;
            for (moby = moby_table_start_003A6C90; moby < D_001DA4A4_003A6C90; moby++) {
                if (moby->f20 < 0xFE && moby->fAA == 0x50A) moby->f34 |= 1;
            }
        }
    }
    front_sound_update();
    lights_update();
    level_frame_count_update();
    return skipped;
}
/* localdecomp:end func_003A6C90 */

typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } T_3A1870;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } E_3A1870;
typedef struct {
    u8 pad[0x24]; T_3A1870 *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} O_3A1870;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; O_3A1870 *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; O_3A1870 *f1A0[1];
} S_225780_3A1870;
/* localdecomp:start func_003A70C8 */
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } CutsceneActorClass;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } CutsceneAnimSequence;
typedef struct {
    u8 pad[0x24]; CutsceneActorClass *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} CutsceneSpawnMoby;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; CutsceneSpawnMoby *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; CutsceneSpawnMoby *f1A0[1];
} CutsceneChunkState;
extern CutsceneChunkState moby_display_holder_003A6F50;
extern CutsceneSpawnMoby *cutscene_class0_moby;
extern void flush_cache_syscall(s32);
extern void wad_decompress(u8 *, u32);
extern void moby_init(CutsceneSpawnMoby *, s32);
extern CutsceneSpawnMoby *moby_spawn_003A6F50(s32, s32);
/* Unpacks the chunk just read and sets up its actors: reads the frame counts from the header,
   creates any actor moby not yet present (class 0 reuses `cutscene_class0_moby`, class 0x215 becomes the
   ship, 0xD54), and hooks up each actor's animation sequence and position keys. */
void load_cutscene_chunk(void) {
    s32 i;
    u8 *chunk;
    s32 *record_offsets;
    u8 *record;
    u8 *key_positions;
    s32 class_id;
    CutsceneSpawnMoby *actor;
    s32 sequence_slot;
    s32 j;
    flush_cache_syscall(0);
    wad_decompress((u8 *)moby_display_holder_003A6F50.f6C, (u32)moby_display_holder_003A6F50.f68);
    flush_cache_syscall(0);
    chunk = moby_display_holder_003A6F50.f68;
    moby_display_holder_003A6F50.f38 = 0;
    record_offsets = (s32 *)(chunk + 0x14);
    moby_display_holder_003A6F50.f40 = *(u16 *)(chunk + 0);
    moby_display_holder_003A6F50.f48 = *(u16 *)(chunk + 8);
    moby_display_holder_003A6F50.f44 = *(u16 *)(chunk + 0xC);
    moby_display_holder_003A6F50.f64 = chunk + *(s32 *)(chunk + 0x10);
    for (i = 0; i < moby_display_holder_003A6F50.f44; i++) {
        record = chunk + *record_offsets++;
        class_id = *(s32 *)record;
        record += 0xC;
        actor = moby_display_holder_003A6F50.f1A0[i];
        key_positions = chunk + *(s32 *)record;
        record += 4;
        if (class_id == 0x215) class_id = 0xD54;
        if (actor == 0) {
            if (class_id == 0) {
                actor = cutscene_class0_moby;
                moby_init(actor, 0);
            } else {
                actor = moby_spawn_003A6F50(class_id, 0x80);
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
            moby_display_holder_003A6F50.f1A0[i] = actor;
            if (actor->fAA == 0xD54) moby_display_holder_003A6F50.f54 = actor;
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
/* localdecomp:end func_003A70C8 */

/* PAL candidate for `find_cutscene_slot` (boot_elf, file 3A6C90.c).
   The C body is the US draft: it already produces retail's exact instruction
   sequence.  Only the address of the table differs: retail reaches
   `cutscene_realtime_ids` through $gp (addiu $a1, $gp, -0x59B8), while Ps2EeAs (this file's
   @ps2as assembler) expands gcc's `la` macro to lui/addiu unless it already
   knows the symbol is small.  The size hint below tells it, before the use;
   it declares a size only and creates no storage. */

/* localdecomp:start func_003A72F8 */
__asm__(".extern D_001D6EF8, 8");
extern s32 cutscene_realtime_ids[2];
/* Returns the slot (0 or 1) of the given id in the table of real-time cutscenes, or -1 if it is
   not one of them. */
s32 find_cutscene_slot(s32 cutscene_id) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (cutscene_realtime_ids[i] == cutscene_id) return i;
    }
    return -1;
}
/* localdecomp:end func_003A72F8 */

typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[4]; s32 f3C; u8 pad40[8]; s16 f48; u8 pad4A[2]; s32 f4C;
    u8 pad50[8]; s32 f58; u8 pad5C[0x68 - 0x5C]; s32 f68; s32 f6C; u8 pad70[0x1E0 - 0x70];
} CutsceneLoadState;
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad10[0x14C - 0x10]; } CutsceneTocEntry;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x1300 - 0x1288]; CutsceneTocEntry r[1]; } CutsceneTocView;
typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } CutsceneAudioState;
typedef struct { u8 pad[6]; u8 f6; u8 pad7[9]; } CutsceneOptionsView;
extern CutsceneLoadState moby_display_holder_003A7328;
extern CutsceneTocView disc_toc_003A7328;
extern CutsceneAudioState sound_stream_state_003A7328;
extern CutsceneOptionsView display_is_50hz_003A7328;
extern u32 popup_seen_bits_short[];
extern s32 memory_top_address[];
extern u8 hero_item_slots[];
extern u8 D_001D9960[8];
extern u8 D_001D98A0[8];
extern u8 D_001E2240[];
extern u8 D_001D98E0[8];
extern u8 D_001D9920[8];
extern f32 cutscene_camera_fov_scale;
extern s32 cutscene_camera_pull_back;
extern s32 game_mode;
extern s32 letterbox_active_003A7328;
extern s32 letterbox_height_003A7328;
extern f32 screen_fade_black_003A7328[1];
extern s32 screen_fade_white[1];
extern void fill_words(void *, s32, s32);
extern s32 find_cutscene_slot(s32);
extern void fade_to_black(s32);
extern s32 read_cutscene_chunk(s32);
extern void load_cutscene_chunk(void);
extern void init_cutscene_effect(void);
extern void stream_voice_request(s32, s32);
extern s32 sce_gs_sync_v(s32);
extern s32 stream_voice_play_preloaded(void);
/* localdecomp:start func_003A7328 */
/* from the US decomp's func_003A71B0 (nonmatching/boot_elf draft) */
extern s32 front_sound_update(void);
__asm__(".extern D_001D9BE0_003A7328, 4");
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
    if (cutscene_id >= 0) { u32 *seen_word = &popup_seen_bits_short[(u32)cutscene_id >> 2]; *seen_word |= 1 << (cutscene_id & 0x1F); }
    slot = find_cutscene_slot(cutscene_id);
    if (slot < 0) return 0;
    fill_words(hero_item_slots, 0, 0x230);
    fill_words(&moby_display_holder_003A7328, 0, 0x1E0);
    fill_words(D_001D9960, 0, 0x40);
    fill_words(D_001D98A0, 0, 0x40);
    fill_words(D_001E2240, 0, 0x40);
    fill_words(D_001E2240 + 0x40, 0, 0x40);
    fill_words(D_001D98E0, 0, 0x40);
    fill_words(D_001D9920, 0, 0x40);
    memory_top = memory_top_address[0];
    moby_display_holder_003A7328.f30 = slot;
    moby_display_holder_003A7328.f68 = memory_top - 0x82000;
    moby_display_holder_003A7328.f6C = memory_top - 0x102000;
    cutscene_camera_fov_scale = 1.0f;
    cutscene_camera_pull_back = 0;
    moby_display_holder_003A7328.f34 = 0;
    moby_display_holder_003A7328.f3C = 0;
    moby_display_holder_003A7328.f58 = memory_top - 0x90000;
    { s32 j; for (j = 0; j < 1; j++) { screen_fade_black_003A7328[j] = 1.0f; screen_fade_white[j] = 0; } }
    game_mode = 2;
    letterbox_active_003A7328 = 1;
    letterbox_height_003A7328 = 0x34;
    options = &display_is_50hz_003A7328;
    if (options->f6 != 0) {
        moby_display_holder_003A7328.f4C = 0;
        extra_buffer = moby_display_holder_003A7328.f58 + 0x8E000;
        extra_sectors = disc_toc_003A7328.r[moby_display_holder_003A7328.f30].fC;
        extra_sector = disc_toc_003A7328.r[moby_display_holder_003A7328.f30].f8;
        if (extra_sectors > 0) {
            disc_read_start(extra_buffer, extra_sector + disc_toc_003A7328.f1284, extra_sectors);
            disc_read_update(1);
            moby_display_holder_003A7328.f4C = extra_buffer;
        }
    }
    if (sound_stream_state_003A7328.f4 != 0) {
        fade_to_black(5);
        disc_read_update(1);
        read_cutscene_chunk(0);
    } else {
        read_cutscene_chunk(0);
        fade_to_black(5);
    }
    if (sound_stream_state_003A7328.f4 != 0) disc_read_update(1);
    load_cutscene_chunk();
    init_cutscene_effect();
    stream_voice_request(moby_display_holder_003A7328.f30 + 4000, 0);
    while (sound_stream_state_003A7328.f76 != 0 || sound_stream_state_003A7328.f9E != 3 || sound_stream_state_003A7328.f98 >= 7000) {
        front_sound_update();
        sce_gs_sync_v(0);
    }
    moby_display_holder_003A7328.f48 = -3;
    stream_voice_play_preloaded();
    read_cutscene_chunk(1);
    for (i = 0; moby_display_holder_003A7328.f48 < i; i--) sce_gs_sync_v(0);
    return 1;
}
/* localdecomp:end func_003A7328 */

typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[6]; u16 f76; u8 p78[0x1C]; s32 f94; u8 p98[6]; u16 f9E; } CutsceneStreamShutdown;
typedef struct { u8 p0[0xC]; u8 bC; u8 pD[0x3B]; s32 f48[1]; } CutsceneActorSequences;
typedef struct { u8 p0[0x24]; CutsceneActorSequences *f24; } CutsceneActorRef;
typedef struct { u8 p0[0x44]; s16 n44; u8 p46[0x15A]; CutsceneActorRef *e[1]; } CutsceneActorList;
typedef struct { u8 p0[0x34]; u16 h34; } S_3A1E48e;
extern CutsceneStreamShutdown sound_stream_state_003A76A0;
extern u8 render_view_state_003A76A0[];
extern CutsceneActorList moby_display_holder_003A76A0;
extern u8 hero_003A76A0[];
extern S_3A1E48e *D_001D9DD8;
extern s32 letterbox_active;
extern s32 letterbox_height;
extern s32 screen_fade_black[1];
extern void fade_to_black(s32);
extern s32 sce_gs_sync_v(s32);
extern void snd_Pump_003A76A0(void);
extern void view_projection_setup();
extern void moby_remove(s32 p);
/* localdecomp:start func_003A76A0 */
/* Same source as its frontbin twin func_003A72A0, in src/frontbin/3A6890.c. */
extern S_3A1E48e *D_001D9DD4_003A76A0[2];
/* Ends a real-time cutscene: stops its audio, waits for disc and sound work to finish, removes
   the actor mobys it created and resets the fade values. */
void unload_cutscene(void) {
    s32 i;
    if ((u16)(sound_stream_state_003A76A0.f76 - 6) >= 2) sound_stream_state_003A76A0.f76 = 5;
    if ((u16)(sound_stream_state_003A76A0.f9E - 6) >= 2) sound_stream_state_003A76A0.f9E = 5;
    fade_to_black(0xC);
    while (sound_stream_state_003A76A0.f6C != 0 || sound_stream_state_003A76A0.f24 != -1 || sound_stream_state_003A76A0.f94 != 0) {
        front_sound_update();
        sce_gs_sync_v(0);
    }
    while (snd_Pump() != 0) {
    }
    {
        s32 j;
        letterbox_active = 0;
        letterbox_height = 0;
        for (j = 0; j >= 0; j--) screen_fade_black[j] = 0;
    }
    {
        u8 *q = render_view_state_003A76A0;
        *(f32 *)(q + 0xB0) = 0.63f;
    }
    view_projection_setup();
    for (i = 0; i < moby_display_holder_003A76A0.n44; i++) {
        CutsceneActorRef *actor = moby_display_holder_003A76A0.e[i];
        if (actor) {
            actor->f24->bC--;
            actor->f24->f48[actor->f24->bC] = 0;
            moby_remove((s32)actor);
            moby_display_holder_003A76A0.e[i] = 0;
        }
    }
    {
        u8 *q = hero_003A76A0;
        if (*(s32 *)(q + 0x12A0)) {
            moby_remove(*(s32 *)(q + 0x12A0));
            *(s32 *)(q + 0x12A0) = 0;
        }
    }
    if (D_001D9DD4_003A76A0[1]) D_001D9DD4_003A76A0[1]->h34 &= ~1;
}
/* localdecomp:end func_003A76A0 */

/* PAL candidate for `play_cutscene` (boot_elf): the US draft
   (rac3-uya-decomp func_003A7708) with the missing declaration of
   `load_cutscene_003A7880` added, so it builds with the flags of
   src/boot_elf/text/3A6C90.c. */

/* localdecomp:start func_003A7880 */
typedef struct { u8 pad[0x44]; s16 h44; u8 pad2[0x15A]; s32 tbl[1]; } CutsceneActorTable;
typedef struct { u8 pad[0x28]; s32 f28; } CutsceneActorLink;
extern CutsceneActorTable moby_display_holder_3A7708;
extern CutsceneActorLink *moby_table_start_3A7708;
extern s32 game_mode;
extern s32 game_mode_pending;
extern s32 draw_layer_flags;
extern s32 frame_counter_total;
extern s32 vu1_loaded_program;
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
extern void packet_wait_flags();
extern void unload_cutscene();
extern s32 load_cutscene_003A7880();
/* Loads and plays a whole real-time cutscene, running its own frame loop until the game state
   leaves 2, then unloads it. Returns 1 if the cutscene could not be loaded or the player skipped
   it, else 0. */
s32 play_cutscene(void) {
    CutsceneActorLink *list_head;
    CutsceneActorLink *actor;
    s32 i;
    s32 skipped;
    s32 next_state;
    if (load_cutscene_003A7880() == 0) return 1;
    list_head = moby_table_start_3A7708;
    /* Chain the actors through +0x28 in front of the level's first moby. */
    for (i = 0; i < moby_display_holder_3A7708.h44; i++) {
        do { actor = (CutsceneActorLink *)moby_display_holder_3A7708.tbl[i]; } while (0);
        if (actor != 0 && list_head != actor) {
            do { actor->f28 = (s32)list_head; list_head = actor; } while (0);
        }
    }
    game_mode = 2;
    do {
        packet_buffer_kick();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        gfx_queue_display_copy(1);
        gfx_put_draw_env();
        memcard_update();
        view_matrices_update();
        anim_pose_slots_update();
        queue_frame_setup();
        vu1_loaded_program = -1;
        update_all_pads();
        skipped = update_cutscene();
        queue_clear_packet(0);
        draw_layer_flags = 0x131;
        draw_frame(0);
        next_state = game_mode_pending;
        if (next_state != -2) {
            game_mode = next_state;
            game_mode_pending = -2;
        }
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter_total = frame_counter_total + 1;
    } while (game_mode == 2);
    game_mode = 0;
    unload_cutscene();
    return skipped;
}
/* localdecomp:end func_003A7880 */

/* localdecomp:start func_003A7A18 */
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } MoviePlaybackState;
extern MoviePlaybackState moby_display_holder_003A7A18;
extern u8 disc_toc_003A8C70[];
extern u8 popup_seen_bits[];
extern u8 sound_slots_base[];
extern u8 movie_language[];
extern u8 disc_read_spindle_mode;
extern u8 game_vsync_callback[];
extern s32 memory_top_address[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern s32 game_mode;
extern s32 frame_counter_total;
extern void stream_stop_all(void);
extern s32 movie_table_index(s32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void fade_to_black(s32);
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void queue_frame_setup();
extern void fonts_upload_forward(void);
extern void packet_buffer_kick();
extern void packet_buffer_swap();
extern void flush_cache_syscall(s32);
extern void sound_reset(void);
extern long snd_CheckLoadInProgress(s32);
extern s32 cd_start_read(s32, s32, s32, void *);
extern void init_movie_buffers(s32, s32, s32, s32);
extern u32 movie_buffer_alloc(s32, u32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern void sceGsSyncVCallback(u8 *);
extern void packet_buffers_reset(void);
/* Plays full-screen movie movie_id from disc: marks it as seen, stops sound, reads its 16-sector
   side file (probably subtitles) if it has one, sets up the stream buffers and runs the movie
   player in the current language. Returns 1 if the player returns nonzero. */
s32 play_movie(s32 movie_id) {
    s32 movie_index;
    u8 *disc_toc;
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
    vram_alloc_ptr = vram_alloc_base;
    one = 1;
    stream_stop_all();
    game_mode = one;
    if (movie_id >= 0) {
        u32 *seen_word = (u32 *)(popup_seen_bits + (((u32)movie_id >> 2) << 2));
        *seen_word |= one << (movie_id & 0x1F);
    }
    movie_index = movie_table_index(movie_id);
    disc_toc = disc_toc_003A8C70;
    movie_table = (s32)disc_toc + 8;
    entry_offset = (movie_index * 4 + 2) << 2;
    sound_slots_base[0x43] |= 8;
    movie_sector = *(s32 *)(entry_offset + movie_table) + *(s32 *)(disc_toc + 4);
    movie_size = *(s32 *)(disc_toc_003A8C70 + entry_offset + 0xC);
    moby_display_holder_003A7A18.f4C = 0;
    moby_display_holder_003A7A18.f34 = 0;
    snd_queue_command_50(2, 0, 0, 0, 0);
    fade_to_black(4);
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter_total = frame_counter_total + 1;
    queue_frame_setup();
    fonts_upload_forward();
    packet_buffer_kick();
    packet_buffer_swap();
    flush_cache_syscall(0);
    sound_reset();
    stream_stop_all();
    flush_cache_syscall(0);
    sound_reset();
    stream_stop_all();
    snd_CheckLoadInProgress(0);
    subtitle_sector = (s32 *)((movie_index << 4) + movie_table);
    buffer_a = memory_top_address[0] - 0x2C0000;
    buffer_b = buffer_a - 0x1E0000;
    subtitle_buffer = buffer_b - 0x8000;
    if (*subtitle_sector != 0) {
        read_mode[0] = 100;
        read_mode[1] = disc_read_spindle_mode;
        read_mode[2] = 0;
        snd_CheckLoadInProgress(0);
        cd_start_read(*subtitle_sector + *(s32 *)(disc_toc + 4), 0x10, subtitle_buffer, read_mode);
        snd_CheckLoadInProgress(0);
        moby_display_holder_003A7A18.f4C = subtitle_buffer;
    } else {
        moby_display_holder_003A7A18.f4C = 0;
    }
    moby_display_holder_003A7A18.f34 = 0;
    init_movie_buffers(buffer_a, 0x2C0000, buffer_b, 0x1E0000);
    one = movie_play(movie_sector, movie_size, (s32 (*)(s32, s32))movie_buffer_alloc, movie_language[0], 0) != 0;
    sce_gs_sync_v(0);
    WaitGsPathsIdle(0, 0);
    sceGsSyncVCallback(game_vsync_callback);
    packet_buffers_reset();
    fade_to_black(4);
    game_mode = 6;
    sound_slots_base[0x43] |= 0x10;
    return one;
}
/* localdecomp:end func_003A7A18 */

/* localdecomp:start func_003A7CB8 */
extern s32 level_pending;
extern s32 transition_load_progress;
extern s32 sound_def_table;
extern s32 level_current;
extern u8 sound_stream_state_003A7CB8[];
extern u8 render_view_state_003A7CB8[];
extern u8 level_toc_buffer[];
typedef struct { u8 pad[0x90]; s32 slot[6]; } LevelEntrySoundSlots;
extern LevelEntrySoundSlots sound_slots_base_003A7CB8;
__asm__(".extern D_001A30B0_003A7CB8, 16");

extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 level_switch(void);
extern void fade_to_black(s32);
extern void flush_cache_syscall(s32);
extern void snd_queue_command_50(s32,s32,s32,s32,s32);
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void snd_queue_command_06(s32);
extern void snd_queue_command_08(void);
extern void gfx_set_fill_color(s32,long,long);
extern void func_0013D310(s32,void *);
extern s32 sce_gs_sync_v(s32);
extern void memcard_update();
extern void save_card_run_state(void);
extern s32 transition_load_step(void);
extern void CdSetReadCallback(s32);
extern long snd_CheckLoadInProgress(s32);
extern void remove_packet_dma_handlers(void);
/* Switches to the pending level (`level_pending`), unless `level_switch` returns nonzero: stops sound
   and the six sound slots, resets what are probably the fog settings, loads the level's table of
   contents and runs the loading loop until it reports done. */
void level_change(void)
{
    s32 i;
    u8 *settings;
    if (level_switch()) return;
    fade_to_black(5);
    transition_load_progress=0;
    level_current=level_pending;
    flush_cache_syscall(0);
    snd_queue_command_50(2,0,0,0,0);
    func_13CA28();
    snd_Pump();
    sound_reset();
    stream_stop_all();
    sound_stream_state_003A7CB8[7]=1;
    for(i=0;i<6;i++) {
        if (sound_slots_base_003A7CB8.slot[i]) {
            snd_queue_command_06(sound_slots_base_003A7CB8.slot[i]);
            snd_queue_command_08();
            sound_def_table=0;
            sound_slots_base_003A7CB8.slot[i]=0;
        }
    }
    settings=render_view_state_003A7CB8;
    *(s32 *)(settings+0x258)=16;
    *(s32 *)(settings+0x250)=0;
    *(s32 *)(settings+0x254)=0;
    *(s32 *)(settings+0x228)=0;
    *(f32 *)(settings+0x22c)=524288.0f;
    *(f32 *)(settings+0x238)=255.0f;
    *(f32 *)(settings+0x23c)=128.0f;
    fog_color_r=settings[0x250];
    fog_color_g=settings[0x254];
    fog_color_b=settings[0x258];
    fog_near_distance=*(f32 *)(settings+0x228);
    fog_far_distance=524288.0f;
    fog_near_intensity=255.0f;
    fog_far_intensity=128.0f;
    gfx_set_fill_color(0,0,0);
    func_0013D310(level_current,level_toc_buffer);
    sound_stream_state_003A7CB8[7]=1;
    do {
        flush_cache_syscall(0);
        sce_gs_sync_v(0);
        memcard_update();
        save_card_run_state();
    } while(!transition_load_step());
    flush_cache_syscall(0);
    sce_gs_sync_v(0);
    memcard_update();
    save_card_run_state();
    while(snd_Pump()) {}
    snd_queue_command_08();
    CdSetReadCallback(0);
    snd_CheckLoadInProgress(0);
    snd_CheckLoadInProgress(0);
    sound_stream_state_003A7CB8[7]=0;
    remove_packet_dma_handlers();
}
/* localdecomp:end func_003A7CB8 */

/* localdecomp:start func_003A7EF8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A7EF8;
typedef union { u128_t q; V_003A7EF8 v; } ShipGlassVertex;
typedef struct { f32 u, v; } ShipGlassUv;
typedef struct { ShipGlassVertex v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } ShipGlassQuad;
typedef struct { s16 i; s16 pad; } ShipGlassIndex;
typedef struct { u8 pad[0x140]; f32 x, y; } ShipGlassCamera;
typedef struct { u8 pad[0x10]; f32 x, y; } ShipGlassOwner;
__asm__(".extern D_001D5B94_003A7EF8, 16");
extern s32 game_mode_003A7EF8;
__asm__(".extern D_001D6EE0, 4");
extern s32 ship_glass_refresh_state;
__asm__(".extern D_001D6EE4, 4");
extern s32 ship_glass_was_live;
__asm__(".extern D_001D6EE8, 4");
extern s32 ship_glass_blend_timer;
extern s16 ship_sequence_mode[];
extern ShipGlassCamera view_matrices;
extern V_003A7EF8 camera_eye_position;
extern ShipGlassVertex ship_glass_world_vertices[];
extern ShipGlassUv ship_glass_uvs[];
extern ShipGlassUv ship_glass_frozen_uvs[];
extern V_003A7EF8 ship_glass_model_vertices[];
extern V_003A7EF8 ship_glass_model_normals[];
extern ShipGlassIndex ship_glass_quad_indices[][4];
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
    V_003A7EF8 matrix[4];
    V_003A7EF8 world_normal;
    V_003A7EF8 reflection;
    V_003A7EF8 view_dir;
    V_003A7EF8 *vertices;
    V_003A7EF8 *normals;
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
    vertices = ship_glass_model_vertices;
    normals = ship_glass_model_normals;
    quads = ship_glass_quad_indices;
    texture = fx_tex0(0x15);
    color = 0x3CA5A281;
    if (game_mode_003A7EF8 == 2) color = 0x28A5A281;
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
    if (game_mode_003A7EF8 == 0 || game_mode_003A7EF8 == 2) {
        if (fabs_asm(view_matrices.x - ((ShipGlassOwner *)ship)->x) < 16.0f
            && fabs_asm(view_matrices.y - ((ShipGlassOwner *)ship)->y) < 16.0f) live_reflection = 1;
    } else {
        live_reflection = 1;
    }
    if (game_mode == 6 && ship_sequence_mode[0] == 2) live_reflection = 0;
    if (live_reflection || ship_glass_refresh_state == 1) {
        ship_glass_was_live = 1;
        timer_tick(&ship_glass_blend_timer);
        blend = (f32)ship_glass_blend_timer / 50.0f;
        for (i = 0; i < vertex_count; i++) {
            vec4_transform(&ship_glass_world_vertices[i], &vertices[i], matrix);
            vec_sub_ab(&view_dir, &ship_glass_world_vertices[i], &camera_eye_position);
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
            if (ship_glass_refresh_state == 1 || ship_glass_blend_timer == 0) {
                ship_glass_uvs[i].u = reflection.x / sphere_scale + 0.5f;
                ship_glass_uvs[i].v = reflection.y / sphere_scale + 0.5f;
            } else {
                u = reflection.x / sphere_scale + 0.5f;
                ship_glass_uvs[i].u = u + (ship_glass_frozen_uvs[i].u - u) * blend;
                u = reflection.y / sphere_scale + 0.5f;
                ship_glass_uvs[i].v = u + (ship_glass_frozen_uvs[i].v - u) * blend;
            }
        }
        if (ship_glass_refresh_state == 1) ship_glass_refresh_state = 2;
    } else {
        if (ship_glass_was_live == 1) {
            ship_glass_was_live = 0;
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
        ship_glass_blend_timer = 50;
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
/* localdecomp:end func_003A7EF8 */

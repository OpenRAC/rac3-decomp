#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/particles/update_particles.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void func_003A8900(void);
extern s32 queue_buffer_upload();
extern void update_particles(s32, s32);
extern s32 movie_table_index(s32);
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
extern u8 sound_slots_base[];
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern s32 sound_stop_timeout;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern s32 snd_queue_command_18(void);
extern s32 sce_gs_sync_v(s32);
extern void sound_records_reset_front(void);
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } SoundRecord;
extern SoundRecord D_0022D430[];
extern s32 ship_part_mobys[];
extern void moby_remove(s32 p);
typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } ShipPartMoby;
typedef struct { ShipPartMoby *f0; u8 pad[0x40]; } S_16C580_3A02D8;
extern S_16C580_3A02D8 D_0016C580_003A5AF8;
extern u32 ship_config;
extern s16 ship_body_classes[4];
extern s16 ship_single_part_class;
extern s16 ship_first_pair_class;
extern s16 ship_second_pair_class;
extern s16 ship_third_pair_class;
extern ShipPartMoby *moby_spawn_003A5AF8(s32, s32);
extern void ship_parts_remove_front(void);
typedef struct { u8 p0[0x20]; s16 f20; } S_16C580_3A0D58;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0D58;
extern S_16C580_3A0D58 D_16C580_003A6578;
extern f32 rand_angle(void);
extern void vec_jitter(f32 *v, f32 r);
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x38]; s32 f6C; } CutsceneReadState;
typedef struct { s32 v[0x53]; } CutsceneChunkSectors;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad2[0xB0]; CutsceneChunkSectors e[1]; } CutsceneChunkToc;
extern CutsceneReadState moby_display_holder_003A6C08;
extern CutsceneChunkToc disc_toc;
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
extern void vec_scale_003A6C90(void *, void *, f32);
extern void update_ship_moby(CutsceneActorPose *, s32);
extern void front_draw_callback2_add(void (*)(), CutsceneActorPose *);
extern void moby_update_bounds(CutsceneActorPose *);
extern s32 func_00381C78(CutsceneActorPose *, s32);
extern s32 func_00381BA0(CutsceneActorPose *);
extern s32 skin_get(void);
extern void lights_update(void);
extern void load_cutscene_chunk(void);
extern s32 read_cutscene_chunk(s32);
extern s32 disc_read_update(s32);
extern void level_frame_count_update(void);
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
extern CutsceneChunkState moby_display_holder_003A70C8;
extern CutsceneActorSetup *cutscene_class0_moby;
extern void flush_cache_syscall(s32);
extern void wad_decompress(u8 *, u32);
extern CutsceneActorSetup *moby_spawn_003A70C8(s32, s32);
extern s32 cutscene_realtime_ids[2];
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
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[6]; u16 f76; u8 p78[0x1C]; s32 f94; u8 p98[6]; u16 f9E; } CutsceneStreamShutdown;
typedef struct { u8 p0[0xC]; u8 bC; u8 pD[0x3B]; s32 f48[1]; } CutsceneActorSequences;
typedef struct { u8 p0[0x24]; CutsceneActorSequences *f24; } CutsceneActorRef;
typedef struct { u8 p0[0x44]; s16 n44; u8 p46[0x15A]; CutsceneActorRef *e[1]; } CutsceneActorList;
typedef struct { u8 p0[0x34]; u16 h34; } S_3A1E48e;
extern CutsceneStreamShutdown sound_stream_state_003A76A0;
extern u8 render_view_state[];
extern CutsceneActorList moby_display_holder_003A76A0;
extern u8 hero_003A76A0[];
extern S_3A1E48e *D_001D9DD8;
extern s32 letterbox_active;
extern s32 letterbox_height;
extern s32 screen_fade_black[1];
extern void fade_to_black(s32);
extern s32 sce_gs_sync_v(s32);
extern s32 snd_Pump_003A76A0(void);
extern void view_projection_setup();
extern void moby_remove(s32 p);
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
extern s32 snd_queue_command_50(s32, s32, s32, s32, s32);
extern void fade_to_black(s32);
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void queue_frame_setup();
extern void fonts_upload_forward(void);
extern void packet_buffer_kick();
extern void packet_buffer_swap();
extern void flush_cache_syscall(s32);
extern void sound_reset(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 cd_start_read(s32, s32, s32, void *);
extern void init_movie_buffers(s32, s32, s32, s32);
extern u32 movie_buffer_alloc(s32, u32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern s32 sceGsSyncVCallback(u8 *);
extern void packet_buffers_reset(void);
typedef struct { u8 pad[0x20]; void *p20; u8 pad2[0x1C]; s32 p40; } CutsceneEffectRecord;
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x1C]; CutsceneEffectRecord *f50; u8 pad3[0x14C]; s32 f1A0[4]; } CutsceneEffectState;
extern CutsceneEffectState moby_display_holder;
extern CutsceneEffectRecord cutscene_effect_record[];
extern s32 cutscene_effect_local_points;
extern void *cutscene_effect_local_points_ptr;
extern s32 cutscene_effect_points;
typedef struct { u8 pad[0x48]; s32 f48; s32 f4C; } ParticleOwnerEntry;
extern u8 *particle_pool_slots;
extern f32 particle_alpha_scale;
extern s32 particle_start_velocity[2];
extern u8 *particle_pool_slots;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A2EE0;
typedef struct {
    V4_3A2EE0 v0; V4_3A2EE0 v10;
    f32 f20; f32 f24; f32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C;
    s32 f40; s32 f44; s32 f48; s32 f4C;
} Particle;
extern u8 *particle_pool_slots;
extern s32 colour_lerp(s32, s32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(f32 *, void *, f32);
extern s32 timer_tick(void *);
/* localdecomp:start func_003A8708 */
#include "vu0.h"
__asm__(".extern D_001D6EEC,4");
/* Updates every particle that belongs to owner: fades its alpha with remaining life, shifts its
   color toward fade_color, spins it, grows it if flagged, moves it with a 1% drag per frame and
   frees it when its life runs out. */
void update_particles(s32 owner,s32 fade_color) {
    s32 i,off;
    if(particle_pool_slots) {
        off=0;
        for(i=0x1FF;i>=0;i--) {
            Particle *particle=(Particle*)(off+(s32)particle_pool_slots);
            if(particle->f48==owner) {
                f32 life_left=(f32)particle->f40/(f32)particle->f44;
                particle->f30=particle->f2C;
                particle->f38=(s32)((f32)particle->f34*life_left);
                particle->f30=colour_lerp(fade_color,particle->f2C,(life_left*life_left)*life_left);
                particle->f24=angle_add(particle->f24,particle->f20);
                if(particle->f3C) particle->f28+=rand_range(0.001f,0.003f);
                vec_add_ab(&particle->v0,&particle->v0,&particle->v10);
                vec_scale(&particle->v10.x,&particle->v10,0.99f);
                if(timer_tick(&particle->f40))particle->f48=0;
            }
            off+=0x50;
        }
    }
}
/* localdecomp:end func_003A8708 */

/* PAL candidate for `draw_particles` (from the US draft, rac3-uya-decomp `update_particles`, commit 13cf5c5).
   The US callee func_003D9760 is at 0x003D98C0 in PAL: it is `fx_billboard` there. */


/* localdecomp:start func_003A8850 */
__asm__(".extern D_001D6EEC_003A8850, 4");
__asm__(".extern D_001D6EF0, 4");
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } ParticlePoolSlot;
extern ParticlePoolSlot *particle_pool_slots_003A8850;
extern f32 particle_alpha_scale;
extern void fx_billboard(ParticlePoolSlot *, s32, s32, s32, f32, f32, f32);
/* Draws every live particle in the pool as a sprite, with its alpha multiplied by the global
   particle alpha scale. */
void draw_particles(void) {
    s32 i;
    s32 off;
    if (particle_pool_slots_003A8850) {
        off = 0;
        for (i = 0x1FF; i >= 0; i--) {
            ParticlePoolSlot *particle = (ParticlePoolSlot *)((u8 *)particle_pool_slots_003A8850 + off);
            if (particle->f48) {
                s32 blend_bits = particle->f3C >> 1;
                s32 blend = 1;
                if (blend_bits) { blend_bits = blend_bits ^ 1; blend = blend_bits != 0; }
                fx_billboard(particle, particle->f4C, particle->f30 | ((s32)((f32)particle->f38 * particle_alpha_scale) << 24), blend, particle->f28, 0.001f, particle->f24);
            }
            off += 0x50;
        }
    }
}
/* localdecomp:end func_003A8850 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A8900);

/* localdecomp:start func_003A8A30 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } IopUploadRecord;
extern s32 iop_upload_base;
extern s32 iop_upload_capacity;
extern s32 iop_upload_next;
extern s32 iop_upload_count;
extern IopUploadRecord D_0022DF20_3A88E8[];
extern s32 sif_set_dma_syscall();
/* Queues a transfer of qwords quadwords from src to the next free space of a destination buffer
   (probably on the IOP) and records it. Returns the record's index, -1 if reserve_qwords do not
   fit, or -2 if all 64 records are used. */
s32 queue_buffer_upload(s32 src, s32 qwords, s32 reserve_qwords, s32 tag) {
    s32 dest = iop_upload_next;
    s32 transfer[4];
    s32 index;
    if (iop_upload_capacity - (dest - iop_upload_base) < reserve_qwords * 16) return -1;
    if (iop_upload_count == 0x40) return -2;
    transfer[0] = src;
    transfer[1] = dest;
    transfer[2] = qwords << 4;
    transfer[3] = 0;
    sif_set_dma_syscall(transfer, 1);
    index = iop_upload_count++;
    ((IopUploadRecord *)((u8 *)D_0022DF20_3A88E8 + index * 16))->f0 = iop_upload_next;
    D_0022DF20_3A88E8[index].f4 = reserve_qwords;
    D_0022DF20_3A88E8[index].f8 = tag;
    *(volatile s32 *)&iop_upload_next = iop_upload_next + reserve_qwords * 16;
    return index;
}
/* localdecomp:end func_003A8A30 */

/* localdecomp:start func_003A8B28 */
extern u8 movie_id_bases;
__asm__(".extern D_001D7FC0, 8");
/* Maps a movie id of 100 or more to its index in the disc's movie table by subtracting the
   highest-indexed nonzero base in the byte table `movie_id_bases` that does not exceed it. Smaller ids
   are returned unchanged. */
s32 movie_table_index(s32 movie_id) {
    s32 i;
    s32 base;
    if (movie_id >= 100) {
        for (i = 0x3B; i >= 0; i--) {
            base = *(&movie_id_bases + i);
            if (movie_id >= base && base != 0) {
                movie_id -= base;
                break;
            }
        }
    }
    return movie_id;
}
/* localdecomp:end func_003A8B28 */

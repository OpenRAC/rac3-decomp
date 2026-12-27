#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_movie.h"
#include "structs/vehicles_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L01_004A8F10 */
typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ u16 unk_34;
} Obj;
typedef struct {
    Obj *obj;
    u8 pad4[4];
    s32 unk_08;
    u8 padC[0x14];
    s16 unk_20;
    s16 unk_22;
    u8 pad24[6];
    s16 unk_2A;
    u8 pad2C[0x40];
    s32 unk_6C;
} ShipState;
typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} ShipLoadContext;
extern ShipState D_0016C580;
extern StreamState sound_stream_state_us;
extern struct Hero hero_us;
extern CutscenePlayback playing_scene_us;
extern ShipLoadContext D_L01_001EA9C0;
extern u8 D_L01_001E1460_004A8F10;
extern u8 D_L01_001E14A0_004A8F10;
__asm__(".extern D_L01_001E1460_004A8F10, 16");
__asm__(".extern D_L01_001E14A0_004A8F10, 16");
extern u8 D_L01_00251480[];
extern s32 dma_packet_buffer_size_veldin_us;
__asm__(".extern D_L01_001E10F0, 16");
extern f32 screen_fade_level_us;
extern s32 D_L01_001DF9D8;
__asm__(".extern D_L01_001DF9D0, 16");
__asm__(".extern D_L01_001DF9D8, 16");
extern void fill_words_us(void *, s32, s32);
extern void packet_buffers_set_size_us(void);
extern void hero_change_state_us(s32, s32);
extern void set_hero_item_moby_flag_bit0(s32);
extern void whip_rope_set_hidden(s32);
extern void fade_to_black_us(s32);
extern void disc_read_update_us(s32);
extern void cutscene_data_load(s32, s32);
extern void stream_voice_request_us(s32, s32);
extern void front_scene_load_set_us(s32);
extern void func_0039EE68(void);
extern s32 sce_gs_sync_v(s32);
extern void stream_voice_play_preloaded_us(void);

/* Sets up a modal scene: clears several buffers and globals, changes the hero state, optionally
 * fades, and starts a sound, then loops calling func_0039EE68 and sce_gs_sync_v until a global
 * state (h76, h9E, h98) reaches the end condition. */
void ship_sequence_load_us(s32 a0) {
    s32 i;
    s32 sel;

    D_0016C580.unk_22 = -1;
    D_0016C580.unk_20 = a0;
    D_0016C580.unk_08 = 0;
    D_0016C580.unk_6C = 0;
    fill_words_us(&playing_scene_us, 0, 0x1E0);
    fill_words_us(&D_L01_001E1460_004A8F10, 0, 0x40);
    fill_words_us(D_L01_00251480, 0, 0x40);
    fill_words_us(D_L01_00251480 + 0x40, 0, 0x40);
    fill_words_us(&D_L01_001E14A0_004A8F10, 0, 0x40);
    packet_buffers_set_size_us();
    dma_packet_buffer_size_veldin_us += -0x60000;
    playing_scene_us.chunk_data = D_L01_001EA9C0.unk_0C + dma_packet_buffer_size_veldin_us;
    *(s32 *)&playing_scene_us.chunk_packed = D_L01_001EA9C0.unk_10 + dma_packet_buffer_size_veldin_us;
    for (i = 0; i < 1; i++) {
        (&screen_fade_level_us)[i] = 1.0f;
        (&D_L01_001DF9D8)[i] = 0;
    }
    hero_change_state_us(0x65, 2);
    hero_us.look_cam_ready = 1;
    set_hero_item_moby_flag_bit0(0);
    whip_rope_set_hidden(1);
    D_0016C580.obj->unk_34 |= 1;
    if (sound_stream_state_us.read_status != 0) {
        fade_to_black_us(6);
        disc_read_update_us(1);
    }
    if (a0 == 0) {
        sel = 2;
        cutscene_data_load(1, 6);
    } else {
        sel = D_0016C580.unk_2A == 0;
        cutscene_data_load(0, D_0016C580.unk_2A == 0 ? 2 : 0);
    }
    stream_voice_request_us(sel | 0x1388, 0);
    front_scene_load_set_us(0);
    while (sound_stream_state_us.channels[1].state != 0 || sound_stream_state_us.channels[2].state != 3 || sound_stream_state_us.channels[2].track >= 0x1B58) {
        func_0039EE68();
        sce_gs_sync_v(0);
    }
    stream_voice_play_preloaded_us();
}
/* localdecomp:end func_L01_004A8F10 */

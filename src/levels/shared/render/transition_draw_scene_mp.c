#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/render/transition_draw_scene_mp.h"

/* declared by functions of L39_0060B428.c, which this file was cut from */
extern void view_matrices_update(void);
extern s32 D_L39_0024BB58;

/* localdecomp:start func_L39_0060B560 */
extern void view_projection_setup_mp(void);
extern void view_matrices_update(void);
extern void transition_sky_draw_mp(void);
extern void texture_paging_begin_mp(s32);
extern void draw_callbacks2_run(void);
extern void gs_alpha_blend_state_add(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void mp_flush_cache(s32);
extern void particle_draw_all(void);
extern void vif0_send_chain(void *);
extern void dma_close_draw_section(void);
extern void draw_callbacks_run(void);
extern void fog_apply(s32);
extern void glow_draw_blur(s32);
extern void glow_draw_composite(void);
extern void depth_blur_draw(s32);
typedef struct { u8 p0[8]; s32 w8; } GsBufferAddresses;
extern GsBufferAddresses mp_vram_layout;
extern u8 mp_scene_vif0_chain[];
extern s32 D_001DA124_sda;
extern s32 depth_blur_pending_mp_sda;
extern s32 glow_pending_mp;
extern s32 depth_blur_pending_mp;
extern s32 D_L39_0024BA08;
extern s32 D_L39_0024BA0C;
extern s32 D_L39_0024BB58;
__asm__(".extern D_L39_00245BB0, 16");
__asm__(".extern D_L39_00245BCC, 16");
__asm__(".extern D_L39_0024BA08, 16");
__asm__(".extern D_L39_0024BA0C, 16");
__asm__(".extern D_L39_0024BB58, 16");

/* The default render callback: draws the transition scene's parts as its flags select (sky,
   particles, extra passes), then the glow and depth blur effects when enabled. */
void transition_draw_scene_mp(void) {
    s32 draw_depth_blur;
    glow_pending_mp = 0;
    view_projection_setup_mp();
    view_matrices_update();
    if (D_001DA124_sda & 1) {
        transition_sky_draw_mp();
    }
    texture_paging_begin_mp(1);
    if (D_L39_0024BA08 != 0) {
        draw_callbacks2_run();
    }
    gs_alpha_blend_state_add();
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x47, 0x53001);
    mp_flush_cache(0);
    particle_draw_all();
    D_L39_0024BB58 = 9;
    packet_set_gs_register(0x47, 0x5360B);
    vif0_send_chain(mp_scene_vif0_chain);
    mp_flush_cache(0);
    dma_close_draw_section();
    if (D_L39_0024BA0C != 0) {
        texture_paging_begin_mp(1);
        packet_set_gs_register(0x4E, ((long)(mp_vram_layout.w8 >> 13) | 0x31000000) | (1L << 32));
        gs_alpha_blend_state_add();
        draw_callbacks_run();
        packet_set_gs_register(0x4E, 0x31000000 | (mp_vram_layout.w8 >> 13));
        dma_close_draw_section();
    }
    fog_apply(0);
    if (glow_pending_mp != 0) {
        glow_draw_blur(0);
        glow_draw_composite();
        draw_depth_blur = depth_blur_pending_mp;
    } else {
        draw_depth_blur = depth_blur_pending_mp_sda;
    }
    if (draw_depth_blur != 0) {
        depth_blur_draw(0);
        depth_blur_pending_mp = 0;
    }
}
/* localdecomp:end func_L39_0060B560 */

/* localdecomp:start func_L39_0060B6F8 */
extern void sky_draw_begin(void);
extern void sky_draw_shells(void);
extern void do_gif_paging(void);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 mp_depth_frame_base[];

/* Draws the sky and then sets the GS test and depth-buffer registers. */
void transition_sky_draw_mp(void)
{
    sky_draw_begin();
    sky_draw_shells();
    do_gif_paging();
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x4E, 0x1000000 | (mp_depth_frame_base[0] >> 13));
}
/* localdecomp:end func_L39_0060B6F8 */

/* localdecomp:start func_L39_0060B750 */
typedef struct MemcardShutdownState {
    u8 pad0[0x18];
    s16 h18;
    u8 pad1A[0x15C - 0x1A];
    s32 f15C;
    u8 pad160[0x164 - 0x160];
    s32 f164;
    u8 pad168[0x17C - 0x168];
    s32 f17C;
} MemcardShutdownState;

typedef struct T_0060B750 {
    u8 pad0[7];
    u8 b7;
} T_0060B750;

extern void fill_words(void *, s32, s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void game_mode_apply_pending_mp(void);
extern void mp_flush_cache(s32);
extern void sound_set_reverb(s32, s32, s32, s32, s32);
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern void sound_stop_all_mp(void);
extern void stream_reset_mp(void);
extern void sound_unload_bank(s32);
extern void sound_resolve_bank_references(void);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern s32 sound_set_disc_callback(s32);
extern void stream_pump_mp(s32);
extern void net_update(void);
extern void fade_to_black_mp(s32);
extern void func_L39_005A3D98(void);
extern void sound_disc_sync(s32);
extern void func_L39_005FD6F8(void);

extern u8 D_L39_0025F580[];
extern s32 coll_result[];
extern u8 mp_stream_state[];
extern s32 mp_sound_state[];
extern MemcardShutdownState mp_memcard_block;
extern s32 mp_level_sound_defs;
__asm__(".extern D_L39_0024BB6C, 16");
extern s32 requested_level_mp;
__asm__(".extern D_L39_0024BB40, 16");
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_002403FC, 16");
extern s32 card_dialog_flags_mp_sda;
extern s32 D_001D5BCC_sda;

/* Shuts the current level down without a transition screen: stops sound and banks, waits for the
   memory card and disc, fades to black and stops the display DMA. */
void level_transition_shutdown_mp(void) {
    s32 i;
    s32 *p;

    fill_words(D_L39_0025F580, -1, 0x80);
    game_mode_push_mp(6, 2, 0, 0, 0);
    game_mode_apply_pending_mp();
    coll_result[4] |= 0x80000000;
    mp_flush_cache(0);
    sound_set_reverb(2, 0, 0, 0, 0);
    sound_before_pump_stub();
    sound_pump();
    sound_stop_all_mp();
    stream_reset_mp();
    mp_stream_state[7] = 1;
    for (i = 0; i < 6; i++) {
        if (mp_sound_state[36 + i] != 0) {
            sound_unload_bank(mp_sound_state[36 + i]);
            sound_resolve_bank_references();
            mp_level_sound_defs = 0;
            mp_sound_state[36 + i] = 0;
        }
    }
    while (mp_memcard_block.f15C >= 3 || mp_memcard_block.f164 >= 0) {
        memcard_l39_update();
        save_l39_screen_update();
    }
    if (mp_memcard_block.f17C != 0) {
        mp_memcard_block.f17C = 0;
    }
    if (mp_memcard_block.h18 >= 0) {
        mp_memcard_block.h18 = -1;
    }
    card_dialog_flags_mp_sda = card_dialog_flags_mp & ~0x200;
    sound_set_disc_callback(0);
    mp_stream_state[7] = 0;
    stream_pump_mp(1);
    while (sound_pump() != 0) {
        net_update();
    }
    mp_stream_state[7] = 1;
    fade_to_black_mp(5);
    D_001D5BCC_sda = requested_level_mp;
    func_L39_005A3D98();
    sound_disc_sync(0);
    mp_stream_state[7] = 0;
    func_L39_005FD6F8();
}
/* localdecomp:end func_L39_0060B750 */

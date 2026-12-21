#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_draw_transition_fade(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_transition_fade */
extern void mp_queue_gs_register(s32, unsigned long);
extern void mp_darken_picture(s32, s32, s32, s32);
__asm__(".extern mp_transition_fade_opacity, 4");
extern f32 mp_transition_fade_opacity;

/* mp_draw_transition_fade: Cover the transition with black. Convert the fade fraction to the GS
   alpha range from 0 to 128. */
void mp_draw_transition_fade(void)
{
    mp_queue_gs_register(0x42, 0x8000000044UL);
    mp_darken_picture(0, 0, 0, (s32)(mp_transition_fade_opacity * 128.0f));
}
/* localdecomp:end mp_draw_transition_fade */

/* localdecomp:start mp_update_transition_frame */
typedef struct {
    u16 phase, frame;
} TransitionCounters;
extern TransitionCounters mp_transition_state[];
extern s32 mp_current_mode, mp_frame_count;
__asm__(".extern mp_transition_update_callback, 4");
__asm__(".extern mp_transition_post_update_callback, 4");
__asm__(".extern mp_transition_scene_flags, 4");
extern s32 (*mp_transition_update_callback)(s32);
extern void (*mp_transition_post_update_callback)(s32);
extern u32 mp_transition_scene_flags;
extern void func_0028F020(void);

/* mp_update_transition_frame: Advance the frame counter and pass the loader readiness flag to
   the update hooks. Return the main hook's completion flag. */
s32 mp_update_transition_frame(s32 assetsReady)
{
    s32 finished;
    mp_current_mode = 6;
    mp_transition_state[8].frame++;
    finished = mp_transition_update_callback(assetsReady);
    if (mp_transition_scene_flags & 16)
        func_0028F020();
    if (mp_transition_post_update_callback)
        mp_transition_post_update_callback(assetsReady);
    mp_frame_count++;
    return finished;
}
/* localdecomp:end mp_update_transition_frame */

/* localdecomp:start mp_draw_transition_scene */
typedef struct {
    u8 pad0[0x8];
    s32 depthBase;
} TransitionBuffers;
extern TransitionBuffers mp_vram_layout_00295188;
extern s32 mp_glow_requests;
extern s32 mp_blur_requested;
extern s32 mp_transition_scene_flags_00295188;
__asm__(".extern mp_transition_scene_flags_00295188, 4");
extern s32 mp_pre_draw_count;
extern s32 mp_post_draw_count;
extern s32 D_002442D8;
extern u8 mp_scene_vif0_chain[];
extern void mp_rebuild_projection();
extern void mp_build_view_matrices(void);
extern void mp_draw_transition_sky(void);
extern void mp_begin_texture_chain(s32);
extern void mp_run_pre_draw_callbacks(void);
extern void mp_queue_scene_draw_state(void);
extern void mp_queue_gs_register(s32, unsigned long);
extern void func_001264E0(s32);
extern void func_0028F0A8(void);
extern void mp_kick_vif0_chain(u32 a);
extern void mp_link_texture_chain(void);
extern void mp_run_post_draw_callbacks(void);
extern void mp_select_camera_fog(s32);
extern void mp_queue_glow_capture_00295188(s32);
extern void mp_queue_glow_composite(void);
extern void mp_queue_blur_00295188(s32);

/* mp_draw_transition_scene: Draw the default loading scene. Run the sky and object passes, then
   composite any requested glow and blur. */
void mp_draw_transition_scene(void)
{
    mp_glow_requests = 0;
    mp_rebuild_projection();
    mp_build_view_matrices();
    if (mp_transition_scene_flags_00295188 & 1)
        mp_draw_transition_sky();
    mp_begin_texture_chain(1);
    if (mp_pre_draw_count != 0)
        mp_run_pre_draw_callbacks();
    mp_queue_scene_draw_state();
    mp_queue_gs_register(8, 5);
    mp_queue_gs_register(0x47, 0x53001);
    func_001264E0(0);
    func_0028F0A8();
    D_002442D8 = 9;
    mp_queue_gs_register(0x47, 0x5360B);
    mp_kick_vif0_chain((u32)mp_scene_vif0_chain);
    func_001264E0(0);
    mp_link_texture_chain();
    /* Disable depth writes while drawing the post-pass objects. */
    if (mp_post_draw_count != 0) {
        mp_begin_texture_chain(1);
        mp_queue_gs_register(0x4E, (mp_vram_layout_00295188.depthBase >> 13) | 0x31000000 | 0x100000000);
        mp_queue_scene_draw_state();
        mp_run_post_draw_callbacks();
        mp_queue_gs_register(0x4E, 0x31000000 | (mp_vram_layout_00295188.depthBase >> 13));
        mp_link_texture_chain();
    }
    mp_select_camera_fog(0);
    if (mp_glow_requests != 0) {
        mp_queue_glow_capture_00295188(0);
        mp_queue_glow_composite();
    }
    if (mp_blur_requested != 0) {
        mp_queue_blur_00295188(0);
        mp_blur_requested = 0;
    }
}
/* localdecomp:end mp_draw_transition_scene */

/* localdecomp:start mp_draw_transition_sky */
extern void mp_begin_sky_chain(void);
extern void mp_draw_sky_layers(void);
extern void mp_finish_sky_chain(void);
extern void mp_queue_gs_register(s32, unsigned long);
extern s32 mp_depth_frame_base[];
/* mp_draw_transition_sky: Submit the sky layers in their own chain, then restore the test and
   depth buffer settings for the scene. */
void mp_draw_transition_sky(void) {
    mp_begin_sky_chain();
    mp_draw_sky_layers();
    mp_finish_sky_chain();
    mp_queue_gs_register(0x47, 0x5360B);
    mp_queue_gs_register(0x4E, (mp_depth_frame_base[0] >> 13) | 0x1000000);
}
/* localdecomp:end mp_draw_transition_sky */

/* localdecomp:start mp_return_to_menu_archive */
typedef struct {
    u8 pad0[0x18];
    s16 selectedSlot;
    u8 pad1A[0x15C - 0x1A];
    s32 state;
    u8 pad160[4];
    s32 request;
    u8 pad168[0x17C - 0x168];
    s32 saveEnabled;
} TransitionCardState;
typedef struct {
    u8 pad0[0x10];
    u32 flags;
} ModeFlags;
typedef struct {
    u8 pad0[7];
    u8 suspended;
    u8 pad8[0x38];
} StreamState;
typedef struct {
    u8 pad0[0x90];
    s32 handles[6];
} SoundBanks;
extern TransitionCardState mp_memcard_block_00295378;
extern ModeFlags mp_transition_mode_state_00295378;
extern StreamState mp_stream_state_00295378;
extern SoundBanks mp_sound_state_00295378;
extern u8 mp_active_visibility_mask[];
extern s32 D_002442EC;
extern s32 mp_card_dialog_flags;
extern s32 mp_current_level;
__asm__(".extern mp_current_level, 4");
extern s32 mp_requested_level;
extern void func_00280130(void *, s32, s32);
extern void mp_request_mode(s32, s32, s32, s32, s32);
extern void mp_apply_mode_change(void);
extern void func_001264E0(s32);
extern s32 sound_set_reverb(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern void mp_reset_sounds();
extern void mp_stop_streams(void);
extern s32 sound_unload_bank(s32 a);
extern void sound_resolve_bank_references(void);
extern void mp_update_memory_cards(void);
extern void mp_update_card_dialog(void);
extern s32 sound_set_disc_callback(s32 a);
extern s16 mp_poll_disc_read(s32);
extern s32 net_update(void);
extern void mp_fade_out(s32);
extern s32 mp_read_menu_archive(void);
extern s32 sound_disc_sync(s32);
extern void mp_remove_draw_dma_handlers(void);

/* mp_return_to_menu_archive: Handle a negative destination. Release sound handles and finish
   card operations before fading out and reading the menu archive. */
void mp_return_to_menu_archive(void)
{
    s32 handleIndex;

    func_00280130(mp_active_visibility_mask, -1, 0x80);
    mp_request_mode(6, 2, 0, 0, 0);
    mp_apply_mode_change();
    mp_transition_mode_state_00295378.flags |= 0x80000000;
    func_001264E0(0);
    sound_set_reverb(2, 0, 0, 0, 0);
    sound_before_pump_stub();
    sound_pump();
    mp_reset_sounds();
    mp_stop_streams();
    mp_stream_state_00295378.suspended = 1;
    for (handleIndex = 0; handleIndex < 6; handleIndex++) {
        if (mp_sound_state_00295378.handles[handleIndex] != 0) {
            sound_unload_bank(mp_sound_state_00295378.handles[handleIndex]);
            sound_resolve_bank_references();
            D_002442EC = 0;
            mp_sound_state_00295378.handles[handleIndex] = 0;
        }
    }
    while (mp_memcard_block_00295378.state >= 3 || mp_memcard_block_00295378.request >= 0) {
        mp_update_memory_cards();
        mp_update_card_dialog();
    }
    if (mp_memcard_block_00295378.saveEnabled != 0)
        mp_memcard_block_00295378.saveEnabled = 0;
    if (mp_memcard_block_00295378.selectedSlot >= 0)
        mp_memcard_block_00295378.selectedSlot = -1;
    mp_card_dialog_flags &= ~0x200;
    sound_set_disc_callback(0);
    mp_stream_state_00295378.suspended = 0;
    mp_poll_disc_read(1);
    while (sound_pump() != 0)
        net_update();
    mp_stream_state_00295378.suspended = 1;
    mp_fade_out(5);
    mp_current_level = mp_requested_level;
    mp_read_menu_archive();
    sound_disc_sync(0);
    mp_stream_state_00295378.suspended = 0;
    mp_remove_draw_dma_handlers();
}
/* localdecomp:end mp_return_to_menu_archive */

/* localdecomp:start mp_transition_setup_stub */
/* mp_transition_setup_stub: Empty hook called after selecting the movie and before initializing
   the scene. */
void mp_transition_setup_stub(void) {
}
/* localdecomp:end mp_transition_setup_stub */

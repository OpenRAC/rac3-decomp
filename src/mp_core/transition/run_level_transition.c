#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_run_level_transition(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_run_level_transition */
typedef struct TransitionView {
    u8 pad0[0x228];
    f32 fogNear;
    f32 fogFar;
    u8 pad230[8];
    f32 nearIntensity;
    f32 farIntensity;
    u8 pad240[0x10];
    s32 red;
    s32 green;
    s32 blue;
} TransitionView;

typedef struct { u8 pad[0x90]; s32 slots[6]; } SoundBanks;
extern s32 mp_requested_level;
extern s32 mp_menu_load_state;
extern s32 mp_current_level;
extern s32 D_002442EC;
extern u8 mp_stream_state[];
extern u8 mp_sound_state[];
extern TransitionView mp_view_parameters;
extern u8 mp_default_fog_red;
extern u8 mp_default_fog_green;
extern u8 mp_default_fog_blue;
extern f32 mp_default_fog_near_distance;
extern f32 mp_default_fog_far_distance;
extern f32 mp_default_fog_near_intensity;
extern f32 mp_default_fog_far_intensity;
extern char mp_scene_scratch[];

extern s32 mp_run_transition_loop(void);
extern void mp_fade_out(s32);
extern void func_001264E0(s32);
extern void sound_set_reverb(s32, s32, s32, s32, s32);
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern void mp_reset_sounds(void);
extern void mp_stop_streams(void);
extern void sound_unload_bank(s32);
extern void sound_resolve_bank_references(void);
extern void mp_set_clear_colour(s32, s32, s32);
extern void mp_load_directory_entry(s32, char *);
extern void mp_sce_gs_sync_v(s32);
extern void mp_update_memory_cards(void);
extern void mp_update_card_dialog(void);
extern void net_update(void);
extern s32 mp_menus_loader(void);
extern s32 sound_set_disc_callback(s32);
extern s32 sound_disc_sync(s32);
extern void mp_remove_draw_dma_handlers(void);

/* mp_run_level_transition: Try the animated transition first. Otherwise stop playback, release
   the six sound banks and pump card and audio services until the menu loader completes. */
void mp_run_level_transition(void) {
    s32 bank;

    if (mp_run_transition_loop() != 0) {
        return;
    }
    if (mp_requested_level != 0x27) {
        mp_fade_out(5);
    }
    mp_menu_load_state = 0;
    mp_current_level = mp_requested_level;
    func_001264E0(0);
    sound_set_reverb(2, 0, 0, 0, 0);
    sound_before_pump_stub();
    sound_pump();
    mp_reset_sounds();
    mp_stop_streams();
    mp_stream_state[7] = 1;
    for (bank = 0; bank < 6; bank++) {
        if (((SoundBanks *)mp_sound_state)->slots[bank] != 0) {
            sound_unload_bank(((SoundBanks *)mp_sound_state)->slots[bank]);
            sound_resolve_bank_references();
            D_002442EC = 0;
            ((SoundBanks *)mp_sound_state)->slots[bank] = 0;
        }
    }
    mp_view_parameters.blue = 0x10;
    mp_view_parameters.red = 0;
    mp_view_parameters.green = 0;
    mp_view_parameters.fogNear = 0;
    mp_view_parameters.fogFar = 524288.0f;
    mp_view_parameters.nearIntensity = 255.0f;
    mp_view_parameters.farIntensity = 128.0f;
    mp_default_fog_red = mp_view_parameters.red;
    mp_default_fog_green = mp_view_parameters.green;
    mp_default_fog_blue = mp_view_parameters.blue;
    mp_default_fog_near_distance = mp_view_parameters.fogNear;
    mp_default_fog_far_distance = 524288.0f;
    mp_default_fog_near_intensity = 255.0f;
    mp_default_fog_far_intensity = 128.0f;
    mp_set_clear_colour(0, 0, 0);
    mp_load_directory_entry(mp_current_level, mp_scene_scratch);
    mp_stream_state[7] = 1;
    do {
        func_001264E0(0);
        mp_sce_gs_sync_v(0);
        mp_update_memory_cards();
        mp_update_card_dialog();
        net_update();
    } while (mp_menus_loader() == 0);
    func_001264E0(0);
    mp_sce_gs_sync_v(0);
    mp_update_memory_cards();
    mp_update_card_dialog();
    net_update();
    while (sound_pump() != 0) {
    }
    sound_resolve_bank_references();
    sound_set_disc_callback(0);
    sound_disc_sync(0);
    sound_disc_sync(0);
    mp_stream_state[7] = 0;
    mp_remove_draw_dma_handlers();
}
/* localdecomp:end mp_run_level_transition */

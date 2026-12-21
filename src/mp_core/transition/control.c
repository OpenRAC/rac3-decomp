#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern s32 mp_run_transition_loop(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_init_level_transition */
#include "vu0.h"

typedef struct {
    s16 source;
    s16 destination;
    s32 handlerIndex;
    s32 firstArg;
    s32 secondArg;
} TransitionRule;

typedef struct {
    s32 sceneIndex;
    void (*init)(s32, s32);
    s32 update;
    s32 afterUpdate;
    void (*draw)(void);
    void (*finish)(void);
} TransitionHandler;

typedef struct {
    u8 pad0[0x10];
    s32 flags;
} ModeFlags;

typedef struct {
    u8 pad0[0x228];
    f32 fogNear;
    f32 fogFar;
    u8 pad1[0x238 - 0x230];
    f32 nearIntensity;
    f32 farIntensity;
    u8 pad2[0x250 - 0x240];
    s32 fogRed;
    s32 fogGreen;
    s32 fogBlue;
} ViewFog;

typedef struct {
    u8 pad0[0x20];
    s16 phase;
    s16 frame;
    u8 pad1[0x2C - 0x24];
    s16 timer;
    s16 sceneIndex;
    u8 pad2[0x64 - 0x30];
    s32 handle;
} TransitionState;

__asm__(".extern D_002442EC, 16");
__asm__(".extern mp_requested_level, 16");
__asm__(".extern mp_current_level, 16");
__asm__(".extern mp_transition_movie_id, 16");
__asm__(".extern mp_default_fog_red, 16");
__asm__(".extern mp_default_fog_green, 16");
__asm__(".extern mp_default_fog_blue, 16");
__asm__(".extern mp_default_fog_near_distance, 16");
__asm__(".extern mp_default_fog_far_distance, 16");
__asm__(".extern mp_default_fog_near_intensity, 16");
__asm__(".extern mp_default_fog_far_intensity, 16");
__asm__(".extern mp_menu_load_state, 16");
extern u8 mp_active_visibility_mask[];
extern ModeFlags mp_transition_mode_state;
extern TransitionState mp_transition_state;
extern s32 mp_sound_state[];
extern s32 D_002442EC;
extern s32 mp_requested_level;
extern s32 mp_current_level;
extern s32 mp_transition_movie_id;
extern TransitionRule mp_transition_rules[];
extern TransitionHandler mp_transition_handlers[];
extern ViewFog mp_view_parameters;
extern u8 mp_default_fog_red;
extern u8 mp_default_fog_green;
extern u8 mp_default_fog_blue;
extern f32 mp_default_fog_near_distance;
extern f32 mp_default_fog_far_distance;
extern f32 mp_default_fog_near_intensity;
extern f32 mp_default_fog_far_intensity;
extern f32 mp_initial_view_direction[];
extern u8 mp_scene_scratch[];
extern s32 mp_menu_load_state;
extern u8 mp_stream_state[];

extern s32 mp_transition_source_level;
extern s32 mp_transition_destination_level;
extern s32 mp_transition_second_arg;
extern s32 mp_transition_first_arg;
extern void (*mp_transition_draw_callback)(void);
extern void (*mp_transition_init_callback)(s32, s32);
extern s32 mp_transition_update_callback;
extern s32 mp_transition_post_update_callback;
extern void (*mp_transition_finish_callback)(void);

extern void func_00280130(void *, s32, s32);
extern void mp_request_mode(s32, s32, s32, s32, s32);
extern void mp_apply_mode_change(void);
extern void func_001264E0(s32);
extern void sound_set_reverb(s32, s32, s32, s32, s32);
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern void mp_reset_sounds(void);
extern void mp_stop_streams(void);
extern void sound_unload_bank(s32);
extern void sound_resolve_bank_references(void);
extern void mp_set_clear_colour(s32, s32, s32);
extern void mp_load_directory_entry(s32, void *);
extern s32 net_update(void);
extern void mp_select_transition_movie(void);
extern void mp_transition_setup_stub_00295570(void);
extern void mp_draw_transition_scene(void);

/* mp_init_level_transition: Choose the scene and callbacks for the current level pair. Stop old
   sounds, start loading the destination and run the selected initializer. Return 1. */
s32 mp_init_level_transition(void) {
    s32 index;
    TransitionRule *rule;
    TransitionHandler *sceneHooks;
    s32 handlerIndex;
    s32 savedDestination;
    s32 sceneIndex;
    s32 source;
    s32 destination;

    func_00280130(mp_active_visibility_mask, -1, 0x80);
    mp_request_mode(6, 2, 0, 0, 0);
    mp_apply_mode_change();
    mp_transition_mode_state.flags |= 0x80000000;
    func_001264E0(0);
    sound_set_reverb(2, 0, 0, 0, 0);
    sound_before_pump_stub();
    sound_pump();
    mp_reset_sounds();
    mp_stop_streams();
    mp_stream_state[7] = 1;
    for (index = 0; index < 6; index++) {
        if (mp_sound_state[0x24 + index] != 0) {
            sound_unload_bank(mp_sound_state[0x24 + index]);
            sound_resolve_bank_references();
            D_002442EC = 0;
            mp_sound_state[0x24 + index] = 0;
        }
    }
    mp_transition_state.phase = 2;
    mp_transition_state.sceneIndex = -1;
    mp_transition_state.frame = -1;
    mp_transition_state.timer = 0;
    mp_transition_state.handle = -1;
    mp_transition_movie_id = 0;
    source = mp_current_level;
    destination = mp_requested_level;
    mp_transition_source_level = source;
    mp_transition_destination_level = destination;
    /* Take the first match. A level of -1 on either side accepts any level there. */
    rule = mp_transition_rules;
    index = 0;
    do {
        if (rule->source == -1) {
            if (rule->destination == destination) break;
        }
        if (rule->source == source) {
            if (rule->destination == -1) break;
            if (rule->destination == destination) break;
        }
        index++;
        rule++;
    } while (index < 17);
    /* Handler 2 covers pairs missing from the 17 rules. */
    handlerIndex = 2;
    mp_transition_second_arg = 0;
    mp_transition_first_arg = 0;
    if (index < 17) {
        mp_transition_second_arg = rule->secondArg;
        mp_transition_first_arg = rule->firstArg;
        handlerIndex = rule->handlerIndex;
    }
    sceneHooks = &mp_transition_handlers[handlerIndex];
    mp_transition_draw_callback = mp_draw_transition_scene;
    mp_transition_init_callback = 0;
    mp_transition_update_callback = 0;
    mp_transition_post_update_callback = 0;
    mp_transition_finish_callback = 0;
    if (sceneHooks->init) mp_transition_init_callback = sceneHooks->init;
    if (sceneHooks->update) mp_transition_update_callback = sceneHooks->update;
    if (sceneHooks->afterUpdate) mp_transition_post_update_callback = sceneHooks->afterUpdate;
    if (sceneHooks->draw) mp_transition_draw_callback = sceneHooks->draw;
    if (sceneHooks->finish) mp_transition_finish_callback = sceneHooks->finish;
    mp_view_parameters.fogFar = 524288.0f;
    mp_view_parameters.nearIntensity = 255.0f;
    mp_view_parameters.farIntensity = 128.0f;
    mp_view_parameters.fogBlue = 0x10;
    mp_view_parameters.fogRed = 0;
    mp_view_parameters.fogGreen = 0;
    mp_view_parameters.fogNear = 0.0f;
    sceneIndex = sceneHooks->sceneIndex;
    mp_transition_state.sceneIndex = sceneIndex;
    mp_default_fog_red = mp_view_parameters.fogRed;
    mp_default_fog_green = mp_view_parameters.fogGreen;
    mp_default_fog_blue = mp_view_parameters.fogBlue;
    mp_default_fog_near_distance = mp_view_parameters.fogNear;
    mp_default_fog_far_distance = 524288.0f;
    mp_default_fog_near_intensity = 255.0f;
    mp_default_fog_far_intensity = 128.0f;
    mp_set_clear_colour(0, 0, 0);
    savedDestination = mp_requested_level;
    mp_transition_mode_state.flags |= 0x80000000;
    qzero(mp_initial_view_direction);
    mp_initial_view_direction[2] = -1.0f;
    mp_current_level = savedDestination;
    mp_menu_load_state = 0;
    (&mp_menu_load_state)[1] = 0;
    mp_load_directory_entry(savedDestination, mp_scene_scratch);
    net_update();
    mp_select_transition_movie();
    mp_transition_setup_stub_00295570();
    if (mp_transition_init_callback != 0) {
        mp_transition_init_callback(mp_transition_first_arg, mp_transition_second_arg);
    }
    return 1;
}
/* localdecomp:end mp_init_level_transition */

/* localdecomp:start mp_finish_level_transition */
__asm__(".extern mp_menu_load_state, 16");
extern u8 mp_transition_loader_done;
extern void (*mp_transition_finish_callback)(void);
extern s32 mp_transition_sound_handle;
__asm__(".extern mp_transition_sound_handle, 4");
extern s32 mp_menu_load_state;
__asm__(".extern mp_menu_load_state, 16");
extern s32 mp_memcard_block[];
extern u8 mp_stream_state[];
extern void func_001264E0(s32);
extern s32 mp_sce_gs_sync_v(s32);
extern s32 net_update(void);
extern void mp_update_memory_cards(void);
extern void mp_update_card_dialog(void);
extern s32 mp_menus_loader(void);
extern void sound_unload_bank(s32);
extern s32 sound_pump(void);
extern void sound_resolve_bank_references(void);
extern s32 sound_set_disc_callback(s32);
extern s32 sound_disc_sync(s32);
extern void mp_remove_draw_dma_handlers(void);
extern void mp_reset_view_state(void);

/* mp_finish_level_transition: Keep servicing the menu loader and cards until both are idle.
   Drain audio work, run the scene's finish hook and reset the view. */
void mp_finish_level_transition(void) {
    (&mp_menu_load_state)[1] = 0;
    if (mp_transition_loader_done == 0) {
        do {
            func_001264E0(0);
            mp_sce_gs_sync_v(0);
            net_update();
            mp_update_memory_cards();
            mp_update_card_dialog();
        } while (!(mp_transition_loader_done = mp_menus_loader() != 0));
    }
    while (mp_memcard_block[0x57] != 2 || mp_memcard_block[0x59] >= 0) {
        func_001264E0(0);
        mp_sce_gs_sync_v(0);
        mp_update_memory_cards();
        mp_update_card_dialog();
        net_update();
    }
    if (mp_transition_sound_handle != 0) {
        sound_unload_bank(mp_transition_sound_handle);
    }
    while (sound_pump() != 0) {
        net_update();
    }
    sound_resolve_bank_references();
    sound_set_disc_callback(0);
    sound_disc_sync(0);
    sound_disc_sync(0);
    mp_stream_state[7] = 0;
    mp_remove_draw_dma_handlers();
    if (mp_transition_finish_callback != 0) {
        mp_transition_finish_callback();
    }
    mp_reset_view_state();
}
/* localdecomp:end mp_finish_level_transition */

/* localdecomp:start mp_run_transition_loop */
extern s32 mp_requested_level;
__asm__(".extern mp_requested_level, 16");
extern s32 mp_transition_movie_id;
__asm__(".extern mp_transition_movie_id, 16");
extern s32 mp_menu_load_state;
__asm__(".extern mp_menu_load_state, 16");
/* Retail stores the frame counter through $gp and reads it through %hi/%lo. */
extern s32 mp_frame_number;
extern s32 mp_frame_number_00295A28;
__asm__(".extern mp_frame_number_00295A28, 16");
extern s32 mp_visibility_mode;
extern u8 mp_transition_assets_ready;
extern u8 mp_transition_loader_done;
extern f32 mp_transition_fade_opacity;
extern u8 mp_transition_alt_copy;
extern s32 net_update(void);
extern void mp_return_to_menu_archive(void);
extern s32 mp_init_level_transition(void);
extern void mp_reset_view_state(void);
extern void mp_poll_controllers(void);
extern s32 mp_update_transition_frame(s32 value);
extern void mp_select_visibility_mode(void);
extern void mp_draw_transition_frame(void);
extern void mp_update_memory_cards(void);
extern void mp_update_card_dialog(void);
extern void mp_wait_for_draw_packets(s32 a);
extern s32 mp_sce_gs_sync_v(s32);
extern s32 mp_menus_loader(void);
extern void mp_submit_draw_packets(void);
extern void mp_swap_packet_buffers(void);
extern void mp_queue_copy_environment(void);
extern void mp_queue_transition_copy(void);
extern void mp_queue_display_copy(s32);
extern void mp_apply_draw_environment(void);
extern void mp_queue_clear(s32);
extern void mp_fade_out(s32);
extern void mp_finish_level_transition(void);

/* mp_run_transition_loop: Run the loading screen until its update hook finishes. Poll the
   controllers, cards and loader between draws. Return 1 after cleanup or a direct return to the
   menu archive. */
s32 mp_run_transition_loop(void) {
    s32 finished;

    net_update();
    if (mp_requested_level < 0) {
        mp_return_to_menu_archive();
        return 1;
    }
    finished = 0;
    net_update();
    mp_init_level_transition();
    net_update();
    mp_transition_assets_ready = 0;
    mp_transition_loader_done = 0;
    while (1) {
        mp_submit_draw_packets();
        mp_swap_packet_buffers();
        mp_queue_copy_environment();
        if (mp_transition_alt_copy != 0) {
            mp_queue_transition_copy();
        } else {
            mp_queue_display_copy(1);
        }
        mp_apply_draw_environment();
        mp_queue_clear(0);
        if (finished != 0) {
            break;
        }
        mp_reset_view_state();
        mp_poll_controllers();
        net_update();
        finished = mp_update_transition_frame(mp_transition_assets_ready);
        mp_visibility_mode = 0;
        mp_select_visibility_mode();
        mp_draw_transition_frame();
        mp_update_memory_cards();
        mp_update_card_dialog();
        mp_wait_for_draw_packets(1);
        mp_sce_gs_sync_v(0);
        mp_frame_number = mp_frame_number_00295A28 + 1;
        /* Only advance the menu loader here when no movie is pending. */
        if (mp_transition_movie_id == 0) {
            mp_transition_loader_done = mp_menus_loader() != 0;
        }
        mp_transition_assets_ready = mp_menu_load_state >= 2;
    }
    mp_wait_for_draw_packets(1);
    mp_sce_gs_sync_v(0);
    if (mp_transition_fade_opacity > 0.0f) {
        mp_fade_out(2);
    }
    mp_finish_level_transition();
    return 1;
}
/* localdecomp:end mp_run_transition_loop */
LINKER_REMNANT("asm/mp_core/remnants", func_00295BB8);

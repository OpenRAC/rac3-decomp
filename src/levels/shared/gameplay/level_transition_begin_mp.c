#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/gameplay/level_transition_begin_mp.h"

/* localdecomp:start func_L39_0060B948 */
#include "vu0.h"

typedef struct {
    s16 from_level;
    s16 to_level;
    s32 type_index;
    s32 a;
    s32 b;
} TransitionRule;

typedef struct {
    s32 f0;
    void (*f4)(s32, s32);
    s32 f8;
    s32 fC;
    void (*f10)(void);
    void (*f14)(void);
} TransitionType;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} P_0060B948;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad1[0x238 - 0x230];
    f32 f238;
    f32 f23C;
    u8 pad2[0x250 - 0x240];
    s32 f250;
    s32 f254;
    s32 f258;
} TransitionViewDefaults;

typedef struct {
    u8 pad0[0x20];
    s16 f20;
    s16 f22;
    u8 pad1[0x2C - 0x24];
    s16 f2C;
    s16 f2E;
    u8 pad2[0x64 - 0x30];
    s32 f64;
} TransitionState;

__asm__(".extern D_L39_0024BB6C, 16");
__asm__(".extern D_L39_0024BB40, 16");
__asm__(".extern D_002412DC, 16");
__asm__(".extern D_L39_00243E90, 16");
__asm__(".extern D_L39_0024BA64, 16");
__asm__(".extern D_L39_0024BA65, 16");
__asm__(".extern D_L39_0024BA66, 16");
__asm__(".extern D_L39_0024BA68, 16");
__asm__(".extern D_L39_0024BA6C, 16");
__asm__(".extern D_L39_0024BA70, 16");
__asm__(".extern D_L39_0024BA74, 16");
__asm__(".extern D_00240288, 16");
extern u8 D_L39_0025F580[];
extern P_0060B948 coll_result;
extern TransitionState mp_transition_state;
extern s32 mp_sound_state[];
extern s32 mp_level_sound_defs;
extern s32 requested_level_mp;
extern s32 mp_current_level;
extern s32 pending_cutscene_id_mp;
extern TransitionRule transition_rules_mp[];
extern TransitionType transition_types_mp[];
extern TransitionViewDefaults mp_view_context;
extern u8 fog_red;
extern u8 fog_green;
extern u8 fog_blue;
extern f32 fog_near_distance_mp;
extern f32 fog_far_distance_mp;
extern f32 fog_near_intensity_mp;
extern f32 fog_far_intensity_mp;
extern f32 D_L39_0024E050[];
extern u8 level_toc_buffer_mp[];
extern s32 mp_menu_load_state;
extern u8 mp_stream_state[];

extern s32 D_001DA138_sda;
extern s32 D_001DA13C_sda;
extern s32 D_001DA11C_sda;
extern s32 D_001DA118_sda;
extern void (*transition_render_callback_mp)(void);
extern void (*D_001DA104_sda)(s32, s32);
extern s32 D_001DA108_sda;
extern s32 D_001DA10C_sda;
extern void (*D_001DA114_sda)(void);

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
extern void gfx_set_fill_color(s32, s32, s32);
extern void mp_load_directory_entry(s32, void *);
extern s32 net_update(void);
extern void queue_level_change_cutscene(void);
extern void func_L01_004CEA60_0060B948(void);
extern void transition_draw_scene_mp(void);

/* Starts a level transition: stops sound and banks, picks the transition type for the (from, to)
   level pair from a rule table, installs its callbacks, resets fog and view defaults, loads the
   destination's table of contents and calls the type's init callback. Returns 1. */
s32 level_transition_begin_mp(void) {
    s32 i;
    TransitionRule *rule;
    TransitionType *type;
    s32 type_index;
    s32 destination;
    s32 type_id;
    s32 from_level;
    s32 to_level;

    fill_words(D_L39_0025F580, -1, 0x80);
    game_mode_push_mp(6, 2, 0, 0, 0);
    game_mode_apply_pending_mp();
    coll_result.f10 |= 0x80000000;
    mp_flush_cache(0);
    sound_set_reverb(2, 0, 0, 0, 0);
    sound_before_pump_stub();
    sound_pump();
    sound_stop_all_mp();
    stream_reset_mp();
    mp_stream_state[7] = 1;
    for (i = 0; i < 6; i++) {
        if (mp_sound_state[0x24 + i] != 0) {
            sound_unload_bank(mp_sound_state[0x24 + i]);
            sound_resolve_bank_references();
            mp_level_sound_defs = 0;
            mp_sound_state[0x24 + i] = 0;
        }
    }
    mp_transition_state.f20 = 2;
    mp_transition_state.f2E = -1;
    mp_transition_state.f22 = -1;
    mp_transition_state.f2C = 0;
    mp_transition_state.f64 = -1;
    pending_cutscene_id_mp = 0;
    from_level = mp_current_level;
    to_level = requested_level_mp;
    D_001DA138_sda = from_level;
    D_001DA13C_sda = to_level;
    rule = transition_rules_mp;
    i = 0;
    do {
        if (rule->from_level == -1) {
            if (rule->to_level == to_level) break;
        }
        if (rule->from_level == from_level) {
            if (rule->to_level == -1) break;
            if (rule->to_level == to_level) break;
        }
        i++;
        rule++;
    } while (i < 17);
    type_index = 2;
    D_001DA11C_sda = 0;
    D_001DA118_sda = 0;
    if (i < 17) {
        D_001DA11C_sda = rule->b;
        D_001DA118_sda = rule->a;
        type_index = rule->type_index;
    }
    type = &transition_types_mp[type_index];
    transition_render_callback_mp = transition_draw_scene_mp;
    D_001DA104_sda = 0;
    D_001DA108_sda = 0;
    D_001DA10C_sda = 0;
    D_001DA114_sda = 0;
    if (type->f4) D_001DA104_sda = type->f4;
    if (type->f8) D_001DA108_sda = type->f8;
    if (type->fC) D_001DA10C_sda = type->fC;
    if (type->f10) transition_render_callback_mp = type->f10;
    if (type->f14) D_001DA114_sda = type->f14;
    mp_view_context.f22C = 524288.0f;
    mp_view_context.f238 = 255.0f;
    mp_view_context.f23C = 128.0f;
    mp_view_context.f258 = 0x10;
    mp_view_context.f250 = 0;
    mp_view_context.f254 = 0;
    mp_view_context.f228 = 0.0f;
    type_id = type->f0;
    mp_transition_state.f2E = type_id;
    fog_red = mp_view_context.f250;
    fog_green = mp_view_context.f254;
    fog_blue = mp_view_context.f258;
    fog_near_distance_mp = mp_view_context.f228;
    fog_far_distance_mp = 524288.0f;
    fog_near_intensity_mp = 255.0f;
    fog_far_intensity_mp = 128.0f;
    gfx_set_fill_color(0, 0, 0);
    destination = requested_level_mp;
    coll_result.f10 |= 0x80000000;
    qzero(D_L39_0024E050);
    D_L39_0024E050[2] = -1.0f;
    mp_current_level = destination;
    mp_menu_load_state = 0;
    (&mp_menu_load_state)[1] = 0;
    mp_load_directory_entry(destination, level_toc_buffer_mp);
    net_update();
    queue_level_change_cutscene();
    func_L01_004CEA60_0060B948();
    if (D_001DA104_sda != 0) {
        D_001DA104_sda(D_001DA118_sda, D_001DA11C_sda);
    }
    return 1;
}
/* localdecomp:end func_L39_0060B948 */


/* localdecomp:start func_L39_0060BCC0 */
extern u8 D_001DA121_sda;
extern void (*D_001DA114_sda)(void);
extern s32 mp_first_sound_bank;
__asm__(".extern D_L39_0024CC40, 4");
extern s32 mp_menu_load_state;
__asm__(".extern D_00240288, 16");
extern s32 mp_memcard_words[];
extern u8 mp_stream_state[];
extern void mp_flush_cache(s32);
extern s32 mp_sce_gs_sync_v(s32);
extern s32 func_L39_001959F8(void);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern s32 func_L39_005A4058(void);
extern void func_L39_00193B80(s32);
extern s32 func_L39_00193590(void);
extern void func_L39_00193B50(void);
extern s32 func_L39_00194B88(s32);
extern s32 func_L39_00194A38(s32);
extern void func_L39_005FD6F8(void);
extern void reset_draw_queues(void);

/* Ends a level transition: waits for loading and the memory card to finish, unloads the first
   sound bank, removes the interrupt handlers and calls the transition's finish callback. */
void level_transition_end_mp(void) {
    (&mp_menu_load_state)[1] = 0;
    if (D_001DA121_sda == 0) {
        do {
            mp_flush_cache(0);
            mp_sce_gs_sync_v(0);
            func_L39_001959F8();
            memcard_l39_update();
            save_l39_screen_update();
        } while (!(D_001DA121_sda = func_L39_005A4058() != 0));
    }
    while (mp_memcard_words[0x57] != 2 || mp_memcard_words[0x59] >= 0) {
        mp_flush_cache(0);
        mp_sce_gs_sync_v(0);
        memcard_l39_update();
        save_l39_screen_update();
        func_L39_001959F8();
    }
    if (mp_first_sound_bank != 0) {
        func_L39_00193B80(mp_first_sound_bank);
    }
    while (func_L39_00193590() != 0) {
        func_L39_001959F8();
    }
    func_L39_00193B50();
    func_L39_00194B88(0);
    func_L39_00194A38(0);
    func_L39_00194A38(0);
    mp_stream_state[7] = 0;
    func_L39_005FD6F8();
    if (D_001DA114_sda != 0) {
        D_001DA114_sda();
    }
    reset_draw_queues();
}
/* localdecomp:end func_L39_0060BCC0 */

/* localdecomp:start func_L39_0060BE00 */
__asm__(".extern D_L39_0024B9C8, 16");
__asm__(".extern D_L39_0024B9C8_b, 4");
__asm__(".extern D_L39_0024BB40, 16");
__asm__(".extern D_L39_00243E90, 16");
__asm__(".extern D_00240288, 16");
extern s32 mp_menu_frame_count;
extern s32 mp_menu_frame_count_b;
extern s32 requested_level_mp;
extern s32 pending_cutscene_id_mp;
extern s32 mp_menu_load_state;
extern u8 D_001DA120_sda;
extern u8 D_001DA121_sda;
extern u8 D_001DA144_sda;
extern f32 D_001DA140_sda;
extern s32 level_occlusion_mode;

extern s32 net_update(void);
extern void level_transition_shutdown_mp(void);
extern s32 level_transition_begin_mp(void);
extern void reset_draw_queues(void);
extern void pads_update_all(void);
extern s32 transition_update_mp(s32);
extern void occlusion_update(void);
extern void transition_draw_frame_mp(void);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern void packet_wait_flags(s32);
extern s32 mp_sce_gs_sync_v(s32);
extern s32 func_L39_005A4058(void);
extern void display_list_send(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void transition_fixed_packets_append(void);
extern void gfx_queue_display_copy(s32);
extern void gfx_put_draw_env_mp(void);
extern void queue_clear_packet(s32);
extern void fade_to_black_mp(s32);
extern void level_transition_end_mp(void);

/* Runs a whole level transition: begins it, then draws and updates frame by frame until the step
   callback reports done, fades out and ends it. If the destination level is negative it only
   shuts down. Returns 1. */
s32 level_transition_run_mp(void) {
    s32 done;

    net_update();
    if (requested_level_mp < 0) {
        level_transition_shutdown_mp();
        return 1;
    }
    done = 0;
    net_update();
    level_transition_begin_mp();
    net_update();
    D_001DA120_sda = 0;
    D_001DA121_sda = 0;
    while (1) {
        display_list_send();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        if (D_001DA144_sda != 0) {
            transition_fixed_packets_append();
        } else {
            gfx_queue_display_copy(1);
        }
        gfx_put_draw_env_mp();
        queue_clear_packet(0);
        if (done != 0) {
            break;
        }
        reset_draw_queues();
        pads_update_all();
        net_update();
        done = transition_update_mp(D_001DA120_sda);
        level_occlusion_mode = 0;
        occlusion_update();
        transition_draw_frame_mp();
        memcard_l39_update();
        save_l39_screen_update();
        packet_wait_flags(1);
        mp_sce_gs_sync_v(0);
        mp_menu_frame_count_b = mp_menu_frame_count + 1;
        if (pending_cutscene_id_mp == 0) {
            D_001DA121_sda = func_L39_005A4058() != 0;
        }
        D_001DA120_sda = mp_menu_load_state >= 2;
    }
    packet_wait_flags(1);
    mp_sce_gs_sync_v(0);
    if (D_001DA140_sda > 0.0f) {
        fade_to_black_mp(2);
    }
    level_transition_end_mp();
    return 1;
}
/* localdecomp:end func_L39_0060BE00 */

LINKER_REMNANT("asm/levels", func_L39_0060BF90);

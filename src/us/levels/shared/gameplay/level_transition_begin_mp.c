#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00609248 */
#include "vu0.h"


__asm__(".extern D_L39_0024BC6C, 16");
__asm__(".extern D_L39_0024BC40, 16");
__asm__(".extern D_L39_0024145C, 16");
__asm__(".extern D_L39_00244000, 16");
__asm__(".extern D_L39_0024BB64, 16");
__asm__(".extern D_L39_0024BB65, 16");
__asm__(".extern D_L39_0024BB66, 16");
__asm__(".extern D_L39_0024BB68_00609248, 16");
__asm__(".extern D_L39_0024BB6C_00609248, 16");
__asm__(".extern D_L39_0024BB70_00609248, 16");
__asm__(".extern D_L39_0024BB74, 16");
__asm__(".extern D_L39_00240408_00609248, 16");
extern u8 D_L39_0025F680_00609248[];
extern struct CollResult coll_result_mp_us;
extern struct MpTransitionState mp_transition_state_us;
extern s32 mp_sound_state_us[];
extern s32 mp_level_sound_defs_us;
extern s32 requested_level_mp_us;
extern s32 current_level_mp_us;
extern s32 pending_cutscene_id_mp_us;
extern struct TransitionRulesMp transition_rules_mp_us[];
extern TransitionType transition_types_mp_us[];
extern struct MpViewContext mp_view_context_us;
extern u8 fog_red_mp_us;
extern u8 fog_green_mp_us;
extern u8 fog_blue_mp_us;
extern f32 D_L39_0024BB68_00609248;
extern f32 D_L39_0024BB6C_00609248;
extern f32 D_L39_0024BB70_00609248;
extern f32 fog_far_intensity_mp_us;
extern f32 D_L39_0024E150[];
extern u8 level_toc_buffer_mp_us[];
extern s32 D_L39_00240408_00609248;
extern u8 mp_stream_state_level_us[];

extern s32 D_001DA138_sda_00609248;
extern s32 D_001DA13C_sda_00609248;
extern s32 D_001DA11C_sda_00609248;
extern s32 D_001DA118_sda_00609248;
extern void (*D_001DA110_sda_00609248)(void);
extern void (*D_001DA104_sda_00609248)(s32, s32);
extern s32 D_001DA108_sda_00609248;
extern s32 D_001DA10C_sda_00609248;
extern void (*D_001DA114_sda_00609248)(void);

extern void fill_words_us(void *, s32, s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void game_mode_apply_pending_mp(void);
extern void mp_flush_cache_us(s32);
extern void sound_set_reverb_us(s32, s32, s32, s32, s32);
extern void sound_before_pump_stub_us(void);
extern s32 sound_pump_us(void);
extern void sound_stop_all_mp_us(void);
extern void stream_reset_mp_us(void);
extern void sound_unload_bank_us(s32);
extern void sound_resolve_bank_references_us(void);
extern void gfx_set_fill_color_us(s32, s32, s32);
extern void mp_load_directory_entry_us(s32, void *);
extern s32 func_00195AE8(void);
extern void queue_level_change_cutscene_us(void);
extern void func_L01_004CADA0_00609248(void);
extern void transition_draw_scene_mp(void);

/* Starts a level transition: stops sound and banks, picks the transition type for the (from, to)
   level pair from a rule table, installs its callbacks, resets fog and view defaults, loads the
   destination's table of contents and calls the type's init callback. Returns 1. */
s32 level_transition_begin_mp_us(void) {
    s32 i;
    struct TransitionRulesMp *e;
    TransitionType *g;
    s32 mode;
    s32 saved;
    s32 v;
    s32 key;
    s32 m;

    fill_words_us(D_L39_0025F680_00609248, -1, 0x80);
    game_mode_push_mp(6, 2, 0, 0, 0);
    game_mode_apply_pending_mp();
    coll_result_mp_us.unk_10 |= 0x80000000;
    mp_flush_cache_us(0);
    sound_set_reverb_us(2, 0, 0, 0, 0);
    sound_before_pump_stub_us();
    sound_pump_us();
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    mp_stream_state_level_us[7] = 1;
    for (i = 0; i < 6; i++) {
        if (mp_sound_state_us[0x24 + i] != 0) {
            sound_unload_bank_us(mp_sound_state_us[0x24 + i]);
            sound_resolve_bank_references_us();
            mp_level_sound_defs_us = 0;
            mp_sound_state_us[0x24 + i] = 0;
        }
    }
    mp_transition_state_us.phase = 2;
    mp_transition_state_us.scene_index = -1;
    mp_transition_state_us.frame = -1;
    mp_transition_state_us.timer = 0;
    mp_transition_state_us.handle = -1;
    pending_cutscene_id_mp_us = 0;
    key = current_level_mp_us;
    m = requested_level_mp_us;
    D_001DA138_sda_00609248 = key;
    D_001DA13C_sda_00609248 = m;
    e = transition_rules_mp_us;
    i = 0;
    do {
        if (e->key == -1) {
            if (e->to_level == m) break;
        }
        if (e->key == key) {
            if (e->to_level == -1) break;
            if (e->to_level == m) break;
        }
        i++;
        e++;
    } while (i < 17);
    mode = 2;
    D_001DA11C_sda_00609248 = 0;
    D_001DA118_sda_00609248 = 0;
    if (i < 17) {
        D_001DA11C_sda_00609248 = e->unk_0C;
        D_001DA118_sda_00609248 = e->unk_08;
        mode = e->idx;
    }
    g = &transition_types_mp_us[mode];
    D_001DA110_sda_00609248 = transition_draw_scene_mp;
    D_001DA104_sda_00609248 = 0;
    D_001DA108_sda_00609248 = 0;
    D_001DA10C_sda_00609248 = 0;
    D_001DA114_sda_00609248 = 0;
    if (g->unk_04) D_001DA104_sda_00609248 = g->unk_04;
    if (g->unk_08) D_001DA108_sda_00609248 = g->unk_08;
    if (g->unk_0C) D_001DA10C_sda_00609248 = g->unk_0C;
    if (g->unk_10) D_001DA110_sda_00609248 = g->unk_10;
    if (g->unk_14) D_001DA114_sda_00609248 = g->unk_14;
    mp_view_context_us.unk_22C = 524288.0f;
    mp_view_context_us.unk_238 = 255.0f;
    mp_view_context_us.unk_23C = 128.0f;
    mp_view_context_us.unk_258 = 0x10;
    mp_view_context_us.unk_250 = 0;
    mp_view_context_us.unk_254 = 0;
    mp_view_context_us.unk_228 = 0.0f;
    v = g->type_id;
    mp_transition_state_us.scene_index = v;
    fog_red_mp_us = mp_view_context_us.unk_250;
    fog_green_mp_us = mp_view_context_us.unk_254;
    fog_blue_mp_us = mp_view_context_us.unk_258;
    D_L39_0024BB68_00609248 = mp_view_context_us.unk_228;
    D_L39_0024BB6C_00609248 = 524288.0f;
    D_L39_0024BB70_00609248 = 255.0f;
    fog_far_intensity_mp_us = 128.0f;
    gfx_set_fill_color_us(0, 0, 0);
    saved = requested_level_mp_us;
    coll_result_mp_us.unk_10 |= 0x80000000;
    qzero(D_L39_0024E150);
    D_L39_0024E150[2] = -1.0f;
    current_level_mp_us = saved;
    D_L39_00240408_00609248 = 0;
    (&D_L39_00240408_00609248)[1] = 0;
    mp_load_directory_entry_us(saved, level_toc_buffer_mp_us);
    func_00195AE8();
    queue_level_change_cutscene_us();
    func_L01_004CADA0_00609248();
    if (D_001DA104_sda_00609248 != 0) {
        D_001DA104_sda_00609248(D_001DA118_sda_00609248, D_001DA11C_sda_00609248);
    }
    return 1;
}
/* localdecomp:end func_L39_00609248 */

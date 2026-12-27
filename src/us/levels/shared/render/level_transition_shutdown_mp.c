#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/*
 * NTSC-U version of `level_transition_shutdown_mp` in
 * src/levels/shared/render/transition_draw_scene_mp.c. Constants changed from PAL to NTSC-U: 5 ->
 * 6.
 */
extern void mp_flush_cache_us(s32);

/* localdecomp:start func_L39_00609050 */


extern void func_0038CB78_00609050(void *, s32, s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void game_mode_apply_pending_mp(void);
extern void sound_set_reverb_us(s32, s32, s32, s32, s32);
extern void sound_before_pump_stub_us(void);
extern s32 sound_pump_us(void);
extern void sound_stop_all_mp_us(void);
extern void stream_reset_mp_us(void);
extern void sound_unload_bank_us(s32);
extern void sound_resolve_bank_references_us(void);
extern void memcard_l39_update_us(void);
extern void save_l39_screen_update_us(void);
extern s32 sound_set_disc_callback_us(s32);
extern void stream_pump_mp_us(s32);
extern void func_00195AE8(void);
extern void fade_to_black_mp_us(s32);
extern void load_level_chunk_from_disc(void);
extern void sound_disc_sync_us(s32);
extern void dmac_vif1_disable(void);

extern u8 D_L39_0025F680_00609050[];
extern s32 coll_result_mp_us[];
extern u8 mp_stream_state_level_us[];
extern s32 mp_sound_state_us[];
extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 mp_level_sound_defs_us;
__asm__(".extern D_L39_0024BC6C, 16");
extern s32 requested_level_mp_us;
__asm__(".extern D_L39_0024BC40, 16");
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024057C, 16");
extern s32 D_001D4CEC_sda_00609050;
extern s32 D_001D5BCC_sda_00609050;

/* Resets the front-end or game state after a mode change: clears buffers, runs audio and stream
 * resets, waits until pending jobs finish and clears the load request. */
void level_transition_shutdown_mp_us(void) {
    s32 i;
    s32 *p;

    func_0038CB78_00609050(D_L39_0025F680_00609050, -1, 0x80);
    game_mode_push_mp(6, 2, 0, 0, 0);
    game_mode_apply_pending_mp();
    coll_result_mp_us[4] |= 0x80000000;
    mp_flush_cache_us(0);
    sound_set_reverb_us(2, 0, 0, 0, 0);
    sound_before_pump_stub_us();
    sound_pump_us();
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    mp_stream_state_level_us[7] = 1;
    for (i = 0; i < 6; i++) {
        if (mp_sound_state_us[36 + i] != 0) {
            sound_unload_bank_us(mp_sound_state_us[36 + i]);
            sound_resolve_bank_references_us();
            mp_level_sound_defs_us = 0;
            mp_sound_state_us[36 + i] = 0;
        }
    }
    while (mp_memcard_block_us.state >= 3 || mp_memcard_block_us.request >= 0) {
        memcard_l39_update_us();
        save_l39_screen_update_us();
    }
    if (mp_memcard_block_us.pending != 0) {
        mp_memcard_block_us.pending = 0;
    }
    if (mp_memcard_block_us.file_status >= 0) {
        mp_memcard_block_us.file_status = -1;
    }
    D_001D4CEC_sda_00609050 = card_dialog_flags_mp_us & ~0x200;
    sound_set_disc_callback_us(0);
    mp_stream_state_level_us[7] = 0;
    stream_pump_mp_us(1);
    while (sound_pump_us() != 0) {
        func_00195AE8();
    }
    mp_stream_state_level_us[7] = 1;
    fade_to_black_mp_us(6);
    D_001D5BCC_sda_00609050 = requested_level_mp_us;
    load_level_chunk_from_disc();
    sound_disc_sync_us(0);
    mp_stream_state_level_us[7] = 0;
    dmac_vif1_disable();
}
/* localdecomp:end func_L39_00609050 */

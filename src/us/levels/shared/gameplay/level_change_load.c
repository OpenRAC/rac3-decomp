#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_005F1758 */


extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 requested_level_mp_us;
extern s32 D_L39_00240408_00609248;
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern s32 mp_level_sound_defs_us;
extern u8 mp_stream_state_level_us[];
extern u8 mp_sound_state_us[];
extern struct MpViewContext mp_view_context_us;
extern u8 fog_red_mp_us;
extern u8 fog_green_mp_us;
extern u8 fog_blue_mp_us;
extern f32 D_L39_0024BB68_00609248;
extern f32 D_L39_0024BB6C_00609248;
extern f32 D_L39_0024BB70_00609248;
extern f32 fog_far_intensity_mp_us;
extern char level_toc_buffer_mp_us[];

extern s32 level_transition_run_mp_us(void);
extern void fade_to_black_mp_us(s32);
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
extern s32 mp_sce_gs_sync_v_us(s32);
extern void memcard_l39_update_us(void);
extern void save_l39_screen_update_us(void);
extern s32 func_00195AE8(void);
extern s32 service_level_archive_load(void);
extern s32 sound_set_disc_callback_us(s32);
extern s32 sound_disc_sync_us(s32);
extern void dmac_vif1_disable(void);

/* Leaves the current level: fades to black, stops the sound and unloads its banks, resets the
   view context, then loads the requested level's archive, drawing frames until it is done. */
void level_change_load_us(void) {
    s32 i;

    if (level_transition_run_mp_us() != 0) {
        return;
    }
    if (requested_level_mp_us != 0x27) {
        fade_to_black_mp_us(6);
    }
    D_L39_00240408_00609248 = 0;
    current_level_mp_us = requested_level_mp_us;
    mp_flush_cache_us(0);
    sound_set_reverb_us(2, 0, 0, 0, 0);
    sound_before_pump_stub_us();
    sound_pump_us();
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    mp_stream_state_level_us[7] = 1;
    for (i = 0; i < 6; i++) {
        if (((SoundStateBankHandles *)mp_sound_state_us)->slots[i] != 0) {
            sound_unload_bank_us(((SoundStateBankHandles *)mp_sound_state_us)->slots[i]);
            sound_resolve_bank_references_us();
            mp_level_sound_defs_us = 0;
            ((SoundStateBankHandles *)mp_sound_state_us)->slots[i] = 0;
        }
    }
    mp_view_context_us.unk_258 = 0x10;
    mp_view_context_us.unk_250 = 0;
    mp_view_context_us.unk_254 = 0;
    mp_view_context_us.unk_228 = 0;
    mp_view_context_us.unk_22C = 524288.0f;
    mp_view_context_us.unk_238 = 255.0f;
    mp_view_context_us.unk_23C = 128.0f;
    fog_red_mp_us = mp_view_context_us.unk_250;
    fog_green_mp_us = mp_view_context_us.unk_254;
    fog_blue_mp_us = mp_view_context_us.unk_258;
    D_L39_0024BB68_00609248 = mp_view_context_us.unk_228;
    D_L39_0024BB6C_00609248 = 524288.0f;
    D_L39_0024BB70_00609248 = 255.0f;
    fog_far_intensity_mp_us = 128.0f;
    gfx_set_fill_color_us(0, 0, 0);
    mp_load_directory_entry_us(current_level_mp_us, level_toc_buffer_mp_us);
    mp_stream_state_level_us[7] = 1;
    do {
        mp_flush_cache_us(0);
        mp_sce_gs_sync_v_us(0);
        memcard_l39_update_us();
        save_l39_screen_update_us();
        func_00195AE8();
    } while (service_level_archive_load() == 0);
    while (mp_memcard_block_us.state != 2 || mp_memcard_block_us.request >= 0) {
        mp_flush_cache_us(0);
        mp_sce_gs_sync_v_us(0);
        memcard_l39_update_us();
        save_l39_screen_update_us();
        func_00195AE8();
    }
    while (sound_pump_us() != 0) {
    }
    sound_resolve_bank_references_us();
    sound_set_disc_callback_us(0);
    sound_disc_sync_us(0);
    sound_disc_sync_us(0);
    mp_stream_state_level_us[7] = 0;
    dmac_vif1_disable();
}
/* localdecomp:end func_L39_005F1758 */

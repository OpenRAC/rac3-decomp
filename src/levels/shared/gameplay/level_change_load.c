#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L39_005F3E38);

/* localdecomp:start func_L39_005F3E58 */
typedef struct ViewFogSettings {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 w250;
    s32 w254;
    s32 w258;
} ViewFogSettings;

typedef struct { u8 pad[0x90]; s32 slots[6]; } SoundStateBankHandles;
extern s32 requested_level_mp;
extern s32 level_load_state_mp;
extern s32 current_level_mp;
extern s32 mp_level_sound_defs;
extern u8 mp_stream_state[];
extern u8 mp_sound_state[];
extern ViewFogSettings mp_view_context;
extern u8 fog_red;
extern u8 fog_green;
extern u8 fog_blue;
extern f32 fog_near_distance_mp;
extern f32 fog_far_distance_mp;
extern f32 fog_near_intensity_mp;
extern f32 fog_far_intensity_mp;
extern char level_toc_buffer_mp[];

extern s32 level_transition_run_mp(void);
extern void fade_to_black_mp(s32);
extern void mp_flush_cache(s32);
extern void sound_set_reverb(s32, s32, s32, s32, s32);
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern void sound_stop_all_mp(void);
extern void stream_reset_mp(void);
extern void sound_unload_bank(s32);
extern void sound_resolve_bank_references(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void mp_load_directory_entry(s32, char *);
extern void mp_sce_gs_sync_v(s32);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern void net_update(void);
extern s32 func_L39_005A4058(void);
extern s32 sound_set_disc_callback(s32);
extern s32 sound_disc_sync(s32);
extern void func_L39_005FD6F8(void);

/* Leaves the current level: fades to black, stops the sound and unloads its banks, resets the
   view context, then loads the requested level's archive, drawing frames until it is done. */
void level_change_load(void) {
    s32 i;

    if (level_transition_run_mp() != 0) {
        return;
    }
    if (requested_level_mp != 0x27) {
        fade_to_black_mp(5);
    }
    level_load_state_mp = 0;
    current_level_mp = requested_level_mp;
    mp_flush_cache(0);
    sound_set_reverb(2, 0, 0, 0, 0);
    sound_before_pump_stub();
    sound_pump();
    sound_stop_all_mp();
    stream_reset_mp();
    mp_stream_state[7] = 1;
    for (i = 0; i < 6; i++) {
        if (((SoundStateBankHandles *)mp_sound_state)->slots[i] != 0) {
            sound_unload_bank(((SoundStateBankHandles *)mp_sound_state)->slots[i]);
            sound_resolve_bank_references();
            mp_level_sound_defs = 0;
            ((SoundStateBankHandles *)mp_sound_state)->slots[i] = 0;
        }
    }
    mp_view_context.w258 = 0x10;
    mp_view_context.w250 = 0;
    mp_view_context.w254 = 0;
    mp_view_context.f228 = 0;
    mp_view_context.f22C = 524288.0f;
    mp_view_context.f238 = 255.0f;
    mp_view_context.f23C = 128.0f;
    fog_red = mp_view_context.w250;
    fog_green = mp_view_context.w254;
    fog_blue = mp_view_context.w258;
    fog_near_distance_mp = mp_view_context.f228;
    fog_far_distance_mp = 524288.0f;
    fog_near_intensity_mp = 255.0f;
    fog_far_intensity_mp = 128.0f;
    gfx_set_fill_color(0, 0, 0);
    mp_load_directory_entry(current_level_mp, level_toc_buffer_mp);
    mp_stream_state[7] = 1;
    do {
        mp_flush_cache(0);
        mp_sce_gs_sync_v(0);
        memcard_l39_update();
        save_l39_screen_update();
        net_update();
    } while (func_L39_005A4058() == 0);
    mp_flush_cache(0);
    mp_sce_gs_sync_v(0);
    memcard_l39_update();
    save_l39_screen_update();
    net_update();
    while (sound_pump() != 0) {
    }
    sound_resolve_bank_references();
    sound_set_disc_callback(0);
    sound_disc_sync(0);
    sound_disc_sync(0);
    mp_stream_state[7] = 0;
    func_L39_005FD6F8();
}
/* localdecomp:end func_L39_005F3E58 */

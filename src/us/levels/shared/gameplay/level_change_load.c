#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005F3E58 (src/levels/shared/L39_005F3E38.c). */
/* localdecomp:start func_L39_005F1758 */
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
typedef struct {
    u8 pad[0x15C];
    s32 state;
    s32 f160;
    s32 pending;
} MenuState_005F1758;

extern MenuState_005F1758 mp_memcard_block_us;
extern s32 requested_level_mp_us;
extern s32 D_L39_00240408_00609248;
extern s32 current_level_mp_us;
__asm__(".extern D_L39_0024145C, 16");
extern s32 mp_level_sound_defs_us;
extern u8 mp_stream_state_level_us[];
extern u8 mp_sound_state_us[];
extern ViewFogSettings mp_view_context_us;
extern u8 fog_red_mp_us;
extern u8 fog_green_mp_us;
extern u8 fog_blue_mp_us;
extern f32 D_L39_0024BB68_00609248;
extern f32 D_L39_0024BB6C_00609248;
extern f32 D_L39_0024BB70_00609248;
extern f32 fog_far_intensity_mp_us;
extern char level_toc_buffer_mp_us[];

extern s32 level_transition_run_mp(void);
extern void fade_to_black_mp(s32);
extern void func_001264E0(s32);
extern void func_00194CB8(s32, s32, s32, s32, s32);
extern void func_00194760(void);
extern s32 func_00193680(void);
extern void sound_stop_all_mp_us(void);
extern void stream_reset_mp_us(void);
extern void func_00193C70(s32);
extern void func_00193C40(void);
extern void func_0038DA28(s32, s32, s32);
extern void func_00195048(s32, void *);
extern s32 func_00139E08(s32);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern s32 func_00195AE8(void);
extern s32 func_L39_005A23F0(void);
extern s32 func_00194C78(s32);
extern s32 func_00194B28(s32);
extern void func_L39_005FAF60(void);

void func_L39_005F1758(void) {
    s32 i;

    if (level_transition_run_mp() != 0) {
        return;
    }
    if (requested_level_mp_us != 0x27) {
        fade_to_black_mp(6);
    }
    D_L39_00240408_00609248 = 0;
    current_level_mp_us = requested_level_mp_us;
    func_001264E0(0);
    func_00194CB8(2, 0, 0, 0, 0);
    func_00194760();
    func_00193680();
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    mp_stream_state_level_us[7] = 1;
    for (i = 0; i < 6; i++) {
        if (((SoundStateBankHandles *)mp_sound_state_us)->slots[i] != 0) {
            func_00193C70(((SoundStateBankHandles *)mp_sound_state_us)->slots[i]);
            func_00193C40();
            mp_level_sound_defs_us = 0;
            ((SoundStateBankHandles *)mp_sound_state_us)->slots[i] = 0;
        }
    }
    mp_view_context_us.w258 = 0x10;
    mp_view_context_us.w250 = 0;
    mp_view_context_us.w254 = 0;
    mp_view_context_us.f228 = 0;
    mp_view_context_us.f22C = 524288.0f;
    mp_view_context_us.f238 = 255.0f;
    mp_view_context_us.f23C = 128.0f;
    fog_red_mp_us = mp_view_context_us.w250;
    fog_green_mp_us = mp_view_context_us.w254;
    fog_blue_mp_us = mp_view_context_us.w258;
    D_L39_0024BB68_00609248 = mp_view_context_us.f228;
    D_L39_0024BB6C_00609248 = 524288.0f;
    D_L39_0024BB70_00609248 = 255.0f;
    fog_far_intensity_mp_us = 128.0f;
    func_0038DA28(0, 0, 0);
    func_00195048(current_level_mp_us, level_toc_buffer_mp_us);
    mp_stream_state_level_us[7] = 1;
    do {
        func_001264E0(0);
        func_00139E08(0);
        memcard_l39_update();
        save_l39_screen_update();
        func_00195AE8();
    } while (func_L39_005A23F0() == 0);
    while (mp_memcard_block_us.state != 2 || mp_memcard_block_us.pending >= 0) {
        func_001264E0(0);
        func_00139E08(0);
        memcard_l39_update();
        save_l39_screen_update();
        func_00195AE8();
    }
    while (func_00193680() != 0) {
    }
    func_00193C40();
    func_00194C78(0);
    func_00194B28(0);
    func_00194B28(0);
    mp_stream_state_level_us[7] = 0;
    func_L39_005FAF60();
}
/* localdecomp:end func_L39_005F1758 */

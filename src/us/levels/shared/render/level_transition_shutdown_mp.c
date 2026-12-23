#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0060B750 (src/levels/shared/L39_0060B428.c): 5 -> 6 */
extern void func_001264E0(s32);

/* localdecomp:start func_L39_00609050 */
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

extern void func_0038CB78_00609050(void *, s32, s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void game_mode_apply_pending_mp(void);
extern void func_001264E0(s32);
extern void func_00194CB8(s32, s32, s32, s32, s32);
extern void func_00194760(void);
extern s32 func_00193680(void);
extern void sound_stop_all_mp_us(void);
extern void stream_reset_mp_us(void);
extern void func_00193C70(s32);
extern void func_00193C40(void);
extern void memcard_l39_update(void);
extern void save_l39_screen_update(void);
extern s32 func_00194C78(s32);
extern void stream_pump_mp_us(s32);
extern void func_00195AE8(void);
extern void fade_to_black_mp(s32);
extern void func_L39_005A2130(void);
extern void func_00194B28(s32);
extern void func_L39_005FAF60(void);

extern u8 D_L39_0025F680_00609050[];
extern s32 coll_result_mp_us[];
extern u8 mp_stream_state_level_us[];
extern s32 mp_sound_state_us[];
extern MemcardShutdownState mp_memcard_block_us;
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
void level_transition_shutdown_mp(void) {
    s32 i;
    s32 *p;

    func_0038CB78_00609050(D_L39_0025F680_00609050, -1, 0x80);
    game_mode_push_mp(6, 2, 0, 0, 0);
    game_mode_apply_pending_mp();
    coll_result_mp_us[4] |= 0x80000000;
    func_001264E0(0);
    func_00194CB8(2, 0, 0, 0, 0);
    func_00194760();
    func_00193680();
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    mp_stream_state_level_us[7] = 1;
    for (i = 0; i < 6; i++) {
        if (mp_sound_state_us[36 + i] != 0) {
            func_00193C70(mp_sound_state_us[36 + i]);
            func_00193C40();
            mp_level_sound_defs_us = 0;
            mp_sound_state_us[36 + i] = 0;
        }
    }
    while (mp_memcard_block_us.f15C >= 3 || mp_memcard_block_us.f164 >= 0) {
        memcard_l39_update();
        save_l39_screen_update();
    }
    if (mp_memcard_block_us.f17C != 0) {
        mp_memcard_block_us.f17C = 0;
    }
    if (mp_memcard_block_us.h18 >= 0) {
        mp_memcard_block_us.h18 = -1;
    }
    D_001D4CEC_sda_00609050 = card_dialog_flags_mp_us & ~0x200;
    func_00194C78(0);
    mp_stream_state_level_us[7] = 0;
    stream_pump_mp_us(1);
    while (func_00193680() != 0) {
        func_00195AE8();
    }
    mp_stream_state_level_us[7] = 1;
    fade_to_black_mp(6);
    D_001D5BCC_sda_00609050 = requested_level_mp_us;
    func_L39_005A2130();
    func_00194B28(0);
    mp_stream_state_level_us[7] = 0;
    func_L39_005FAF60();
}
/* localdecomp:end func_L39_00609050 */

#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005C1E10 (src/levels/shared/L39_005C1E10.c) */
/* localdecomp:start func_L39_005BFDC8 */
typedef struct MpStreamChannels {
    u8 pad0[0x2C];
    s16 h2C;
    u8 pad2E[0xE];
    s16 h3C;
    s16 h3E;
    u8 pad40[4];
    s32 w44;
    s16 h48;
    u8 pad4A[2];
    s16 h4C;
    s16 h4E;
    u8 pad50[0x1C];
    s32 w6C;
    u8 pad70[4];
    s16 h74;
    s16 h76;
    u8 pad78[0x1C];
    s32 w94;
    u8 pad98[4];
    s16 h9C;
    s16 h9E;
    u8 padA0[0x1C];
    s32 wBC;
    u8 padC0[4];
    s16 hC4;
    s16 hC6;
} MpStreamChannels;

extern s32 D_001D7CF8_sda;
extern s32 D_L39_0024C280_2;
__asm__(".extern D_L39_0024C280, 16");
extern s32 mp_stream_reset_wait_frames_us;
extern MpStreamChannels mp_stream_state_level_us;
extern void func_00194760(void);
extern void func_00194820(void);
extern s32 func_00193680(void);
extern s32 func_00139E08(s32);
extern void func_00194A38(s32);

/* Resets the audio stream state: stops the streams, waits for pending work to drain, then clears
 * the channel records of the stream block. */
void stream_reset_mp_us(void) {
    u16 t;
    D_001D7CF8_sda = 1;
    D_L39_0024C280_2 = 0xB4;
    func_00194760();
    func_00194820();
    while (func_00193680() != 0) {
        func_00139E08(0);
        if (mp_stream_reset_wait_frames_us == 0) {
            break;
        }
        mp_stream_reset_wait_frames_us--;
    }
    func_00194A38(1);
    t = mp_stream_state_level_us.h3C;
    mp_stream_state_level_us.h4E = 0;
    mp_stream_state_level_us.h4C = 0;
    mp_stream_state_level_us.w44 = 0;
    if (mp_stream_state_level_us.h3C != -1) {
        mp_stream_state_level_us.h48 = t;
    }
    mp_stream_state_level_us.h76 = 0;
    mp_stream_state_level_us.h74 = 0;
    mp_stream_state_level_us.w6C = 0;
    mp_stream_state_level_us.h9E = 0;
    mp_stream_state_level_us.h9C = 0;
    mp_stream_state_level_us.w94 = 0;
    mp_stream_state_level_us.hC6 = 0;
    mp_stream_state_level_us.hC4 = 0;
    mp_stream_state_level_us.wBC = 0;
    mp_stream_state_level_us.h2C = 0;
    mp_stream_state_level_us.h3C = -1;
    mp_stream_state_level_us.h3E = -1;
    D_001D7CF8_sda = 0;
}
/* localdecomp:end func_L39_005BFDC8 */

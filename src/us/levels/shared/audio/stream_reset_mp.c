#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_005BFDC8 */

extern s32 D_001D7CF8_sda;
extern s32 D_L39_0024C280_2;
__asm__(".extern D_L39_0024C280, 16");
extern s32 mp_stream_reset_wait_frames_us;
extern struct MpStreamStateLevel mp_stream_state_level_us;
extern void sound_before_pump_stub_us(void);
extern void sound_stop_all_streams_us(void);
extern s32 sound_pump_us(void);
extern s32 mp_sce_gs_sync_v_us(s32);
extern void sound_check_disc_idle_us(s32);

/* Resets the audio stream state: stops the streams, waits for pending work to drain, then clears
 * the channel records of the stream block. */
void stream_reset_mp_us(void) {
    u16 t;
    D_001D7CF8_sda = 1;
    D_L39_0024C280_2 = 0xB4;
    sound_before_pump_stub_us();
    sound_stop_all_streams_us();
    while (sound_pump_us() != 0) {
        mp_sce_gs_sync_v_us(0);
        if (mp_stream_reset_wait_frames_us == 0) {
            break;
        }
        mp_stream_reset_wait_frames_us--;
    }
    sound_check_disc_idle_us(1);
    t = mp_stream_state_level_us.unk_3C;
    mp_stream_state_level_us.unk_4E = 0;
    mp_stream_state_level_us.unk_4C = 0;
    mp_stream_state_level_us.unk_44 = 0;
    if (mp_stream_state_level_us.unk_3C != -1) {
        mp_stream_state_level_us.unk_48 = t;
    }
    mp_stream_state_level_us.unk_76 = 0;
    mp_stream_state_level_us.unk_74 = 0;
    mp_stream_state_level_us.unk_6C = 0;
    mp_stream_state_level_us.unk_9E = 0;
    mp_stream_state_level_us.unk_9C = 0;
    mp_stream_state_level_us.unk_94 = 0;
    mp_stream_state_level_us.unk_C6 = 0;
    mp_stream_state_level_us.unk_C4 = 0;
    mp_stream_state_level_us.unk_BC = 0;
    mp_stream_state_level_us.unk_2C = 0;
    mp_stream_state_level_us.unk_3C = -1;
    mp_stream_state_level_us.unk_3E = -1;
    D_001D7CF8_sda = 0;
}
/* localdecomp:end func_L39_005BFDC8 */

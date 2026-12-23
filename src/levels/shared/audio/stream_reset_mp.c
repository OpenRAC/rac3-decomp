#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C1E10 */
typedef struct MpStreamChannels {
    u8 pad0[0x2C];
    s16 h2C;
    u8 pad2E[0xE];
    s16 queued_track;
    s16 h3E;
    u8 pad40[4];
    s32 w44;
    s16 last_queued_track;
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

extern s32 D_001D7D38_sda;
extern s32 D_L39_0024C180_sda;
__asm__(".extern D_L39_0024C180, 16");
extern s32 mp_stream_reset_wait_frames;
extern MpStreamChannels mp_stream_state;
extern void sound_before_pump_stub(void);
extern void sound_stop_all_streams(void);
extern s32 sound_pump(void);
extern s32 mp_sce_gs_sync_v(s32);
extern void sound_check_disc_idle(s32);

/* Stops all streams, waits up to 180 frames for the sound system to finish and clears the
   channels and the queued tracks. */
void stream_reset_mp(void) {
    u16 queued_track;
    D_001D7D38_sda = 1;
    D_L39_0024C180_sda = 0xB4;
    sound_before_pump_stub();
    sound_stop_all_streams();
    while (sound_pump() != 0) {
        mp_sce_gs_sync_v(0);
        if (mp_stream_reset_wait_frames == 0) {
            break;
        }
        mp_stream_reset_wait_frames--;
    }
    sound_check_disc_idle(1);
    queued_track = mp_stream_state.queued_track;
    mp_stream_state.h4E = 0;
    mp_stream_state.h4C = 0;
    mp_stream_state.w44 = 0;
    if (mp_stream_state.queued_track != -1) {
        mp_stream_state.last_queued_track = queued_track;
    }
    mp_stream_state.h76 = 0;
    mp_stream_state.h74 = 0;
    mp_stream_state.w6C = 0;
    mp_stream_state.h9E = 0;
    mp_stream_state.h9C = 0;
    mp_stream_state.w94 = 0;
    mp_stream_state.hC6 = 0;
    mp_stream_state.hC4 = 0;
    mp_stream_state.wBC = 0;
    mp_stream_state.h2C = 0;
    mp_stream_state.queued_track = -1;
    mp_stream_state.h3E = -1;
    D_001D7D38_sda = 0;
}
/* localdecomp:end func_L39_005C1E10 */

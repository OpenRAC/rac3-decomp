#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C1E10 */
typedef struct MpStreamChannels {
    u8 pad0[0x2C];
    s16 unk_2C;
    u8 pad2E[0xE];
    s16 queued_track;
    s16 unk_3E;
    u8 pad40[4];
    s32 unk_44;
    s16 last_queued_track;
    u8 pad4A[2];
    s16 unk_4C;
    s16 unk_4E;
    u8 pad50[0x1C];
    s32 unk_6C;
    u8 pad70[4];
    s16 unk_74;
    s16 unk_76;
    u8 pad78[0x1C];
    s32 unk_94;
    u8 pad98[4];
    s16 unk_9C;
    s16 unk_9E;
    u8 padA0[0x1C];
    s32 unk_BC;
    u8 padC0[4];
    s16 unk_C4;
    s16 unk_C6;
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
    mp_stream_state.unk_4E = 0;
    mp_stream_state.unk_4C = 0;
    mp_stream_state.unk_44 = 0;
    if (mp_stream_state.queued_track != -1) {
        mp_stream_state.last_queued_track = queued_track;
    }
    mp_stream_state.unk_76 = 0;
    mp_stream_state.unk_74 = 0;
    mp_stream_state.unk_6C = 0;
    mp_stream_state.unk_9E = 0;
    mp_stream_state.unk_9C = 0;
    mp_stream_state.unk_94 = 0;
    mp_stream_state.unk_C6 = 0;
    mp_stream_state.unk_C4 = 0;
    mp_stream_state.unk_BC = 0;
    mp_stream_state.unk_2C = 0;
    mp_stream_state.queued_track = -1;
    mp_stream_state.unk_3E = -1;
    D_001D7D38_sda = 0;
}
/* localdecomp:end func_L39_005C1E10 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"

extern u8 mp_sound_state_us[];

/* localdecomp:start func_L39_005F1248 */
#include "vu0.h"

extern u8 mp_listener_history_us[];
extern s32 D_001D86FC_sda;
extern void sound_before_pump_stub_us(void);
extern s32 sound_pump_us(void);
extern void sound_stop_all_us(void);
extern s32 mp_sce_gs_sync_v_us(s32);
extern void sound_records_reset_us(void);

/* Shuts down pending loads: calls the load-wait routines, waits up to 180 frames for them to
 * finish, then clears a set of four vectors and 0x34 slot entries before calling `sound_records_reset_us`. */
void sound_stop_all_mp_us(void) {
    s32 i;
    struct SoundStopAllSlot *p;

    sound_before_pump_stub_us();
    sound_pump_us();
    sound_stop_all_us();
    D_001D86FC_sda = 0xB4;
    while (sound_pump_us() != 0) {
        mp_sce_gs_sync_v_us(0);
        if (D_001D86FC_sda == 0) {
            break;
        }
        D_001D86FC_sda--;
    }
    for (i = 3; i >= 0; i--) {
        qzero(mp_listener_history_us + i * 0x10);
    }
    p = (struct SoundStopAllSlot *)mp_sound_state_us;
    p->unk_48 = 0;
    for (i = 0x33; i >= 0; i--) {
        p->unk_C0 = 0;
        p->unk_D0 = 0;
        p = (struct SoundStopAllSlot *)(p->unk_80);
    }
    sound_records_reset_us();
}
/* localdecomp:end func_L39_005F1248 */

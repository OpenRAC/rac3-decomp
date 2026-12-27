#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_005C0AC8 */
extern s16 mp_stream_state_us[];
extern void stream_update_mp_us(void);
extern void sound_before_pump_stub_us(void);
extern void sound_pump_us(void);
extern void sound_after_pump_stub_us(void);
extern void func_L39_0058F078(s32);

/* Runs a fixed sequence of four calls (`stream_update_mp_us` and three SDK-range functions), looping
 * with func_L39_0058F078(10000) while the status in `mp_stream_state_us`[2] is nonzero if arg0 is set;
 * returns that status. */
s16 stream_pump_mp_us(s32 arg0) {
    struct MpStreamStateRecord *q;
    if (arg0 != 0) {
        while (1) {
            stream_update_mp_us();
            sound_before_pump_stub_us();
            sound_pump_us();
            sound_after_pump_stub_us();
            if (mp_stream_state_us[2] == 0) {
                break;
            }
            func_L39_0058F078(10000);
            if (mp_stream_state_us[2] == 0) {
                break;
            }
        }
    } else {
        stream_update_mp_us();
        sound_before_pump_stub_us();
        sound_pump_us();
        sound_after_pump_stub_us();
    }
    q = mp_stream_state_us;
    return q->read_status;
}
/* localdecomp:end func_L39_005C0AC8 */

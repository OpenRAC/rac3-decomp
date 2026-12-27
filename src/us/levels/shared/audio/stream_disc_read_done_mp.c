#include "common.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[4];
    s16 unk_04;
    u8 unk_06;
    u8 pad7[0x11];
    void (*unk_18)(s32, s32);
    s32 unk_1C;
} MpStreamDiscReadRecord;

/* localdecomp:start func_L39_005C0B70 */
extern MpStreamDiscReadRecord mp_stream_state_us;
extern s32 sound_disc_error_us(void);
extern void mp_flush_cache_us(s32);

/* Completion handler for a pending asynchronous request (only when a0 is 1): marks it done, and
 * calls the stored callback with its data and a success flag, clearing the callback. */
void stream_disc_read_done_mp_us(s32 a0) {
    MpStreamDiscReadRecord *p;
    void (*cb)(s32, s32);
    s32 data;
    s32 flag;

    if (a0 == 1) {
        p = &mp_stream_state_us;
        if (p->unk_04 == 0) {
            p->unk_18 = 0;
            p->unk_1C = 0;
        } else if (sound_disc_error_us() != 0) {
            p->unk_04 = 2;
        } else {
            mp_flush_cache_us(0);
            flag = p->unk_06 == 0;
            cb = p->unk_18;
            p->unk_04 = 0;
            p->unk_06 = 0;
            if (cb != 0) {
                data = p->unk_1C;
                p->unk_18 = 0;
                p->unk_1C = 0;
                cb(data, flag);
            }
        }
    }
}
/* localdecomp:end func_L39_005C0B70 */

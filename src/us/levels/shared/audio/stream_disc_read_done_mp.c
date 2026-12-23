#include "common.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[4];
    s16 h4;
    u8 b6;
    u8 pad7[0x11];
    void (*f18)(s32, s32);
    s32 f1C;
} MpStreamDiscReadRecord;

/* localdecomp:start func_L39_005C0B70 */
extern MpStreamDiscReadRecord mp_stream_state_us;
extern s32 func_00194C30(void);
extern void func_001264E0(s32);

/* Completion handler for a pending asynchronous request (only when a0 is 1): marks it done, and
 * calls the stored callback with its data and a success flag, clearing the callback. */
void stream_disc_read_done_mp_us(s32 a0) {
    MpStreamDiscReadRecord *p;
    void (*cb)(s32, s32);
    s32 data;
    s32 flag;

    if (a0 == 1) {
        p = &mp_stream_state_us;
        if (p->h4 == 0) {
            p->f18 = 0;
            p->f1C = 0;
        } else if (func_00194C30() != 0) {
            p->h4 = 2;
        } else {
            func_001264E0(0);
            flag = p->b6 == 0;
            cb = p->f18;
            p->h4 = 0;
            p->b6 = 0;
            if (cb != 0) {
                data = p->f1C;
                p->f18 = 0;
                p->f1C = 0;
                cb(data, flag);
            }
        }
    }
}
/* localdecomp:end func_L39_005C0B70 */

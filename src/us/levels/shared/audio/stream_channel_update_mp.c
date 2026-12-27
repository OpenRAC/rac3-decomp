#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/audio_types.h"


/* localdecomp:start func_L39_005BFEF0 */
extern void func_193D98(s32);
extern void func_194858(s32);
extern void func_194888(s32);
extern void func_1948B8(s32, void *, unsigned long);
extern void func_1948E8(s32, void *, unsigned long);
extern void func_193E80(s32, void *, unsigned long);
extern void func_194918(s32, void *, unsigned long);
extern s32 timer_tick_short_us(void *);
extern void func_0039DA48(s32, long);
extern void func_0039DA60(s32, long);
extern void stream_poll_callback_us(s32, long);
extern void func_0039D800(s32, long);

/* Updates a music stream slot: moves its state between 5, 6 and 0, pauses or resumes the stream by
 * a flag bit, and registers the ready and remaining-time callbacks while it plays. */
void stream_channel_update_mp_us(MpStreamChannelState *s) {
    s32 h;
    if (s->unk_0A != 9 && s->unk_00 != 0 && s->unk_00 != 0xFFFFFFFF) {
        if (s->unk_0A == 5) {
            if (s->unk_00 == 0) {
                s->unk_0A = 0;
            } else {
                func_193D98(s->unk_00);
                s->unk_0A = 6;
            }
        } else if (s->unk_0A == 6) {
            if (s->unk_00 == 0) s->unk_0A = 0;
        }
        if (s->unk_00 != 0) {
            if (s->unk_0C & 0x8000) {
                if (!(s->unk_0A & 0x8000)) {
                    func_194858(s->unk_00);
                    s->unk_0A |= 0x8000;
                }
                if (timer_tick_short_us(s->unk_0E) == 2) s->unk_0C = 4;
            } else if (s->unk_0A & 0x8000) {
                func_194888(s->unk_00);
                s->unk_0A ^= 0x8000;
            }
            if (!(s->unk_0A & 0x8000)) {
                if (s->unk_0A == 1 || s->unk_0A == 8 || s->unk_0A == 9) {
                } else if (s->unk_0A != 2 && s->unk_0A != 3) {
                    h = s->unk_00;
                    s->unk_00 = 0xFFFFFFFF;
                    func_1948B8(h, func_0039DA48, (u32)s);
                    func_1948E8(h, func_0039DA60, (u32)s);
                    func_193E80(h, stream_poll_callback_us, (u32)s);
                } else if (s->unk_00 != 0xFFFFFFFF && s->unk_0A == 2) {
                    func_194918(s->unk_00, func_0039D800, (u32)s);
                }
            }
        }
    } else if (s->unk_0A == 7 || s->unk_00 == 0) {
        s->unk_0A = 0;
    }
    if (s->unk_0A == 0) s->unk_04 = -1;
}
/* localdecomp:end func_L39_005BFEF0 */

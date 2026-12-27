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
    if (s->state != 9 && s->handle != 0 && s->handle != 0xFFFFFFFF) {
        if (s->state == 5) {
            if (s->handle == 0) {
                s->state = 0;
            } else {
                func_193D98(s->handle);
                s->state = 6;
            }
        } else if (s->state == 6) {
            if (s->handle == 0) s->state = 0;
        }
        if (s->handle != 0) {
            if (s->control & 0x8000) {
                if (!(s->state & 0x8000)) {
                    func_194858(s->handle);
                    s->state |= 0x8000;
                }
                if (timer_tick_short_us(s->unk_0E) == 2) s->control = 4;
            } else if (s->state & 0x8000) {
                func_194888(s->handle);
                s->state ^= 0x8000;
            }
            if (!(s->state & 0x8000)) {
                if (s->state == 1 || s->state == 8 || s->state == 9) {
                } else if (s->state != 2 && s->state != 3) {
                    h = s->handle;
                    s->handle = 0xFFFFFFFF;
                    func_1948B8(h, func_0039DA48, (u32)s);
                    func_1948E8(h, func_0039DA60, (u32)s);
                    func_193E80(h, stream_poll_callback_us, (u32)s);
                } else if (s->handle != 0xFFFFFFFF && s->state == 2) {
                    func_194918(s->handle, func_0039D800, (u32)s);
                }
            }
        }
    } else if (s->state == 7 || s->handle == 0) {
        s->state = 0;
    }
    if (s->state == 0) s->track = -1;
}
/* localdecomp:end func_L39_005BFEF0 */

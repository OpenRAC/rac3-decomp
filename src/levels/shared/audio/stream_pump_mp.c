#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/stream_pump_mp.h"
#include "structs/shared_audio_records.h"

typedef struct MpDiscReadRequest {
    u8 pad0[4];
    s16 unk_04;
    u8 unk_06;
    u8 pad7[0x11];
    void (*callback)(s32, s32);
    s32 callback2;
} MpDiscReadRequest;

/* localdecomp:start func_L39_005C2B10 */
extern s16 mp_stream_state[];
extern void stream_update_mp(void);
extern void sound_before_pump_stub(void);
extern void sound_pump(void);
extern void sound_after_pump_stub(void);
extern void spin_delay(s32);

/* Runs one stream update and sound pump; with wait set, repeats until the current disc read has
   finished. Returns the read status. */
/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
/* from rac2-decomp's func_002B7CE0, renamed */
s16 stream_pump_mp(s32 wait) {
    struct MpStreamStateRecord *stream;
    if (wait != 0) {
        while (1) {
            stream_update_mp();
            sound_before_pump_stub();
            sound_pump();
            sound_after_pump_stub();
            if (mp_stream_state[2] == 0) {
                break;
            }
            spin_delay(10000);
            if (mp_stream_state[2] == 0) {
                break;
            }
        }
    } else {
        stream_update_mp();
        sound_before_pump_stub();
        sound_pump();
        sound_after_pump_stub();
    }
    stream = mp_stream_state;
    return stream->read_status;
}
/* localdecomp:end func_L39_005C2B10 */

/* localdecomp:start func_L39_005C2BB8 */
extern MpDiscReadRequest mp_stream_state_short;
extern s32 sound_disc_error(void);
extern void mp_flush_cache(s32);

/* The disc completion callback (reason 1): on a disc error marks the read for retry, otherwise
   flushes the cache and calls the read's own callback with its argument and a success flag. */
void stream_disc_read_done_mp(s32 reason) {
    MpDiscReadRequest *stream;
    void (*callback)(s32, s32);
    s32 callback_arg;
    s32 succeeded;

    if (reason == 1) {
        stream = &mp_stream_state_short;
        if (stream->unk_04 == 0) {
            stream->callback = 0;
            stream->callback2 = 0;
        } else if (sound_disc_error() != 0) {
            stream->unk_04 = 2;
        } else {
            mp_flush_cache(0);
            succeeded = stream->unk_06 == 0;
            callback = stream->callback;
            stream->unk_04 = 0;
            stream->unk_06 = 0;
            if (callback != 0) {
                callback_arg = stream->callback2;
                stream->callback = 0;
                stream->callback2 = 0;
                callback(callback_arg, succeeded);
            }
        }
    }
}
/* localdecomp:end func_L39_005C2BB8 */

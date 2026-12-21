#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern s16 mp_poll_disc_read(s32);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_poll_disc_read */
extern s16 mp_stream_state[];
extern void mp_update_streams(void);
extern void sound_before_pump_stub(void);
extern void sound_pump(void);
extern void sound_after_pump_stub(void);
extern void func_00280108(s32);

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
/* mp_poll_disc_read: Pump the stream and disc services once or until idle when wait is set.
   Return the current read state. */
s16 mp_poll_disc_read(s32 wait) {
    s16 *service;
    if (wait != 0) {
        while (1) {
            mp_update_streams();
            sound_before_pump_stub();
            sound_pump();
            sound_after_pump_stub();
            if (mp_stream_state[2] == 0) {
                break;
            }
            func_00280108(10000);
            if (mp_stream_state[2] == 0) {
                break;
            }
        }
    } else {
        mp_update_streams();
        sound_before_pump_stub();
        sound_pump();
        sound_after_pump_stub();
    }
    service = mp_stream_state;
    return service[2];
}
/* localdecomp:end mp_poll_disc_read */

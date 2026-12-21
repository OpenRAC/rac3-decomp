#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_request_level */
typedef struct {
    u8 pad00[0x18];
    s16 fileStatus;
    u8 pad1A[0x17C - 0x1A];
    s32 pending;
} TransitionCard;
extern TransitionCard mp_memcard_block;
extern s32 mp_level_change_requested;
extern s32 mp_requested_level_002846D8 __attribute__((section(".sdata")));
extern s32 mp_current_level;
__asm__(".extern mp_current_level, 16");
extern s32 mp_previous_level;
__asm__(".extern mp_previous_level, 16");
extern s32 mp_card_dialog_flags;
__asm__(".extern mp_card_dialog_flags, 16");
extern void mp_level_request_hook_stub_002846D8(s32 *);

/* mp_request_level: Save the current level and request the destination. A destination of -1
   also clears card and transition state. */
void mp_request_level(s32 destination) {
    s32 request = destination;
    s32 nextLevel;
    mp_level_request_hook_stub_002846D8(&request);
    nextLevel = request;
    mp_level_change_requested = 1;
    mp_previous_level = mp_current_level;
    mp_requested_level_002846D8 = nextLevel;
    if (nextLevel == -1) {
        if (mp_memcard_block.pending != 0) {
            mp_memcard_block.pending = 0;
        }
        if (mp_memcard_block.fileStatus >= 0) {
            mp_memcard_block.fileStatus = nextLevel;
        }
        mp_card_dialog_flags &= ~0x200;
    }
}
/* localdecomp:end mp_request_level */

LINKER_REMNANT("asm/mp_core/remnants", func_00284758);

/* localdecomp:start mp_card_scratch_buffer */
extern s32  mp_packet_buffer_size[] __attribute__((section(".sdata")));
extern s8 mp_first_packet_buffer[];

/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 Forja contributors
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
/* from rac2-decomp's func_00288970, renamed */
/* mp_card_scratch_buffer: Store a scratch pointer for size bytes at the end of the workspace.
   Return 0 on success or clear out and return -1 above 256 KiB. */
s32 mp_card_scratch_buffer(u32 size, s32 *out) {
    if (size > 0x40000U) {
        *out = 0;
        return -1;
    }
    *out = (*(s32 *)((s32)mp_first_packet_buffer) + mp_packet_buffer_size[0]) - size;
    return 0;
}
/* localdecomp:end mp_card_scratch_buffer */

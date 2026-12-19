#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern s16 func_0028DAE8(s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028DAE8 */
extern s16 D_00225660[];
extern void func_0028D160(void);
extern void func_00194670(void);
extern void func_00193590(void);
extern void func_00194668(void);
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
s16 func_0028DAE8(s32 arg0) {
    s16 *q;
    if (arg0 != 0) {
        while (1) {
            func_0028D160();
            func_00194670();
            func_00193590();
            func_00194668();
            if (D_00225660[2] == 0) {
                break;
            }
            func_00280108(10000);
            if (D_00225660[2] == 0) {
                break;
            }
        }
    } else {
        func_0028D160();
        func_00194670();
        func_00193590();
        func_00194668();
    }
    q = D_00225660;
    return q[2];
}
/* localdecomp:end func_0028DAE8 */

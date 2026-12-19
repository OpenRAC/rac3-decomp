/* PAL mp_core near miss for src/mp_core/184C40.c. With the file's committed flags
 * `-O2 -G8 -fopt-stack -mno-check-zero-division`: 108 differing words (tools/check.py): retail saves
 * s0-s5 with `sq` and reads D_002407A4 with lui/lw, not through $gp. The earlier draft
 * assumed `-mvu0-use-vf0-vf2 -O2 -G8 -mno-check-zero-division @ps2as`, a line the file
 * does not use: with it the C gives 5 (the out[m] load is scheduled before the buf
 * loads). The file's flags were not changed: it also holds func_00184F08 (matched with
 * the current line) and hand-written ASM_FUNC blocks. */
#include "common.h"

extern f32 *D_002407A4;
extern f32 func_00184C40(f32);
extern void func_00184BE8(f32 *data, s32 count, s32 *index, f32 *value);

void func_00184CA8(f32 *out, f32 *in, f32 gain) {
    f32 buf[5];
    s32 idx;
    f32 val;
    s32 idx2;
    f32 val2;
    f32 p;
    f32 base;
    f32 a;
    f32 b;
    f32 v;
    f32 d;
    f32 cur;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;

    func_00184BE8(out, 0x40, &idx, &val);
    p = 1.0f;
    for (i = 0; i < 11; i++) {
        p *= 1.0f - in[1 + i] * in[1 + i];
    }
    base = gain - func_00184C40(p) * 0.5f;
    a = in[0] * in[0] + 1.0f;
    b = in[0] * -2.0f;
    for (i = 0, j = 0; i < 5; j += 32, i++) {
        buf[i] = base - func_00184C40(a + b * D_002407A4[j]) * 0.5f;
    }
    for (m = 1; m < 0x40; m++) {
        n = m >> 4;
        v = buf[n] + (f32)(m & 0xF) * 0.0625f * (buf[n + 1] - buf[n]);
        cur = out[m];
        d = (cur - v) * 0.5f;
        if (0.2630344033f < d) {
            d = 0.2630344033f;
        }
        d = (-1.0f < d) ? d : -1.0f;
        if (m < 0x10) {
            d *= (f32)m * 0.0625f;
        }
        out[m] = cur + d;
    }
    func_00184BE8(out, 0x40, &idx2, &val2);
    d = val - val2;
    for (m = 0; m < 0x40; m++) {
        out[m] += d;
    }
}

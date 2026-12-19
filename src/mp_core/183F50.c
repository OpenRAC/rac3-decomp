#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00183F50(f32 *, f32 *, s32);
extern void func_00184078(f32 *, f32 *, s32);
/* --- end of declarations from other files --- */

#include "cpu.h"
#include "structs/mp_voice_vu0.h"

extern s32 D_0024078C;
extern void func_001845F0(s32);

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00183F50);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00184078);
/* localdecomp:start func_001841B8 */
extern const u8 D_00000000[];
extern const u8 D_00000000_b[];
extern const u8 D_850[];
extern void func_001845C0(void);
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);

void func_001841B8(f32 *real, f32 *imag, s32 count) {
    s32 entry;

    func_001845C0();
    func_00184FF8((void *)0x11004000, real, count * sizeof(f32));
    func_00184FF8((void *)0x11004400, imag, count * sizeof(f32));
    if (count == 256) {
        entry = ((s32)D_00000000_b - (s32)D_00000000) >> 3;
    } else {
        entry = ((s32)D_850 - (s32)D_00000000) >> 3;
    }
    runVoiceMicroprogram(entry);
    func_00185108(real, (void *)0x11004000, count * sizeof(f32));
    func_00185108(imag, (void *)0x11004400, count * sizeof(f32));
}
/* localdecomp:end func_001841B8 */
/* localdecomp:start func_001842A0 */
extern const u8 D_00000000[];
extern const u8 D_00000000_b[];
extern const u8 D_850[];
extern const u8 D_DD8[];
extern const f32 D_001BD380[];
extern const f32 D_001BD780[];
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);

void func_001842A0(f32 *re, f32 *im, s32 n) {
    s32 entry;
    f32 r0, i0, rh, ih;

    if (n == 256) {
        entry = ((s32)D_00000000_b - (s32)D_00000000) >> 3;
    } else {
        entry = ((s32)D_850 - (s32)D_00000000) >> 3;
    }
    func_00184FF8((void *)0x11004000, re, n * sizeof(f32));
    func_00184FF8((void *)0x11004400, im, n * sizeof(f32));
    runVoiceMicroprogram(entry);
    entry = ((s32)D_DD8 - (s32)D_00000000) >> 3;
    r0 = ((f32 *)0x11004000)[0];
    rh = ((f32 *)0x11004000)[n >> 1];
    i0 = ((f32 *)0x11004400)[0];
    ih = ((f32 *)0x11004400)[n >> 1];
    func_00184FF8((void *)0x11004800, D_001BD380, n * sizeof(f32));
    runVoiceMicroprogram(entry);
    func_00185108(re, (void *)0x11004000, n * sizeof(f32));
    func_00185108(im, (void *)0x11004400, n * sizeof(f32));
    func_00184FF8((void *)0x11004800, D_001BD780, 0x400);
    re[0] = r0 + i0;
    re[n] = r0 - i0;
    im[0] = 0;
    im[n] = 0;
    re[n >> 1] = rh;
    im[n >> 1] = -ih;
}
/* localdecomp:end func_001842A0 */
/* localdecomp:start func_00184488 */
s32 func_00184488(u32 mode) {
    s32 result = 0;

    D_0024078C = mode;
    switch (mode) {
    case 2:
        func_001845F0(0);
        break;
    case 0:
    case 1:
    case 3:
    case 4:
        break;
    default:
        D_0024078C = 0;
        result = -1;
        break;
    }
    return result;
}
/* localdecomp:end func_00184488 */
/* localdecomp:start func_001844F0 */
s32 func_001844F0(void) {
    s32 result = 0;

    switch (D_0024078C) {
    case 1:
    case 3:
        func_001845F0(0);
        break;
    case 0:
    case 2:
    case 4:
        break;
    default:
        D_0024078C = 0;
        result = -1;
        break;
    }
    return result;
}
/* localdecomp:end func_001844F0 */
/* localdecomp:start func_00184558 */
void func_00184558(u32 *packet) {
    CpuSync();
    CpuSyncP();
    while (*(volatile u32 *)0x10008000 & 0x100) {
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = (u32)packet & 0x0FFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
}
/* localdecomp:end func_00184558 */

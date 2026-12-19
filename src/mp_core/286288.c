#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00286288 */
extern u8 D_0024DE30[];
extern s32 D_0024DBD8[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_0024D580[];
extern s32 D_0024453C;
extern void func_00280180();
#include "vu0.h"
/* from boot_elf's func_00398878 (src/boot_elf/text/398190.c), its twin */
void func_00286288(s32 *hdr, s32 base, s32 *src, s32 n) {
    s32 *list = hdr + 4;
    s32 cnt = hdr[0];
    s32 off = hdr[2];
    s32 size = hdr[3];
    s32 i;
    for (i = 0; i < cnt; i++, list++) {
        s32 v = *list;
        if (v == 0) D_0024DBD8[i] = (s32)D_0024DE30;
        else D_0024DBD8[i] = v - (off - (s32)D_0024DE30);
    }
    func_00280180(D_0024DE30, (u8 *)hdr + off, size);
    for (D_0024453C = 0; D_0024453C < n; D_0024453C++) {
        s32 a = *src++;
        s32 b = *src++;
        s32 c = *src++;
        s32 d = *src++;
        s32 e;
        e = plzcw_asm(d);
        e = 30 - e;
        D_0024D580[D_0024453C].a = ((base + a) << 4) + b;
        D_0024D580[D_0024453C].b = ((base + c) << 4) + e;
    }
}
/* localdecomp:end func_00286288 */

#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00294890(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00294890 */
#include "vu0.h"
extern s32 D_00240274_00294890;
extern s32 D_00240270_00294890;
extern s32 D_00240240_00294890;
__asm__(".extern D_00240274_00294890, 16");
__asm__(".extern D_00240270_00294890, 16");
__asm__(".extern D_00240240_00294890, 16");
extern s32 D_0024E3C0[];
void func_00294890(void) {
    s32 i;
    s32 *p = D_0024E3C0;
    D_00240274_00294890 = 0;
    D_00240270_00294890 = D_00240240_00294890;
    for (i = 0x3F; i >= 0; i--) {
        p[0] = 0;
        p[1] = 0;
        p += 4;
    }
}
/* localdecomp:end func_00294890 */

/* localdecomp:start func_002948D8 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } E_3A3128;
extern E_3A3128 D_0024E3C0_002948D8[];
extern s32 func_00126620();
/* from boot_elf's func_003A8A30 */
typedef struct { s32 base; s32 size; u8 pad8[0x28]; s32 cur; s32 count; } S_003A8678;
extern S_003A8678 D_00240240_002948D8 __attribute__((section(".sdata")));
s32 func_002948D8(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 cur = D_00240240_002948D8.cur;
    s32 v[4];
    s32 r;
    if (D_00240240_002948D8.size - (cur - D_00240240_002948D8.base) < a2 * 16) return -1;
    if (D_00240240_002948D8.count == 0x40) return -2;
    v[0] = a0;
    v[1] = cur;
    v[2] = a1 << 4;
    v[3] = 0;
    func_00126620(v, 1);
    r = D_00240240_002948D8.count++;
    ((E_3A3128 *)((u8 *)D_0024E3C0_002948D8 + r * 16))->f0 = D_00240240_002948D8.cur;
    D_0024E3C0_002948D8[r].f4 = a2;
    D_0024E3C0_002948D8[r].f8 = a3;
    D_00240240_002948D8.cur = D_00240240_002948D8.cur + a2 * 16;
    return r;
}
/* localdecomp:end func_002948D8 */

/* localdecomp:start func_002949D0 */
extern u8 D_002435F0_002949D0;
__asm__(".extern D_002435F0_002949D0, 8");
s32 func_002949D0(s32 arg0) {
    s32 i;
    s32 v;
    if (arg0 >= 100) {
        for (i = 0x3B; i >= 0; i--) {
            v = *(&D_002435F0_002949D0 + i);
            if (arg0 >= v && v != 0) {
                arg0 -= v;
                break;
            }
        }
    }
    return arg0;
}
/* localdecomp:end func_002949D0 */

#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_002865F8(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002865F8 */
extern s32 *D_00240290;
__asm__(".extern D_00240290, 16");
extern s32 D_00244448[5];
__asm__(".extern D_00244448, 32");
extern s32 *D_00244420;
__asm__(".extern D_00244420, 16");
extern s32 D_00244424;
__asm__(".extern D_00244424, 16");
extern s32 D_00244428;
__asm__(".extern D_00244428, 16");
extern s32 D_0024442C;
__asm__(".extern D_0024442C, 16");
extern s32 D_00244430;
__asm__(".extern D_00244430, 16");
extern char D_00242020[];
extern char D_00242030[];
extern s32 D_00247480[];
extern s32 *func_00284B30(s32, s32, char *, s32);
extern void func_00280220(s32 *, s32, s32);
extern void func_002867D0_002865F8(s32, s32);
extern s32 func_002948D8_002865F8(s32, s32, s32, char *);
extern void func_002849D8(s32, s32, s32);
extern void func_001264E0(s32);
extern void func_00284840(s32, s32);
extern void func_002849A8(void);

void func_002865F8(void)
{
    s32 *hdr = D_00240290;
    s32 *g;
    s32 i;
    s32 size;
    s32 *r;
    s32 addr;
    s32 n;

    i = 0;
    do {
        s32 j = i + 1;
        D_00244448[i] = (hdr[9 + i * 2] + 0x3F) & 0xFFFFFFC0u;
        i = j;
    } while (i < 5);
    size = (hdr[7] + 0x3F) & 0xFFFFFFC0u;
    g = D_00247480;
    r = func_00284B30(size, 0, D_00242020, 0x39E);
    func_00280220(r, hdr[6] + (s32)hdr, size);
    D_00244420 = r;
    D_00244424 = (s32)r + r[1];
    addr = g[4] + 0x30000;
    D_00244428 = (s32)r + r[2];
    D_00244430 = (s32)r + r[3];
    D_0024442C = (s32)r + r[4];
    if (r[0x54 / 4] != 0) {
        n = ((hdr[9] + 0x3F) & 0xFFFFFFC0u) >> 4;
        func_002867D0_002865F8(0, addr);
        D_00244420[0x94 / 4] = func_002948D8_002865F8(hdr[8] + (s32)hdr, n, n, D_00242030);
        func_002849D8(0, addr, 1);
    }
    if (D_00244420[0x58 / 4] != 0) {
        s32 m = (s32)func_00284B30(D_00244420[0x58 / 4], 0, D_00242020, 0x3CE);
        func_002867D0_002865F8(1, m);
        func_001264E0(0);
        func_00284840(1, m);
    }
    func_002849A8();
}
/* localdecomp:end func_002865F8 */

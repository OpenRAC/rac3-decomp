#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027C3E8 */
__asm__(".extern D_002441E4, 16");
__asm__(".extern D_002441E5, 16");
__asm__(".extern D_002441E6, 16");
__asm__(".extern D_002441E8, 16");
__asm__(".extern D_002441EC, 16");
__asm__(".extern D_002441F0, 16");
__asm__(".extern D_002441F4, 16");
typedef struct {
    u8 pad[0x450];
    s32 f450;
} E_3821E8;

typedef struct {
    u8 p0[0x228];
    f32 f228;
    f32 f22C;
    u8 p230[8];
    f32 f238;
    f32 f23C;
    u8 p240[0x10];
    s32 f250;
    s32 f254;
    s32 f258;
} S_3821E8;

extern u8 D_00244DC0_0027C3E8[];
extern S_3821E8 D_00246000;
extern u8 D_00244014, D_00244015, D_00244016;
extern u8 D_002441E4, D_002441E5, D_002441E6;
extern f32 D_00244034, D_00244038, D_0024403C, D_00244040;
extern f32 D_002441E8, D_002441EC, D_002441F0, D_002441F4;
extern s32 D_00244538, D_002441F8;
extern void func_0027D2E8();

void func_0027C3E8(s32 a) {
    s32 c;

    if (((E_3821E8 *)(a * 0x460 + (s32)D_00244DC0_0027C3E8))->f450 != 0) {
        D_00246000.f250 = D_00244014;
        D_00246000.f254 = D_00244015;
        D_00246000.f258 = D_00244016;
        D_00246000.f228 = D_00244034;
        D_00246000.f22C = D_00244038;
        D_00246000.f238 = D_0024403C;
        D_00246000.f23C = D_00244040;
        c = 0x40000;
    } else {
        D_00246000.f250 = D_002441E4;
        D_00246000.f254 = D_002441E5;
        D_00246000.f258 = D_002441E6;
        D_00246000.f228 = D_002441E8;
        D_00246000.f22C = D_002441EC;
        D_00246000.f238 = D_002441F0;
        D_00246000.f23C = D_002441F4;
        c = 0x7D0000;
    }

    D_00244538 = c;
    func_0027D2E8();
    D_002441F8 = 0;
}
/* localdecomp:end func_0027C3E8 */

/* localdecomp:start func_0027C4C8 */
extern unsigned char *D_00244300_0027C4C8 __attribute__((section(".sdata")));

int func_0027C4C8(int a0, int a1, int a2)
{
    unsigned char *base = D_00244300_0027C4C8;
    unsigned char *end = base + *(int *)base;
    unsigned short *node = (unsigned short *)(base + 4);
    int i2;
    int i1;
    int i0;
    i2 = a2 - node[0];
    if (i2 < 0) return 0;
    if (!(i2 < node[1])) return 0;
    if (!node[i2 + 2]) return 0;
    node = (unsigned short *)(base + node[i2 + 2] * 4);
    i1 = a1 - node[0];
    if (i1 < 0) return 0;
    if (!(i1 < node[1])) return 0;
    if (!node[i1 + 2]) return 0;
    node = (unsigned short *)(base + node[i1 + 2] * 4);
    i0 = a0 - node[0];
    if (i0 < 0 || !(i0 < node[1])) return 0;
    if (node[i0 + 2] == 0xFFFF) return 0;
    return (int)(end + node[i0 + 2] * 128);
}
/* localdecomp:end func_0027C4C8 */

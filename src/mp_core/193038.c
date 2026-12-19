#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193038 */
typedef struct {
    unsigned long a : 1;
    unsigned long b : 1;
    unsigned long c : 1;
    unsigned long d : 11;
    unsigned long e : 11;
    unsigned long f : 3;
    u16 g;
    u16 h;
    u8 pad8[8];
} Bits_13B0C8;
typedef struct {
    u8 pad0[8];
    u32 f8;
    u32 fC;
    u32 f10;
    u8 pad14[0xAD - 0x14];
    u8 fAD;
    u8 padAE[0xB7 - 0xAE];
    u8 fB7;
} S_13B0C8;
extern S_13B0C8 D_001A5810_00193038;
__asm__(".extern D_002413A0, 16");
__asm__(".extern D_00240430, 16");
__asm__(".extern D_00240434, 16");
extern u32 D_002413A0;
extern u16 D_00240430;
extern u16 D_00240434;
extern char D_00240B68[];
extern s32 func_00120048();
extern s32 func_001206F4();

void func_00193038(char *dst)
{
    Bits_13B0C8 st;
    u8 *p = (u8 *)&st;
    char tmp[16];
    u32 i;

    st.b = D_002413A0;
    st.a = D_001A5810_00193038.fAD;
    st.c = D_001A5810_00193038.f8;
    st.d = D_001A5810_00193038.fC;
    st.e = D_001A5810_00193038.f10;
    st.f = D_001A5810_00193038.fB7;
    st.g = D_00240430;
    st.h = D_00240434;
    for (i = 0; i < 8; i++) {
        func_00120048(tmp, D_00240B68, p[i]);
        func_001206F4(dst, tmp);
        dst += 2;
    }
}
/* localdecomp:end func_00193038 */

/* localdecomp:start func_00193178 */
__asm__(".extern D_002413A0_00193178, 16");
__asm__(".extern D_00240430_00193178, 16");
__asm__(".extern D_00240434_00193178, 16");
typedef union {
    u8 b[8];
    unsigned long q;
    struct { u32 a : 1; } f;
    u16 h[4];
} Cfg_13B208;
typedef struct {
    u8 pad0[8];
    s32 x8;
    s32 xC;
    s32 x10;
    u8 pad14[0xAD - 0x14];
    u8 xAD;
    u8 padAE[0xB7 - 0xAE];
    u8 xB7;
} S_143950_13B208;
extern S_143950_13B208 D_001A5810;
extern s32 D_002413A0_00193178;
extern s32 D_00240430_00193178;
extern s32 D_00240434_00193178;
void func_00193178(char *str) {
    Cfg_13B208 cfg;
    u8 *s = (u8 *)str;
    u8 *d = cfg.b;
    s32 hi, lo;
    s32 f1, f25, f2, f3, f14;
    while (*s != 0) {
        hi = -1;
        lo = -1;
        if (*s >= '0' && *s <= '9') {
            hi = *s - '0';
        } else if (*s >= 'A' && *s <= 'F') {
            hi = *s - 'A' + 10;
        }
        if (s[1] >= '0' && s[1] <= '9') {
            lo = s[1] - '0';
        } else if (s[1] >= 'A' && s[1] <= 'F') {
            lo = s[1] - 'A' + 10;
        }
        s += 2;
        *d++ = (hi << 4) + lo;
    }
    f1 = (s32)(cfg.q >> 1);
    f2 = (s32)(cfg.q >> 2);
    f3 = (s32)(cfg.q >> 3);
    f14 = (s32)(cfg.q >> 14);
    f25 = (s32)(cfg.q >> 25);
    D_002413A0_00193178 = f1 & 1;
    D_001A5810.xAD = cfg.f.a;
    D_001A5810.x8 = f2 & 1;
    D_001A5810.xC = f3 & 0x7FF;
    D_001A5810.x10 = f14 & 0x7FF;
    D_001A5810.xB7 = f25 & 7;
    D_00240430_00193178 = cfg.h[2];
    D_00240434_00193178 = cfg.h[3];
}
/* localdecomp:end func_00193178 */

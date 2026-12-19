#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00147900(u8 *);
extern void func_001479E8(u8 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00147900 */
extern void func_00147888(s32);
extern void func_00147810(s32);

void func_00147900(u8 *p)
{
    u32 *s = (u32 *)p;

    func_00147888(1);
    s[0] = *(volatile u32 *)0x1000B410;
    s[1] = *(volatile u32 *)0x1000B430;
    s[2] = *(volatile u32 *)0x1000B420;
    s[3] = *(volatile u32 *)0x1000B400;
    while (*(volatile u32 *)0x10002010 & 0xF0) {
    }
    func_00147810(0);
    s[4] = *(volatile u32 *)0x1000B010;
    s[5] = *(volatile u32 *)0x1000B020;
    s[6] = *(volatile u32 *)0x1000B000;
    s[7] = *(volatile u32 *)0x10002020;
    s[8] = *(volatile u32 *)0x10002010;
}
/* localdecomp:end func_00147900 */

/* localdecomp:start func_001479E8 */
/* libipu: restore the IPU and its DMA channels from a saved state; 2.9-ee-991111 */
typedef struct {
    u32 d4madr;     /* 0x00 */
    u32 d4tadr;     /* 0x04 */
    u32 d4qwc;      /* 0x08 */
    u32 d4chcr;     /* 0x0C */
    u32 d3madr;     /* 0x10 */
    u32 d3qwc;      /* 0x14 */
    u32 d3chcr;     /* 0x18 */
    u32 ipubp;      /* 0x1C */
} E_13A368;

extern void func_00147810_001479E8(u32);
extern void func_00147888_001479E8(u32);

void func_001479E8(u8 *arg) {
    E_13A368 *e = (E_13A368 *)arg;
    u32 bp = e->ipubp;
    u32 cmd = bp & 0x7F;
    u32 n = ((bp >> 16) & 3) + ((bp >> 8) & 0xF);
    u32 madr = e->d4madr - n * 16;
    u32 qwc = e->d4qwc + n;

    if (e->d3madr != 0 && e->d3qwc != 0) {
        *(volatile u32 *)0x1000B010 = e->d3madr;
        *(volatile u32 *)0x1000B020 = e->d3qwc;
        func_00147810_001479E8(e->d3chcr | 0x100);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = cmd;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    if (madr != 0 && qwc != 0) {
        *(volatile u32 *)0x1000B410 = madr;
        *(volatile u32 *)0x1000B430 = e->d4tadr;
        *(volatile u32 *)0x1000B420 = qwc;
        func_00147888_001479E8(e->d4chcr | 0x100);
    }
}
/* localdecomp:end func_001479E8 */

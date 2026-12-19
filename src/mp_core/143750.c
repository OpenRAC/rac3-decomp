#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00143750 */
typedef struct {
    u8 pad0[0xEC];
    u32 fEC;
    u8 padF0[4];
    int fF4;
    int fF8;
    u8 padFC[0x184 - 0xFC];
    int f184;
} S_1360D0;
typedef struct {
    u32 f0;
    u8 pad4[0xC - 4];
    int fC;
    int f10;
} In_1360D0;
int func_0012CD60(void);
int func_0012CDB0(void);

void func_00143750(S_1360D0 *s, In_1360D0 *in)
{
    u32 src;
    u32 dst;
    int n;
    int q;
    int stride;
    int cnt;
    u32 base;
    int i;
    int j;
    int di;
    u32 a;
    u32 b;

    src = in->f0 & 0x0FFFFFFF;
    base = s->fEC & 0x0FFFFFFF;
    if (s->f184 == 3 || s->fF4 == 0) {
        n = in->f10 * 0x180;
        q = n >> 4;
        if (s->fF4) {
            stride = (s->fF4 >> 4) * 0x180;
        } else {
            stride = n;
        }
        cnt = 1;
    } else {
        stride = (s->fF4 >> 4) * 0xC0;
        n = (in->f10 >> 1) * 0x180;
        q = n >> 4;
        cnt = 2;
    }
    for (i = 0; i < cnt; i++) {
        dst = base;
        for (j = 0; j < in->fC; j++) {
            di = func_0012CD60();
            *(volatile u32 *)0x1000D480 = 0;
            *(volatile u32 *)0x1000D410 = src;
            *(volatile u32 *)0x1000D420 = q;
            *(volatile u32 *)0x1000D400 = 0x101;
            if (di) {
                func_0012CDB0();
            }
            a = src + n;
            b = dst + stride;
            while (*(volatile u32 *)0x1000D400 & 0x100) {
            }
            di = func_0012CD60();
            *(volatile u32 *)0x1000D080 = 0;
            *(volatile u32 *)0x1000D010 = dst;
            *(volatile u32 *)0x1000D020 = q;
            *(volatile u32 *)0x1000D000 = 0x100;
            if (di) {
                func_0012CDB0();
            }
            while (*(volatile u32 *)0x1000D000 & 0x100) {
            }
            while (*(volatile u32 *)0x1000D020) {
            }
            dst = b;
            src = a;
        }
        base += s->fF8 * 0xC0;
    }
}
/* localdecomp:end func_00143750 */

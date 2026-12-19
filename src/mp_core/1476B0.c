#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void func_001476B0(void *s);
extern void func_001476B0();
/* --- end of declarations from other files --- */

/* localdecomp:start func_001476B0 */
extern s32 func_00147778();
extern s32 func_0012CD60(void);
extern s32 func_001433D0(s32, s32 *);
int func_0012CD60(void);
int func_0012CDB0(void);
extern s32 func_0012CDB0(void);
extern char D_001B6A10[];
typedef struct { u8 pad[0x868]; void *x868; } S_0013A030;

typedef struct { s32 type; s32 pad4; long f8; long f10; } Cb_0013A030;

void func_001476B0(void *s) {
    S_0013A030 *p = s;
    Cb_0013A030 cb;
    s32 r;

    ((void (*)(void *, char *))func_00147778)(p, D_001B6A10);
    cb.type = 2;
    func_001433D0((s32)p->x868, (s32 *)&cb);
    *(volatile s32 *)0x10002010 = 0x40000000;   /* IPU_CTRL */
    cb.type = 3;
    func_001433D0((s32)p->x868, (s32 *)&cb);
    r = func_0012CD60();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;   /* D_ENABLEW = D_ENABLER | ... */
    *(volatile s32 *)0x1000B000 = 0;            /* D3_CHCR */
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & 0xFFFEFFFF;
    if (r != 0) {
        func_0012CDB0();
    }
    *(volatile s32 *)0x1000B020 = 0;            /* D4_CHCR */
}
/* localdecomp:end func_001476B0 */

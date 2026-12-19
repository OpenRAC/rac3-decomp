#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern long func_0013FD88();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013FC20 */
typedef struct {
    u8 pad0[0x82C];
    int f82C;
    u8 pad830[0x868 - 0x830];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int f878;
} S_1325A0;
int func_00143448(int x);
void func_00147610(void);

void func_0013FC20(S_1325A0 *s)
{
    int cnt;
    u32 bp;
    int mode;
    u32 avail;

    cnt = 0;
    while ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        bp = *(volatile u32 *)0x10002020;
        mode = s->f82C;
        avail = ((bp & 0xFF00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7F);
        if ((mode == 0x20000000 || mode == 0x30000000 || mode == 0x40000000) && avail < 0x20 &&
            *(volatile u32 *)0x1000B420 == 0) {
            func_00143448(s->f868);
            if (s->f878) {
                goto err;
            }
            cnt = 0;
        }
        if (cnt++ > 0x1388) {
            func_00143448(s->f868);
            if (s->f878) {
            err:
                func_00147610();
                s->f82C = 0;
                return;
            }
            cnt = 0;
        }
    }
    s->f82C = 0;
}
/* localdecomp:end func_0013FC20 */

/* localdecomp:start func_0013FD88 */
typedef struct {
    u8 pad0[0x82C];
    s32 f82C;
    u8 pad830[0x868 - 0x830];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} S_132708;

extern s32 func_00143448_0013FD88(s32);
extern void func_00147610(void);

long func_0013FD88(S_132708 *p)
{
    long r;
    s32 n;
    u32 bp;
    s32 m;
    u32 avail;

    n = 0;
    while ((r = *(volatile long *)0x10002000) < 0 && !(*(volatile u32 *)0x10002010 & 0x4000)) {
        bp = *(volatile u32 *)0x10002020;
        m = p->f82C;
        avail = ((bp & 0xFF00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7F);
        if ((m == 0x20000000 || m == 0x30000000 || m == 0x40000000) && avail < 0x20
            && *(volatile u32 *)0x1000B420 == 0) {
            func_00143448_0013FD88(p->f868);
            if (p->f878 != 0) {
                func_00147610();
                break;
            }
            n = 0;
        }
        if (n++ >= 0x1F5) {
            func_00143448_0013FD88(p->f868);
            if (p->f878 != 0) {
                func_00147610();
                break;
            }
            n = 0;
        }
    }
    p->f82C = 0;
    return r;
}
/* localdecomp:end func_0013FD88 */

/* localdecomp:start func_0013FF08 */
extern void func_00140118();
extern long func_0013FD88();
typedef struct {
    u8 pad0[0x12C];
    s32 x12C;
    u8 pad130[0x828 - 0x130];
    s32 x828;
    s32 x82C;
    u8 pad830[0x848 - 0x830];
    s32 x848;
    s32 x84C;
    u8 pad850[0x858 - 0x850];
    s32 x858;
} S_132428;
/* libmpeg: get n bits through IPU FDEC; 2.9-ee-991111 */
static __inline__ void cmd_132888(S_132428 *p, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    p->x82C = cmd & 0xF0000000;
    if (p->x82C == 0x20000000 || p->x82C == 0x30000000 || p->x82C == 0x40000000) {
        p->x828 = 0;
    } else {
        p->x828 = 1;
    }
}

u32 func_0013FF08(S_132428 *p, s32 n) {
    u32 r;

    func_00140118(p);
    if (p->x828 != 0 || p->x84C < n) {
        cmd_132888(p, 0x40000000);
        p->x848 = func_0013FD88((S_132708 *)p);
    }
    r = (u32)p->x848 >> (0x20 - n);
    p->x84C = 0x20;
    cmd_132888(p, n | 0x40000000);
    p->x848 = func_0013FD88((S_132708 *)p);
    return r;
}
/* localdecomp:end func_0013FF08 */

/* localdecomp:start func_0013FFF0 */
extern void func_00140118();
extern long func_0013FD88();

s32 func_0013FFF0(S_132428 *s, s32 n) {
    u8 *p;
    long v;
    volatile s32 *hw;
    p = (u8 *)s;
    if (*(s32 *)(p + 0x828) != 0 || *(s32 *)(p + 0x84C) < n) {
        func_00140118(p);
        hw = (volatile s32 *)0x10002000; *hw = 0x40000000;
        *(s32 *)(p + 0x828) = 0;
        *(s32 *)(p + 0x82C) = 0x40000000;
        v = func_0013FD88((S_132708 *)p);
        *(s32 *)(p + 0x848) = (s32)v;
        *(s32 *)(p + 0x84C) = 0x20;
    }
    return (s32)((u32)*(s32 *)(p + 0x848) >> (-n));
}
/* localdecomp:end func_0013FFF0 */

/* localdecomp:start func_00140080 */
extern void func_00140118();
void func_00140080(u8 *p, s32 a1) {
    s32 t;
    func_00140118(p, a1);
    a1 = a1 | 0x40000000;
    *(volatile u32 *)0x10002000 = a1;
    t = a1 & 0xF0000000;
    *(s32 *)(p + 0x82C) = t;
    if (t == 0x20000000 || t == 0x30000000 || t == 0x40000000) {
        *(s32 *)(p + 0x828) = 0;
    } else {
        *(s32 *)(p + 0x828) = 1;
    }
    {
        long r = func_0013FD88((S_132708 *)p);
        *(s32 *)(p + 0x848) = (s32)r;
        *(s32 *)(p + 0x84C) = 0x20;
    }
}
/* localdecomp:end func_00140080 */

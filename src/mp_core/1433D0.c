#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
int func_00143448(int x);
extern s32 func_001433D0(s32, s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001433D0 */
#include "cpu.h"
#include "cpu.h"
typedef struct {
    s32 (*fn)();
    s32 arg;
    void *gp;
} E_135D50_00135D50;
typedef struct {
    u8 pad[0xC];
    E_135D50_00135D50 e[1];
} T_135D50_00135D50;
typedef struct {
    u8 pad[0x40];
    T_135D50_00135D50 *x40;
} S_135D50_00135D50;

s32 func_001433D0(s32 h, s32 *idx)
{
    S_135D50_00135D50 *s = (S_135D50_00135D50 *)h;
    T_135D50_00135D50 *t;
    void *org;
    s32 (*fn)();
    s32 r = 0;

    if (s != 0) {
        t = s->x40;
        if (t != 0) {
            fn = t->e[*idx].fn;
            if (fn != 0) {
                org = CpuSwapGp(t->e[*idx].gp);
                r = fn(h, idx, t->e[*idx].arg);
                CpuSwapGp(org);
            }
        }
    }
    return r;
}
/* localdecomp:end func_001433D0 */

/* localdecomp:start func_00143448 */
#include "cpu.h"
typedef struct {
    u8 pad0[0x18];
    s32 (*fn)(int, s32 *, s32);
    s32 pad1C;
    s32 gp;
} T_135DC8_00135DC8;

int func_00143448(int x) {
    s32 loc[8];
    loc[0] = 1;
    if (x != 0) {
        T_135DC8_00135DC8 *t = *(T_135DC8_00135DC8 **)(x + 0x40);
        if (t != 0) {
            s32 (*fn)(int, s32 *, s32) = t->fn;
            if (fn != 0) {
                void *old;
                s32 r;
                void *cur;
                old = CpuSwapGp((void *)t->gp);
                r = fn(x, loc, *(s32 *)((u8 *)t + loc[0] * 12 + 0x10));
                cur = CpuSwapGp(old);
            }
        }
    }
    return 1;
}
/* localdecomp:end func_00143448 */

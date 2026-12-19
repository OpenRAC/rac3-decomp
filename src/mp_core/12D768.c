#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0012D768(u64);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D768 */
extern void func_0012D550(int n);
extern void func_0012D560(int n);
extern void func_0012D550(int);
typedef struct N_125328 {
    struct N_125328 *next;
    u8 pad4[0xC];
    u64 f10;
    u64 f18;
    u64 f20;
} N_125328;
typedef struct {
    u8 pad0[0x18];
    N_125328 *head;
    s32 f1C;
} T_125328;
extern T_125328 D_0019F398_0012D768;

void func_0012D768(u64 now) {
    T_125328 *t = &D_0019F398_0012D768;
    N_125328 *n;
    u64 cur;
    u64 v;
    u32 mode;
    u32 sh;

    n = t->head;
    if (t->f1C >= 0) {
        return;
    }
    mode = *(volatile u32 *)0x10001010;
    if (n == 0) {
        func_0012D560(0);
        func_0012D550(mode & ~0x800);
        return;
    }
    cur = n->f20 + n->f10 - n->f18;
    for (n = n->next; n != 0; n = n->next) {
        v = n->f20 + n->f10 - n->f18;
        if (v < cur + 0x7333) {
            cur = v;
        } else {
            break;
        }
    }
    sh = mode & 3;
    if ((long)(cur - now) < 0x7333) {
        func_0012D560(*(volatile u32 *)0x10001000 + (int)(0x7333UL >> (sh << 2)));
        func_0012D550(mode & ~0x800);
        return;
    }
    func_0012D550(mode & ~0x800);
    func_0012D560((int)(cur >> (sh << 2)));
}
/* localdecomp:end func_0012D768 */

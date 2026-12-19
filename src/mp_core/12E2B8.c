#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012E2B8 */
typedef struct Alarm_125D18 {
    struct Alarm_125D18 *next;
    volatile int id;
    void *handler;
    void *arg;
} Alarm_125D18;
extern Alarm_125D18 *D_001CA5C0;
extern int func_0012DDA0(void);
extern s32 func_0012E108(int id, int time, void *cb, void *arg);
extern int func_0012DF90(int id);
extern s32 func_0012E258();
int func_0012CD60(void);
int func_0012CDB0(void);

int func_0012E2B8(int time, void *handler, void *arg)
{
    Alarm_125D18 *p;
    Alarm_125D18 *q;
    int di;
    int id;

    if (handler == 0) {
        return 0x80000016;
    }
    di = func_0012CD60();
    q = D_001CA5C0;
    if (q) {
        D_001CA5C0 = q->next;
    }
    p = q;
    if (p == 0) {
        if (di) {
            func_0012CDB0();
        }
        return 0x80008005;
    }
    id = func_0012DDA0();
    if (id < 0) {
        p->next = D_001CA5C0;
        D_001CA5C0 = p;
        p->id = 0;
        if (di) {
            func_0012CDB0();
        }
        return id;
    }
    p->handler = handler;
    p->arg = arg;
    p->id = id;
    func_0012E108(id, time, func_0012E258, p);
    func_0012DF90(id);
    if (di) {
        func_0012CDB0();
    }
    return ((u32)p << 4) | (id & 0xFE) | 1;
}
/* localdecomp:end func_0012E2B8 */

/* localdecomp:start func_0012E3E8 */
typedef struct Node_125E48 {
    struct Node_125E48 *next;
    volatile s32 id;
    s32 x8;
    s32 xC;
} Node_125E48;

extern Node_125E48 *D_001CA5C0_0012E3E8;
extern s32 func_0012DD30(void);
extern void func_0012E010(s32, s32, void *, Node_125E48 *);
extern s32 func_0012DEE0(s32);
extern s32 func_0012E258(void);

static inline Node_125E48 *alloc_125E48(void) {
    Node_125E48 *n = D_001CA5C0_0012E3E8;
    if (n != 0) {
        D_001CA5C0_0012E3E8 = n->next;
    }
    return n;
}

static inline void free_125E48(Node_125E48 *n) {
    n->next = D_001CA5C0_0012E3E8;
    D_001CA5C0_0012E3E8 = n;
}

s32 func_0012E3E8(s32 a, s32 b, s32 c) {
    Node_125E48 *n;
    s32 id;

    if (b == 0) {
        return 0x80000016;
    }
    n = alloc_125E48();
    if (n == 0) {
        return 0x80008005;
    }
    id = func_0012DD30();
    if (id < 0) {
        free_125E48(n);
        n->id = 0;
        return id;
    }
    n->x8 = b;
    n->xC = c;
    n->id = id;
    func_0012E010(id, a, func_0012E258, n);
    func_0012DEE0(id);
    return ((s32)n << 4) | (id & 0xFE) | 1;
}
/* localdecomp:end func_0012E3E8 */

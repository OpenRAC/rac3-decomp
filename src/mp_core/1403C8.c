#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
void func_001403C8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_001403C8 */
typedef struct {
    int f0;
    int pad4;
    int a[4];
    int b[4];
    u8 pad28[0x12C - 0x28];
    int n;
    u8 pad130[0x140 - 0x130];
} Blk_132D48;
typedef struct {
    u8 pad0[0x5A0];
    Blk_132D48 blk[2];
    int f820;
    u8 pad824[0x87C - 0x824];
    int f87C;
} S_132D48;
extern u64 D_001CCAC0[];
int func_0012CD60(void);
void func_0012CDB0(void);

static inline u64 tag_132D48(u32 addr, int id, int qwc)
{
    return ((u64)addr << 32) | ((u64)id << 28) | (u64)qwc;
}

void func_001403C8(S_132D48 *s)
{
    u64 *p;
    int i;
    int n;
    int idx;
    int di;
    int id;

    if (s->f87C == 0) {
        idx = s->f820;
        n = s->blk[idx].n;
        p = (u64 *)(((u32)D_001CCAC0 & 0x0FFFFFFF) | 0x20000000);
        for (i = 0; i < n; i++) {
            p[0] = tag_132D48(s->blk[idx].a[i] & 0x0FFFFFFF, 3, 0x30);
            p[2] = tag_132D48(s->blk[idx].b[i] & 0x0FFFFFFF, i == n - 1 ? 0 : 3, 0x30);
            p += 4;
        }
        di = func_0012CD60();
        CpuSync();
        *(volatile u32 *)0x1000D480 = s->blk[s->f820].f0;
        *(volatile u32 *)0x1000D430 = (u32)D_001CCAC0;
        *(volatile u32 *)0x1000D420 = 0;
        *(volatile u32 *)0x1000D400 = 0x105;
        if (di) {
            func_0012CDB0();
        }
    }
}
/* localdecomp:end func_001403C8 */

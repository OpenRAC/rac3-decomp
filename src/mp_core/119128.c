#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_00119128(void *, u32, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00119128 */
typedef struct Chunk_1170B8 {
    u32 prev_size;
    u32 size;
    struct Chunk_1170B8 *fd;
    struct Chunk_1170B8 *bk;
} Chunk_1170B8;

void *func_00119128(void *reent, u32 n, u32 elem_size)
{
    extern void *func_0011CAB0();
    extern void *func_0011D534();
    Chunk_1170B8 *p;
    u32 csz;
    u32 sz = n * elem_size;
    void *mem;

    mem = func_0011CAB0(reent, sz);

    if (mem == 0) {
        return 0;
    } else {
        p = (Chunk_1170B8 *)((char *)mem - 8);
        csz = p->size & ~3;
        do {
            u32 mzsz = csz - 4;
            if (mzsz <= 9 * sizeof(mzsz)) {
                u32 *mz = (u32 *)mem;
                if (mzsz >= 5 * sizeof(mzsz)) {
                    *mz++ = 0;
                    *mz++ = 0;
                    if (mzsz >= 7 * sizeof(mzsz)) {
                        *mz++ = 0;
                        *mz++ = 0;
                        if (mzsz >= 9 * sizeof(mzsz)) {
                            *mz++ = 0;
                            *mz++ = 0;
                        }
                    }
                }
                *mz++ = 0;
                *mz++ = 0;
                *mz = 0;
            } else {
                func_0011D534(mem, 0, mzsz);
            }
        } while (0);
        return mem;
    }
}
/* localdecomp:end func_00119128 */
TEXT_FILL(1);

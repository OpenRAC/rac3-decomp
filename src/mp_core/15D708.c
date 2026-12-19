#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_0015D798(u32 *state);
extern void func_0015D7D8(u32 *, const void *, u32);
extern void func_0015D938(u8 *, u32 *);

/* localdecomp:start func_0015D708 */
void func_0015D708(const void *key, u32 keySize, const void *data, u32 dataSize, u8 *out)
{
    u32 ctx[24];

    func_0015D798(ctx);
    if (key && keySize) {
        func_0015D7D8(ctx, key, keySize);
    }
    func_0015D7D8(ctx, data, dataSize);
    func_0015D938(out, ctx);
}
/* localdecomp:end func_0015D708 */

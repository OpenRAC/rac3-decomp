#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_0015D798(u32 *state);
extern void func_0015D7D8(u32 *, const void *, u32);
extern void func_0015D938(u8 *, u32 *);

/* localdecomp:start func_0015D6A8 */
void func_0015D6A8(const void *data, u32 size, u8 *digest) {
    u32 state[22];

    func_0015D798(state);
    func_0015D7D8(state, data, size);
    func_0015D938(digest, state);
}
/* localdecomp:end func_0015D6A8 */

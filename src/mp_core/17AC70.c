#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017ACE8(PeerRoom *);
extern s32 func_0017AC70(PeerRoom *);
/* --- end of declarations from other files --- */

extern s32 func_00177CA0(const u32 *, u32 *);
extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);
extern void func_0017B7F0(ChannelChain *);
extern void func_00178E10(u32 *);

/* localdecomp:start func_0017AC70 */
s32 func_0017AC70(PeerRoom *ctx) {
    u32 id = 0xFFFF;
    u8 buffer[16];

    if (ctx == 0 || ctx->id == 0) {
        return -1;
    }

    func_00177CA0((u32 *)ctx->transport, &id);
    func_001794F0(ctx, buffer, 15, 0);
    return func_00179128(ctx, id, buffer, 0, 0);
}
/* localdecomp:end func_0017AC70 */

/* localdecomp:start func_0017ACE8 */
void func_0017ACE8(PeerRoom *ctx) {
    u32 id = 0xFFFF;
    u8 buffer[0x10];
    s32 i = 0;

    func_00177CA0((u32 *)ctx->transport, &id);
    func_001794F0(ctx, buffer, 0x10, 0);
    func_00179128(ctx, id, buffer, 0, 0);
    func_0017B7F0(&ctx->chain);
    for (; i < ctx->count; i++) {
        func_00178E10((u32 *)&ctx->entries[i]);
    }
}
/* localdecomp:end func_0017ACE8 */

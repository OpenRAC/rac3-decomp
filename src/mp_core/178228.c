#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00178228(PeerState *ctx, u32 id);
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerHeader_178228;

extern u32 func_00175FA0(u32 *state);
extern s32 func_00176F48(PeerState *, u32, const void *, const void *, u32);

/* localdecomp:start func_00178228 */
void func_00178228(PeerState *ctx, u32 id) {
    PeerHeader_178228 header;
    u16 current;

    current = ctx->current;
    header.type = 0x81;
    header.size = 2;
    header.sequence = func_00175FA0((u32 *)ctx);
    header.flags = 0;
    header.source = ctx->localId;
    func_00176F48(ctx, id, &header, &current, 2);
}
/* localdecomp:end func_00178228 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00178298);

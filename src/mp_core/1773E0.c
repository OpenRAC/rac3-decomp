#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001773E0(void *ctx, void *packet, s32 size, void *buffer, s32 length);
extern s32 func_00177580(PeerState *, s32, void *, s32);
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerHeader_1777C0;

extern void *func_001778D0(s32 *state);
extern s32 func_00179120(void *p);
extern void func_00175F68(u32 *state);
extern u32 func_00175FA0(u32 *state);
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);
extern s32 func_001777C0(PeerState *peer, u8 *data, s32 size);

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_001773E0);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00177580);
/* localdecomp:start func_001777C0 */
s32 func_001777C0(PeerState *peer, u8 *data, s32 size) {
    PeerHeader_1777C0 header;
    void *channel;
    u32 type = 0xB0;

    channel = func_001778D0((s32 *)peer);
    if (channel == 0) {
        return 0;
    }
    header.type = type;
    header.source = peer->localId;
    header.flags = func_00179120(channel);
    header.size = size;
    header.sequence = func_00175FA0((u32 *)peer);
    func_00179128(channel, peer->localId, (u8 *)&header, data, header.size);
    if (size == 0) {
        func_00175F68((u32 *)peer);
    }
    return size;
}
/* localdecomp:end func_001777C0 */

#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001794F0(void *, u8 *, s32, s32);
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 channel;
    u16 size;
    u16 source;
    u16 sequence;
} PeerHeader_1794F0;

typedef struct {
    u8 pad00[8];
    u32 *transport;
    u8 id;
} Channel_1794F0;

extern s32 func_00177CA0(const u32 *, u32 *);
extern u32 func_00175FA0(u32 *state);
extern u32 func_0017C370(void);
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001521C0(void *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_001794F0 */
void func_001794F0(void *arg, u8 *out, s32 type, s32 size) {
    Channel_1794F0 *channel = arg;
    PeerHeader_1794F0 *header = (PeerHeader_1794F0 *)out;
    u32 source = 0xFFFF;
    u16 sequence;
    u8 id;

    func_00177CA0(channel->transport, &source);
    header->type = type | 0x80;
    header->size = size;
    sequence = func_00175FA0(channel->transport);
    id = channel->id;
    header->sequence = sequence;
    header->channel = id;
    header->source = source;
}
/* localdecomp:end func_001794F0 */
/* localdecomp:start func_00179570 */
s32 func_00179570(PeerRoom *room) {
    LobbyRequest *old;
    u32 now;
    s32 i;

    if (room == 0 || room->enabled != 0) {
        return -1;
    }
    now = func_0017C370();
    old = room->entries;
    func_00152150(&room->entries, room->count * 2 * sizeof(LobbyRequest));
    if (room->entries == 0) {
        room->entries = old;
        return -1;
    }
    for (i = 0; i < room->count; i++) {
        room->entries[i] = old[i];
    }
    func_001521C0(&old);
    room->count *= 2;
    for (; i < room->count; i++) {
        func_0011D534((void *)(i * sizeof(LobbyRequest) + (u32)room->entries), 0, sizeof(LobbyRequest));
        room->entries[i].time = now;
    }
    return 0;
}
/* localdecomp:end func_00179570 */

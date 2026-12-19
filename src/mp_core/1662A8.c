#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001662A8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_001662A8 */
/* The remote as this function fills it. */
typedef struct {
    s32 state;
    u8 pad04[4];
    u32 destination;
    u32 channel;
    DmeWriteCursor first;
    DmeWriteCursor second;
    DmeTime timer;
    DmeTime lastTimer;
    u8 pad50[0x10];
    u32 elapsed;
    u32 interval;
    u32 value;
    u32 alternate;
    u32 sequence;
    u8 pad74[0xC];
    s32 handle;
} Remote_1662A8;

typedef struct {
    u8 pad00[0x50];
    u32 firstSize;
    u32 secondSize;
} Session_1662A8;

typedef struct {
    u32 address;
    u32 port;
    s32 handle;
} Target_1662A8;

extern DmeHandshakeApi *D_001A1DE0;
extern s32 func_00166100(DmeEndpointState *, u32 *, s32 *);
extern s32 func_00166198(void *, u32 *, s32 *);
extern PoolEntry *func_001674C8(DmePool *);
extern s32 func_00161E28(DmeWriteCursor *, u32);
extern s32 func_00165910(void);
extern s32 func_001532B0(DmeTime *);
extern s32 func_001658B8(void);
extern s32 func_00168768(DmeEndpointState *, DmeRemote *, DmeHandshake *);
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

s32 func_001662A8(DmeEndpointState *ctx, Target_1662A8 *target, Remote_1662A8 **out) {
    DmeHandshake message;
    DmePacketHeader header;
    u32 address;
    s32 port;
    Remote_1662A8 *entry;
    s32 result;

    if (!out) {
        return 1;
    }
    *out = 0;
    if (!ctx) {
        return 2;
    }
    address = 0;
    port = 0;
    func_00166100(ctx, &address, &port);
    if (target->port == port && address == target->address) {
        return 21;
    }
    address = 0;
    port = 0;
    func_00166198(ctx, &address, &port);
    if (target->port == port && address == target->address) {
        return 21;
    }
    entry = (Remote_1662A8 *)func_001674C8((DmePool *)ctx);
    if (!entry) {
        return 7;
    }
    *out = entry;
    if (func_00161E28(&entry->first, ((Session_1662A8 *)ctx)->firstSize) != 0
        || func_00161E28(&entry->second, ((Session_1662A8 *)ctx)->secondSize) != 0) {
        entry->state = 6;
        return 7;
    }
    entry->state = 9;
    entry->value = func_00165910();
    entry->sequence = func_00165910();
    entry->channel = target->port;
    entry->destination = target->address;
    func_001532B0(&entry->timer);
    func_001532B0(&entry->lastTimer);
    entry->interval = 1000;
    entry->elapsed = 0;
    entry->handle = target->handle;
    if (func_001658B8() == 1) {
        D_001A1DE0->negative(-1, entry->handle, &message);
        result = func_00168768(ctx, (DmeRemote *)entry, &message);
    } else {
        func_00167530(ctx, (DmeRemote *)entry, 4, &header);
        header.flags |= 0x40;
        result = func_00167608(ctx, (DmeRemote *)entry, &header, 0, 0);
    }
    if (result) {
        entry->state = 6;
        return 7;
    }
    return 0;
}
/* localdecomp:end func_001662A8 */

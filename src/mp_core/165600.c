#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165730();
extern s32 func_00165600(DmeService *, u32, u32);
/* --- end of declarations from other files --- */

/* The host-change message 00165600 sends to every connected peer. */
typedef struct {
    u32 magic;
    u32 type;
    u32 host;
} DmeHostMessage;

extern s32 func_00165300(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);

/* localdecomp:start func_00165600 */
s32 func_00165600(DmeService *svc, u32 start, u32 host)
{
    DmeHostMessage message;
    s32 found = 0;
    u32 index = 0;
    DmePeerRef *peer;

    message.magic = 0xEFF0CDAB;
    message.type = 3;
    message.host = host;
    if (start != 0) {
        if (host < start) {
            index = start - 1;
        }
    } else {
        index = svc->count - 1;
    }
    for (; host < index; index--) {
        if (svc->entries[index].type == 3) {
            found = 1;
        }
        if (svc->entries[index].type == 4) {
            found = 1;
        }
    }
    if (found == 0) {
        peer = svc->entries;
        for (index = 0; index < svc->count; index++, peer++) {
            if (peer->type == 3 || peer->type == 4) {
                func_00165300(svc, peer, 7, (s32)&message, sizeof(message));
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00165600 */
typedef struct {
    u8 pad00[8];
    u32 addressA;
    u32 addressB;
    u16 portA;
    u16 portB;
    u16 id;
} DmeJoinInfo_165730;

typedef struct {
    u8 pad00[0x2C];
    s32 (*setKey)(s32 handle, s32 client, u8 *key);
    u8 pad30[0x54 - 0x30];
    void (*makeKey)(u8 *key);
} KeyApi_165730;

extern KeyApi_165730 *D_001A1DE0;
extern s32 func_001661F8(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern void func_00166520();
extern s32 func_00166DF0(DmeEndpointState *ctx, DmeRemote *conn);

/* localdecomp:start func_00165730 */
s32 func_00165730(DmeService *svc, DmeJoinInfo_165730 *info, DmePeerRef *ref)
{
    u32 remoteAddress[2];
    u8 key[0x40];
    DmeSlot *slot;
    DmeRemote *remote;
    u32 index;
    u32 addressA;
    u32 addressB;
    u16 id;

    if (svc == 0) {
        return 0;
    }
    if (info == 0) {
        return 0;
    }
    index = 0;
    addressA = info->addressA;
    addressB = info->addressB;
    id = info->id;
    slot = svc->slots;
    for (; index < 32; index++, slot++) {
        remote = slot->handle;
        if (remote == 0) {
            continue;
        }
        /* FAKEMATCH: no-op increment and decrement of portB, keeps its load where retail has it (permuter find) */
        info->portB++;
        info->portB--;
        if (func_001661F8(svc->context, remote, &remoteAddress[0], &remoteAddress[1]) != 0) {
            return 0;
        }
        if (remoteAddress[1] == 0) {
            continue;
        }
        if (remoteAddress[0] == addressA && remoteAddress[1] == info->portA) {
            ref->valueA = addressB;
            ref->valueB = info->portB;
            ref->first = remote;
        } else if (remoteAddress[0] == addressB && remoteAddress[1] == info->portB) {
            ref->valueA = addressA;
            ref->valueB = info->portA;
            ref->second = remote;
        } else {
            continue;
        }
        func_00166520(remote, id);
        if (D_001A1DE0 != 0) {
            D_001A1DE0->makeKey(key);
            D_001A1DE0->setKey(-1, id, key);
        }
        func_00166DF0(svc->context, remote);
        ref->type = 2;
        slot->handle = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00165730 */
TEXT_FILL(1);

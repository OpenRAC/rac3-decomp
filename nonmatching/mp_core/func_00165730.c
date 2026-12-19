/* Near miss of func_00165730 (src/mp_core/165600.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 5 diff (tools/check.py --target mp_core).
   What differs: the scheduler moves the lui/addiu of &D_001A1DE0 above `jal func_00166520`;
   retail computes it after the call. Everything else matches. Calling func_00166520 in each
   arm instead of after the if/else gives 69. The join record's layout (addresses at 8 and 0xC,
   ports at 0x10 and 0x12, id at 0x14) and the key table's entries at 0x2C and 0x54 are local
   types. */
#include "structs/mp_dme_item.h"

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
extern void func_00166520(DmeRemote *, u32);
extern s32 func_00166DF0(DmeEndpointState *ctx, DmeRemote *conn);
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

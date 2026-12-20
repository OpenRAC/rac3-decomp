#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165390(DmeService *svc, u32 index);
extern s32 func_00165400(DmeService *, DmeRemote *, s32);
/* --- end of declarations from other files --- */

/* The word at 0x1A4 of a DmeService (inside its padding): this player's id. */
typedef struct {
    u8 pad000[0x1A4];
    u32 playerId;
} DmeServiceId;

typedef struct {
    u32 magic;
    u32 type;
    u32 playerId;
} DmeLeaveMessage;

extern s32 func_00165300(DmeService *, DmePeerRef *, u8, DmeLeaveMessage *, u32);

/* localdecomp:start func_00165390 */
s32 func_00165390(DmeService *svc, u32 index)
{
    DmeLeaveMessage message;

    if (index >= svc->count) {
        return 8;
    }
    message.magic = 0xEFF0CDAB;
    message.type = 2;
    message.playerId = ((DmeServiceId *)svc)->playerId;
    return func_00165300(svc, &svc->entries[index], 7, &message, sizeof(message));
}
/* localdecomp:end func_00165390 */
/* localdecomp:start func_00165400 */
typedef struct {
    u8 pad000[0x1AC];
    void (*onError)(s32, s32, s32);
    u8 pad1B0[4];
    void (*onHostChange)(s32, s32);
    void (*onLeave)(s32, s32);
} DmeServiceCb_165400;

extern s32 func_001646B0(DmeService *, DmeRemote *);
extern void func_00166490(DmeEndpointState *, DmeRemote *);
extern void func_00164700(DmeService *, s32 *, s32 *);
extern void func_001639C8(DmeService *);
extern s32 func_00165598(DmeService *, s32 *);
extern s32 func_00165600(DmeService *, u32, u32);
extern void *func_0011D534(void *, s32, u32);
s32 func_00165400(DmeService *svc, DmeRemote *remote, s32 unused)
{
    s32 index = -2;
    s32 type = 0;
    s32 host = -2;
    s32 next = -2;
    DmePeerRef *ref;
    DmeServiceCb_165400 *cb = (DmeServiceCb_165400 *)svc;

    index = func_001646B0(svc, remote);
    if (index == -2) {
        func_00166490(svc->context, remote);
        func_00164700(svc, &type, &host);
        if (type == 5 || type == 0) {
            func_001639C8(svc);
            if (cb->onError != 0) {
                cb->onError(-2, 0, 6);
            }
            return 6;
        }
        return 0;
    }
    ref = &svc->entries[index];
    func_00164700(svc, &type, &host);
    if (type == 5 || type == 0) {
        func_001639C8(svc);
        if (cb->onError != 0) {
            cb->onError(-2, 0, 6);
        }
        return 6;
    }
    if (ref->first != 0) {
        func_00166490(svc->context, ref->first);
    }
    if (ref->second != 0) {
        func_00166490(svc->context, ref->second);
    }
    cb->onLeave(index, 1);
    if (ref->type == 4) {
        func_00165598(svc, &next);
    }
    func_0011D534(ref, 0, sizeof(*ref));
    ref->first = 0;
    ref->second = 0;
    {
        s32 h = host;
        if (next != -2) {
            cb->onHostChange(next, h);
        }
    }
    func_00165600(svc, host, index);
    return 0;
}
/* localdecomp:end func_00165400 */

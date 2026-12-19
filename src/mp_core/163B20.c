#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00163B20(DmeService *svc, s32 target, u8 flags, const void *data, u32 size);
extern s32 func_00163CC8();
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

/* A DmePeerRef's link flags (0x1C and 0x20, inside its padding). */
typedef struct {
    u8 pad00[0x1C];
    s32 linked;
    s32 shared;
} DmePeerLink;

/* Whether a DmeService may broadcast through its endpoint (0x1A8, inside its
 * padding). */
typedef struct {
    u8 pad000[0x1A8];
    s32 broadcast;
} DmeServiceBroadcast;

extern s32 func_00166870(DmeEndpointState *ctx, u8 flags, const void *data, u32 size);
extern s32 func_00165300(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);

/* localdecomp:start func_00163B20 */
s32 func_00163B20(DmeService *svc, s32 target, u8 flags, const void *data, u32 size)
{
    DmePeerRef *peer;
    u32 index;
    s32 result = 0;
    s32 broadcast = 0;

    if (svc == 0) {
        return 2;
    }
    if (target == -1) {
        peer = svc->entries;
        for (index = 0; index < svc->count; index++, peer++) {
            if (((DmePeerLink *)peer)->linked == 0) {
                continue;
            }
            if (((DmePeerLink *)peer)->shared != 0 && !(flags & 4) &&
                ((DmeServiceBroadcast *)svc)->broadcast != 0) {
                broadcast = 1;
                continue;
            }
            if (peer->type == 3 || peer->type == 4) {
                result = func_00165300(svc, peer, flags, (s32)data, size);
            }
            if (result != 0 && result != 6) {
                return result;
            }
        }
        if (broadcast) {
            result = func_00166870(svc->context, flags, data, size);
            if (result != 0) {
                return 7;
            }
        }
    } else {
        if ((u32)target >= svc->count) {
            return 8;
        }
        peer = &svc->entries[target];
        if (peer->type == 3 || peer->type == 4) {
            result = func_00165300(svc, peer, flags, (s32)data, size);
        }
    }
    return result;
}
/* localdecomp:end func_00163B20 */
/* localdecomp:start func_00163CC8 */
s32 func_00163CC8(DmeService *svc, u32 playerId)
{
    DmeLeaveMessage message;
    DmePeerRef *peer;
    u32 index;
    s32 result = 0;

    message.magic = 0xEFF0CDAB;
    message.type = 2;
    message.playerId = playerId;
    if (svc == 0) {
        return 2;
    }
    ((DmeServiceId *)svc)->playerId = playerId;
    peer = svc->entries;
    for (index = 0; index < svc->count; index++, peer++) {
        if (peer->type == 3 || peer->type == 4) {
            result = func_00165300(svc, peer, 7, (s32)&message, sizeof(message));
        }
        if (result != 0 && result != 6) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end func_00163CC8 */

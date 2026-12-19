#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00163FF8(DmeService *, DmeRemote *, s32);
extern void func_001641A8(void);
extern void func_001641B0(DmeService *, DmeRemote *, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00163FF8 */
/* DmeHandshakeApi (structs/mp_dme_item.h) with the key maker at 0x54. */
typedef struct {
    u8 pad00[0x2C];
    void (*setKey)(s32 handle, s32 slot, u8 *key);
    u8 pad30[0x54 - 0x30];
    void (*makeKey)(u8 *key);
} KeyApi_163FF8;

extern KeyApi_163FF8 *D_001A1DE0;
extern void func_00164700(DmeService *, s32 *, s32 *);
extern s32 func_00164770(DmeService *ctx);
extern void func_00166520();
extern s32 func_00166DF0(DmeEndpointState *ctx, DmeRemote *conn);
extern s32 func_00166EE8(DmeEndpointState *, DmeRemote *);
extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
extern s32 func_001532B0(DmeTime *timer);

/* A remote asks to join. Kind 7: it gets a free peer entry and a fresh key, else it is refused.
   Otherwise it waits in one of 32 slots and is refused after 30 s, or when no slot is free. */
void func_00163FF8(DmeService *svc, DmeRemote *remote, s32 unused) {
    u8 key[0x40];
    s32 kind = 0;
    s32 index = -2;
    u32 elapsed;
    DmeSlot *slot;
    DmePeerRef *ref;
    u32 i;
    u32 free;
    s32 entry;

    func_00164700(svc, &kind, &index);
    if (kind == 7) {
        entry = func_00164770(svc);
        if (entry != -2) {
            ref = &svc->entries[entry];
            ref->type = 2;
            ref->first = remote;
            ref->second = 0;
            func_00166520(remote, entry);
            if (D_001A1DE0 != 0) {
                D_001A1DE0->makeKey(key);
                D_001A1DE0->setKey(-1, entry, key);
            }
            func_00166DF0(svc->context, remote);
        } else {
            func_00166EE8(svc->context, remote);
        }
        return;
    }
    free = 32;
    for (i = 0, slot = svc->slots; i < 32; i++, slot++) {
        if (slot->handle == remote) {
            func_001532E0(&slot->timer, &elapsed);
            if (elapsed <= 30000)
                return;
            func_00166EE8(svc->context, remote);
            slot->handle = 0;
            return;
        }
        if (slot->handle == 0 && free == 32)
            free = i;
    }
    if (free != 32) {
        svc->slots[free].handle = remote;
        func_001532B0(&svc->slots[free].timer);
    } else {
        func_00166EE8(svc->context, remote);
    }
}
/* localdecomp:end func_00163FF8 */

/* localdecomp:start func_001641A8 */
void func_001641A8(void) {
}
/* localdecomp:end func_001641A8 */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_001641B0);

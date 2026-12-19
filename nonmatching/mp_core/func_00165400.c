/* Near miss of func_00165400 (src/mp_core/165390.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 2 diff (tools/check.py --target mp_core, with the file's
   `extern void func_00165400(...)` from the callers made s32: retail returns 6 or 0).
   What differs: before the host-change callback retail fills the beq's delay slot with
   `lw $a1, 4($sp)` (host) and leaves the jalr's slot a nop; this C schedules the callback's
   `lw $v0, 0x1B4($s0)` first, so reorg makes the branch a beql and puts the host load in the
   jalr's slot. Same 2 with the callback in a local, host in a local, an s32-returning or
   u32-taking callback type; the func_00165600 call in both branches gives 19. The callbacks
   at 0x1AC, 0x1B4 and 0x1B8 are in DmeService's padding, hence DmeServiceCb_165400. */
#include "structs/mp_dme_item.h"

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
    if (next != -2) {
        cb->onHostChange(next, host);
    }
    func_00165600(svc, host, index);
    return 0;
}

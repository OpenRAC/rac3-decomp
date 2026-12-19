/* Near miss of func_001641B0 (src/mp_core/163FF8.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 5 diff (tools/check.py --target mp_core). Uses DmeService.pending and pendingTimer
   (0x194, 0x198 in structs/mp_dme_item.h).
   What differs: only the entry test of the loop over the peers. Retail compares
   `sltu $v0, $v0, $v1`, func_00164808's result (known 0 there) against count; this C tests
   `beqz count`, one word shorter, which shifts the next four. Seeding i from that result
   (15), a separate status variable, a while-style loop with entry++ at the bottom, the
   increments swapped (all 5) or i = 0 in its declaration (87) do not give retail's test.
   func_0015B0A8 (159460.c) has the same loop entry. func_00165300's arg3 is s32 in its
   definition, so the message addresses are passed as (s32). */
#include "structs/mp_dme_item.h"

extern void func_00164700(DmeService *, s32 *, s32 *);
extern s32 func_001532B0(DmeTime *timer);

/* The hello func_00164808 builds (DmeHelloMessage in 164808.c); `last` marks the final one
   sent to a new peer. */
typedef struct {
    u32 magic;
    u32 type;
    u32 address[2];
    u16 port[2];
    s16 peer;
    u8 local;
    u8 last;
    u8 data[0x40];
} Hello_1641B0;

extern s32 func_001646B0(DmeService *, DmeRemote *);
extern void func_00166490(DmeEndpointState *, DmeRemote *);
extern s32 func_00164808(DmeService *svc, s32 peer, Hello_1641B0 *msg);
extern s32 func_00165390(DmeService *svc, u32 index);
extern s32 func_00165300(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);

/* A remote's connection is up. Marks which of the peer's two links it is; a peer that was
   added (type 2) is told about every other peer and they about it, a connected one (type 1)
   becomes type 4. */
void func_001641B0(DmeService *svc, DmeRemote *remote, s32 unused) {
    Hello_1641B0 hello;
    Hello_1641B0 other;
    s32 kind = 0;
    s32 index = -2;
    s32 peer;
    DmePeerRef *ref;
    DmePeerRef *entry;
    u32 i;

    func_00164700(svc, &kind, &index);
    peer = func_001646B0(svc, remote);
    if (peer == -2) {
        func_00166490(svc->context, remote);
        return;
    }
    ref = &svc->entries[peer];
    if (ref->first == remote) {
        ref->primaryEnabled = 1;
        func_001532B0(&svc->pendingTimer);
        svc->pending = 0;
    } else if (ref->second == remote) {
        ref->secondaryEnabled = 1;
        func_001532B0(&svc->pendingTimer);
        svc->pending = 0;
    }
    if (ref->type == 2) {
        ref->type = 3;
        if (kind == 7) {
            if (index) {
                if (func_00164808(svc, index, &hello)) {
                    return;
                }
                if (func_00165300(svc, ref, 7, (s32)&hello, sizeof(hello))) {
                    return;
                }
            }
            if (func_00164808(svc, peer, &hello)) {
                return;
            }
            for (i = 0, entry = svc->entries; i < svc->count; i++, entry++) {
                if (entry->type == 3 && i != peer && i != index) {
                    func_00164808(svc, i, &other);
                    if (func_00165300(svc, ref, 7, (s32)&other, sizeof(other))) {
                        return;
                    }
                    if (func_00165300(svc, entry, 7, (s32)&hello, sizeof(hello))) {
                        return;
                    }
                }
            }
            hello.last = 1;
            if (func_00165300(svc, ref, 7, (s32)&hello, sizeof(hello))) {
                return;
            }
        }
    } else if (ref->type == 1) {
        ref->type = 4;
    } else {
        return;
    }
    func_00165390(svc, peer);
}

/* PAL mp_core near miss for src/mp_core/175F58.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * Same instructions as retail but one: the argument move of func_0017B4D8 (`move $a0, $s0`) is
 * moved by sched1's interblock pass from the loop body into the loop test, so it fills the
 * `beqz $s0` delay slot instead of the `jal func_0017B4D8` one, and everything after it shifts by
 * a word (40 differing words, tools/check.py). The loop is a goto loop: retail enters it with a
 * `b` to the `e = e->next` test and its back branch is a plain `bne` with a nop, and a `for` loop
 * duplicates the exit test in front of the loop and hoists the 0x40000000 mask into a fifth saved
 * register (99 words). The early exits share the final `return 0` (retail's `ld $s0` in their
 * delay slots). The extern of func_001767C8 in the file takes `void *`, hence `arg`. */
#include "structs/mp_dme_item.h"

typedef struct Entry_1767C8 {
    struct Entry_1767C8 *prev;
    struct Entry_1767C8 *next;
    u8 pad08[0x14];
    u32 sent;
} Entry_1767C8;

typedef struct {
    u8 pad00[0x50];
    s32 pending;
} PeerView_1767C8;

extern u32 func_0017C370(void);
extern s32 func_00176630(PeerState *ctx);
extern s32 func_00176950(PeerState *ctx);
extern void *func_00177330(s32 *session, s32 index);
extern s32 func_001796D0(void *room);
extern s32 func_001766A8(PeerState *receiver, u32 now);
extern void func_00175E60(void *peer);
extern u32 func_0017B4D8(const u32 *session);
extern void func_0017B4F0(u32 *session, u32 mask);
extern void func_0017B4E0(u32 *session, u32 mask);
extern s32 func_00175C18(PeerState *ctx, Entry_1767C8 *entry);
extern s32 func_00175D40(PeerState *ctx, Entry_1767C8 *entry);

s32 func_001767C8(void *arg) {
    PeerState *ctx = arg;
    u32 now = func_0017C370();
    u32 r;
    void *link;
    Entry_1767C8 *e;
    u32 flags;

    if (func_00176630(ctx) == 0 && func_00176950(ctx) == 0 && ctx->current > 0) {
        link = func_00177330((s32 *)ctx, ctx->current);
        if (link != 0) {
            func_001796D0(link);
        }
    }
    r = 0;
    if (ctx->receive != 0) {
        r = func_001766A8(ctx, now);
    }
    if (r <= 8000 && ((PeerView_1767C8 *)ctx)->pending != 0) {
        func_00175E60(ctx);
    }
    if (ctx->current != 0 && func_00177330((s32 *)ctx, ctx->current) != 0) {
        e = (Entry_1767C8 *)ctx->entries;
        goto next;
loop:
        flags = func_0017B4D8((u32 *)e);
        if (flags & 0x40000000) {
            func_00175C18(ctx, e);
            func_0017B4F0((u32 *)e, 0x40000000);
        }
        if (flags & 0x3000) {
            func_00175D40(ctx, e);
            goto next;
        }
        if ((flags & 0x4000) && (s32)(now - e->sent) > 1500) {
            func_0017B4F0((u32 *)e, 0x4000);
            func_0017B4E0((u32 *)e, 0x2000);
        }
next:
        e = e->next;
        if (e != 0 && e != (Entry_1767C8 *)ctx->record) {
            goto loop;
        }
    }
    return 0;
}

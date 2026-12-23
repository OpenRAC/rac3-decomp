#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003E6700();
extern void func_003E6700(void **, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3E5C60.c's earlier functions */
extern s32 func_003E6730();
extern s32 func_003E74D0();
extern void func_003E6238();
typedef struct { u8 pad[0x10]; s32 a[16]; } S_3E06A0;
extern s32 func_003E5F88(void **p);
extern void func_003E5FA8(S_3E06A0 **p);
extern void func_003E5FD8(s32 *arg0);
extern s32 func_003E6078(void **p);

/* localdecomp:start func_003E6178 */
extern s32 func_003E74D0();
extern s32 func_003E5F88();
extern s32 func_003E68D0(s32);
extern s32 func_003E7258();
/* Releases the element in the given root slot (under 35) and empties the slot, then runs four
   full passes of the context's element sweep so that elements left without references are
   destroyed. Returns 0 for a bad slot. */
s32 func_003E6178(s32 *context_ref, u32 slot) {
    s32 *entry;
    s32 pass;
    if (slot < 0x23) {
        entry = (s32 *)((u8 *)(slot * 4) + *context_ref);
        entry += 0x14;
        if (*entry) func_003E74D0(*entry);
        *entry = 0;
        for (pass = 3; pass >= 0; pass--) {
            func_003E7258(func_003E68D0(func_003E5F88(context_ref)));
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E6178 */

/* localdecomp:start func_003E6208 */
/* Clears the context's 35 root slots without releasing anything. */
void func_003E6208(s32 **context_ref) {
    s32 i;
    for (i = 0; i < 35; i++) (*context_ref)[i + 20] = 0;
}
/* localdecomp:end func_003E6208 */

/* localdecomp:start func_003E6238 */
typedef struct { u8 b[16]; } B16_003E0930;
extern B16_003E0930 D_001D9640;
extern void func_003E69F0();
extern void func_003E5FD8();
extern void func_003E6208();
extern void func_003E5FA8();
/* Resets a GUI context: empties both element tables, its screens, slots and word table, copies
   the default 16-byte header and marks no screen as running. */
void func_003E6238(u8 **context_ref) {
    B16_003E0930 header;
    func_003E69F0(*context_ref + 0x1C4);
    func_003E69F0(*context_ref + 0x21CC);
    func_003E5FD8(context_ref);
    func_003E6208(context_ref);
    func_003E5FA8(context_ref);
    header = D_001D9640;
    *(B16_003E0930 *)*context_ref = header;
    *(s32 *)(*context_ref + 0x1BC) = -1;
}
/* localdecomp:end func_003E6238 */

/* localdecomp:start func_003E62E0 */
/* func_003E62E0: MATCH (agent, 2026-10-17). Flags: the file's own (no override).
 * Second loop: the entry is read twice through two differently built addresses, the test through
 * y = x + 0x50; *(y + o) and the argument through *(x + o + 0x50). cse1 keeps them apart; combine turns both into
 * (plus sll o), and the post-reload cse makes the later one retail's `move $v1, $a2` copy (the argument's add was
 * hoisted above the test by sched1). Same mechanism as func_003E6480's match.
 * USES INLINE ASM: a register fence `__asm__("" : "+r"(x));` on x = j << 2 (the empty-asm barrier form listed under
 * "Forms still under review" in Matching-Patterns). Without it loop.c strength-reduces y (20-23 diffs); every
 * fence-free form tried (barrier/do-while tails, j * 4, 0x50 + x) stays at 20+ or gives func_003E6480's
 * single-add shape instead. Flag it for review when inserting. */
typedef struct { u8 pad0[0x50]; s32 *E[35]; s32 A[16]; s32 B[16]; u8 pad1[0x50]; u8 C[16]; s32 x1BC; } O_003E09D8;
extern s32 func_003E73A0();
extern void func_003E73F8();
extern void func_003E73D0();
extern void func_003E73A8();
extern void func_003E7420();
extern s32 func_003EDF90();
/* Per-frame update of a GUI context: for each of the 16 screen places, ends a screen that has
   turned itself off, starts the queued one (unless the place is flagged to drop it) and updates
   the running one; then updates the elements in the 35 root slots. */
void func_003E62E0(O_003E09D8 **context_ref) {
    s32 i;
    s32 slot;
    for (i = 0; i < 16; i++) {
        (*context_ref)->x1BC = i;
        if ((*context_ref)->A[i] != 0 && func_003E73A0((*context_ref)->A[i]) == 0) {
            func_003E73F8((*context_ref)->A[i]);
            (*context_ref)->A[i] = 0;
        }
        if ((*context_ref)->B[i] != 0 || (*context_ref)->C[i] != 0) {
            if ((*context_ref)->A[i] == 0) {
                if ((*context_ref)->C[i] != 0) {
                    (*context_ref)->B[i] = 0;
                    (*context_ref)->C[i] = 0;
                    goto L;
                }
                (*context_ref)->A[i] = (*context_ref)->B[i];
                func_003E73D0((*context_ref)->A[i]);
                func_003E73A8((*context_ref)->A[i], 1);
                (*context_ref)->B[i] = 0;
            } else {
                goto M;
            }
        }
L:
        if ((*context_ref)->A[i] != 0) {
M:
            if (func_003E73A0((*context_ref)->A[i]) == 1) {
                func_003E7420((*context_ref)->A[i]);
            }
        }
    }
    (*context_ref)->x1BC = -1;
    for (slot = 0; slot < 35; slot++) {
        O_003E09D8 *context = *context_ref;
        s32 slot_offset, entry_offset;
        slot_offset = slot << 2;
        __asm__("" : "+r"(slot_offset));
        entry_offset = slot_offset + 0x50;
        if (*(s32 **)(entry_offset + (s32)context) != 0) {
            func_003EDF90(*(s32 **)(slot_offset + (s32)context + 0x50), context);
        }
    }
}
/* localdecomp:end func_003E62E0 */

/* localdecomp:start func_003E6480 */
/* func_003E6480: MATCH (agent, 2026-10-17). Flags: the file's own (no override).
 * Loop 2: the entry is loaded twice in the source (test through x + bb + 0x50, call argument through a separate
 * y = x + 0x50; *(y + bb)), so cse1 keeps two loads; combine then makes both addresses (plus sll bb) and the
 * post-reload cse deletes the second add and turns the second load into retail's `move $a0, $v1` in the jal slot.
 * x = j << 2 as its own statement gives the sll retail's $a0. The empty volatile asm (already in the earlier draft)
 * is still needed: without it loop.c strength-reduces y (20 diffs). It is the documented empty-asm barrier form
 * ("Forms still under review" in Matching-Patterns), so flag it for review when inserting. */
typedef struct { u8 p0[0x50]; s32 a[0x23]; s32 b[16]; u8 p1[0x1BC - 0xDC - 0x40]; s32 f1BC; u8 p2[0x41D8 - 0x1C0]; s32 f41D8; } O_3E0B78;
extern s32 func_003E73A0();
extern void func_003E7448();
extern void func_003E7470();
extern void func_003EE038();
/* Draws a GUI context: calls each running screen's first draw callback, draws the elements in
   the root slots (skipped while the hold-off count at +0x41D8 is positive, which counts down
   instead) and then calls each screen's second draw callback. */
void func_003E6480(O_3E0B78 **context_ref) {
    s32 i, slot, k;
    s32 hold_frames, slot_offset, offset, context;
    for (i = 0; i < 16; i++) {
        offset = i << 2;
        (*context_ref)->f1BC = i;
        if (*(s32 *)((u8 *)*context_ref + offset + 0xDC) != 0) {
            if (func_003E73A0(*(s32 *)((u8 *)*context_ref + offset + 0xDC)) == 1) {
                func_003E7448(*(s32 *)((u8 *)*context_ref + offset + 0xDC));
            }
        }
    }
    hold_frames = (*context_ref)->f41D8;
    if (hold_frames <= 0) {
        (*context_ref)->f1BC = -1;
        for (slot = 0; slot < 0x23; slot++) {
            context = (s32)*context_ref;
            slot_offset = slot << 2;
            if (*(s32 *)(slot_offset + context + 0x50) != 0) {
                s32 y = slot_offset + 0x50;
                func_003EE038(*(s32 *)(y + context), context);
                __asm__ __volatile__("");
                do { } while (0);
            }
        }
    } else {
        (*context_ref)->f41D8 = hold_frames - 1;
    }
    for (k = 0; k < 16; k++) {
        offset = k << 2;
        (*context_ref)->f1BC = k;
        if (*(s32 *)((u8 *)*context_ref + offset + 0xDC) != 0) {
            if (func_003E73A0(*(s32 *)((u8 *)*context_ref + offset + 0xDC)) == 1) {
                func_003E7470(*(s32 *)((u8 *)*context_ref + offset + 0xDC));
            }
        }
    }
    (*context_ref)->f1BC = -1;
}
/* localdecomp:end func_003E6480 */

/* localdecomp:start func_003E65C8 */
typedef struct { u8 pad[0xDC]; s32 A[16]; s32 B[16]; } O_003E0CC0;
extern s32 func_003E73A0();
/* Queues the screen in the first place with nothing running or queued, provided its state is
   still 0. Returns the place's index, or -1. */
s32 func_003E65C8(O_003E0CC0 **context_ref, s32 screen) {
    s32 place = -1;
    s32 i;
    if (func_003E73A0(screen) == 0) {
        for (i = 0; i < 16; i++) {
            if ((*context_ref)->A[i] == 0 && (*context_ref)->B[i] == 0) {
                (*context_ref)->B[i] = screen;
                place = i;
                break;
            }
        }
    }
    return place;
}
/* localdecomp:end func_003E65C8 */

/* localdecomp:start func_003E6680 */
typedef struct { u8 pad[0x11C]; s32 slots[36]; u8 used[1]; } T_3E0D78;
typedef struct { T_3E0D78 *t; } S_3E0D78;
/* Queues the screen as the successor in the place now being run, if nothing is queued there and
   the place is not flagged as closing. Returns 1 if it did. */
s32 func_003E6680(S_3E0D78 *context_ref, s32 screen) {
    s32 place = func_003E6078(context_ref);
    T_3E0D78 *context;
    if (place < 0) return 0;
    context = context_ref->t;
    if (context->slots[place] != 0) return 0;
    if (context->used[place] != 0) return 0;
    context->slots[place] = screen;
    return 1;
}
/* localdecomp:end func_003E6680 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E66F8);

/* localdecomp:start func_003E6700 */
extern s32 func_003E6AD8();
 
/* Adds an element to the context's element table under the given id. The insert result is left
   in the return register for callers to test. */
void func_003E6700(void **context_ref, s32 element, s32 id) {
    func_003E6AD8((u8 *)*context_ref + 0x1C4, id, element);
}
/* localdecomp:end func_003E6700 */

/* localdecomp:start func_003E6730 */
extern void *func_003E6A58();
 
/* Looks up an element by id in the context's element table; the id is passed through in the
   second argument register. Returns 0 if absent. */
s32 func_003E6730(void **context_ref) {
    return func_003E6A58((u8 *)*context_ref + 0x1C4);
}
/* localdecomp:end func_003E6730 */

/* localdecomp:start func_003E6750 */
typedef struct {
    u8 pad0[0xDC];
    s32 a[16];
    s32 b[16];
    u8 pad1[0x50];
    u8 c[16];
} S_3E0E48;
/* Closes the screen in the given place: drops any queued successor and flags the place so none
   is started. Returns 1 if a screen was running there and it was not already flagged. */
s32 func_003E6750(void *context_ref, s32 place) {
    S_3E0E48 *context = *(S_3E0E48 **)context_ref;
    s32 closed = 0;
    if (context->a[place] != 0 && context->c[place] == 0) {
        context->b[place] = 0;
        (*(S_3E0E48 **)context_ref)->c[place] = 1;
        closed = 1;
    }
    return closed;
}
/* localdecomp:end func_003E6750 */

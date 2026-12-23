#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_00392B20();
extern s32 func_00392C78();
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);


/* localdecomp:start func_00392A18 */
extern s32 D_001D5C78;
/* Returns the address 0x7090 bytes past D_001D5C78, or 0 when that pointer is null. */
s32 func_00392A18(void) { s32 base = D_001D5C78; if (base != 0) return base + 0x7090; return 0; }
/* localdecomp:end func_00392A18 */

/* localdecomp:start func_00392A38 */
/* Empties the pop-up queue: resets its indices and count, fills the entries with 0xCD and
   unlocks it. */
void *func_00392A38(queue) u8 *queue; {  /* K&R: a later caller uses an unprototyped call */
    void *result;
    *(s32 *)(queue + 0x58) = 0; *(s32 *)(queue + 0x5C) = 0; *(s32 *)(queue + 0x60) = 0;
    result = ((void *(*)(void *, s32, s32))func_0011A264)(queue + 8, 0xCD, 0x50);
    queue[0x6C] = 0; *(s32 *)(queue + 0x68) = 1;
    return result;
}
/* localdecomp:end func_00392A38 */

typedef struct { s32 a, b; } E_38E;
typedef struct { u8 pad[8]; E_38E e[10]; s32 f58, f5C, f60, f64, f68; u8 f6C; } S_38E;
/* localdecomp:start func_00392A80 */
/* Takes the oldest entry off the ten-entry queue into out_id and out_kind. Returns 0 if the
   queue is empty; emptying it unlocks it. */
s32 func_00392A80(S_38E *queue, s32 *out_id, s32 *out_kind) {
    s32 next_read;
    if (queue->f60 == 0) return 0;
    if (--queue->f60 == 0) queue->f6C = 0;
    *out_id = queue->e[queue->f5C].a;
    *out_kind = queue->e[queue->f5C].b;
    queue->e[queue->f5C].a = -1;
    queue->e[queue->f5C].b = -1;
    next_read = queue->f5C + 1;
    if (next_read == 10) next_read = 0;
    queue->f5C = next_read;
    return 1;
}
/* localdecomp:end func_00392A80 */

/* localdecomp:start func_00392B20 */
/* Adds id to the ten-entry queue, marking ids of 100 and up as kind 1. Returns 0 if the queue is
   full or locked. */
s32 func_00392B20(S_38E *queue, s32 id) {
    s32 next_write, new_count;
    if (queue->f60 == 10 || queue->f6C != 0) return 0;
    queue->e[queue->f58].a = id;
    queue->e[queue->f58].b = id >= 100;
    next_write = queue->f58 + 1;
    new_count = queue->f60 + 1;
    if (next_write == 10) next_write = 0;
    queue->f60 = new_count;
    queue->f58 = next_write;
    return 1;
}
/* localdecomp:end func_00392B20 */

/* localdecomp:start func_00392B98 */
extern void *func_00392A38();
 
/* Empties the queue by calling func_00392A38. */
void func_00392B98(s32 *queue) {
    func_00392A38();
}
/* localdecomp:end func_00392B98 */

/* localdecomp:start func_00392BB8 */
extern s32 func_0039EF28();
typedef struct { u8 p0[8]; struct { s32 id; s32 x; } e[10]; s32 head; s32 tail; } S_E380;
extern u8 D_00142BA0[];
/* Sets the bit in D_00142BA0 for every id still waiting in the queue, probably marking them as
   seen, then calls func_0039EF28. */
void func_00392BB8(s32 *queue_ptr) {
    S_E380 *queue = (S_E380 *)queue_ptr;
    s32 index = queue->tail;
    if (index != queue->head) {
        do {
            s32 id = queue->e[index].id;
            if (id >= 0) {
                u32 *word = (u32 *)(D_00142BA0 + (((u32)id >> 2) << 2));
                *word |= 1 << (id & 0x1F);
            }
            index = (index + 1 != 10) ? index + 1 : 0;
        } while (index != queue->head);
    }
    func_0039EF28();
}
/* localdecomp:end func_00392BB8 */

/* localdecomp:start func_00392C48 */
extern void func_00392BB8(s32 *);
extern void func_00392B98(s32 *);
/* Marks the queued ids as seen, clears the first word of the record and empties the queue. */
void func_00392C48(s32 *queue) {
    func_00392BB8(queue);
    *queue = 0;
    func_00392B98(queue);
}
/* localdecomp:end func_00392C48 */

typedef struct {
    u8 pad0[0x60];
    s32 active;
    u8 flag64;
    u8 pad65[3];
    s32 mode68;
    u8 flag6C;
} Object_0038E440;
extern s32 D_001D5B94;
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
/* localdecomp:start func_00392C78 */
/* Takes the next queued entry and asks for the game mode that shows it (1 for kind 0, 2 for kind
   1). Returns 1 on success; a refused request empties the queue. */
s32 func_00392C78(Object_0038E440 *queue) {
    register s32 result;
    s32 entry[2];
    s32 push_mode;

    if (queue->active == 0) {
        goto inactive;
    }
    queue->flag64 = 0;
    queue->flag6C = 1;
    entry[0] = 0;
    result = 0;
    entry[1] = 0;
    func_00392A80(queue, &entry[0], &entry[1]);

    push_mode = 1;
    if ((u32)(D_001D5B94 - 1) < 2) {
        push_mode = 2;
    }
    queue->mode68 = push_mode;

    if (entry[1] == 0) {
        result = func_003A0EC0(1, push_mode, 0, entry[0], 0);
    } else if (entry[1] == 1) {
        result = func_003A0EC0(2, push_mode, entry[0], 0, 0);
    }
    if (result < 0) {
        func_00392B98((s32 *)queue);
    }
    return result == 0;
inactive:
    return 0;
}
/* localdecomp:end func_00392C78 */

/* localdecomp:start func_00392D40 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern u8 D_001D5587_00392D40;
__asm__(".extern D_001D5587_00392D40, 16");
extern s32 func_0039EF28();

/* Remaps a requested level number in place according to progress flags: 13 becomes 23 while
   D_001D5587 is zero, and 3 becomes 6 while a story flag bit is set. May first clear that bit
   and save. */
void func_00392D40(s32 *level_ptr) {
    s32 *level = level_ptr;
    register u8 *page_temp __asm__("$2") = (u8 *)0x140000;
    register u8 *page __asm__("$17");
    register u8 *late_base __asm__("$3");
    register s32 replacement __asm__("$2");
    u8 *base;
    u8 flags;
    s32 requested;

    __asm__ volatile("" : "+r"(page_temp));
    base = page_temp + 0x26E0;
    page = page_temp;
    flags = base[0x82];

    if ((flags & 1) == 0) {
        requested = *level;
    } else {
        if (base[0x14] != 0) {
            requested = *level;
            if (requested == 3) {
                goto evaluate;
            }
            base[0x82] = flags & 0xFE;
            func_0039EF28();
        }
        requested = *level;
    }

evaluate:
    if (requested == 0xD && D_001D5587_00392D40 == 0) {
        replacement = 0x17;
    } else {
        if (requested != 3) {
            return;
        }
        late_base = page + 0x26E0;
        __asm__ volatile("" : "+r"(late_base));
        if ((late_base[0x82] & 1) == 0) {
            return;
        }
        replacement = 6;
    }
    *level = replacement;
}
/* localdecomp:end func_00392D40 */

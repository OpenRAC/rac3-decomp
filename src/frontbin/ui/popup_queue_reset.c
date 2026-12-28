#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "structs/boot_elf_records.h"
#include "structs/ui_types.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern s32 mem_set(s32, s32, s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();


/* localdecomp:start func_00392A18 */
extern s32 gui_memory_map;
/* Returns the address 0x7090 bytes past `gui_memory_map`, or 0 when that pointer is null. */
s32 hud_gui_movie_block_get(void) { s32 base = gui_memory_map; if (base != 0) return base + 0x7090; return 0; }
/* localdecomp:end func_00392A18 */

/* localdecomp:start func_00392A38 */
/* Empties the pop-up queue: resets its indices and count, fills the entries with 0xCD and
   unlocks it. */
void *popup_queue_reset(queue) struct HudGuiMovieBlockGetQueue *queue; {  /* K&R: a later caller uses an unprototyped call */
    void *result;
    queue->unk_58 = 0; queue->unk_5C = 0; queue->unk_60 = 0;
    result = ((void *(*)(void *, s32, s32))mem_set)((u8 *)queue + 8, 0xCD, 0x50);
    queue->unk_6C = 0; queue->unk_68 = 1;
    return result;
}
/* localdecomp:end func_00392A38 */

/* localdecomp:start func_00392A80 */
/* Takes the oldest entry off the ten-entry queue into out_id and out_kind. Returns 0 if the
   queue is empty; emptying it unlocks it. */
s32 popup_queue_pop(PopupQueueResetView *queue, s32 *out_id, s32 *out_kind) {
    s32 next_read;
    if (queue->count == 0) return 0;
    if (--queue->count == 0) queue->unk_6C = 0;
    *out_id = queue->e[queue->unk_5C].a;
    *out_kind = queue->e[queue->unk_5C].b;
    queue->e[queue->unk_5C].a = -1;
    queue->e[queue->unk_5C].b = -1;
    next_read = queue->unk_5C + 1;
    if (next_read == 10) next_read = 0;
    queue->unk_5C = next_read;
    return 1;
}
/* localdecomp:end func_00392A80 */

/* localdecomp:start func_00392B20 */
/* Adds id to the ten-entry queue, marking ids of 100 and up as kind 1. Returns 0 if the queue is
   full or locked. */
s32 popup_queue_push(PopupQueueResetView *queue, s32 id) {
    s32 next_write, new_count;
    if (queue->count == 10 || queue->unk_6C != 0) return 0;
    queue->e[queue->unk_58].a = id;
    queue->e[queue->unk_58].b = id >= 100;
    next_write = queue->unk_58 + 1;
    new_count = queue->count + 1;
    if (next_write == 10) next_write = 0;
    queue->count = new_count;
    queue->unk_58 = next_write;
    return 1;
}
/* localdecomp:end func_00392B20 */

/* localdecomp:start func_00392B98 */
extern void *popup_queue_reset();
 
/* Empties the queue by calling `popup_queue_reset`. */
void popup_queue_empty(s32 *queue) {
    popup_queue_reset();
}
/* localdecomp:end func_00392B98 */

/* localdecomp:start func_00392BB8 */
extern s32 objectives_refresh_all();
typedef struct { u8 unk_00[8]; struct { s32 id; s32 x; } e[10]; s32 head; s32 tail; } S_E380;
extern u8 movie_seen_flags[];
/* Sets the bit in `movie_seen_flags` for every id still waiting in the queue, probably marking them as
   seen, then calls `objectives_refresh_all`. */
void popup_queue_mark_seen(s32 *queue_ptr) {
    S_E380 *queue = (S_E380 *)queue_ptr;
    s32 index = queue->tail;
    if (index != queue->head) {
        do {
            s32 id = queue->e[index].id;
            if (id >= 0) {
                u32 *word = (u32 *)(movie_seen_flags + (((u32)id >> 2) << 2));
                *word |= 1 << (id & 0x1F);
            }
            index = (index + 1 != 10) ? index + 1 : 0;
        } while (index != queue->head);
    }
    objectives_refresh_all();
}
/* localdecomp:end func_00392BB8 */

/* localdecomp:start func_00392C48 */
extern void popup_queue_mark_seen(s32 *);
extern void popup_queue_empty(s32 *);
/* Marks the queued ids as seen, clears the first word of the record and empties the queue. */
void popup_queue_flush(s32 *queue) {
    popup_queue_mark_seen(queue);
    *queue = 0;
    popup_queue_empty(queue);
}
/* localdecomp:end func_00392C48 */

extern s32 game_mode;
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
/* localdecomp:start func_00392C78 */
/* Takes the next queued entry and asks for the game mode that shows it (1 for kind 0, 2 for kind
   1). Returns 1 on success; a refused request empties the queue. */
s32 popup_queue_show_next(MovieQueueState *queue) {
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
    popup_queue_pop(queue, &entry[0], &entry[1]);

    push_mode = 1;
    if ((u32)(game_mode - 1) < 2) {
        push_mode = 2;
    }
    queue->mode68 = push_mode;

    if (entry[1] == 0) {
        result = game_mode_push(1, push_mode, 0, entry[0], 0);
    } else if (entry[1] == 1) {
        result = game_mode_push(2, push_mode, entry[0], 0, 0);
    }
    if (result < 0) {
        popup_queue_empty((s32 *)queue);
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

/* Remaps a requested level number in place according to progress flags: 13 becomes 23 while
   D_001D5587 is zero, and 3 becomes 6 while a story flag bit is set. May first clear that bit
   and save. */
void level_remap(s32 *level_ptr) {
    s32 *level = level_ptr;
    register u8 *page_temp __asm__("$2") = (u8 *)0x140000;
    register u8 *page __asm__("$17");
    register u8 *late_base __asm__("$3");
    register s32 replacement __asm__("$2");
    u8 *base;
    u8 flags;
    s32 requested;

    __asm__ volatile("" : "+r"(page_temp));
    base = page_temp + ASIA_OR(0x2660, 0x26E0);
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
            objectives_refresh_all();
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
        late_base = page + ASIA_OR(0x2660, 0x26E0);
        __asm__ volatile("" : "+r"(late_base));
        if ((late_base[0x82] & 1) == 0) {
            return;
        }
        replacement = 6;
    }
    *level = replacement;
}
/* localdecomp:end func_00392D40 */

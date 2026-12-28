#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_queue_init.h"
#include "vu0.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 mem_set(s32, s32, s32);
extern s32 mem_set();
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern s32 game_mode;
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];

/* localdecomp:start func_00392DF8 */
extern s32 hud_gui;
/* Returns the address 0x7090 bytes into the resident data block (`hud_gui`), or 0 when the
   block is not loaded. */
s32 hud_gui_movie_block_get(void) { s32 v = hud_gui; if (v != 0) return v + 0x7090; return 0; }
/* localdecomp:end func_00392DF8 */

/* localdecomp:start func_00392E18 */
/* Empties a movie queue: fills its ten entries with 0xCD, resets the head, tail and count,
   clears the busy flag and sets the mode to 1. */
void *popup_queue_reset(queue) struct HudGuiMovieBlockGetQueue *queue; {  /* K&R: a later caller uses an unprototyped call */
    void *result;
    queue->unk_58 = 0; queue->unk_5C = 0; queue->unk_60 = 0;
    result = ((void *(*)(void *, s32, s32))mem_set)((u8 *)queue + 8, 0xCD, 0x50);
    queue->unk_6C = 0; queue->unk_68 = 1;
    return result;
}
/* localdecomp:end func_00392E18 */

/* localdecomp:start func_00392E60 */
/* Takes the oldest entry off the queue, returning its id and kind through the pointers. Returns
   0 if the queue is empty, and clears the busy flag when the last entry is taken. */
s32 popup_queue_pop(PopupQueueResetView *queue, s32 *id_out, s32 *kind_out) {
    s32 next;
    if (queue->count == 0) return 0;
    if (--queue->count == 0) queue->unk_6C = 0;
    *id_out = queue->e[queue->unk_5C].a;
    *kind_out = queue->e[queue->unk_5C].b;
    queue->e[queue->unk_5C].a = -1;
    queue->e[queue->unk_5C].b = -1;
    next = queue->unk_5C + 1;
    if (next == 10) next = 0;
    queue->unk_5C = next;
    return 1;
}
/* localdecomp:end func_00392E60 */

/* localdecomp:start func_00392F00 */
/* Adds an id to the queue, with kind 1 for ids of 100 and above. Returns 0 if the queue is full
   (ten entries) or busy, else 1. */
s32 popup_queue_push(PopupQueueResetView *queue, s32 id) {
    s32 next, new_count;
    if (queue->count == 10 || queue->unk_6C != 0) return 0;
    queue->e[queue->unk_58].a = id;
    queue->e[queue->unk_58].b = id >= 100;
    next = queue->unk_58 + 1;
    new_count = queue->count + 1;
    if (next == 10) next = 0;
    queue->count = new_count;
    queue->unk_58 = next;
    return 1;
}
/* localdecomp:end func_00392F00 */

/* localdecomp:start func_00392F78 */
extern void *popup_queue_reset();
 
/* Resets the queue. */
void popup_queue_empty(s32 *queue) {
    popup_queue_reset();
}
/* localdecomp:end func_00392F78 */

extern s32 objectives_refresh_all();
extern u8 popup_seen_bits[];
/* localdecomp:start func_00392F98 */
/* the copy of `popup_queue_mark_seen` */
typedef struct { u8 unk_00[8]; struct { s32 id; s32 x; } e[10]; s32 head; s32 tail; } S_E380_00392F98;
/* Sets the bit for every id still queued in the table at `popup_seen_bits` (probably marking those
   movies as seen), without removing them, then calls `objectives_refresh_all`. */
void popup_queue_mark_seen(s32 *queue_data) {
    S_E380_00392F98 *queue = (S_E380_00392F98 *)queue_data;
    s32 i = queue->tail;
    if (i != queue->head) {
        do {
            s32 id = queue->e[i].id;
            if (id >= 0) {
                u32 *flags = (u32 *)(popup_seen_bits + (((u32)id >> 2) << 2));
                *flags |= 1 << (id & 0x1F);
            }
            i = (i + 1 != 10) ? i + 1 : 0;
        } while (i != queue->head);
    }
    objectives_refresh_all();
}
/* localdecomp:end func_00392F98 */

/* localdecomp:start func_00393028 */
extern void popup_queue_mark_seen(s32 *);
extern void popup_queue_empty(s32 *);
/* Discards the queue: marks its remaining ids, clears its first word and resets it. */
void popup_queue_flush(s32 *queue) {
    popup_queue_mark_seen(queue);
    *queue = 0;
    popup_queue_empty(queue);
}
/* localdecomp:end func_00393028 */

extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
/* localdecomp:start func_00393058 */
/* Starts the next queued movie: pops one entry and requests its screen (screen 1 for kind 0,
   screen 2 for kind 1). Resets the queue if the request fails. Returns 1 if the request was
   accepted, 0 if it was not or the queue was empty. */
s32 popup_queue_show_next(Object *queue) {
    register s32 result;
    s32 values[2];
    s32 mode;

    if (queue->active == 0) {
        goto inactive;
    }
    queue->flag64 = 0;
    queue->flag6C = 1;
    values[0] = 0;
    result = 0;
    values[1] = 0;
    popup_queue_pop(queue, &values[0], &values[1]);

    mode = 1;
    if ((u32)(game_mode - 1) < 2) {
        mode = 2;
    }
    queue->mode68 = mode;

    if (values[1] == 0) {
        result = game_mode_push(1, mode, 0, values[0], 0);
    } else if (values[1] == 1) {
        result = game_mode_push(2, mode, values[0], 0, 0);
    }
    if (result < 0) {
        popup_queue_empty((s32 *)queue);
    }
    return result == 0;
inactive:
    return 0;
}
/* localdecomp:end func_00393058 */

/* localdecomp:start func_00393120 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern u8 D_001D5587_00393120;
__asm__(".extern D_001D5587_00393120, 16");

/* Adjusts a requested level number in place: level 13 becomes 23 while D_001D5587 is 0, and
   level 3 becomes 6 when bit 0 of the byte at D_00142762 is set. For any other level that bit is
   cleared (with a call to `objectives_refresh_all`) if the byte at D_001426F4 is nonzero. */
void level_remap(s32 *level_ptr) {
    s32 *level_out = level_ptr;
    register u8 *page_temp __asm__("$2") = (u8 *)0x140000;
    register u8 *page __asm__("$17");
    register u8 *late_base __asm__("$3");
    register s32 output __asm__("$2");
    u8 *base;
    u8 flags;
    s32 level;

    __asm__ volatile("" : "+r"(page_temp));
    base = page_temp + ASIA_OR(0x2660, 0x26E0);
    page = page_temp;
    flags = base[0x82];

    if ((flags & 1) == 0) {
        level = *level_out;
    } else {
        if (base[0x14] != 0) {
            level = *level_out;
            if (level == 3) {
                goto evaluate;
            }
            base[0x82] = flags & 0xFE;
            objectives_refresh_all();
        }
        level = *level_out;
    }

evaluate:
    if (level == 0xD && D_001D5587_00393120 == 0) {
        output = 0x17;
    } else {
        if (level != 3) {
            return;
        }
        late_base = page + ASIA_OR(0x2660, 0x26E0);
        __asm__ volatile("" : "+r"(late_base));
        if ((late_base[0x82] & 1) == 0) {
            return;
        }
        output = 6;
    }
    *level_out = output;
}
/* localdecomp:end func_00393120 */

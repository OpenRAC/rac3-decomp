#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mpeg_rewind_arena();
extern u32 mpeg_alloc_aligned();
extern void mpeg_init_arena();
extern void mpeg_mark_arena();
extern s32 mpeg_suspend_callback();
extern s32 mpeg_resume_callback();
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_init_arena */
/* mpeg_init_arena: Set the arena base and byte size and start both allocation cursors at the
 * base. */
void mpeg_init_arena(s32 *arena, s32 base, s32 size) {
    arena[1] = size;
    arena[0] = base;
    arena[2] = base;
    arena[3] = base;
}
/* localdecomp:end mpeg_init_arena */

/* localdecomp:start mpeg_mark_arena */
/* mpeg_mark_arena: Save the arena cursor after allocating persistent decoder storage. */
void mpeg_mark_arena(s32 *arena) {
    arena[3] = arena[2];
}
/* localdecomp:end mpeg_mark_arena */

/* localdecomp:start mpeg_rewind_arena */
/* mpeg_rewind_arena: Restore the saved arena cursor to reuse frame storage after a size change. */
void mpeg_rewind_arena(s32 *arena) {
    arena[2] = arena[3];
}
/* localdecomp:end mpeg_rewind_arena */

/* localdecomp:start mpeg_alloc_aligned */
extern s32 mpeg_report_error();
typedef struct { u32 base; u32 size; u32 cursor; } MpegArena;
extern char mpeg_arena_exhausted_message[];
/* from rac4-decomp's func_00142550 */
/* mpeg_alloc_aligned: Round the arena cursor up to alignment and reserve bytes. Return the
 * address or report exhaustion to decoder and return zero. */
u32 mpeg_alloc_aligned(s32 decoder, MpegArena *arena, s32 bytes, u32 alignment) {
    s32 address;
    u32 end;
    address = ((u32) ((arena->cursor + alignment) - 1) / alignment) * alignment;
    end = address + bytes;
    if ((u32) (arena->base + arena->size) < end) {
        mpeg_report_error(decoder, mpeg_arena_exhausted_message);
        return 0;
    }
    arena->cursor = end;
    return address;
}
/* localdecomp:end mpeg_alloc_aligned */

/* localdecomp:start mpeg_suspend_callback */
typedef struct { u8 pad[0x40]; u8 *decoder; } MpegSuspendHandle;
extern void ipu_save_state(u8 *);
/* mpeg_suspend_callback: Save IPU and DMA state at offset 0x68 of the decoder on handle. Return
 * 1. */
s32 mpeg_suspend_callback(MpegSuspendHandle *handle) {
    ipu_save_state(handle->decoder + 0x68);
    return 1;
}
/* localdecomp:end mpeg_suspend_callback */

/* localdecomp:start mpeg_resume_callback */
typedef struct { u8 pad[0x40]; u8 *decoder; } MpegResumeHandle;
extern void ipu_restore_state(u8 *);
/* mpeg_resume_callback: Restore the IPU and DMA state saved on handle and return 1. */
s32 mpeg_resume_callback(MpegResumeHandle *handle) {
    ipu_restore_state(handle->decoder + 0x68);
    return 1;
}
/* localdecomp:end mpeg_resume_callback */
TEXT_FILL(1);

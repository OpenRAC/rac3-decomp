#include "common.h"
#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start stdio_init_file */
typedef struct { u8 *current; s32 available; s32 writeSpace; s16 flags; s16 descriptor; u8 *buffer; s32 size; s32 lineSize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *context; } StandardFile_118838;
extern s32 stdio_read_cookie();
extern s32 stdio_write_cookie();
extern long stdio_seek_cookie();
extern s32 stdio_close_cookie();
/* stdio_init_file: Set up a standard stream with flags, descriptor and context. Use the
 * stream itself as the cookie for the four descriptor callbacks. */
void stdio_init_file(StandardFile_118838 *stream, s32 flags, s32 descriptor, void *context) {
    stream->current = 0;
    stream->available = 0;
    stream->writeSpace = 0;
    stream->flags = flags;
    stream->descriptor = descriptor;
    stream->buffer = 0;
    stream->size = 0;
    stream->lineSize = 0;
    stream->cookie = stream;
    stream->read = stdio_read_cookie;
    stream->write = stdio_write_cookie;
    stream->seek = stdio_seek_cookie;
    stream->close = stdio_close_cookie;
    stream->context = context;
}
/* localdecomp:end stdio_init_file */

extern void *malloc_r(void *, u32);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start stdio_allocate_files */
/* stdio_allocate_files: Use allocator to allocate a list and capacity zeroed stream records
 * in one block. Return the list or null on failure. */
FileList *stdio_allocate_files(void *allocator, u32 capacity) {
    FileList *list;
    StdioFile *entries;
    u32 bytes;

    bytes = sizeof(StdioFile) * capacity;
    list = malloc_r(allocator, sizeof(FileList) + bytes);
    if (!list) {
        return 0;
    }
    entries = (StdioFile *)(list + 1);
    list->capacity = capacity;
    list->next = 0;
    list->entries = entries;
    func_0011D534(entries, 0, bytes);
    return list;
}
/* localdecomp:end stdio_allocate_files */

extern void stdio_init(void *);
extern FileList *stdio_allocate_files(void *, u32);

/* localdecomp:start stdio_reserve_file */
/* stdio_reserve_file: Reserve a free stream in context, growing the list four slots at a
 * time. Return the reset slot or null with error 12 on allocation failure. */
StdioFile *stdio_reserve_file(StdioState *context) {
    FileList *list;
    StdioFile *stream;
    s32 remaining;

    if (!context->initialized) {
        stdio_init(context);
    }
    for (list = &context->glue; ; list = list->next) {
        for (remaining = list->capacity, stream = list->entries; --remaining >= 0; ++stream)
            if (!stream->flags)
                goto available;
        if (list->next == 0 && (list->next = stdio_allocate_files(context, 4)) == 0) {
            context->error = 12;
            return 0;
        }
    }
available:
    /* A nonzero flag keeps another open from taking this slot. No descriptor is attached yet. */
    stream->flags = 1;
    stream->file = -1;
    stream->context = context;
    stream->current = 0;
    stream->available = stream->writeSpace = 0;
    stream->buffer = 0;
    stream->size = 0;
    stream->lineSize = 0;
    stream->ungetBuffer = 0;
    stream->ungetSize = 0;
    stream->lineBuffer = 0;
    stream->lineCapacity = 0;
    return stream;
}
/* localdecomp:end stdio_reserve_file */

/* localdecomp:start stdio_cleanup */
typedef struct StreamContext_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} StreamContext_00118720;
typedef struct StreamFile_00118720 {
    u8 *current;
    s32 available;
    s32 writeSpace;
    s16 flags;
    s16 descriptor;
    u8 *buffer;
    s32 size;
    s32 lineSize;
    void *cookie;
    void *read;
    s32 (*write)(void *, u8 *, s32);
    void *seek;
    void *close;
    u8 pad30[0x24];
    StreamContext_00118720 *context;
} StreamFile_00118720;
extern s32 stdio_walk_files(void *, void *);
extern s32 func_0011A8A0(StreamFile_00118720 *);
/* stdio_cleanup: Flush all open files in context at exit. Ignore the combined error status. */
void stdio_cleanup(void *context) {
    stdio_walk_files(context, func_0011A8A0);
}
/* localdecomp:end stdio_cleanup */

LINKER_REMNANT("asm/mp_core/remnants", func_0011ACE0);

extern void stdio_cleanup(void *);
extern void stdio_init_file(StandardFile_118838 *, s32, s32, void *);

/* localdecomp:start stdio_init */
/* stdio_init: Install the exit flush hook and attach the three standard streams to context. */
void stdio_init(void *context) {
    StdioState *state = context;

    state->cleanup = stdio_cleanup;
    state->initialized = 1;
    /* Input is readable. Output is line buffered and the error stream is unbuffered. */
    stdio_init_file(&state->files[0], 4, 0, state);
    stdio_init_file(&state->files[1], 9, 1, state);
    stdio_init_file(&state->files[2], 10, 2, state);
    state->glue.next = 0;
    state->glue.entries = &state->files[0];
    state->glue.capacity = 3;
}
/* localdecomp:end stdio_init */
TEXT_FILL(1);

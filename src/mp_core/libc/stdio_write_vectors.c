#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 stdio_walk_files(void *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start stdio_write_vectors */
extern s32 func_0011D430();
typedef struct StdioCleanupContext {
    u8 pad0[0x38];
    void *cleanup;
} StdioCleanupContext;
typedef struct FlushStreamFile {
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
    StdioCleanupContext *context;
} FlushStreamFile;
extern s32 func_0011A8A0(FlushStreamFile *);
typedef struct {
    u8 *base;
    u32 length;
} StdioIoVector;
typedef struct {
    StdioIoVector *vectors;
    s32 vectorCount;
    s32 remaining;
} StdioUio;
typedef struct {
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
} StdioWriteFile;
extern s32 stdio_prepare_write(StdioWriteFile *);
extern u8 *func_0011D20C(u8 *, s32, u32);

/* stdio_write_vectors: Write the request vectors to stream, reducing the remaining byte count
 * after each transfer. Return zero on completion or -1 on error. */
s32 stdio_write_vectors(void *stream, void *request) {
    StdioWriteFile *file = stream;
    StdioUio *batch = request;
    u32 length;
    u8 *source;
    StdioIoVector *vector;
    s32 written;
    s32 space;
    u8 *newline;
    s32 foundNewline;
    s32 throughNewline;

    if ((length = batch->remaining) == 0) {
        return 0;
    }
    if ((((file->flags & 8) == 0) || (file->buffer == 0)) && stdio_prepare_write(file)) {
        return -1;
    }
    vector = batch->vectors;
    length = 0;
    /* Unbuffered streams send each span straight to the write callback. */
    if (file->flags & 2) {
        do {
            while (length == 0) {
                source = vector->base;
                length = vector->length;
                vector++;
            }
            written = file->write(file->cookie, source, length < 0x400 ? length : 0x400);
            if (written <= 0) {
                goto err;
            }
            source += written;
            length -= written;
        } while ((batch->remaining -= written) != 0);
    } else if ((file->flags & 1) == 0) {
        do {
            while (length == 0) {
                source = vector->base;
                length = vector->length;
                vector++;
            }
            written = file->writeSpace;
            if (file->flags & 0x200) {
                if (length < written) {
                    written = length;
                }
                func_0011D430(file->current, source, written);
                file->writeSpace -= written;
                file->current += written;
                written = length;
            } else if (file->current > file->buffer && length > written) {
                func_0011D430(file->current, source, written);
                file->current += written;
                if (func_0011A8A0((FlushStreamFile *)file)) {
                    goto err;
                }
            } else if (length >= (written = file->size)) {
                written = file->write(file->cookie, source, written);
                if (written <= 0) {
                    goto err;
                }
            } else {
                written = length;
                func_0011D430(file->current, source, written);
                file->writeSpace -= written;
                file->current += written;
            }
            source += written;
            length -= written;
        } while ((batch->remaining -= written) != 0);
    } else {
        foundNewline = 0;
        do {
            while (length == 0) {
                foundNewline = 0;
                source = vector->base;
                length = vector->length;
                vector++;
            }
            /* On a line buffered stream, flush as soon as the newline reaches the buffer. */
            if (!foundNewline) {
                newline = func_0011D20C(source, '\n', length);
                throughNewline = newline ? newline + 1 - source : length + 1;
                foundNewline = 1;
            }
            space = length < throughNewline ? length : throughNewline;
            written = file->writeSpace + file->size;
            if (file->current > file->buffer && space > written) {
                func_0011D430(file->current, source, written);
                file->current += written;
                if (func_0011A8A0((FlushStreamFile *)file)) {
                    goto err;
                }
            } else if (space >= (written = file->size)) {
                written = file->write(file->cookie, source, written);
                if (written <= 0) {
                    goto err;
                }
            } else {
                written = space;
                func_0011D430(file->current, source, written);
                file->writeSpace -= written;
                file->current += written;
            }
            if ((throughNewline -= written) == 0) {
                if (func_0011A8A0((FlushStreamFile *)file)) {
                    goto err;
                }
                foundNewline = 0;
            }
            source += written;
            length -= written;
        } while ((batch->remaining -= written) != 0);
    }
    return 0;
err:
    file->flags |= 0x40;
    return -1;
}
/* localdecomp:end stdio_write_vectors */

/* localdecomp:start stdio_walk_files */
typedef struct {
    u8 pad0[0xC];
    s16 flags;
    u8 padE[0x58 - 0xE];
} StdioWalkFile;
typedef struct StdioGlue {
    struct StdioGlue *next;
    s32 capacity;
    StdioWalkFile *entries;
} StdioGlue;
typedef struct {
    u8 pad0[0x1D8];
    StdioGlue glue;
} StdioGlueReent;
/* stdio_walk_files: Apply visitor to every open stream in context. Return the bitwise OR of
 * the callback results. */
s32 stdio_walk_files(void *context, void *visitor) {
    StdioGlueReent *state = context;
    s32 (*callback)(StdioWalkFile *) = (s32 (*)(StdioWalkFile *))visitor;
    StdioWalkFile *stream;
    s32 remaining;
    s32 status = 0;
    StdioGlue *list;
    for (list = &state->glue; list != 0; list = list->next) {
        for (stream = list->entries, remaining = list->capacity; --remaining >= 0; stream++) {
            if (stream->flags != 0) {
                status |= (*callback)(stream);
            }
        }
    }
    return status;
}
/* localdecomp:end stdio_walk_files */
TEXT_FILL(1);

#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void stdio_make_buffer();
/* --- end of declarations from other files --- */

/* localdecomp:start lseek_r */
extern s32 mp_system_errno[];
/* lseek_r: Seek descriptor by offset relative to whence. Return the new position or -1 and
 * copy any system error to context. */
long lseek_r(void *context, s32 descriptor, s32 offset, s32 whence) {
    extern long console_seek_stub();
    long result;
    mp_system_errno[0] = 0;
    result = console_seek_stub(descriptor, offset, whence);
    if (result == -1 && mp_system_errno[0] != 0) {
        *(s32 *)context = mp_system_errno[0];
    }
    return result;
}
/* localdecomp:end lseek_r */

/* localdecomp:start stdio_make_buffer */
extern long stdio_seek_cookie();
typedef struct {
    u8 pad0[0x3C];
    void *cleanup;
} BufferContext_119390;
typedef struct {
    u8 *current;
    s32 available;
    s32 writeSpace;
    u16 flags;
    s16 descriptor;
    u8 *buffer;
    s32 size;
    s32 lineSize;
    void *cookie;
    void *read;
    void *write;
    void *seek;
    void *close;
    u8 pad30[0x40 - 0x30];
    u8 ungetStorage[3];
    u8 singleByte[1];
    u8 pad44[0x4C - 0x44];
    s32 blockSize;
    s32 offset;
    BufferContext_119390 *context;
} BufferedFile_119390;
typedef struct {
    s16 device;
    u16 inode;
    u32 mode;
    u8 reserved[0x70 - 8];
} FileStatus_119390;
extern s32 fstat_r();
extern void *malloc_r();
extern void stdio_cleanup();
extern s32 console_is_terminal();

/* stdio_make_buffer: Choose a buffer for stream. Fall back to the embedded byte when
 * unbuffered or out of memory. Enable line buffering for a terminal. */
void stdio_make_buffer(BufferedFile_119390 *stream)
{
    FileStatus_119390 status;
    s32 size;
    s32 mayBeTerminal;
    u8 *buffer;

    if (stream->flags & 2) {
        stream->buffer = stream->current = stream->singleByte;
        stream->size = 1;
        return;
    }
    if (stream->descriptor < 0 || fstat_r(stream->context, stream->descriptor, &status) < 0) {
        mayBeTerminal = 0;
        size = 0x400;
        stream->flags |= 0x800;
    } else {
        mayBeTerminal = (status.mode & 0xF000) == 0x2000;
        size = 0x400;
        if ((status.mode & 0xF000) == 0x8000 && stream->seek == (void *)stdio_seek_cookie) {
            stream->flags |= 0x400;
            stream->blockSize = size;
        } else {
            stream->flags |= 0x800;
        }
    }
    buffer = malloc_r(stream->context, size);
    if (buffer == 0) {
        stream->flags |= 2;
        stream->buffer = stream->current = stream->singleByte;
        stream->size = 1;
    } else {
        stream->context->cleanup = stdio_cleanup;
        stream->flags |= 0x80;
        stream->buffer = stream->current = buffer;
        stream->size = size;
        if (mayBeTerminal && console_is_terminal(stream->descriptor)) {
            stream->flags |= 1;
        }
    }
}
/* localdecomp:end stdio_make_buffer */
TEXT_FILL(1);

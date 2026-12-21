#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void stdio_make_buffer();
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
} OutputStream_118E78;
extern s32 stdio_prepare_write(OutputStream_118E78 *);
extern void stdio_make_buffer(void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00125C58 */
typedef struct { u8 *current; s32 available; s32 writeSpace; s16 flags; s16 descriptor; u8 *buffer; s32 size; s32 lineSize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *context; } OutputStream_118838;
typedef char *va_list_00125C58;
extern s32 func_00123540_00125C58(OutputStream_118838 *, const char *, va_list_00125C58);
extern s32 func_00123540_00125C58();
extern void *mp_libc_context[];
typedef struct {
    u8 *current;
    s32 available;
    s32 writeSpace;
    s16 flags;
    s16 descriptor;
    u8 *buffer;
    s32 size;
    u8 pad18[0x54 - 0x18];
    void *context;
} StringStream_11E800;

/* vsprintf: Format arguments into destination with no practical size limit. Terminate the
 * string and return the count or a negative error. */
s32 func_00125C58(u8 *destination, s32 format, s32 arguments)
{
    extern s32 func_00123540_00125C58();
    StringStream_11E800 stream;
    s32 count;

    stream.flags = 0x208;
    stream.buffer = stream.current = destination;
    stream.size = stream.writeSpace = 0x7FFFFFFF;
    stream.context = mp_libc_context[0];
    count = func_00123540_00125C58(&stream, format, arguments);
    *stream.current = 0;
    return count;
}
/* localdecomp:end func_00125C58 */

LINKER_REMNANT("asm/mp_core/remnants", func_00125CB0);

/* localdecomp:start write_r */
extern s32 mp_system_errno[];
extern s32 console_write();

/* write_r: Write bytes from buffer to descriptor. Return the count or -1 and transfer any
 * system error into context. */
long write_r(void *context, s32 descriptor, void *buffer, s32 bytes)
{
    long result;

    mp_system_errno[0] = 0;
    if ((result = console_write(descriptor, buffer, bytes)) == -1 && mp_system_errno[0] != 0) {
        *(s32 *)context = mp_system_errno[0];
    }
    return result;
}
/* localdecomp:end write_r */

/* localdecomp:start stdio_prepare_write */
extern void *mp_libc_context[];
typedef struct StreamContext_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} StreamContext_00118720;
extern void stdio_init(void *);
typedef struct {
    u8 pad0[0x3C];
    void *cleanup;
} BufferState_119390;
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
    BufferState_119390 *context;
} BufferFile_119390;
extern void free_r();

typedef struct StreamState_11E8C0 {
    u8 pad0[0x38];
    s32 initialized;
} StreamState_11E8C0;
typedef struct WritableStream_11E8C0 {
    u8 *current;
    s32 available;
    s32 writeSpace;
    s16 flags;
    s16 descriptor;
    u8 *buffer;
    s32 size;
    s32 lineSize;
    u8 pad1C[0x30 - 0x1C];
    u8 *ungetBuffer;
    u8 pad34[0x40 - 0x34];
    u8 ungetStorage[4];
    u8 pad44[0x54 - 0x44];
    StreamState_11E8C0 *context;
} WritableStream_11E8C0;

/* stdio_prepare_write: Switch output to writing, discard pushback and allocate a buffer if
 * necessary. Set the available space according to buffering mode. Return zero or -1 if
 * writing is disallowed. */
s32 stdio_prepare_write(OutputStream_118E78 *output) {
    WritableStream_11E8C0 *stream = (WritableStream_11E8C0 *)output;

    if (stream->context == 0) {
        stream->context = mp_libc_context[0];
    }
    do {
        if (stream->context->initialized == 0) {
            stdio_init((StreamContext_00118720 *)stream->context);
        }
    } while (0);
    if ((stream->flags & 8) == 0) {
        if ((stream->flags & 0x10) == 0) {
            return -1;
        }
        if (stream->flags & 4) {
            if (stream->ungetBuffer != 0) {
                if (stream->ungetBuffer != stream->ungetStorage) {
                    free_r(stream->context, stream->ungetBuffer);
                }
                stream->ungetBuffer = 0;
            }
            stream->flags &= ~0x24;
            stream->available = 0;
            stream->current = stream->buffer;
        }
        stream->flags |= 8;
    }
    if (stream->buffer == 0) {
        stdio_make_buffer((BufferFile_119390 *)stream);
    }
    if (stream->flags & 1) {
        stream->writeSpace = 0;
        stream->lineSize = -stream->size;
    } else {
        stream->writeSpace = (stream->flags & 2) ? 0 : stream->size;
    }
    return 0;
}
/* localdecomp:end stdio_prepare_write */
TEXT_FILL(1);

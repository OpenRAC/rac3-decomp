#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0011FFA0);
/* localdecomp:start func_0011FFA8 */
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
} StringOutput_0011FFA8;
typedef char *va_list_0011FFA8;
extern void *mp_libc_context[];
extern s32 func_00123540_0011FFA8(StringOutput_0011FFA8 *, const char *, va_list_0011FFA8);

/* snprintf: Format the trailing arguments into destination. Reserve room for NUL if size is
 * positive. Return the formatter count or a negative error. */
s32 func_0011FFA8(char *destination, u32 size, const char *format, ...) {
    s32 count;
    va_list_0011FFA8 arguments;
    StringOutput_0011FFA8 stream;

    /* Combine write mode with the string stream flag. */
    stream.flags = 0x208;
    stream.buffer = stream.current = (u8 *)destination;
    stream.size = stream.writeSpace = (size > 0 ? size - 1 : 0);
    stream.context = mp_libc_context[0];
    arguments = (char *)__builtin_next_arg(format)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    count = func_00123540_0011FFA8(&stream, format, arguments);
    if (size > 0)
        *stream.current = 0;
    return count;
}
/* localdecomp:end func_0011FFA8 */

/* localdecomp:start func_00120048 */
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
} StringOutput_11B2E8;
extern void *mp_libc_context[];
extern s32 func_00123540_00120048();
/* sprintf: Write format and its trailing arguments into destination and terminate it. Return
 * the formatter count or a negative error. The caller supplies enough space. */
s32 func_00120048(char *destination, const char *format, ...) {
    StringOutput_11B2E8 stream;
    s32 count;
    char *arguments;
    stream.flags = 0x208;
    stream.buffer = stream.current = (u8 *)destination;
    stream.size = stream.writeSpace = 0x7FFFFFFF;
    stream.context = mp_libc_context[0];
    arguments = (char *)__builtin_next_arg(format) - 0x30;
    count = func_00123540_00120048(&stream, format, arguments);
    *stream.current = 0;
    return count;
}
/* localdecomp:end func_00120048 */

/* localdecomp:start string_input_eof */
/* string_input_eof: Return zero bytes on refill so scanning stops at the end of the supplied
 * string. */
s32 string_input_eof(void) {
    return 0;
}
/* localdecomp:end string_input_eof */

/* localdecomp:start mp_sscanf */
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
    void *write;
    void *seek;
    void *close;
    u8 *ungetBuffer;
    s32 ungetSize;
    u8 pad38[0x44 - 0x38];
    u8 *lineBuffer;
    u8 pad48[0x54 - 0x48];
    void *context;
} StringInput_001200E0;
typedef char *va_list_001200E0;
extern void *mp_libc_context[];
extern s32 func_00120884();
extern s32 string_input_eof();
extern s32 func_00124EC8_001200E0(StringInput_001200E0 *, const char *, va_list_001200E0);

/* sscanf: Scan text with format into the trailing output pointers. Return the assignment
 * count or -1 for input failure before an assignment. */
s32 mp_sscanf(const char *text, const char *format, ...) {
    s32 assigned;
    va_list_001200E0 arguments;
    StringInput_001200E0 stream;

    stream.flags = 4;
    stream.buffer = stream.current = (u8 *)text;
    stream.size = stream.available = func_00120884(text);
    stream.read = string_input_eof;
    stream.ungetBuffer = 0;
    stream.lineBuffer = 0;
    stream.context = mp_libc_context[0];
    arguments = (char *)__builtin_next_arg(format)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    assigned = func_00124EC8_001200E0(&stream, format, arguments);
    return assigned;
}
/* localdecomp:end mp_sscanf */

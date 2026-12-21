#include "structs/mp_heap.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 open_r(void *, const char *, s32, s32);
/* --- end of declarations from other files --- */

extern void *mp_libc_context[];
extern HeapInfo mallinfo_r(void *);

/* localdecomp:start func_0011E670 */
/* mallinfo: Return a snapshot of the current heap's allocation and free space statistics. */
HeapInfo func_0011E670(void) {
    return mallinfo_r(mp_libc_context[0]);
}
/* localdecomp:end func_0011E670 */

LINKER_REMNANT("asm/mp_core/remnants", func_0011E6A0);

/* localdecomp:start open_r */
extern s32 mp_system_errno[];
/* open_r: Open path with flags and mode. Return the descriptor or -1 and transfer any system
 * error to context. */
s32 open_r(void *context, const char *path, s32 flags, s32 mode) {
    extern s32 func_00126920(const char *, s32, s32);
    s32 result;
    mp_system_errno[0] = 0;
    result = func_00126920(path, flags, mode);
    if (result == -1 && mp_system_errno[0] != 0) {
        *(s32 *)context = mp_system_errno[0];
    }
    return result;
}
/* localdecomp:end open_r */

LINKER_REMNANT("asm/mp_core/remnants", func_0011E710);

/* localdecomp:start func_0011E718 */
typedef struct { u8 *current; s32 available; s32 writeSpace; s16 flags; s16 descriptor; u8 *buffer; s32 size; s32 lineSize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *context; } OutputFile_118838;
typedef struct OutputContext_11AF48 {
    u8 pad0[8];
    OutputFile_118838 *standardOutput;
} OutputContext_11AF48;
typedef char *va_list_0011E718;
extern void *mp_libc_context[];
extern s32 func_00123540_0011E718(OutputFile_118838 *, const char *, va_list_0011E718);

/* printf: Print format and its trailing arguments on the current standard output. Return the
 * character count or a negative error. */
s32 func_0011E718(const char *format, ...) {
    s32 result;
    va_list_0011E718 arguments;
    OutputContext_11AF48 *context;
    arguments = (char *)__builtin_next_arg(format)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    context = mp_libc_context[0];
    context->standardOutput->context = context;
    result = func_00123540_0011E718(context->standardOutput, format, arguments);
    return result;
}
/* localdecomp:end func_0011E718 */

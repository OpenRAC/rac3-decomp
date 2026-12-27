#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern void *libc_impure_ptr[];


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


typedef char *va_list_11AF48;
extern s32 libc_vfprintf(StdStream *, const char *, va_list_11AF48);


typedef void (*SigFn_11B168)(s32);


extern s32 libc_vfprintf();


/* declarations of 11CD78.c's earlier functions */


/* localdecomp:start func_0011E800 */

/* Formats into a caller's string with no length limit, using a temporary string stream, and
   appends the terminating zero. Returns the formatter's result. */
s32 libc_vsprintf(u8 *dest, s32 format, s32 args)
{
    extern s32 libc_vfprintf();
    SprintfFile stream;
    s32 result;

    stream.flags = 0x208;
    stream.base = stream.p = dest;
    stream.size = stream.w = 0x7FFFFFFF;
    stream.data = libc_impure_ptr[0];
    result = libc_vfprintf(&stream, format, args);
    *stream.p = 0;
    return result;
}
/* localdecomp:end func_0011E800 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0011E858);

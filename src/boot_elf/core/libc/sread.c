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


extern s32 sread();
extern s32 swrite();
extern long sseek();
extern s32 sclose();


typedef char *va_list_11AF48;
extern s32 libc_vfprintf(StdStream *, const char *, va_list_11AF48);


typedef void (*SigFn_11B168)(s32);


/* localdecomp:start func_0011B2E8 */
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    u8 pad18[0x54 - 0x18];
    void *data;
} SprintfStream;
extern s32 libc_vfprintf();
/* Writes formatted text into str, adds the terminating zero and returns the result of the
   formatting routine. */
s32 libc_sprintf(char *str, const char *fmt, ...) {
    SprintfStream file;
    s32 result;
    char *ap;
    file.flags = 0x208;
    file.base = file.p = str;
    file.size = file.w = 0x7FFFFFFF;
    file.data = libc_impure_ptr[0];
    ap = (char *)__builtin_next_arg(fmt) - 0x30;
    result = libc_vfprintf(&file, fmt, ap);
    *file.p = 0;
    return result;
}
/* localdecomp:end func_0011B2E8 */

/* localdecomp:start func_0011B378 */
extern long libc_read_r(void *, s32, void *, s32);
/* Read callback for a file stream: reads up to n bytes into buf and advances the cached offset,
   or drops the offset-valid flag (0x1000) on failure. */
s32 sread(SreadFile *fp, void *buf, s32 count) {
    s32 result = libc_read_r(fp->reent, fp->file, buf, count);
    if (result >= 0) {
        fp->off += result;
    } else {
        fp->flags &= ~0x1000;
    }
    return result;
}
/* localdecomp:end func_0011B378 */

/* localdecomp:start func_0011B3E0 */
extern long libc_lseek_r(void *, s32, s32, s32);
extern long libc_write_r(void *, s32, char *, s32);
/* Write callback for a file stream: in append mode (0x100) seeks to the end first, then writes n
   bytes from buf. */
s32 swrite(void *cookie, char *buf, s32 count) {
    register SwriteFile *fp = cookie;
    if (fp->flags & 0x100)
        libc_lseek_r(fp->reent, fp->file, 0, 2);
    fp->flags &= ~0x1000;
    return libc_write_r(fp->reent, fp->file, buf, count);
}
/* localdecomp:end func_0011B3E0 */

/* localdecomp:start func_0011B460 */
typedef struct File_0011B460 {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x50 - 0x10];
    s32 offset;
    void *data;
} File_0011B460;

/* Seek callback for a file stream: seeks and caches the new offset with the offset-valid flag
   (0x1000) set, or clears the flag on failure. */
long sseek(File_0011B460 *fp, s32 offset, s32 whence)
{
    extern long libc_lseek_r(void *, s32, s32, s32);
    long result;

    result = libc_lseek_r(fp->data, fp->file, offset, whence);
    if (result == -1) {
        fp->flags &= ~0x1000;
    } else {
        fp->flags |= 0x1000;
        fp->offset = result;
    }
    return result;
}
/* localdecomp:end func_0011B460 */

/* localdecomp:start func_0011B4C8 */
extern s32 libc_close_r(void *, s32);

/* Close callback for a file stream: closes its file descriptor. */
s32 sclose(StdStream *fp) {
    return libc_close_r(fp->data, fp->file);
}
/* localdecomp:end func_0011B4C8 */

ASM_FUNC("asm/boot_elf/handwritten", func_0011B4E4);

ASM_FUNC("asm/boot_elf/handwritten", func_0011B610);

ASM_FUNC("asm/boot_elf/handwritten", func_0011B754);

ASM_FUNC("asm/boot_elf/handwritten", func_0011B868);

ASM_FUNC("asm/boot_elf/handwritten", func_0011B9A0);

ASM_FUNC("asm/boot_elf/handwritten", func_0011BB58);

LINKER_REMNANT("asm/boot_elf/remnants", func_0011BD14);

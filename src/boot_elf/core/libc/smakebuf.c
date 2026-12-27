#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/libc/smakebuf.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


extern long sseek();


extern s32 libc_errno[];


/* localdecomp:start func_00119330 */
/* Moves the position of file descriptor fd and returns the new offset, or -1. On failure copies
   any error number into reent. */
long libc_lseek_r(void *reent, s32 fd, s32 offset, s32 whence) {
    extern long libc_glue_lseek();
    long result;
    libc_errno[0] = 0;
    result = libc_glue_lseek(fd, offset, whence);
    if (result == -1 && libc_errno[0] != 0) {
        *(s32 *)reent = libc_errno[0];
    }
    return result;
}
/* localdecomp:end func_00119330 */

/* localdecomp:start func_00119390 */
extern s32 libc_fstat_r();
extern void *libc_malloc_r();
extern void cleanup_r();
extern s32 libc_glue_isatty();

/* Gives stream fp its buffer. Unbuffered streams, and streams for which allocation fails, use
   the one-byte internal buffer; regular files are marked as seek-optimizable and terminals
   become line buffered. */
void smakebuf(SmakebufFile *fp)
{
    SmakebufStat st;
    s32 size;
    s32 could_be_tty;
    u8 *buffer;

    if (fp->flags & 2) {
        fp->base = fp->p = fp->nbuf;
        fp->size = 1;
        return;
    }
    if (fp->file < 0 || libc_fstat_r(fp->data, fp->file, &st) < 0) {
        could_be_tty = 0;
        size = 0x400;
        fp->flags |= 0x800;
    } else {
        could_be_tty = (st.st_mode & 0xF000) == 0x2000;
        size = 0x400;
        if ((st.st_mode & 0xF000) == 0x8000 && fp->seek == sseek) {
            fp->flags |= 0x400;
            fp->blksize = size;
        } else {
            fp->flags |= 0x800;
        }
    }
    buffer = libc_malloc_r(fp->data, size);
    if (buffer == 0) {
        fp->flags |= 2;
        fp->base = fp->p = fp->nbuf;
        fp->size = 1;
    } else {
        fp->data->cleanup = cleanup_r;
        fp->flags |= 0x80;
        fp->base = fp->p = buffer;
        fp->size = size;
        if (could_be_tty && libc_glue_isatty(fp->file)) {
            fp->flags |= 1;
        }
    }
}
/* localdecomp:end func_00119390 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_001194E4);

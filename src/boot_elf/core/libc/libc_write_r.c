#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/libc/libc_write_r.h"
#include "structs/globals_system.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern void *libc_impure_ptr[];


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


extern void sinit(CleanupReent *);


extern s32 libc_errno[];

extern s32 libc_swsetup(SfvwriteFile *);


extern void libc_free_r();


typedef char *va_list_11AF48;


typedef void (*SigFn_11B168)(s32);


extern long libc_write_r(void *, s32, char *, s32);


/* localdecomp:start func_0011E860 */
extern s32 libc_glue_write();

/* Writes n bytes from buf to file descriptor fd through the low-level write call. On failure
   with an error number set, copies it into the reentrancy structure. Returns the write call's
   result. */
long libc_write_r(void *reent, s32 fd, char *data, s32 length)
{
    long result;

    libc_errno[0] = 0;
    result = libc_glue_write(fd, data, length);
    if (result == -1 && libc_errno[0] != 0) {
        *(s32 *)reent = libc_errno[0];
    }
    return result;
}
/* localdecomp:end func_0011E860 */

/* localdecomp:start func_0011E8C0 */
typedef struct SwsetupReent {
    u8 pad0[0x38];
    s32 didinit;
} SwsetupReent;
typedef struct SwsetupFile {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    u8 pad1C[0x30 - 0x1C];
    u8 *ub;
    u8 pad34[0x40 - 0x34];
    u8 ubuf[4];
    u8 pad44[0x54 - 0x44];
    SwsetupReent *data;
} SwsetupFile;

/* Prepares a stream for writing: initializes the library state if needed, switches a read/write
   stream out of read mode, allocates a buffer if there is none and sets the write space for
   line-buffered or unbuffered streams. Returns -1 if the stream cannot be written, otherwise 0. */
s32 libc_swsetup(SfvwriteFile *stream) {
    SwsetupFile *fp = (SwsetupFile *)stream;

    if (fp->data == 0) {
        fp->data = libc_impure_ptr[0];
    }
    do {
        if (fp->data->didinit == 0) {
            sinit((CleanupReent *)fp->data);
        }
    } while (0);
    if ((fp->flags & 8) == 0) {
        if ((fp->flags & 0x10) == 0) {
            return -1;
        }
        if (fp->flags & 4) {
            if (fp->ub != 0) {
                if (fp->ub != fp->ubuf) {
                    libc_free_r(fp->data, fp->ub);
                }
                fp->ub = 0;
            }
            fp->flags &= ~0x24;
            fp->r = 0;
            fp->p = fp->base;
        }
        fp->flags |= 8;
    }
    if (fp->base == 0) {
        smakebuf(fp);
    }
    if (fp->flags & 1) {
        fp->w = 0;
        fp->lbfsize = -fp->size;
    } else {
        fp->w = (fp->flags & 2) ? 0 : fp->size;
    }
    return 0;
}
/* localdecomp:end func_0011E8C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011E9CC);

ASM_FUNC("asm/boot_elf/handwritten", func_0011EA00);

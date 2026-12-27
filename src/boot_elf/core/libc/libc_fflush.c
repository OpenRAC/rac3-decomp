#include "common.h"
#include "names/boot_elf.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern void *libc_impure_ptr[];


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


/* localdecomp:start func_00118720 */
extern void sinit(CleanupReent *);
extern s32 libc_fwalk(void *, void *);

/* Writes out the buffered output of stream fp, or of every open stream when fp is 0. Returns 0
   on success; on a write error it sets the stream's error flag (0x40) and returns -1. */
s32 libc_fflush(FflushFile *fp)
{
    u8 *data_start;
    s32 remaining;
    s32 t;

    if (fp == 0) {
        return libc_fwalk(libc_impure_ptr[0], libc_fflush);
    }
    if (fp->data == 0) {
        fp->data = libc_impure_ptr[0];
    }
    do {
        if (fp->data->cleanup == 0) {
            sinit(fp->data);
        }
    } while (0);
    t = fp->flags;
    if ((t & 8) != 0) {
        data_start = fp->base;
        if (data_start != 0) {
            remaining = fp->data_start - data_start;
            fp->data_start = data_start;
            fp->w = (t & 3) ? 0 : fp->size;
            while (remaining > 0) {
                t = fp->write(fp->cookie, data_start, remaining);
                if (t <= 0) {
                    fp->flags |= 0x40;
                    return -1;
                }
                data_start += t;
                remaining -= t;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_00118720 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_00118834);

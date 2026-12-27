#include "common.h"
#include "names/boot_elf.h"
#include "structs/libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */


/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


extern void sinit(CleanupReent *);
extern s32 libc_fwalk(void *, void *);

/* localdecomp:start func_00118838 */
extern s32 sread();
extern s32 swrite();
extern long sseek();
extern s32 sclose();
/* Initialises stream fp with the given flags and file descriptor, the default read, write, seek
   and close callbacks, and data as its owning reentrancy structure. */
void findfp_std(StdStream *fp, s32 flags, s32 file, void *data) {
    fp->p = 0;
    fp->r = 0;
    fp->w = 0;
    fp->flags = flags;
    fp->file = file;
    fp->base = 0;
    fp->size = 0;
    fp->lbfsize = 0;
    fp->cookie = fp;
    fp->read = sread;
    fp->write = swrite;
    fp->seek = sseek;
    fp->close = sclose;
    fp->data = data;
}
/* localdecomp:end func_00118838 */

/* localdecomp:start func_00118898 */
extern s32 libc_fflush(FflushFile *);
/* Flushes every open stream belonging to reent. */
void cleanup_r(void *reent) {
    libc_fwalk(reent, libc_fflush);
}
/* localdecomp:end func_00118898 */

LINKER_REMNANT("asm/boot_elf/remnants", func_001188B8);

/* localdecomp:start func_001188C0 */
typedef struct {
    u8 pad0[0x38];
    s32 sdidinit;
    void (*cleanup)(void *);
    u8 pad40[0x1D8 - 0x40];
    void *glue_next;
    s32 glue_niobs;
    StdStream *glue_iobs;
    StdStream sf[3];
} StdioInitReent;
extern void cleanup_r(void *);
/* One-time setup of a reentrancy structure's standard I/O: installs the cleanup hook and
   initializes the standard input, output and error streams. */
void sinit(CleanupReent *reent_ptr) {
    StdioInitReent *reent = (StdioInitReent *)reent_ptr;

    reent->cleanup = cleanup_r;
    reent->sdidinit = 1;
    findfp_std(&reent->sf[0], 4, 0, reent);
    findfp_std(&reent->sf[1], 9, 1, reent);
    findfp_std(&reent->sf[2], 0xA, 2, reent);
    reent->glue_next = 0;
    reent->glue_niobs = 3;
    reent->glue_iobs = &reent->sf[0];
}
/* localdecomp:end func_001188C0 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0011894C);

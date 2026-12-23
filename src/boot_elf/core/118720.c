#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */
extern void libc_raise(s32);
extern void program_terminate(s32) __attribute__((noreturn));

typedef struct AssertReent {
    u8 pad0[0xC];
    void *err;
} AssertReent;
extern void *libc_impure_ptr[];
extern char libc_assert_format[];
extern s32 libc_fprintf(void *, char *, ...);
extern void libc_abort(void);

typedef struct AtexitBlock {
    struct AtexitBlock *next;
    s32 ind;
    void (*fns[32])(void);
} AtexitBlock;
typedef struct {
    u8 pad148[0x148];
    AtexitBlock *atexit;
    AtexitBlock atexit0;
} AtexitReent;
extern void *libc_impure_ptr[];
extern void *libc_malloc(u32);

extern long libc_strtol(s32, s32, s32);

extern s32 func_0011A160();

typedef struct Bigint {
    struct Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;
extern s32 libc_bigint_compare(Bigint *, Bigint *);

/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */

extern void *libc_impure_ptr[];

/* localdecomp:start func_00118720 */
typedef struct CleanupReent {
    u8 pad0[0x38];
    void *cleanup;
} CleanupReent;
typedef struct FflushFile {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    void *cookie;
    void *read;
    s32 (*write)(void *, u8 *, s32);
    void *seek;
    void *close;
    u8 pad30[0x24];
    CleanupReent *data;
} FflushFile;
extern void *libc_impure_ptr[];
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
            remaining = fp->p - data_start;
            fp->p = data_start;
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

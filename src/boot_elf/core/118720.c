#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */
extern void func_0011B240(s32);
extern void func_0013AFE8(s32) __attribute__((noreturn));

typedef struct Reent_116F98 {
    u8 pad0[0xC];
    void *err;
} Reent_116F98;
extern void *D_0013D770[];
extern char D_00150080[];
extern s32 func_00118950(void *, char *, ...);
extern void func_00116F80(void);

typedef struct At_116FD0 {
    struct At_116FD0 *next;
    s32 ind;
    void (*fns[32])(void);
} At_116FD0;
typedef struct {
    u8 pad148[0x148];
    At_116FD0 *atexit;
    At_116FD0 atexit0;
} Reent_116FD0;
extern void *D_0013D770[];
extern void *func_001194E8(u32);

extern long func_0011BFD8(s32, s32, s32);

extern s32 func_0011A160();

typedef struct Bigint_1171C8 {
    struct Bigint_1171C8 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_1171C8;
extern s32 func_0011ABB8(Bigint_1171C8 *, Bigint_1171C8 *);

/* func_00118660: returns the global pointer stored at D_0013D770.
   Retail reaches D_0013D770 through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */

extern void *D_0013D770[];

/* localdecomp:start func_00118720 */
typedef struct Reent_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} Reent_00118720;
typedef struct File_00118720 {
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
    Reent_00118720 *data;
} File_00118720;
extern void *D_0013D770[];
extern void func_001188C0(Reent_00118720 *);
extern s32 func_00119258(void *, void *);

/* Writes out the buffered output of stream fp, or of every open stream when fp is 0. Returns 0
   on success; on a write error it sets the stream's error flag (0x40) and returns -1. */
s32 func_00118720(File_00118720 *fp)
{
    u8 *data_start;
    s32 remaining;
    s32 t;

    if (fp == 0) {
        return func_00119258(D_0013D770[0], func_00118720);
    }
    if (fp->data == 0) {
        fp->data = D_0013D770[0];
    }
    do {
        if (fp->data->cleanup == 0) {
            func_001188C0(fp->data);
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

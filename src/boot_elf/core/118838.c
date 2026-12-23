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

/* localdecomp:start func_00118838 */
typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
extern s32 func_0011B378();
extern s32 func_0011B3E0();
extern long func_0011B460();
extern s32 func_0011B4C8();
/* Initialises stream fp with the given flags and file descriptor, the default read, write, seek
   and close callbacks, and data as its owning reentrancy structure. */
void func_00118838(F_118838 *fp, s32 flags, s32 file, void *data) {
    fp->p = 0;
    fp->r = 0;
    fp->w = 0;
    fp->flags = flags;
    fp->file = file;
    fp->base = 0;
    fp->size = 0;
    fp->lbfsize = 0;
    fp->cookie = fp;
    fp->read = func_0011B378;
    fp->write = func_0011B3E0;
    fp->seek = func_0011B460;
    fp->close = func_0011B4C8;
    fp->data = data;
}
/* localdecomp:end func_00118838 */

/* localdecomp:start func_00118898 */
extern s32 func_00118720(File_00118720 *);
/* Flushes every open stream belonging to reent. */
void func_00118898(void *reent) {
    func_00119258(reent, func_00118720);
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
    F_118838 *glue_iobs;
    F_118838 sf[3];
} Reent_1188C0;
extern void func_00118898(void *);
/* One-time setup of a reentrancy structure's standard I/O: installs the cleanup hook and
   initializes the standard input, output and error streams. */
void func_001188C0(Reent_00118720 *reent_ptr) {
    Reent_1188C0 *reent = (Reent_1188C0 *)reent_ptr;

    reent->cleanup = func_00118898;
    reent->sdidinit = 1;
    func_00118838(&reent->sf[0], 4, 0, reent);
    func_00118838(&reent->sf[1], 9, 1, reent);
    func_00118838(&reent->sf[2], 0xA, 2, reent);
    reent->glue_next = 0;
    reent->glue_niobs = 3;
    reent->glue_iobs = &reent->sf[0];
}
/* localdecomp:end func_001188C0 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0011894C);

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

typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
extern s32 func_0011B378();
extern s32 func_0011B3E0();
extern long func_0011B460();
extern s32 func_0011B4C8();

extern s32 func_00118720(File_00118720 *);

extern s32 func_0011C108();

typedef struct Chunk_001189B0 {
    u32 prev_size;
    u32 size;
    struct Chunk_001189B0 *fd;
    struct Chunk_001189B0 *bk;
} Chunk_001189B0;
extern Chunk_001189B0 *D_0013D778[];
extern unsigned long D_0013DB80;
extern unsigned long D_0013DB88;
extern void func_0011A328(void *);
extern void func_0011A3A8(void *);
extern s32 func_00118CA8(void *, u32);

extern s32 func_0011F5A8();
extern s32 D_1D48C0[];

typedef struct {
    u8 *base;
    u32 len;
} Iov_118E78;
typedef struct {
    Iov_118E78 *iov;
    s32 iovcnt;
    s32 resid;
} Uio_118E78;
typedef struct {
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
} F_118E78;
extern s32 func_0011E8C0(F_118E78 *);
extern u8 *func_00119F3C(u8 *, s32, u32);

typedef struct {
    u8 pad0[0xC];
    s16 flags;
    u8 padE[0x58 - 0xE];
} F_119258;
typedef struct G_119258 {
    struct G_119258 *next;
    s32 niobs;
    F_119258 *iobs;
} G_119258;
typedef struct {
    u8 pad0[0x1D8];
    G_119258 glue;
} R_119258;

extern void *D_0013D770[];
extern void *func_001192F8(void *);

extern long func_0011B460();
typedef struct {
    u8 pad0[0x3C];
    void *cleanup;
} R_119390;
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    u16 flags;
    s16 file;
    u8 *base;
    s32 size;
    s32 lbfsize;
    void *cookie;
    void *read;
    void *write;
    void *seek;
    void *close;
    u8 pad30[0x40 - 0x30];
    u8 ubuf[3];
    u8 nbuf[1];
    u8 pad44[0x4C - 0x44];
    s32 blksize;
    s32 offset;
    R_119390 *data;
} F_119390;
typedef struct {
    s16 st_dev;
    u16 st_ino;
    u32 st_mode;
    u8 rest[0x70 - 8];
} St_119390;
extern s32 func_00118E18();
extern void *func_001197E0();
extern void func_00118898();
extern s32 func_0011F5A0();

extern void *D_0013D770[];
extern void func_0011A328(void *);
extern void *func_001197E0(void *, u32);
extern void func_0011A3A8(void *);

extern void func_0011A328();
extern void func_001189B0();
extern void func_0011A3A8();

extern s32 D_0013DBD0;
extern s32 D_0013DBD4;
extern s32 D_0013E310;
extern s32 func_0011ED10(void);
extern void func_0011EE60(s32);

extern s32 D_0013DBD0;
extern s32 D_0013DBD4;
extern s32 D_0013E310;
extern void func_0011EE40(s32);

typedef struct Big_11A3F8 {
    struct Big_11A3F8 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Big_11A3F8;
typedef struct {
    u8 pad[0x4C];
    Big_11A3F8 **freelist;
} Reent_11A3F8;
extern void *func_001170B8();

typedef struct N_11A4A0 { struct N_11A4A0 *next; s32 idx; } N_11A4A0;
typedef struct { u8 pad[0x4C]; N_11A4A0 **tab; } S_11A4A0;

typedef struct Big_11A718 {
    struct Big_11A718 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Big_11A718;
extern void *func_0011A3F8();

typedef struct Bigint_0011A750 {
    struct Bigint_0011A750 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0011A750;
extern void *func_0011A3F8();

typedef struct Bigint_0011AA60 {
    struct Bigint_0011AA60 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0011AA60;
extern void *func_0011A3F8();
extern void func_0011A4A0();

typedef struct Bigint_0011AC20 {
    struct Bigint_0011AC20 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0011AC20;
extern s32 func_0011ABB8();
extern void *func_0011A3F8();

typedef struct Big_11ADB0 {
    struct Big_11ADB0 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Big_11ADB0;
typedef union {
    double d;
    u32 L[2];
} Dbl_11ADB0;

typedef struct Reent_11AF48 {
    u8 pad0[8];
    F_118838 *out;
} Reent_11AF48;
typedef char *va_list_11AF48;
extern void *D_0013D770[];
extern s32 func_0011CE78(F_118838 *, const char *, va_list_11AF48);

extern s32 D_1D48C0[];
extern s32 func_0011F468();

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} Dbl_11B018;

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} Dbl_11B060;

extern s32 func_0011F4F0();
extern s32 D_1D48C0[];

typedef struct {
    u8 pad0[0x1D4];
    u32 *freelist;
} R_11B0F8;
extern void *func_001197E0();

typedef void (*SigFn_11B168)(s32);
typedef struct {
    s32 err;
    u8 pad4[0x1D0];
    SigFn_11B168 *sig_func;
} Reent_11B168;
extern s32 func_0011B0F8();
extern s32 func_0011B2D0(void *);
extern s32 func_0011B270(s32 *, s32, s32);

extern s32 func_0011B168(void *, s32);

extern s32 func_0011F5C8(s32, s32);
extern s32 D_1D48C0[];

extern s32 func_0011F5C0(void);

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
} F_11B2E8;
extern void *D_0013D770[];
extern s32 func_0011CE78();
/* Writes formatted text into str, adds the terminating zero and returns the result of the
   formatting routine. */
s32 func_0011B2E8(char *str, const char *fmt, ...) {
    F_11B2E8 file;
    s32 result;
    char *ap;
    file.flags = 0x208;
    file.base = file.p = (u8 *)str;
    file.size = file.w = 0x7FFFFFFF;
    file.data = D_0013D770[0];
    ap = (char *)__builtin_next_arg(fmt) - 0x30;
    result = func_0011CE78(&file, fmt, ap);
    *file.p = 0;
    return result;
}
/* localdecomp:end func_0011B2E8 */

/* localdecomp:start func_0011B378 */
typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x40];
    s32 off;
    void *reent;
} F_11B378;
extern long func_0011AFB8(void *, s32, void *, s32);
/* Read callback for a file stream: reads up to n bytes into buf and advances the cached offset,
   or drops the offset-valid flag (0x1000) on failure. */
s32 func_0011B378(F_11B378 *fp, void *buf, s32 count) {
    s32 result = func_0011AFB8(fp->reent, fp->file, buf, count);
    if (result >= 0) {
        fp->off += result;
    } else {
        fp->flags &= ~0x1000;
    }
    return result;
}
/* localdecomp:end func_0011B378 */

/* localdecomp:start func_0011B3E0 */
typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x44];
    void *reent;
} F_11B3E0;
extern long func_00119330(void *, s32, s32, s32);
extern long func_0011E860(void *, s32, char *, s32);
/* Write callback for a file stream: in append mode (0x100) seeks to the end first, then writes n
   bytes from buf. */
s32 func_0011B3E0(void *cookie, char *buf, s32 count) {
    register F_11B3E0 *fp = cookie;
    if (fp->flags & 0x100)
        func_00119330(fp->reent, fp->file, 0, 2);
    fp->flags &= ~0x1000;
    return func_0011E860(fp->reent, fp->file, buf, count);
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
long func_0011B460(File_0011B460 *fp, s32 offset, s32 whence)
{
    extern long func_00119330(void *, s32, s32, s32);
    long result;

    result = func_00119330(fp->data, fp->file, offset, whence);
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
extern s32 func_00117170(void *, s32);

/* Close callback for a file stream: closes its file descriptor. */
s32 func_0011B4C8(F_118838 *fp) {
    return func_00117170(fp->data, fp->file);
}
/* localdecomp:end func_0011B4C8 */

ASM_FUNC("asm/boot_elf/handwritten", func_0011B4E4);

ASM_FUNC("asm/boot_elf/handwritten", func_0011B610);

ASM_FUNC("asm/boot_elf/handwritten", func_0011B754);

ASM_FUNC("asm/boot_elf/handwritten", func_0011B868);

ASM_FUNC("asm/boot_elf/handwritten", func_0011B9A0);

ASM_FUNC("asm/boot_elf/handwritten", func_0011BB58);

LINKER_REMNANT("asm/boot_elf/remnants", func_0011BD14);

#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/libc/sread.h"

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

typedef struct LibcBigint {
    struct LibcBigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} LibcBigint;
extern s32 libc_bigint_compare(LibcBigint *, LibcBigint *);

/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */

extern void *libc_impure_ptr[];

typedef struct CleanupReent {
    u8 pad0[0x38];
    void *cleanup;
} CleanupReent;
typedef struct LibcStream {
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
} LibcStream;
extern void *libc_impure_ptr[];
extern void sinit(CleanupReent *);
extern s32 libc_fwalk(void *, void *);

typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } StdStream;
extern s32 sread();
extern s32 swrite();
extern long sseek();
extern s32 sclose();

extern s32 libc_fflush(LibcStream *);

extern s32 libc_vfiprintf();

typedef struct HeapChunk {
    u32 prev_size;
    u32 size;
    struct HeapChunk *fd;
    struct HeapChunk *bk;
} HeapChunk;
extern HeapChunk *libc_malloc_bins[];
extern unsigned long libc_malloc_trim_threshold;
extern unsigned long libc_malloc_top_pad;
extern void malloc_lock(void *);
extern void malloc_unlock(void *);
extern s32 libc_malloc_trim_r(void *, u32);

extern s32 libc_glue_fstat();
extern s32 libc_errno[];

typedef struct {
    u8 *base;
    u32 len;
} LibcIoVec;
typedef struct {
    LibcIoVec *iov;
    s32 iovcnt;
    s32 resid;
} LibcUio;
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
} SfvwriteFile;
extern s32 libc_swsetup(SfvwriteFile *);
extern u8 *libc_memchr(u8 *, s32, u32);

typedef struct {
    u8 pad0[0xC];
    s16 flags;
    u8 padE[0x58 - 0xE];
} FwalkFile;
typedef struct StdioGlue {
    struct StdioGlue *next;
    s32 niobs;
    FwalkFile *iobs;
} StdioGlue;
typedef struct {
    u8 pad0[0x1D8];
    StdioGlue glue;
} StdioReent;

extern void *libc_impure_ptr[];
extern void *localeconv_r(void *);

extern long sseek();
typedef struct {
    u8 pad0[0x3C];
    void *cleanup;
} SmakebufReent;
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
    SmakebufReent *data;
} LibcFile;
typedef struct {
    s16 st_dev;
    u16 st_ino;
    u32 st_mode;
    u8 rest[0x70 - 8];
} LibcStat;
extern s32 libc_fstat_r();
extern void *libc_malloc_r();
extern void cleanup_r();
extern s32 libc_glue_isatty();

extern void *libc_impure_ptr[];
extern void malloc_lock(void *);
extern void *libc_malloc_r(void *, u32);
extern void malloc_unlock(void *);

extern void malloc_lock();
extern void libc_free_r();
extern void malloc_unlock();

extern s32 malloc_lock_owner_thread;
extern s32 malloc_lock_depth;
extern s32 malloc_lock_semaphore;
extern s32 get_thread_id_syscall(void);
extern void wait_sema_syscall(s32);

extern s32 malloc_lock_owner_thread;
extern s32 malloc_lock_depth;
extern s32 malloc_lock_semaphore;
extern void signal_sema_syscall(s32);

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
} BigintAllocReent;
extern void *libc_calloc_r();

typedef struct BigintFreeNode { struct BigintFreeNode *next; s32 idx; } BigintFreeNode;
typedef struct { u8 pad[0x4C]; BigintFreeNode **tab; } BigintFreeReent;

typedef struct Big_11A718 {
    struct Big_11A718 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Big_11A718;
extern void *bigint_alloc();

typedef struct Bigint_0011A750 {
    struct Bigint_0011A750 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0011A750;
extern void *bigint_alloc();

typedef struct Bigint_0011AA60 {
    struct Bigint_0011AA60 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0011AA60;
extern void *bigint_alloc();
extern void _Bfree();

typedef struct Bigint_0011AC20 {
    struct Bigint_0011AC20 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0011AC20;
extern s32 libc_bigint_compare();
extern void *bigint_alloc();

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
} D2bDouble;

typedef struct PrintfReent {
    u8 pad0[8];
    StdStream *out;
} PrintfReent;
typedef char *va_list_11AF48;
extern void *libc_impure_ptr[];
extern s32 libc_vfprintf(StdStream *, const char *, va_list_11AF48);

extern s32 libc_errno[];
extern s32 libc_glue_read();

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

extern s32 libc_glue_sbrk();
extern s32 libc_errno[];

typedef struct {
    u8 pad0[0x1D4];
    u32 *freelist;
} SignalTableReent;
extern void *libc_malloc_r();

typedef void (*SigFn_11B168)(s32);
typedef struct {
    s32 err;
    u8 pad4[0x1D0];
    SigFn_11B168 *sig_func;
} SignalReent;
extern s32 init_signal_r();
extern s32 libc_getpid_r(void *);
extern s32 libc_kill_r(s32 *, s32, s32);

extern s32 libc_raise_r(void *, s32);

extern s32 libc_glue_kill(s32, s32);
extern s32 libc_errno[];

extern s32 libc_glue_getpid(void);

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
extern void *libc_impure_ptr[];
extern s32 libc_vfprintf();
/* Writes formatted text into str, adds the terminating zero and returns the result of the
   formatting routine. */
s32 libc_sprintf(char *str, const char *fmt, ...) {
    SprintfStream file;
    s32 result;
    char *ap;
    file.flags = 0x208;
    file.base = file.p = (u8 *)str;
    file.size = file.w = 0x7FFFFFFF;
    file.data = libc_impure_ptr[0];
    ap = (char *)__builtin_next_arg(fmt) - 0x30;
    result = libc_vfprintf(&file, fmt, ap);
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
} SreadFile;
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
typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x44];
    void *reent;
} SwriteFile;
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

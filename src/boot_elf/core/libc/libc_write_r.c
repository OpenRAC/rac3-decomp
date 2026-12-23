#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/libc/libc_write_r.h"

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

typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } StdStream;
extern s32 sread();
extern s32 swrite();
extern long sseek();
extern s32 sclose();

extern s32 libc_fflush(FflushFile *);

extern s32 libc_vfiprintf();

typedef struct MallocChunk {
    u32 prev_size;
    u32 size;
    struct MallocChunk *fd;
    struct MallocChunk *bk;
} MallocChunk;
extern MallocChunk *libc_malloc_bins[];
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
} WriteIovec;
typedef struct {
    WriteIovec *iov;
    s32 iovcnt;
    s32 resid;
} WriteUio;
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
typedef struct StreamGlue {
    struct StreamGlue *next;
    s32 niobs;
    FwalkFile *iobs;
} StreamGlue;
typedef struct {
    u8 pad0[0x1D8];
    StreamGlue glue;
} FwalkReent;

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
} SmakebufFile;
typedef struct {
    s16 st_dev;
    u16 st_ino;
    u32 st_mode;
    u8 rest[0x70 - 8];
} SmakebufStat;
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

typedef struct StdoutReent {
    u8 pad0[8];
    StdStream *out;
} StdoutReent;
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
} RaiseReent;
extern s32 init_signal_r();
extern s32 libc_getpid_r(void *);
extern s32 libc_kill_r(s32 *, s32, s32);

extern s32 libc_raise_r(void *, s32);

extern s32 libc_glue_kill(s32, s32);
extern s32 libc_errno[];

extern s32 libc_glue_getpid(void);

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
} SprintfFile;
extern void *libc_impure_ptr[];
extern s32 libc_vfprintf();

typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x40];
    s32 off;
    void *reent;
} SreadFile;
extern long libc_read_r(void *, s32, void *, s32);

typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x44];
    void *reent;
} SwriteFile;
extern long libc_lseek_r(void *, s32, s32, s32);
extern long libc_write_r(void *, s32, char *, s32);

extern s32 libc_close_r(void *, s32);

extern void *libc_impure_ptr[];
extern long libc_strtol_r(void *, s32, s32, s32);

extern s32 libc_vfiprintf_r(void *, StdStream *, const char *, va_list_11AF48);

extern void *libc_impure_ptr[];
extern s32 libc_mb_cur_max[];
extern char libc_printf_blank_pad[];
extern char libc_printf_zero_pad[];
extern char libc_hex_digits_lower[];
extern char libc_null_string_text[];
extern char libc_hex_digits_upper[];
extern char libc_bad_base_message[];
extern s32 libc_sbprintf();
extern s32 libc_strlen();

extern s32 libc_vfprintf_r(void *, StdStream *, const char *, va_list_11AF48);

typedef union {
    double d;
    struct {
        s32 lo;
        s32 hi;
    } w;
} Dbl_11E560;
extern char *libc_dtoa_r();

/* localdecomp:start func_0011E860 */
extern s32 libc_errno[];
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
        func_00119390((SmakebufFile *)fp);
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

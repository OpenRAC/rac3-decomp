#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/libc/bigint_alloc.h"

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

/* localdecomp:start func_0011A3F8 */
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
/* Returns a zero-length big integer with room for 2^k words, reusing one from reent's free list
   for that size or allocating it. Returns 0 if allocation fails. */
void *bigint_alloc(BigintAllocReent *reent, s32 k) {
    s32 max_words;
    Big_11A3F8 *big;
    if (reent->freelist == 0) {
        reent->freelist = (Big_11A3F8 **)libc_calloc_r(reent, 4, 16);
        if (reent->freelist == 0) {
            return 0;
        }
    }
    if ((big = reent->freelist[k]) != 0) {
        reent->freelist[k] = big->next;
    } else {
        max_words = 1 << k;
        big = (Big_11A3F8 *)libc_calloc_r(reent, 1, 0x18 + (max_words - 1) * 4);
        if (big == 0) {
            return 0;
        }
        big->k = k;
        big->maxwds = max_words;
    }
    big->sign = big->wds = 0;
    return big;
}
/* localdecomp:end func_0011A3F8 */

/* localdecomp:start func_0011A4A0 */
typedef struct BigintFreeNode { struct BigintFreeNode *next; s32 idx; } BigintFreeNode;
typedef struct { u8 pad[0x4C]; BigintFreeNode **tab; } BigintFreeReent;
/* Puts big integer big back on reent's free list for its size. Does nothing if big is 0. */
void _Bfree(BigintFreeReent *reent, BigintFreeNode *big) {
    if (big != 0) {
        BigintFreeNode **freelists = reent->tab;
        big->next = freelists[big->idx];
        freelists[big->idx] = big;
    }
}
/* localdecomp:end func_0011A4A0 */

/* localdecomp:start func_0011A4D0 */
typedef struct Big_11A4D0 {
    struct Big_11A4D0 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Big_11A4D0;
/* Multiplies big integer b by multiplier and adds carry. Returns the result, which is a larger
   copy (with b freed) when the carry does not fit. */
Big_11A4D0 *bigint_multadd(void *reent, Big_11A4D0 *b, s32 multiplier, s32 carry) {
    extern void *func_0011A0B0();
    s32 i, wds;
    u32 *x;
    u32 xi, y, z;
    Big_11A4D0 *grown;

    wds = b->wds;
    x = b->x;
    i = 0;
    do {
        xi = *x;
        y = (xi & 0xffff) * multiplier + carry;
        z = (xi >> 16) * multiplier + (y >> 16);
        carry = (s32)(z >> 16);
        *x++ = (z << 16) + (y & 0xffff);
    } while (++i < wds);
    if (carry) {
        if (wds >= b->maxwds) {
            grown = (Big_11A4D0 *)bigint_alloc(reent, b->k + 1);
            func_0011A0B0((char *)&grown->sign, (char *)&b->sign, b->wds * sizeof(s32) + 2 * sizeof(int));
            _Bfree((BigintFreeReent *)reent, (BigintFreeNode *)b);
            b = grown;
        }
        b->x[wds++] = carry;
        b->wds = wds;
    }
    return b;
}
/* localdecomp:end func_0011A4D0 */

/* localdecomp:start func_0011A5D8 */
/* Returns the number of leading zero bits in x, 32 if x is 0. */
s32 bigint_leading_zeros(u32 x)
{
    s32 count = 0;

    if (!(x & 0xffff0000)) {
        count = 16;
        x <<= 16;
    }
    if (!(x & 0xff000000)) {
        count += 8;
        x <<= 8;
    }
    if (!(x & 0xf0000000)) {
        count += 4;
        x <<= 4;
    }
    if (!(x & 0xc0000000)) {
        count += 2;
        x <<= 2;
    }
    if (!(x & 0x80000000)) {
        count++;
        if (!(x & 0x40000000)) {
            return 32;
        }
    }
    return count;
}
/* localdecomp:end func_0011A5D8 */

/* localdecomp:start func_0011A658 */
/* Shifts *value right past its trailing zero bits and returns how many there were. Returns 32 if
   *value is 0. */
s32 bigint_strip_low_zeros(u32 *value) {
    s32 count;
    u32 bits = *value;
    if (bits & 7) {
        if (bits & 1) {
            return 0;
        }
        if (bits & 2) {
            *value = bits >> 1;
            return 1;
        }
        *value = bits >> 2;
        return 2;
    }
    count = 0;
    if (!(bits & 0xffff)) {
        count = 16;
        bits >>= 16;
    }
    if (!(bits & 0xff)) {
        count += 8;
        bits >>= 8;
    }
    if (!(bits & 0xf)) {
        count += 4;
        bits >>= 4;
    }
    if (!(bits & 0x3)) {
        count += 2;
        bits >>= 2;
    }
    if (!(bits & 1)) {
        count++;
        bits >>= 1;
        if (!bits & 1) {
            return 32;
        }
    }
    *value = bits;
    return count;
}
/* localdecomp:end func_0011A658 */

/* localdecomp:start func_0011A718 */
typedef struct Big_11A718 {
    struct Big_11A718 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Big_11A718;
extern void *bigint_alloc();
/* Returns a new one-word big integer holding value. */
Big_11A718 *int_to_bigint(void *reent, s32 value) {
    Big_11A718 *b;
    b = (Big_11A718 *)bigint_alloc(reent, 1);
    b->x[0] = value;
    b->wds = 1;
    return b;
}
/* localdecomp:end func_0011A718 */

/* localdecomp:start func_0011A750 */
typedef struct Bigint_0011A750 {
    struct Bigint_0011A750 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0011A750;
extern void *bigint_alloc();

/* Returns a new big integer holding the product of a and b. */
Bigint_0011A750 *bigint_multiply(void *reent, Bigint_0011A750 *a, Bigint_0011A750 *b)
{
    Bigint_0011A750 *product;
    s32 k;
    s32 wa;
    s32 wb;
    s32 wc;
    u32 carry;
    u32 y;
    u32 z;
    u32 *x;
    u32 *xa;
    u32 *xae;
    u32 *xb;
    u32 *xbe;
    u32 *xc;
    u32 *xc0;
    u32 z2;

    if (a->wds < b->wds) {
        product = a;
        a = b;
        b = product;
    }
    k = a->k;
    wa = a->wds;
    wb = b->wds;
    wc = wa + wb;
    if (wc > a->maxwds) {
        k++;
    }
    product = (Bigint_0011A750 *)bigint_alloc(reent, k);
    for (x = product->x, xa = x + wc; x < xa; x++) {
        *x = 0;
    }
    xa = a->x;
    xae = xa + wa;
    xb = b->x;
    xbe = xb + wb;
    xc0 = product->x;
    for (; xb < xbe; xb++, xc0++) {
        if ((y = *xb & 0xffff) != 0) {
            x = xa;
            xc = xc0;
            carry = 0;
            do {
                z = (*x & 0xffff) * y + (*xc & 0xffff) + carry;
                carry = z >> 16;
                z2 = (*x++ >> 16) * y + (*xc >> 16) + carry;
                carry = z2 >> 16;
                ((u16 *)xc)[1] = (u16)z2;
                ((u16 *)xc)[0] = (u16)z;
                xc++;
            } while (x < xae);
            *xc = carry;
        }
        if ((y = *xb >> 16) != 0) {
            x = xa;
            xc = xc0;
            carry = 0;
            z2 = *xc;
            do {
                z = (*x & 0xffff) * y + (*xc >> 16) + carry;
                carry = z >> 16;
                ((u16 *)xc)[1] = (u16)z;
                ((u16 *)xc)[0] = (u16)z2;
                xc++;
                z2 = (*x++ >> 16) * y + (*xc & 0xffff) + carry;
                carry = z2 >> 16;
            } while (x < xae);
            *xc = z2;
        }
    }
    for (xc0 = product->x, xc = xc0 + wc; wc > 0 && !*--xc; --wc) {
    }
    product->wds = wc;
    return product;
}
/* localdecomp:end func_0011A750 */

/* localdecomp:start func_0011A960 */
typedef struct Big_11A960 {
    struct Big_11A960 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Big_11A960;
typedef struct {
    u8 pad[0x48];
    Big_11A960 *p5s;
} Pow5Reent;
extern s32 libc_small_powers_of_five[];
/* Multiplies b by 5^k and returns the result, freeing replaced values. Repeated squares of 625
   are cached on reent for reuse. */
Big_11A960 *bigint_pow5_multiply(Pow5Reent *reent, Big_11A960 *b, s32 exponent) {
    Big_11A960 *b1, *p5, *p51;
    s32 i;

    if ((i = exponent & 3)) {
        b = (Big_11A960 *)bigint_multadd(reent, (void *)b, libc_small_powers_of_five[i - 1], 0);
    }
    if (!(exponent >>= 2)) {
        return b;
    }
    if (!(p5 = reent->p5s)) {
        p5 = reent->p5s = (Big_11A960 *)int_to_bigint(reent, 625);
        p5->next = 0;
    }
    for (;;) {
        if (exponent & 1) {
            b1 = (Big_11A960 *)bigint_multiply(reent, (void *)b, (void *)p5);
            _Bfree((void *)reent, (void *)b);
            b = b1;
        }
        if (!(exponent >>= 1)) {
            break;
        }
        if (!(p51 = p5->next)) {
            p51 = p5->next = (Big_11A960 *)bigint_multiply(reent, (void *)p5, (void *)p5);
            p51->next = 0;
        }
        p5 = p51;
    }
    return b;
}
/* localdecomp:end func_0011A960 */

/* localdecomp:start func_0011AA60 */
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

/* Returns b shifted left by k bits as a new big integer and frees b. */
Bigint_0011AA60 *bigint_shift_left(void *reent, Bigint_0011AA60 *b, s32 shift)
{
    s32 i;
    s32 k1;
    s32 n;
    s32 n1;
    Bigint_0011AA60 *b1;
    u32 *x;
    u32 *x1;
    u32 *xe;
    u32 z;

    n = shift >> 5;
    k1 = b->k;
    n1 = n + b->wds + 1;
    for (i = b->maxwds; n1 > i; i <<= 1) {
        k1++;
    }
    b1 = (Bigint_0011AA60 *)bigint_alloc(reent, k1);
    x1 = b1->x;
    for (i = 0; i < n; i++) {
        *x1++ = 0;
    }
    x = b->x;
    xe = x + b->wds;
    if ((shift &= 0x1f) != 0) {
        k1 = 32 - shift;
        z = 0;
        do {
            *x1++ = *x << shift | z;
            z = *x++ >> k1;
        } while (x < xe);
        if ((*x1 = z) != 0) {
            ++n1;
        }
    } else {
        do {
            *x1++ = *x++;
        } while (x < xe);
    }
    b1->wds = n1 - 1;
    _Bfree(reent, b);
    return b1;
}
/* localdecomp:end func_0011AA60 */

/* localdecomp:start func_0011ABB8 */
/* Compares two big integers by magnitude; returns a negative value, 0 or a positive value as a
   is smaller than, equal to or larger than b. */
s32 libc_bigint_compare(LibcBigint *a, LibcBigint *b)
{
    u32 *xa;
    u32 *xa0;
    u32 *xb;
    u32 *xb0;
    s32 i;
    s32 j;

    i = a->wds;
    j = b->wds;
    if ((i -= j) != 0) {
        return i;
    }
    xa0 = a->x;
    xa = xa0 + j;
    xb0 = b->x;
    xb = xb0 + j;
    for (;;) {
        if (*--xa != *--xb) {
            return *xa < *xb ? -1 : 1;
        }
        if (xa <= xa0) {
            break;
        }
    }
    return 0;
}
/* localdecomp:end func_0011ABB8 */

/* localdecomp:start func_0011AC20 */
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

/* Returns the absolute difference of a and b as a new big integer, with its sign field set when
   a is smaller than b. */
Bigint_0011AC20 *bigint_difference(void *reent, Bigint_0011AC20 *a, Bigint_0011AC20 *b)
{
    s32 i;
    s32 wa;
    s32 wb;
    s32 borrow;
    s32 y;
    s32 z;
    u32 *xa;
    u32 *xae;
    u32 *xb;
    u32 *xbe;
    u32 *xc;
    Bigint_0011AC20 *c;

    i = libc_bigint_compare(a, b);
    if (!i) {
        c = (Bigint_0011AC20 *)bigint_alloc(reent, 0);
        c->wds = 1;
        c->x[0] = 0;
        return c;
    }
    if (i < 0) {
        c = a;
        a = b;
        b = c;
        i = 1;
    } else {
        i = 0;
    }
    c = (Bigint_0011AC20 *)bigint_alloc(reent, a->k);
    c->sign = i;
    wa = a->wds;
    xa = a->x;
    xae = xa + wa;
    wb = b->wds;
    xb = b->x;
    xbe = xb + wb;
    xc = c->x;
    borrow = 0;
    do {
        y = (*xa & 0xffff) - (*xb & 0xffff) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) - (*xb++ >> 16) + borrow;
        borrow = z >> 16;
        ((u16 *)xc)[1] = (u16)z;
        ((u16 *)xc)[0] = (u16)y;
        xc++;
    } while (xb < xbe);
    while (xa < xae) {
        y = (*xa & 0xffff) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) + borrow;
        borrow = z >> 16;
        ((u16 *)xc)[1] = (u16)z;
        ((u16 *)xc)[0] = (u16)y;
        xc++;
    }
    while (!*--xc) {
        wa--;
    }
    c->wds = wa;
    return c;
}
/* localdecomp:end func_0011AC20 */

/* localdecomp:start func_0011ADB0 */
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
/* Splits a double into a big integer mantissa with trailing zeros removed. Stores the matching
   binary exponent in *exponent and the number of mantissa bits in *bits. */
Big_11ADB0 *double_to_bigint(void *reent, double _d, s32 *exponent, s32 *bits) {
    extern void *bigint_alloc();
    extern s32 bigint_strip_low_zeros();
    extern s32 bigint_leading_zeros();
    D2bDouble d;
    Big_11ADB0 *b;
    s32 de, i, k;
    u32 *x, y, z;
    d.d = _d;
    b = (Big_11ADB0 *)bigint_alloc(reent, 1);
    x = b->x;
    z = d.L[1] & 0xFFFFF;
    d.L[1] &= 0x7FFFFFFF;
    if ((de = (s32)(d.L[1] >> 20))) {
        z |= 0x100000;
    }
    if (d.L[0]) {
        y = d.L[0];
        if ((k = bigint_strip_low_zeros(&y))) {
            x[0] = y | z << (32 - k);
            z >>= k;
        } else {
            x[0] = y;
        }
        i = b->wds = (x[1] = z) ? 2 : 1;
    } else {
        k = bigint_strip_low_zeros(&z);
        x[0] = z;
        i = b->wds = 1;
        k += 32;
    }
    if (de) {
        *exponent = de - 1075 + k;
        *bits = 53 - k;
    } else {
        *exponent = de - 1075 + 1 + k;
        *bits = 32 * i - bigint_leading_zeros(x[i - 1]);
    }
    return b;
}
/* localdecomp:end func_0011ADB0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011AF38);

LINKER_REMNANT("asm/boot_elf/remnants", func_0011AF40);

/* localdecomp:start func_0011AF48 */
typedef struct PrintfReent {
    u8 pad0[8];
    StdStream *out;
} PrintfReent;
typedef char *va_list_11AF48;
extern void *libc_impure_ptr[];
extern s32 libc_vfprintf(StdStream *, const char *, va_list_11AF48);

/* Prints formatted text to the current standard output stream and returns the result of the
   formatting routine. */
s32 libc_printf(const char *fmt, ...) {
    s32 ret;
    va_list_11AF48 ap;
    PrintfReent *reent;
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    reent = libc_impure_ptr[0];
    reent->out->data = reent;
    ret = libc_vfprintf(reent->out, fmt, ap);
    return ret;
}
/* localdecomp:end func_0011AF48 */

/* localdecomp:start func_0011AFB8 */
extern s32 libc_errno[];
extern s32 libc_glue_read();

/* Reads up to count bytes from file descriptor fd into buf and returns the count, or -1. On
   failure copies any error number into reent. */
long libc_read_r(void *reent, s32 fd, void *buf, s32 count)
{
    long result;

    libc_errno[0] = 0;
    if ((result = libc_glue_read(fd, buf, count)) == -1 && libc_errno[0] != 0) {
        *(s32 *)reent = libc_errno[0];
    }
    return result;
}
/* localdecomp:end func_0011AFB8 */

/* localdecomp:start func_0011B018 */
typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} Dbl_11B018;

/* Returns 1 if x is positive or negative infinity, otherwise 0. */
int libc_isinf(double x)
{
    s32 hx, lx;
    do {
        Dbl_11B018 ew_u;
        ew_u.value = x;
        hx = ew_u.parts.msw;
        lx = ew_u.parts.lsw;
    } while (0);
    hx &= 0x7fffffff;
    hx |= (u32)(lx | (-lx)) >> 31;
    hx = 0x7ff00000 - hx;
    return 1 - (int)((u32)(hx | (-hx)) >> 31);
}
/* localdecomp:end func_0011B018 */

/* localdecomp:start func_0011B060 */
typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} Dbl_11B060;
/* Returns 1 if x is NaN, otherwise 0. */
int libc_isnan(double x) {
    s32 hx, lx;
    do {
        Dbl_11B060 ew_u;
        ew_u.value = x;
        hx = ew_u.parts.msw;
        lx = ew_u.parts.lsw;
    } while (0);
    hx &= 0x7fffffff;
    hx |= (u32)(lx | (-lx)) >> 31;
    hx = 0x7ff00000 - hx;
    return (int)(((u32)hx) >> 31);
}
/* localdecomp:end func_0011B060 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0011B09C);

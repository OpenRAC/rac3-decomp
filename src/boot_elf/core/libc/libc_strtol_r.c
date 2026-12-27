#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern void *libc_impure_ptr[];


extern long libc_strtol(s32, s32, s32);


typedef struct Bigint {
    struct Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;

/* `get_reent`: returns the global pointer stored at `libc_impure_ptr`.
   Retail reaches `libc_impure_ptr` through lui/%lo, so the global is declared as an
   unsized array (never small data) and read at offset 0. */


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

typedef struct {
    /* 0x00 */ u8 *p;
    /* 0x04 */ s32 r;
    /* 0x08 */ s32 w;
    /* 0x0C */ s16 flags;
    /* 0x0E */ s16 file;
    /* 0x10 */ u8 *base;
    /* 0x14 */ s32 size;
    /* 0x18 */ s32 lbfsize;
    /* 0x1C */ void *cookie;
    /* 0x20 */ void *read;
    /* 0x24 */ void *write;
    /* 0x28 */ void *seek;
    /* 0x2C */ void *close;
    /* 0x30 */ u8 pad[0x24];
    /* 0x54 */ void *data;
} StdStream;


typedef struct MallocChunk {
    u32 prev_size;
    u32 size;
    struct MallocChunk *fd;
    struct MallocChunk *bk;
} MallocChunk;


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


typedef char *va_list_11AF48;


typedef void (*SigFn_11B168)(s32);


/* localdecomp:start func_0011BDA0 */
typedef struct {
    /* 0x00 */ s32 err;
} StrtolReent;
extern u8 libc_ctype_table;
/* Parses a signed 64-bit integer in the given base from the string, after leading whitespace and
   an optional sign; base 0 picks 8, 10 or 16 from the prefix. On overflow returns the limit and
   sets the error number to 34. Stores the end of the number, or the start of the string if there
   were no digits, in end_arg when it is not 0. */
long libc_strtol_r(void *reent_arg, s32 str_arg, s32 end_arg, s32 base) {
    StrtolReent *reent = reent_arg;
    const char *str = (const char *)str_arg;
    char **end_ptr = (char **)end_arg;
    const char *s = str;
    unsigned long long value;
    int c;
    unsigned long long cutoff;
    int negative = 0, digit_state, cutlim;

    do {
        c = *s++;
    } while (((u8 *)&libc_ctype_table)[c] & 8);
    if (c == '-') {
        negative = 1;
        c = *s++;
    } else if (c == '+') {
        c = *s++;
    }
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0) {
        base = c == '0' ? 8 : 10;
    }
    cutoff = negative ? 0x8000000000000000ULL : 0x7FFFFFFFFFFFFFFFULL;
    cutlim = cutoff % (unsigned long long)base;
    cutoff /= (unsigned long long)base;
    for (value = 0, digit_state = 0;; c = *s++) {
        if (((u8 *)&libc_ctype_table)[c] & 4) {
            c -= '0';
        } else if (((u8 *)&libc_ctype_table)[c] & 3) {
            c -= (((u8 *)&libc_ctype_table)[c] & 1) ? 'A' - 10 : 'a' - 10;
        } else {
            break;
        }
        if (c < base) {
            if (digit_state < 0 || value > cutoff || (value == cutoff && c > cutlim)) {
                digit_state = -1;
            } else {
                digit_state = 1;
                value *= base;
                value += c;
            }
        } else {
            break;
        }
    }
    if (digit_state < 0) {
        value = negative ? 0x8000000000000000ULL : 0x7FFFFFFFFFFFFFFFULL;
        reent->err = 34;
    } else if (negative) {
        value = -value;
    }
    if (end_ptr != 0) {
        *end_ptr = (char *)(digit_state ? s - 1 : str);
    }
    return value;
}
/* localdecomp:end func_0011BDA0 */

/* localdecomp:start func_0011BFD8 */
extern long libc_strtol_r(void *, s32, s32, s32);

/* Parses a long integer from string str in the given base, storing the end position in end_ptr
   if it is not 0. */
long libc_strtol(s32 str, s32 end_ptr, s32 base)
{
    return libc_strtol_r(libc_impure_ptr[0], str, end_ptr, base);
}
/* localdecomp:end func_0011BFD8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011C004);

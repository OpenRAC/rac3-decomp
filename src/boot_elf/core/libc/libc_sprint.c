#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 116F80.c's earlier functions */

extern void *libc_impure_ptr[];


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
extern void sinit(CleanupReent *);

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

extern s32 libc_fflush(FflushFile *);

extern s32 libc_vfiprintf();

typedef struct MallocChunk {
    u32 prev_size;
    u32 size;
    struct MallocChunk *fd;
    struct MallocChunk *bk;
} MallocChunk;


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


typedef __builtin_va_list PrintfArgList;


typedef void (*SigFn_11B168)(s32);


/* localdecomp:start func_0011C008 */
/* Writes out the pieces gathered in uio to the stream and empties the list. Returns 0 at once
   when there is nothing to write, otherwise the writer's result. */
s32 libc_sprint(SfvwriteFile *fp, WriteUio *uio) {
    s32 result;
    if (uio->resid == 0) {
        uio->iovcnt = 0;
        return 0;
    }
    result = sfvwrite(fp, uio);
    uio->resid = 0;
    uio->iovcnt = 0;
    return result;
}
/* localdecomp:end func_0011C008 */

/* localdecomp:start func_0011C050 */
extern s32 libc_vfiprintf(StdStream *, const char *, PrintfArgList);
typedef struct StreamBuffer {
    u8 *_base;
    int _size;
} StreamBuffer;
typedef struct SbprintfFile {
    u8 *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    StreamBuffer _bf;
    int _lbfsize;
    void *_cookie;
    int (*_read)();
    int (*_write)();
    int (*_seek)();
    int (*_close)();
    StreamBuffer _ub;
    u8 *_up;
    int _ur;
    u8 _ubuf[3];
    u8 _nbuf[1];
    StreamBuffer _lb;
    int _blksize;
    int _offset;
    CleanupReent *_data;
} SbprintfFile;

/* Formats into an unbuffered stream through a temporary 1024-byte buffer: builds a buffered copy
   of the stream on the stack, prints into it and flushes it. Returns the character count, or -1
   if flushing fails, and copies the error flag back. */
s32 libc_sbprintf(StdStream *stream, const char *format, PrintfArgList args)
{
    SbprintfFile *fp = (SbprintfFile *)stream;
    s32 result;
    SbprintfFile buffered;
    u8 buf[1024];

    buffered._data = fp->_data;
    buffered._flags = fp->_flags & ~2;
    buffered._file = fp->_file;
    buffered._cookie = fp->_cookie;
    buffered._write = fp->_write;
    buffered._bf._base = buffered._p = buf;
    buffered._bf._size = buffered._w = sizeof(buf);
    buffered._lbfsize = 0;
    result = libc_vfiprintf((StdStream *)&buffered, format, args);
    if (result >= 0 && libc_fflush((FflushFile *)&buffered)) {
        result = -1;
    }
    if (buffered._flags & 0x40) {
        fp->_flags |= 0x40;
    }
    return result;
}
/* localdecomp:end func_0011C050 */

/* localdecomp:start func_0011C108 */
extern s32 libc_vfiprintf_r(void *, StdStream *, const char *, PrintfArgList);

/* Formatted print to a stream without floating-point conversions: makes sure the stream has its
   library state set up, then runs the formatter. Returns the formatter's result. */
s32 libc_vfiprintf(StdStream *fp, const char *format, PrintfArgList args)
{
    do {
        if (fp->data == 0) {
            fp->data = libc_impure_ptr[0];
        }
        if (((CleanupReent *)fp->data)->cleanup == 0) {
            sinit(fp->data);
        }
    } while (0);
    return libc_vfiprintf_r(fp->data, fp, format, args);
}
/* localdecomp:end func_0011C108 */

/* localdecomp:start func_0011C180 */
extern s32 libc_mb_cur_max[];
extern char libc_printf_blank_pad[];
extern char libc_printf_zero_pad[];
extern char libc_hex_digits_lower[];
extern char libc_null_string_text[];
extern char libc_hex_digits_upper[];
extern char libc_bad_base_message[];
extern s32 libc_sbprintf();
extern s32 libc_strlen();

/* The printf formatter without floating-point support. Parses format, converts each argument and
   writes literal runs, padding, sign or prefix and digits to the stream in gathered pieces.
   Returns the number of characters written, or -1 on a stream error; the first argument is not
   used. */
s32 libc_vfiprintf_r(void *unused, StdStream *fp, const char *format, PrintfArgList args)
{
    extern u64 umoddi3();
    extern u64 libgcc_udivdi3();
    char *cursor;
    s32 ch;
    s32 n;
    s32 m;
    char *cp;
    WriteIovec *iovp;
    s32 flags;
    s32 ret;
    s32 width;
    s32 prec;
    char sign;
    s32 wide_char;
    s32 state;
    u64 uquad;
    enum { OCT, DEC, HEX } base;
    s32 dprec;
    s32 realsz;
    s32 size;
    char *xdigs;
    WriteUio uio;
    WriteIovec iov[8];
    char buf[40];
    char prefix[2];

    state = 0;
    if (!(fp->flags & 8) || fp->base == 0) {
        if (libc_swsetup((SfvwriteFile *)fp)) {
            return -1;
        }
    }
    if ((fp->flags & 0x1A) == 0xA && fp->file >= 0) {
        return libc_sbprintf(fp, format, args);
    }
    cursor = (char *)format;
    uio.iov = iovp = iov;
    uio.resid = 0;
    uio.iovcnt = 0;
    ret = 0;
    for (;;) {
        cp = cursor;
        while ((n = libc_mbtowc_r(libc_impure_ptr[0], &wide_char, cursor, libc_mb_cur_max[0], &state)) > 0) {
            cursor += n;
            if (wide_char == '%') {
                cursor--;
                break;
            }
        }
        if ((m = cursor - cp) != 0) {
            {
                iovp->base = (u8 *)(cp);
                iovp->len = (m);
                uio.resid += (m);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
            ret += m;
        }
        if (n <= 0) {
            goto done;
        }
        cursor++;
        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';
rflag:
        ch = *cursor++;
reswitch:
        switch (ch) {
        case ' ':
            if (!sign) {
                sign = ' ';
            }
            goto rflag;
        case '#':
            flags |= 1;
            goto rflag;
        case '*':
            width = __builtin_va_arg(args, s32);
            if (width >= 0) {
                goto rflag;
            }
            width = -width;
        case '-':
            flags |= 4;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *cursor++) == '*') {
                n = __builtin_va_arg(args, s32);
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while ((u32)(ch - '0') <= 9) {
                n = 10 * n + (ch - '0');
                ch = *cursor++;
            }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0':
            flags |= 0x80;
            goto rflag;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            n = 0;
            do {
                n = 10 * n + (ch - '0');
                ch = *cursor++;
            } while ((u32)(ch - '0') <= 9);
            width = n;
            goto reswitch;
        case 'h':
            flags |= 0x40;
            goto rflag;
        case 'l':
            if (*cursor == 'l') {
                cursor++;
                flags |= 0x20;
            } else {
                flags |= 0x10;
            }
            goto rflag;
        case 'q':
            flags |= 0x20;
            goto rflag;
        case 'c':
            cp = buf;
            *cp = __builtin_va_arg(args, s32);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= 0x10;
        case 'd':
        case 'i':
            if (flags & 0x10) {
                uquad = __builtin_va_arg(args, long);
            } else if (flags & 0x40) {
                uquad = (short)__builtin_va_arg(args, s32);
            } else {
                uquad = __builtin_va_arg(args, s32);
            }
            if ((long)uquad < 0) {
                uquad = -uquad;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'n':
            if (flags & 0x10) {
                *__builtin_va_arg(args, long *) = ret;
            } else if (flags & 0x40) {
                *__builtin_va_arg(args, short *) = ret;
            } else {
                *__builtin_va_arg(args, s32 *) = ret;
            }
            continue;
        case 'O':
            flags |= 0x10;
        case 'o':
            if (flags & 0x10) {
                uquad = __builtin_va_arg(args, u64);
            } else if (flags & 0x40) {
                uquad = (u16)__builtin_va_arg(args, s32);
            } else {
                uquad = __builtin_va_arg(args, u32);
            }
            base = OCT;
            goto nosign;
        case 'p':
            uquad = (u64)(long)__builtin_va_arg(args, void *);
            base = HEX;
            xdigs = libc_hex_digits_lower;
            flags |= 2;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = __builtin_va_arg(args, char *)) == 0) {
                cp = libc_null_string_text;
            }
            if (prec >= 0) {
                char *p = (char *)libc_memchr((u8 *)cp, 0, prec);
                if (p != 0) {
                    size = p - cp;
                    if (size > prec) {
                        size = prec;
                    }
                } else {
                    size = prec;
                }
            } else {
                size = libc_strlen(cp);
            }
            sign = '\0';
            break;
        case 'U':
            flags |= 0x10;
        case 'u':
            if (flags & 0x10) {
                uquad = __builtin_va_arg(args, u64);
            } else if (flags & 0x40) {
                uquad = (u16)__builtin_va_arg(args, s32);
            } else {
                uquad = __builtin_va_arg(args, u32);
            }
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = libc_hex_digits_upper;
            goto hex;
        case 'x':
            xdigs = libc_hex_digits_lower;
hex:
            if (flags & 0x10) {
                uquad = __builtin_va_arg(args, u64);
            } else if (flags & 0x40) {
                uquad = (u16)__builtin_va_arg(args, s32);
            } else {
                uquad = __builtin_va_arg(args, u32);
            }
            base = HEX;
            if (flags & 1 && uquad != 0) {
                flags |= 2;
            }
nosign:
            sign = '\0';
number:
            if ((dprec = prec) >= 0) {
                flags &= ~0x80;
            }
            cp = buf + 40;
            if (uquad != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--cp = (uquad & 7) + '0';
                        uquad >>= 3;
                    } while (uquad);
                    if (flags & 1 && *cp != '0') {
                        *--cp = '0';
                    }
                    break;
                case DEC:
                    while (uquad >= 10) {
                        *--cp = umoddi3(uquad, 10) + '0';
                        uquad = libgcc_udivdi3(uquad, 10);
                    }
                    *--cp = uquad + '0';
                    break;
                case HEX:
                    do {
                        *--cp = xdigs[uquad & 15];
                        uquad >>= 4;
                    } while (uquad);
                    break;
                default:
                    cp = libc_bad_base_message;
                    size = libc_strlen(cp);
                    goto skipsize;
                }
            }
            size = buf + 40 - cp;
skipsize:
            break;
        default:
            if (ch == '\0') {
                goto done;
            }
            cp = buf;
            *cp = ch;
            size = 1;
            sign = '\0';
            break;
        }
        realsz = dprec > size ? dprec : size;
        if (sign) {
            realsz++;
        } else if (flags & 2) {
            realsz += 2;
        }
        if ((flags & 0x84) == 0) {
            if ((n = (width - realsz)) > 0) {
                while (n > 16) {
                    {
                        iovp->base = (u8 *)(libc_printf_blank_pad);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(libc_printf_blank_pad);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
            }
        }
        if (sign) {
            {
                iovp->base = (u8 *)(&sign);
                iovp->len = (1);
                uio.resid += (1);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
        } else if (flags & 2) {
            prefix[0] = '0';
            prefix[1] = ch;
            {
                iovp->base = (u8 *)(prefix);
                iovp->len = (2);
                uio.resid += (2);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
        }
        if ((flags & 0x84) == 0x80) {
            if ((n = (width - realsz)) > 0) {
                while (n > 16) {
                    {
                        iovp->base = (u8 *)(libc_printf_zero_pad);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(libc_printf_zero_pad);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
            }
        }
        if ((n = (dprec - size)) > 0) {
            while (n > 16) {
                {
                    iovp->base = (u8 *)(libc_printf_zero_pad);
                    iovp->len = (16);
                    uio.resid += (16);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
                n -= 16;
            }
            {
                iovp->base = (u8 *)(libc_printf_zero_pad);
                iovp->len = (n);
                uio.resid += (n);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
        }
        {
            iovp->base = (u8 *)(cp);
            iovp->len = (size);
            uio.resid += (size);
            iovp++;
            if (++uio.iovcnt >= 8) {
                if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                    goto error;
                }
                iovp = iov;
            }
        }
        if (flags & 4) {
            if ((n = (width - realsz)) > 0) {
                while (n > 16) {
                    {
                        iovp->base = (u8 *)(libc_printf_blank_pad);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(libc_printf_blank_pad);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (libc_sprint((SfvwriteFile *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
            }
        }
        ret += width > realsz ? width : realsz;
        if (uio.resid && libc_sprint((SfvwriteFile *)fp, &uio)) {
            goto error;
        }
        uio.iovcnt = 0;
        iovp = iov;
    }
done:
    if (uio.resid && libc_sprint((SfvwriteFile *)fp, &uio)) {
        goto error;
    }
    uio.iovcnt = 0;
    iovp = iov;
error:
    return (fp->flags & 0x40) ? -1 : ret;
}
/* localdecomp:end func_0011C180 */

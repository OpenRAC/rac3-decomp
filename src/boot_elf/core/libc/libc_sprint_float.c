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
typedef __builtin_va_list va_list_11AF48;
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

typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x40];
    s32 off;
    void *reent;
} F_11B378;
extern long func_0011AFB8(void *, s32, void *, s32);

typedef struct {
    u8 pad0[0xC];
    u16 flags;
    s16 file;
    u8 pad10[0x44];
    void *reent;
} F_11B3E0;
extern long func_00119330(void *, s32, s32, s32);
extern long func_0011E860(void *, s32, char *, s32);

extern s32 func_00117170(void *, s32);

extern void *D_0013D770[];
extern long func_0011BDA0(void *, s32, s32, s32);

extern s32 func_0011C180(void *, F_118838 *, const char *, va_list_11AF48);

extern void *D_0013D770[];
extern s32 D_0013D774[];
extern char D_00150390[];
extern char D_001503A0[];
extern char D_001503B0[];
extern char D_001503C8[];
extern char D_001503D0[];
extern char D_001503E8[];
extern s32 func_0011C050();
extern s32 func_0011B868();

/* localdecomp:start func_0011CD78 */
/* Writes out the pieces gathered in uio to the stream and empties the list; the floating-point
   formatter's copy of the same helper. Returns 0 at once when there is nothing to write,
   otherwise the writer's result. */
s32 func_0011CD78(F_118E78 *fp, Uio_118E78 *uio) {
    s32 result;
    if (uio->resid == 0) {
        uio->iovcnt = 0;
        return 0;
    }
    result = func_00118E78(fp, uio);
    uio->resid = 0;
    uio->iovcnt = 0;
    return result;
}
/* localdecomp:end func_0011CD78 */

/* localdecomp:start func_0011CDC0 */
typedef struct Sbuf_0011CDC0 {
    u8 *_base;
    int _size;
} Sbuf_0011CDC0;
typedef struct File_0011CDC0 {
    u8 *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    Sbuf_0011CDC0 _bf;
    int _lbfsize;
    void *_cookie;
    int (*_read)();
    int (*_write)();
    int (*_seek)();
    int (*_close)();
    Sbuf_0011CDC0 _ub;
    u8 *_up;
    int _ur;
    u8 _ubuf[3];
    u8 _nbuf[1];
    Sbuf_0011CDC0 _lb;
    int _blksize;
    int _offset;
    Reent_00118720 *_data;
} File_0011CDC0;

/* Formats into an unbuffered stream through a temporary 1024-byte buffer, using the
   floating-point formatter. Returns the character count, or -1 if flushing fails, and copies the
   error flag back to the stream. */
s32 func_0011CDC0(File_0011CDC0 *fp, const char *format, va_list_11AF48 args)
{
    s32 result;
    File_0011CDC0 buffered;
    u8 buf[1024];

    buffered._data = fp->_data;
    buffered._flags = fp->_flags & ~2;
    buffered._file = fp->_file;
    buffered._cookie = fp->_cookie;
    buffered._write = fp->_write;
    buffered._bf._base = buffered._p = buf;
    buffered._bf._size = buffered._w = sizeof(buf);
    buffered._lbfsize = 0;
    result = func_0011CE78((F_118838 *)&buffered, format, args);
    if (result >= 0 && func_00118720((File_00118720 *)&buffered)) {
        result = -1;
    }
    if (buffered._flags & 0x40) {
        fp->_flags |= 0x40;
    }
    return result;
}
/* localdecomp:end func_0011CDC0 */

/* localdecomp:start func_0011CE78 */
extern s32 func_0011CEF0(void *, F_118838 *, const char *, va_list_11AF48);

/* Formatted print to a stream, floating point included: makes sure the stream has its library
   state set up, then runs the formatter. Returns the formatter's result. */
s32 func_0011CE78(F_118838 *fp, const char *format, va_list_11AF48 args)
{
    do {
        if (fp->data == 0) {
            fp->data = D_0013D770[0];
        }
        if (((Reent_00118720 *)fp->data)->cleanup == 0) {
            func_001188C0(fp->data);
        }
    } while (0);
    return func_0011CEF0(fp->data, fp, format, args);
}
/* localdecomp:end func_0011CE78 */

/* localdecomp:start func_0011CEF0 */
extern char D_00150580[];
extern char D_00150590[];
extern char D_001505A0[];
extern char D_001505A8[];
extern char D_001505B0[];
extern char D_001505C8[];
extern char D_001505D0[];
extern char D_001505E8[];
extern char D_00150608[];
extern char D_00150610[];

/* The full printf formatter, including the e, f and g conversions. Parses format, converts each
   argument and writes the pieces to the stream. Returns the number of characters written, or -1
   on a stream error. */
s32 func_0011CEF0(void *reent, F_118838 *fp, const char *format, va_list_11AF48 args)
{
    extern void *func_00119310(void);
    extern s32 func_00119F08();
    extern s32 func_0011B868();
    extern s32 func_0011B018(double);
    extern s32 func_0011B060(double);
    extern char *func_0011E560(void *, double, s32, s32, char *, s32 *, s32, s32 *);
    extern s32 func_0011E720(char *, s32, s32);
    extern u64 func_00128580();
    extern u64 func_00127FB0();
    char *cursor;
    s32 ch;
    s32 n;
    s32 m;
    char *cp;
    Iov_118E78 *iovp;
    s32 flags;
    s32 ret;
    s32 width;
    s32 prec;
    char negative;
    char sign;
    s32 wide_char;
    s32 state;
    char *decimal_point;
    double float_value;
    s32 exponent;
    s32 exponent_length;
    s32 digit_count;
    char exponent_text[7];
    u64 uquad;
    enum { OCT, DEC, HEX } base;
    s32 dprec;
    s32 realsz;
    s32 size;
    char *xdigs;
    Uio_118E78 uio;
    Iov_118E78 iov[8];
    char buf[348];
    char prefix[2];

    decimal_point = *(char **)func_00119310();
    state = 0;
    if (!(fp->flags & 8) || fp->base == 0) {
        if (func_0011E8C0((F_118E78 *)fp)) {
            return -1;
        }
    }
    if ((fp->flags & 0x1A) == 0xA && fp->file >= 0) {
        return func_0011CDC0((File_0011CDC0 *)fp, format, args);
    }
    cursor = (char *)format;
    uio.iov = iovp = iov;
    uio.resid = 0;
    uio.iovcnt = 0;
    ret = 0;
    for (;;) {
        cp = cursor;
        while ((n = func_00119F08(D_0013D770[0], &wide_char, cursor, D_0013D774[0], &state)) > 0) {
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
                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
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
        case 'L':
            flags |= 8;
            goto rflag;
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
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G':
            if (prec == -1) {
                prec = 6;
            } else if ((ch == 'g' || ch == 'G') && prec == 0) {
                prec = 1;
            }
            if (flags & 8) {
                float_value = (double)__builtin_va_arg(args, long double);
            } else {
                float_value = __builtin_va_arg(args, double);
            }
            if (func_0011B018(float_value)) {
                if (float_value < 0) {
                    sign = '-';
                }
                cp = D_001505A0;
                size = 3;
                break;
            }
            if (func_0011B060(float_value)) {
                cp = D_001505A8;
                size = 3;
                break;
            }
            flags |= 0x100;
            cp = func_0011E560(reent, float_value, prec, flags, &negative, &exponent, ch, &digit_count);
            if (ch == 'g' || ch == 'G') {
                if (exponent <= -4 || exponent > prec) {
                    ch = (ch == 'g') ? 'e' : 'E';
                } else {
                    ch = 'g';
                }
            }
            if (ch <= 'e') {
                --exponent;
                exponent_length = func_0011E720(exponent_text, exponent, ch);
                size = exponent_length + digit_count;
                if (digit_count > 1 || flags & 1) {
                    ++size;
                }
            } else if (ch == 'f') {
                if (exponent > 0) {
                    size = exponent;
                    if (prec || flags & 1) {
                        size += prec + 1;
                    }
                } else {
                    size = prec + 2;
                }
            } else if (exponent >= digit_count) {
                size = exponent;
                if (flags & 1) {
                    ++size;
                }
            } else {
                size = digit_count + (exponent > 0 ? 1 : 2 - exponent);
            }
            if (negative) {
                sign = '-';
            }
            break;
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
            xdigs = D_001505B0;
            flags |= 2;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = __builtin_va_arg(args, char *)) == 0) {
                cp = D_001505C8;
            }
            if (prec >= 0) {
                char *p = (char *)func_00119F3C((u8 *)cp, 0, prec);
                if (p != 0) {
                    size = p - cp;
                    if (size > prec) {
                        size = prec;
                    }
                } else {
                    size = prec;
                }
            } else {
                size = func_0011B868(cp);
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
            xdigs = D_001505D0;
            goto hex;
        case 'x':
            xdigs = D_001505B0;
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
            cp = buf + 348;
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
                        *--cp = func_00128580(uquad, 10) + '0';
                        uquad = func_00127FB0(uquad, 10);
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
                    cp = D_001505E8;
                    size = func_0011B868(cp);
                    goto skipsize;
                }
            }
            size = buf + 348 - cp;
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
                        iovp->base = (u8 *)(D_00150580);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(D_00150580);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_0011CD78((F_118E78 *)fp, &uio)) {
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
                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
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
                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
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
                        iovp->base = (u8 *)(D_00150590);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(D_00150590);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_0011CD78((F_118E78 *)fp, &uio)) {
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
                    iovp->base = (u8 *)(D_00150590);
                    iovp->len = (16);
                    uio.resid += (16);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_0011CD78((F_118E78 *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
                n -= 16;
            }
            {
                iovp->base = (u8 *)(D_00150590);
                iovp->len = (n);
                uio.resid += (n);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
        }
        /* 0x100 marks a floating-point conversion, whose digits need a decimal point, zero fill
           or an exponent inserted around them. */
        if ((flags & 0x100) == 0) {
            {
                iovp->base = (u8 *)(cp);
                iovp->len = (size);
                uio.resid += (size);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
        } else {
            if (ch >= 'f') {
                if (float_value == 0) {
                    {
                        iovp->base = (u8 *)(D_00150608);
                        iovp->len = (1);
                        uio.resid += (1);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    if (exponent < digit_count || (flags & 1) != 0) {
                        {
                            iovp->base = (u8 *)(decimal_point);
                            iovp->len = (1);
                            uio.resid += (1);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                        if ((n = (digit_count - 1)) > 0) {
                            while (n > 16) {
                                {
                                    iovp->base = (u8 *)(D_00150590);
                                    iovp->len = (16);
                                    uio.resid += (16);
                                    iovp++;
                                    if (++uio.iovcnt >= 8) {
                                        if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                            goto error;
                                        }
                                        iovp = iov;
                                    }
                                }
                                n -= 16;
                            }
                            {
                                iovp->base = (u8 *)(D_00150590);
                                iovp->len = (n);
                                uio.resid += (n);
                                iovp++;
                                if (++uio.iovcnt >= 8) {
                                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                        goto error;
                                    }
                                    iovp = iov;
                                }
                            }
                        }
                    }
                } else if (exponent <= 0) {
                    {
                        iovp->base = (u8 *)(D_00150608);
                        iovp->len = (1);
                        uio.resid += (1);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    if (exponent || digit_count) {
                        {
                            iovp->base = (u8 *)(decimal_point);
                            iovp->len = (1);
                            uio.resid += (1);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                        if ((n = (-exponent)) > 0) {
                            while (n > 16) {
                                {
                                    iovp->base = (u8 *)(D_00150590);
                                    iovp->len = (16);
                                    uio.resid += (16);
                                    iovp++;
                                    if (++uio.iovcnt >= 8) {
                                        if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                            goto error;
                                        }
                                        iovp = iov;
                                    }
                                }
                                n -= 16;
                            }
                            {
                                iovp->base = (u8 *)(D_00150590);
                                iovp->len = (n);
                                uio.resid += (n);
                                iovp++;
                                if (++uio.iovcnt >= 8) {
                                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                        goto error;
                                    }
                                    iovp = iov;
                                }
                            }
                        }
                        {
                            iovp->base = (u8 *)(cp);
                            iovp->len = (digit_count);
                            uio.resid += (digit_count);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                    }
                } else if (exponent >= digit_count) {
                    {
                        iovp->base = (u8 *)(cp);
                        iovp->len = (digit_count);
                        uio.resid += (digit_count);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    if ((n = (exponent - digit_count)) > 0) {
                        while (n > 16) {
                            {
                                iovp->base = (u8 *)(D_00150590);
                                iovp->len = (16);
                                uio.resid += (16);
                                iovp++;
                                if (++uio.iovcnt >= 8) {
                                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                        goto error;
                                    }
                                    iovp = iov;
                                }
                            }
                            n -= 16;
                        }
                        {
                            iovp->base = (u8 *)(D_00150590);
                            iovp->len = (n);
                            uio.resid += (n);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                    }
                    if (flags & 1) {
                        {
                            iovp->base = (u8 *)(D_00150610);
                            iovp->len = (1);
                            uio.resid += (1);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                    }
                } else {
                    {
                        iovp->base = (u8 *)(cp);
                        iovp->len = (exponent);
                        uio.resid += (exponent);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    cp += exponent;
                    {
                        iovp->base = (u8 *)(D_00150610);
                        iovp->len = (1);
                        uio.resid += (1);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    {
                        iovp->base = (u8 *)(cp);
                        iovp->len = (digit_count - exponent);
                        uio.resid += (digit_count - exponent);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                }
            } else {
                if (digit_count > 1 || flags & 1) {
                    prefix[0] = *cp++;
                    prefix[1] = '.';
                    {
                        iovp->base = (u8 *)(prefix);
                        iovp->len = (2);
                        uio.resid += (2);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    if (float_value || flags & 1 == 0) {
                        {
                            iovp->base = (u8 *)(cp);
                            iovp->len = (digit_count - 1);
                            uio.resid += (digit_count - 1);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                    } else {
                        if ((n = (digit_count - 1)) > 0) {
                            while (n > 16) {
                                {
                                    iovp->base = (u8 *)(D_00150590);
                                    iovp->len = (16);
                                    uio.resid += (16);
                                    iovp++;
                                    if (++uio.iovcnt >= 8) {
                                        if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                            goto error;
                                        }
                                        iovp = iov;
                                    }
                                }
                                n -= 16;
                            }
                            {
                                iovp->base = (u8 *)(D_00150590);
                                iovp->len = (n);
                                uio.resid += (n);
                                iovp++;
                                if (++uio.iovcnt >= 8) {
                                    if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                        goto error;
                                    }
                                    iovp = iov;
                                }
                            }
                        }
                    }
                } else {
                    {
                        iovp->base = (u8 *)(cp);
                        iovp->len = (1);
                        uio.resid += (1);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                }
                {
                    iovp->base = (u8 *)(exponent_text);
                    iovp->len = (exponent_length);
                    uio.resid += (exponent_length);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_0011CD78((F_118E78 *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
            }
        }
        if (flags & 4) {
            if ((n = (width - realsz)) > 0) {
                while (n > 16) {
                    {
                        iovp->base = (u8 *)(D_00150580);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_0011CD78((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(D_00150580);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_0011CD78((F_118E78 *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
            }
        }
        ret += width > realsz ? width : realsz;
        if (uio.resid && func_0011CD78((F_118E78 *)fp, &uio)) {
            goto error;
        }
        uio.iovcnt = 0;
        iovp = iov;
    }
done:
    if (uio.resid && func_0011CD78((F_118E78 *)fp, &uio)) {
        goto error;
    }
    uio.iovcnt = 0;
    iovp = iov;
error:
    return (fp->flags & 0x40) ? -1 : ret;
}
/* localdecomp:end func_0011CEF0 */

/* localdecomp:start func_0011E560 */
typedef union {
    double d;
    struct {
        s32 lo;
        s32 hi;
    } w;
} Dbl_11E560;
extern char *func_001173F8();

/* Converts a number to a digit string for the e, f and g conversions. Stores the sign character
   in sign, the decimal point position in decpt and the digit count in length, and pads with
   trailing zeros to the requested precision (not for g without the # flag). */
char *func_0011E560(void *reent, double value, s32 precision, s32 flags, char *sign, s32 *decpt, s32 conversion, s32 *length)
{
    Dbl_11E560 bits;
    s32 mode;
    s32 digits_negative;
    char *digits;
    char *pad_end;
    char *digits_end;

    if (conversion == 'f') {
        mode = 3;
    } else {
        if (conversion == 'e' || conversion == 'E') {
            precision++;
        }
        mode = 2;
    }
    bits.d = value;
    if (bits.w.hi < 0) {
        value = -value;
        *sign = '-';
    } else {
        *sign = 0;
    }
    digits = func_001173F8(reent, value, mode, precision, decpt, &digits_negative, &digits_end);
    if ((conversion != 'g' && conversion != 'G') || (flags & 1)) {
        pad_end = digits + precision;
        if (conversion == 'f') {
            if (*digits == '0' && value) {
                *decpt = -precision + 1;
            }
            pad_end += *decpt;
        }
        if (value == 0) {
            digits_end = pad_end;
        }
        while (digits_end < pad_end) {
            *digits_end++ = '0';
        }
    }
    *length = digits_end - digits;
    return digits;
}
/* localdecomp:end func_0011E560 */

/* localdecomp:start func_0011E720 */
/* Writes an exponent suffix into out: the exponent letter, a sign and at least two digits.
   Returns the number of characters written. */
s32 func_0011E720(char *out, s32 exponent, s32 letter)
{
    char *cursor;
    char *digit;
    char digits[308];

    cursor = out;
    *cursor++ = letter;
    if (exponent < 0) {
        exponent = -exponent;
        *cursor++ = '-';
    } else {
        *cursor++ = '+';
    }
    digit = digits + 308;
    if (exponent > 9) {
        do {
            *--digit = exponent % 10 + '0';
        } while ((exponent /= 10) > 9);
        *--digit = exponent + '0';
        for (; digit < digits + 308; *cursor++ = *digit++) {
        }
    } else {
        *cursor++ = '0';
        *cursor++ = exponent + '0';
    }
    return cursor - out;
}
/* localdecomp:end func_0011E720 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0011E7FC);

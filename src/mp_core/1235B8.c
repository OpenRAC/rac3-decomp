#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00120884();
/* --- end of declarations from other files --- */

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
typedef struct Reent_00118720 {
    u8 pad0[0x38];
    void *cleanup;
} Reent_00118720;
typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
typedef __builtin_va_list va_list_11AF48;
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
extern void *D_0019D880[];
extern s32 D_0019D884[];
extern s32 func_00125D18(F_118E78 *);
extern u8 *func_0011D20C(u8 *, s32, u32);
extern s32 func_00123440(F_118E78 *, Uio_118E78 *);
extern s32 func_00123488(File_0011CDC0 *, const char *, va_list_11AF48);

/* localdecomp:start func_001235B8 */
extern char D_001B3930[];
extern char D_001B3940[];
extern char D_001B3950[];
extern char D_001B3958[];
extern char D_001B3960[];
extern char D_001B3978[];
extern char D_001B3980[];
extern char D_001B3998[];
extern char D_001B39B8[];
extern char D_001B39C0[];

s32 func_001235B8(void *data, F_118838 *fp, const char *fmt0, va_list_11AF48 ap)
{
    extern void *func_0011C228(void);
    extern s32 func_0011D1D8();
    extern s32 func_00120884();
    extern s32 func_0011F9E0(double);
    extern s32 func_0011FA28(double);
    extern char *func_00124C28(void *, double, s32, s32, char *, s32 *, s32, s32 *);
    extern s32 func_00124DE8(char *, s32, s32);
    extern u64 func_00130D30();
    extern u64 func_00130760();
    char *fmt;
    s32 ch;
    s32 n;
    s32 m;
    char *cp;
    Iov_118E78 *iovp;
    s32 flags;
    s32 ret;
    s32 width;
    s32 prec;
    char softsign;
    char sign;
    s32 wc;
    s32 state;
    char *decimal_point;
    double _double;
    s32 expt;
    s32 expsize;
    s32 ndig;
    char expstr[7];
    u64 uquad;
    enum { OCT, DEC, HEX } base;
    s32 dprec;
    s32 realsz;
    s32 size;
    char *xdigs;
    Uio_118E78 uio;
    Iov_118E78 iov[8];
    char buf[348];
    char ox[2];

    decimal_point = *(char **)func_0011C228();
    state = 0;
    if (!(fp->flags & 8) || fp->base == 0) {
        if (func_00125D18((F_118E78 *)fp)) {
            return -1;
        }
    }
    if ((fp->flags & 0x1A) == 0xA && fp->file >= 0) {
        return func_00123488((File_0011CDC0 *)fp, fmt0, ap);
    }
    fmt = (char *)fmt0;
    uio.iov = iovp = iov;
    uio.resid = 0;
    uio.iovcnt = 0;
    ret = 0;
    for (;;) {
        cp = fmt;
        while ((n = func_0011D1D8(D_0019D880[0], &wc, fmt, D_0019D884[0], &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }
        if ((m = fmt - cp) != 0) {
            {
                iovp->base = (u8 *)(cp);
                iovp->len = (m);
                uio.resid += (m);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (func_00123440((F_118E78 *)fp, &uio)) {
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
        fmt++;
        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';
rflag:
        ch = *fmt++;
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
            width = __builtin_va_arg(ap, s32);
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
            if ((ch = *fmt++) == '*') {
                n = __builtin_va_arg(ap, s32);
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while ((u32)(ch - '0') <= 9) {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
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
                ch = *fmt++;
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
            if (*fmt == 'l') {
                fmt++;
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
            *cp = __builtin_va_arg(ap, s32);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= 0x10;
        case 'd':
        case 'i':
            if (flags & 0x10) {
                uquad = __builtin_va_arg(ap, long);
            } else if (flags & 0x40) {
                uquad = (short)__builtin_va_arg(ap, s32);
            } else {
                uquad = __builtin_va_arg(ap, s32);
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
                _double = (double)__builtin_va_arg(ap, long double);
            } else {
                _double = __builtin_va_arg(ap, double);
            }
            if (func_0011F9E0(_double)) {
                if (_double < 0) {
                    sign = '-';
                }
                cp = D_001B3950;
                size = 3;
                break;
            }
            if (func_0011FA28(_double)) {
                cp = D_001B3958;
                size = 3;
                break;
            }
            flags |= 0x100;
            cp = func_00124C28(data, _double, prec, flags, &softsign, &expt, ch, &ndig);
            if (ch == 'g' || ch == 'G') {
                if (expt <= -4 || expt > prec) {
                    ch = (ch == 'g') ? 'e' : 'E';
                } else {
                    ch = 'g';
                }
            }
            if (ch <= 'e') {
                --expt;
                expsize = func_00124DE8(expstr, expt, ch);
                size = expsize + ndig;
                if (ndig > 1 || flags & 1) {
                    ++size;
                }
            } else if (ch == 'f') {
                if (expt > 0) {
                    size = expt;
                    if (prec || flags & 1) {
                        size += prec + 1;
                    }
                } else {
                    size = prec + 2;
                }
            } else if (expt >= ndig) {
                size = expt;
                if (flags & 1) {
                    ++size;
                }
            } else {
                size = ndig + (expt > 0 ? 1 : 2 - expt);
            }
            if (softsign) {
                sign = '-';
            }
            break;
        case 'n':
            if (flags & 0x10) {
                *__builtin_va_arg(ap, long *) = ret;
            } else if (flags & 0x40) {
                *__builtin_va_arg(ap, short *) = ret;
            } else {
                *__builtin_va_arg(ap, s32 *) = ret;
            }
            continue;
        case 'O':
            flags |= 0x10;
        case 'o':
            if (flags & 0x10) {
                uquad = __builtin_va_arg(ap, u64);
            } else if (flags & 0x40) {
                uquad = (u16)__builtin_va_arg(ap, s32);
            } else {
                uquad = __builtin_va_arg(ap, u32);
            }
            base = OCT;
            goto nosign;
        case 'p':
            uquad = (u64)(long)__builtin_va_arg(ap, void *);
            base = HEX;
            xdigs = D_001B3960;
            flags |= 2;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = __builtin_va_arg(ap, char *)) == 0) {
                cp = D_001B3978;
            }
            if (prec >= 0) {
                char *p = (char *)func_0011D20C((u8 *)cp, 0, prec);
                if (p != 0) {
                    size = p - cp;
                    if (size > prec) {
                        size = prec;
                    }
                } else {
                    size = prec;
                }
            } else {
                size = func_00120884(cp);
            }
            sign = '\0';
            break;
        case 'U':
            flags |= 0x10;
        case 'u':
            if (flags & 0x10) {
                uquad = __builtin_va_arg(ap, u64);
            } else if (flags & 0x40) {
                uquad = (u16)__builtin_va_arg(ap, s32);
            } else {
                uquad = __builtin_va_arg(ap, u32);
            }
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = D_001B3980;
            goto hex;
        case 'x':
            xdigs = D_001B3960;
hex:
            if (flags & 0x10) {
                uquad = __builtin_va_arg(ap, u64);
            } else if (flags & 0x40) {
                uquad = (u16)__builtin_va_arg(ap, s32);
            } else {
                uquad = __builtin_va_arg(ap, u32);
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
                        *--cp = func_00130D30(uquad, 10) + '0';
                        uquad = func_00130760(uquad, 10);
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
                    cp = D_001B3998;
                    size = func_00120884(cp);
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
                        iovp->base = (u8 *)(D_001B3930);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(D_001B3930);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_00123440((F_118E78 *)fp, &uio)) {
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
                    if (func_00123440((F_118E78 *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
        } else if (flags & 2) {
            ox[0] = '0';
            ox[1] = ch;
            {
                iovp->base = (u8 *)(ox);
                iovp->len = (2);
                uio.resid += (2);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (func_00123440((F_118E78 *)fp, &uio)) {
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
                        iovp->base = (u8 *)(D_001B3940);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(D_001B3940);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_00123440((F_118E78 *)fp, &uio)) {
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
                    iovp->base = (u8 *)(D_001B3940);
                    iovp->len = (16);
                    uio.resid += (16);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_00123440((F_118E78 *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
                n -= 16;
            }
            {
                iovp->base = (u8 *)(D_001B3940);
                iovp->len = (n);
                uio.resid += (n);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (func_00123440((F_118E78 *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
        }
        if ((flags & 0x100) == 0) {
            {
                iovp->base = (u8 *)(cp);
                iovp->len = (size);
                uio.resid += (size);
                iovp++;
                if (++uio.iovcnt >= 8) {
                    if (func_00123440((F_118E78 *)fp, &uio)) {
                        goto error;
                    }
                    iovp = iov;
                }
            }
        } else {
            if (ch >= 'f') {
                if (_double == 0) {
                    {
                        iovp->base = (u8 *)(D_001B39B8);
                        iovp->len = (1);
                        uio.resid += (1);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    if (expt < ndig || (flags & 1) != 0) {
                        {
                            iovp->base = (u8 *)(decimal_point);
                            iovp->len = (1);
                            uio.resid += (1);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_00123440((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                        if ((n = (ndig - 1)) > 0) {
                            while (n > 16) {
                                {
                                    iovp->base = (u8 *)(D_001B3940);
                                    iovp->len = (16);
                                    uio.resid += (16);
                                    iovp++;
                                    if (++uio.iovcnt >= 8) {
                                        if (func_00123440((F_118E78 *)fp, &uio)) {
                                            goto error;
                                        }
                                        iovp = iov;
                                    }
                                }
                                n -= 16;
                            }
                            {
                                iovp->base = (u8 *)(D_001B3940);
                                iovp->len = (n);
                                uio.resid += (n);
                                iovp++;
                                if (++uio.iovcnt >= 8) {
                                    if (func_00123440((F_118E78 *)fp, &uio)) {
                                        goto error;
                                    }
                                    iovp = iov;
                                }
                            }
                        }
                    }
                } else if (expt <= 0) {
                    {
                        iovp->base = (u8 *)(D_001B39B8);
                        iovp->len = (1);
                        uio.resid += (1);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    if (expt || ndig) {
                        {
                            iovp->base = (u8 *)(decimal_point);
                            iovp->len = (1);
                            uio.resid += (1);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_00123440((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                        if ((n = (-expt)) > 0) {
                            while (n > 16) {
                                {
                                    iovp->base = (u8 *)(D_001B3940);
                                    iovp->len = (16);
                                    uio.resid += (16);
                                    iovp++;
                                    if (++uio.iovcnt >= 8) {
                                        if (func_00123440((F_118E78 *)fp, &uio)) {
                                            goto error;
                                        }
                                        iovp = iov;
                                    }
                                }
                                n -= 16;
                            }
                            {
                                iovp->base = (u8 *)(D_001B3940);
                                iovp->len = (n);
                                uio.resid += (n);
                                iovp++;
                                if (++uio.iovcnt >= 8) {
                                    if (func_00123440((F_118E78 *)fp, &uio)) {
                                        goto error;
                                    }
                                    iovp = iov;
                                }
                            }
                        }
                        {
                            iovp->base = (u8 *)(cp);
                            iovp->len = (ndig);
                            uio.resid += (ndig);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_00123440((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                    }
                } else if (expt >= ndig) {
                    {
                        iovp->base = (u8 *)(cp);
                        iovp->len = (ndig);
                        uio.resid += (ndig);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    if ((n = (expt - ndig)) > 0) {
                        while (n > 16) {
                            {
                                iovp->base = (u8 *)(D_001B3940);
                                iovp->len = (16);
                                uio.resid += (16);
                                iovp++;
                                if (++uio.iovcnt >= 8) {
                                    if (func_00123440((F_118E78 *)fp, &uio)) {
                                        goto error;
                                    }
                                    iovp = iov;
                                }
                            }
                            n -= 16;
                        }
                        {
                            iovp->base = (u8 *)(D_001B3940);
                            iovp->len = (n);
                            uio.resid += (n);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_00123440((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                    }
                    if (flags & 1) {
                        {
                            iovp->base = (u8 *)(D_001B39C0);
                            iovp->len = (1);
                            uio.resid += (1);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_00123440((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                    }
                } else {
                    {
                        iovp->base = (u8 *)(cp);
                        iovp->len = (expt);
                        uio.resid += (expt);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    cp += expt;
                    {
                        iovp->base = (u8 *)(D_001B39C0);
                        iovp->len = (1);
                        uio.resid += (1);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    {
                        iovp->base = (u8 *)(cp);
                        iovp->len = (ndig - expt);
                        uio.resid += (ndig - expt);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                }
            } else {
                if (ndig > 1 || flags & 1) {
                    ox[0] = *cp++;
                    ox[1] = '.';
                    {
                        iovp->base = (u8 *)(ox);
                        iovp->len = (2);
                        uio.resid += (2);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    if (_double || flags & 1 == 0) {
                        {
                            iovp->base = (u8 *)(cp);
                            iovp->len = (ndig - 1);
                            uio.resid += (ndig - 1);
                            iovp++;
                            if (++uio.iovcnt >= 8) {
                                if (func_00123440((F_118E78 *)fp, &uio)) {
                                    goto error;
                                }
                                iovp = iov;
                            }
                        }
                    } else {
                        if ((n = (ndig - 1)) > 0) {
                            while (n > 16) {
                                {
                                    iovp->base = (u8 *)(D_001B3940);
                                    iovp->len = (16);
                                    uio.resid += (16);
                                    iovp++;
                                    if (++uio.iovcnt >= 8) {
                                        if (func_00123440((F_118E78 *)fp, &uio)) {
                                            goto error;
                                        }
                                        iovp = iov;
                                    }
                                }
                                n -= 16;
                            }
                            {
                                iovp->base = (u8 *)(D_001B3940);
                                iovp->len = (n);
                                uio.resid += (n);
                                iovp++;
                                if (++uio.iovcnt >= 8) {
                                    if (func_00123440((F_118E78 *)fp, &uio)) {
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
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                }
                {
                    iovp->base = (u8 *)(expstr);
                    iovp->len = (expsize);
                    uio.resid += (expsize);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_00123440((F_118E78 *)fp, &uio)) {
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
                        iovp->base = (u8 *)(D_001B3930);
                        iovp->len = (16);
                        uio.resid += (16);
                        iovp++;
                        if (++uio.iovcnt >= 8) {
                            if (func_00123440((F_118E78 *)fp, &uio)) {
                                goto error;
                            }
                            iovp = iov;
                        }
                    }
                    n -= 16;
                }
                {
                    iovp->base = (u8 *)(D_001B3930);
                    iovp->len = (n);
                    uio.resid += (n);
                    iovp++;
                    if (++uio.iovcnt >= 8) {
                        if (func_00123440((F_118E78 *)fp, &uio)) {
                            goto error;
                        }
                        iovp = iov;
                    }
                }
            }
        }
        ret += width > realsz ? width : realsz;
        if (uio.resid && func_00123440((F_118E78 *)fp, &uio)) {
            goto error;
        }
        uio.iovcnt = 0;
        iovp = iov;
    }
done:
    if (uio.resid && func_00123440((F_118E78 *)fp, &uio)) {
        goto error;
    }
    uio.iovcnt = 0;
    iovp = iov;
error:
    return (fp->flags & 0x40) ? -1 : ret;
}
/* localdecomp:end func_001235B8 */

/* localdecomp:start func_00124C28 */
typedef union {
    double d;
    struct {
        s32 lo;
        s32 hi;
    } w;
} Dbl_11E560;
extern char *func_00119468();

char *func_00124C28(void *data, double value, s32 ndigits, s32 flags, char *sign, s32 *decpt, s32 ch, s32 *length)
{
    Dbl_11E560 u;
    s32 mode;
    s32 dsgn;
    char *digits;
    char *bp;
    char *rve;

    if (ch == 'f') {
        mode = 3;
    } else {
        if (ch == 'e' || ch == 'E') {
            ndigits++;
        }
        mode = 2;
    }
    u.d = value;
    if (u.w.hi < 0) {
        value = -value;
        *sign = '-';
    } else {
        *sign = 0;
    }
    digits = func_00119468(data, value, mode, ndigits, decpt, &dsgn, &rve);
    if ((ch != 'g' && ch != 'G') || (flags & 1)) {
        bp = digits + ndigits;
        if (ch == 'f') {
            if (*digits == '0' && value) {
                *decpt = -ndigits + 1;
            }
            bp += *decpt;
        }
        if (value == 0) {
            rve = bp;
        }
        while (rve < bp) {
            *rve++ = '0';
        }
    }
    *length = rve - digits;
    return digits;
}
/* localdecomp:end func_00124C28 */

#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef __builtin_va_list va_list_124EC8;
extern const char D_001B3330[];
extern const s16 D_001B3B40[];
extern char D_001B3B68[];
extern s32 func_0011F818(StdioFile *);
extern u32 func_0011AFE8(void *, u32, u32, StdioFile *);
extern s32 func_00122548(s32, StdioFile *);
extern s32 func_00120048(char *, const char *, ...);
extern f64 func_00118F70(const char *);
extern long func_00118FB0(s32);
extern long func_001221D0(s32, s32, s32);
extern unsigned long func_00122430(const char *, char **, s32);
char *func_00125B58(char *tab, char *fmt);

/* localdecomp:start func_00124EC8 */
s32 func_00124EC8(StdioFile *fp, const char *fmt0, va_list_124EC8 ap)
{
    char *fmt = (char *)fmt0;
    s32 c;
    u32 width;
    char *p;
    s32 n;
    s32 flags;
    char *p0;
    s32 nassigned;
    s32 nread;
    s32 base = 0;
    s32 nbytes = 1;
    s32 wc;
    unsigned long (*ccfn)() = 0;
    char ccltab[256];
    char buf[350];
    char *lptr;

    short *sp;
    s32 *ip;
    float *flp;
    double *ldp;
    double *dp;
    long *lp;

    nassigned = 0;
    nread = 0;
    for (;;) {
        wc = *fmt;
        fmt += nbytes;
        if (wc == 0)
            return nassigned;
        if (nbytes == 1 && ((D_001B3330 + 1)[(u32)(wc)] & 8)) {
            for (;;) {
                if (fp->available <= 0 && func_0011F818(fp))
                    return nassigned;
                if (!((D_001B3330 + 1)[(u32)(*fp->current)] & 8))
                    break;
                nread++, fp->available--, fp->current++;
            }
            continue;
        }
        if (wc != '%')
            goto literal;
        width = 0;
        flags = 0;

    again:
        c = *fmt++;

        switch (c) {
        case '%':
        literal:
            lptr = fmt - nbytes;
            for (n = 0; n < nbytes; ++n) {
                if (fp->available <= 0 && func_0011F818(fp))
                    goto input_failure;
                if (*fp->current != *lptr)
                    goto match_failure;
                fp->available--, fp->current++;
                nread++;
                ++lptr;
            }
            continue;

        case '*':
            flags |= 0x08;
            goto again;
        case 'l':
            flags |= 0x01;
            goto again;
        case 'L':
            flags |= 0x02;
            goto again;
        case 'h':
            flags |= 0x04;
            goto again;

        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            width = width * 10 + c - '0';
            goto again;

        case 'D':
            flags |= 0x01;
        case 'd':
            c = 3;
            ccfn = (unsigned long (*)())func_001221D0;
            base = 10;
            break;

        case 'i':
            c = 3;
            ccfn = (unsigned long (*)())func_001221D0;
            base = 0;
            break;

        case 'O':
            flags |= 0x01;
        case 'o':
            c = 3;
            ccfn = (unsigned long (*)())func_00122430;
            base = 8;
            break;

        case 'u':
            c = 3;
            ccfn = (unsigned long (*)())func_00122430;
            base = 10;
            break;

        case 'X':
        case 'x':
            flags |= 0x100;
            c = 3;
            ccfn = (unsigned long (*)())func_00122430;
            base = 16;
            break;

        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
            c = 4;
            break;

        case 's':
            c = 2;
            break;

        case '[':
            fmt = func_00125B58(ccltab, fmt);
            flags |= 0x20;
            c = 1;
            break;

        case 'c':
            flags |= 0x20;
            c = 0;
            break;

        case 'p':
            flags |= 0x10 | 0x100;
            c = 3;
            ccfn = (unsigned long (*)())func_00122430;
            base = 16;
            break;

        case 'n':
            if (flags & 0x08)
                continue;
            if (flags & 0x04) {
                sp = __builtin_va_arg(ap, short *);
                *sp = nread;
            } else if (flags & 0x01) {
                lp = __builtin_va_arg(ap, long *);
                *lp = nread;
            } else {
                ip = __builtin_va_arg(ap, s32 *);
                *ip = nread;
            }
            continue;

        case '\0':
            return -1;

        default:
            if ((D_001B3330 + 1)[(u32)(c)] & 1)
                flags |= 0x01;
            c = 3;
            ccfn = (unsigned long (*)())func_001221D0;
            base = 10;
            break;
        }

        if (fp->available <= 0 && func_0011F818(fp))
            goto input_failure;

        if ((flags & 0x20) == 0) {
            while ((D_001B3330 + 1)[(u32)(*fp->current)] & 8) {
                nread++;
                if (--fp->available > 0)
                    fp->current++;
                else if (func_0011F818(fp))
                    goto input_failure;
            }
        }

        switch (c) {

        case 0:
            if (width == 0)
                width = 1;
            if (flags & 0x08) {
                u32 sum = 0;

                for (;;) {
                    if ((n = fp->available) < width) {
                        sum += n;
                        width -= n;
                        fp->current += n;
                        if (func_0011F818(fp)) {
                            if (sum == 0)
                                goto input_failure;
                            break;
                        }
                    } else {
                        sum += width;
                        fp->available -= width;
                        fp->current += width;
                        break;
                    }
                }
                nread += sum;
            } else {
                u32 r = func_0011AFE8((void *)__builtin_va_arg(ap, char *), 1, width, fp);

                if (r == 0)
                    goto input_failure;
                nread += r;
                nassigned++;
            }
            break;

        case 1:
            if (width == 0)
                width = ~0;
            if (flags & 0x08) {
                n = 0;
                while (ccltab[*fp->current]) {
                    n++, fp->available--, fp->current++;
                    if (--width == 0)
                        break;
                    if (fp->available <= 0 && func_0011F818(fp)) {
                        if (n == 0)
                            goto input_failure;
                        break;
                    }
                }
                if (n == 0)
                    goto match_failure;
            } else {
                p0 = p = __builtin_va_arg(ap, char *);
                while (ccltab[*fp->current]) {
                    fp->available--;
                    *p++ = *fp->current++;
                    if (--width == 0)
                        break;
                    if (fp->available <= 0 && func_0011F818(fp)) {
                        if (p == p0)
                            goto input_failure;
                        break;
                    }
                }
                n = p - p0;
                if (n == 0)
                    goto match_failure;
                *p = 0;
                nassigned++;
            }
            nread += n;
            break;

        case 2:
            if (width == 0)
                width = ~0;
            if (flags & 0x08) {
                n = 0;
                while (!((D_001B3330 + 1)[(u32)(*fp->current)] & 8)) {
                    n++, fp->available--, fp->current++;
                    if (--width == 0)
                        break;
                    if (fp->available <= 0 && func_0011F818(fp))
                        break;
                }
                nread += n;
            } else {
                p0 = p = __builtin_va_arg(ap, char *);
                while (!((D_001B3330 + 1)[(u32)(*fp->current)] & 8)) {
                    fp->available--;
                    *p++ = *fp->current++;
                    if (--width == 0)
                        break;
                    if (fp->available <= 0 && func_0011F818(fp))
                        break;
                }
                *p = 0;
                nread += p - p0;
                nassigned++;
            }
            continue;

        case 3:
            if (--width > sizeof(buf) - 2)
                width = sizeof(buf) - 2;
            width++;
            flags |= 0x40 | 0x80 | 0x200;
            for (p = buf; width; width--) {
                c = *fp->current;
                switch (c) {
                case '0':
                    if (base == 0) {
                        base = 8;
                        flags |= 0x100;
                    }
                    if (flags & 0x200)
                        flags &= ~(0x40 | 0x200 | 0x80);
                    else
                        flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                    base = D_001B3B40[base];
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '8':
                case '9':
                    base = D_001B3B40[base];
                    if (base <= 8)
                        break;
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case 'A':
                case 'B':
                case 'C':
                case 'D':
                case 'E':
                case 'F':
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                    if (base <= 10)
                        break;
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '+':
                case '-':
                    if (flags & 0x40) {
                        flags &= ~0x40;
                        goto ok;
                    }
                    break;

                case 'x':
                case 'X':
                    if (flags & 0x100 && p == buf + 1) {
                        base = 16;
                        flags &= ~0x100;
                        goto ok;
                    }
                    break;
                }

                break;
            ok:
                *p++ = c;
                if (--fp->available > 0)
                    fp->current++;
                else if (func_0011F818(fp))
                    break;
            }
            if (flags & 0x80) {
                if (p > buf)
                    func_00122548(*(char *)--p, fp);
                goto match_failure;
            }
            c = ((char *)p)[-1];
            if (c == 'x' || c == 'X') {
                --p;
                func_00122548(c, fp);
            }
            if ((flags & 0x08) == 0) {
                unsigned long res;

                *p = 0;
                res = (*ccfn)(buf, (char **)0, base);
                if (flags & 0x10)
                    *(__builtin_va_arg(ap, void **)) = (void *)res;
                else if (flags & 0x04) {
                    sp = __builtin_va_arg(ap, short *);
                    *sp = res;
                } else if (flags & 0x01) {
                    lp = __builtin_va_arg(ap, long *);
                    *lp = res;
                } else {
                    ip = __builtin_va_arg(ap, s32 *);
                    *ip = res;
                }
                nassigned++;
            }
            nread += p - buf;
            break;

        case 4: {
            long leading_zeroes;
            long zeroes, exp_adjust;
            char *exp_start;

            if (--width > sizeof(buf) - 2)
                width = sizeof(buf) - 2;
            width++;
            flags |= 0x40 | 0x80 | 0x100 | 0x200;
            zeroes = 0;
            exp_adjust = 0;
            for (p = buf; width;) {
                c = *fp->current;
                switch (c) {

                case '0':
                    if (flags & 0x80) {
                        flags &= ~0x40;
                        zeroes++;
                        goto fskip;
                    }
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    flags &= ~(0x40 | 0x80);
                    goto fok;

                case '+':
                case '-':
                    if (flags & 0x40) {
                        flags &= ~0x40;
                        goto fok;
                    }
                    break;
                case '.':
                    if (flags & 0x100) {
                        flags &= ~(0x40 | 0x100);
                        leading_zeroes = zeroes;
                        goto fok;
                    }
                    break;
                case 'e':
                case 'E':
                    if ((flags & (0x80 | 0x200)) == 0x200 || ((flags & 0x200) && zeroes)) {
                        if (!(flags & 0x100)) {
                            exp_adjust = zeroes - leading_zeroes;
                            exp_start = p;
                        }
                        flags = (flags & ~(0x200 | 0x100)) | 0x40 | 0x80;
                        zeroes = 0;
                        goto fok;
                    }
                    break;
                }
                break;
            fok:
                *p++ = c;
                width--;
            fskip:
                ++nread;
                if (--fp->available > 0)
                    fp->current++;
                else if (func_0011F818(fp))
                    break;
            }
            if (zeroes)
                flags &= ~0x80;
            if (flags & 0x80) {
                if (flags & 0x200) {
                    while (p > buf) {
                        func_00122548(*(char *)--p, fp);
                        --nread;
                    }
                    goto match_failure;
                }
                c = *(char *)--p;
                --nread;
                if (c != 'e' && c != 'E') {
                    func_00122548(c, fp);
                    c = *(char *)--p;
                    --nread;
                }
                func_00122548(c, fp);
            }
            if ((flags & 0x08) == 0) {
                double res;
                long new_exp;

                *p = 0;
                if ((flags & (0x100 | 0x200)) == 0x200) {
                    exp_adjust = zeroes - leading_zeroes;
                    new_exp = -exp_adjust;
                    exp_start = p;
                } else if (exp_adjust)
                    new_exp = func_00118FB0((s32)(exp_start + 1)) - exp_adjust;
                if (exp_adjust) {
                    if (exp_start >= buf + sizeof(buf) - ((8 * sizeof(long) - 1) * 4 / 13 + 2))
                        exp_start = buf + sizeof(buf) - ((8 * sizeof(long) - 1) * 4 / 13 + 2) - 1;
                    func_00120048(exp_start, D_001B3B68, new_exp);
                }
                res = func_00118F70(buf);
                if (flags & 0x01) {
                    dp = __builtin_va_arg(ap, double *);
                    *dp = res;
                } else if (flags & 0x02) {
                    ldp = __builtin_va_arg(ap, double *);
                    *ldp = res;
                } else {
                    flp = __builtin_va_arg(ap, float *);
                    *flp = res;
                }
                nassigned++;
            }
            break;
        }
        }
    }
input_failure:
    return nassigned ? nassigned : -1;
match_failure:
    return nassigned;
}
/* localdecomp:end func_00124EC8 */
/* localdecomp:start func_00125B58 */
char *func_00125B58(char *tab, char *fmt) {
    s32 c, n, v;

    c = *fmt++;
    if (c == '^') {
        v = 1;
        c = *fmt++;
    } else
        v = 0;
    for (n = 0; n < 256; n++)
        tab[n] = v;
    if (c == 0)
        return fmt - 1;

    v = 1 - v;
    for (;;) {
        tab[c] = v;
    doswitch:
        n = *fmt++;
        switch (n) {
        case 0:
            return fmt - 1;

        case '-':
            n = *fmt;
            if (n == ']' || n < c) {
                c = '-';
                break;
            }
            fmt++;
            do {
                tab[++c] = v;
            } while (c < n);
            goto doswitch;

        case ']':
            return fmt;

        default:
            c = n;
            break;
        }
    }
}
/* localdecomp:end func_00125B58 */

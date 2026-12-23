#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_004F0A78 (src/levels/39_multiplayer_menu/L39_004ECE38.c) */
extern void *crypto_get_globals(void);

/* localdecomp:start func_L39_004F0878 */
typedef struct {
    s32 val;
    s32 width;
    s8 sep;
} CryptoTimeField;

typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} SslBigNum;

typedef struct {
    u8 pad[0x1C8];
    s32 days[2][13];
} CryptoTimeGlobals;

typedef struct {
    s32 f0;
    s32 f4;
    u32 hi;
    u32 lo;
    s32 ns;
} CryptoParsedTime;

typedef struct {
    CryptoTimeField f[10];
} CryptoTimeFieldSet;

extern CryptoTimeFieldSet D_L39_00478D68_004F0878;
extern u8 ctype_flags_us[];

extern void *crypto_get_globals(void);
extern SslBigNum *BN_new(void);
extern s32 crypto_time_parse_fields_us(u8 *, u32, CryptoTimeField *, s32);
extern s32 BN_set_word(SslBigNum *, unsigned long);
extern unsigned long BN_mod_word(SslBigNum *, unsigned long);
extern SslBigNum *func_L39_004FC380_004F0878(SslBigNum *);
extern s32 BN_sub_word(SslBigNum *, unsigned long);
extern s32 BN_mul_word(SslBigNum *, unsigned long);
extern unsigned long BN_div_word(SslBigNum *, unsigned long);
extern s32 BN_add(SslBigNum *, SslBigNum *, SslBigNum *);
extern s32 BN_sub(SslBigNum *, SslBigNum *, SslBigNum *);
extern s32 BN_add_word(SslBigNum *, unsigned long);
extern void BN_init(SslBigNum *);
extern SslBigNum *BN_copy(SslBigNum *, SslBigNum *);
extern s32 BN_mask_bits(SslBigNum *, s32);
extern s32 BN_num_bits(SslBigNum *);
extern s32 BN_bn2bin(SslBigNum *, u8 *);
extern void BN_free(SslBigNum *);
extern s32 crypto_time_add_ms(CryptoParsedTime *, CryptoParsedTime *, long);

/* Probably parses a date and time string of the given type (1, 2 or 6) into a record, reading the
 * fields by width and separator, checking month and day against a days table, and returning 0 or an
 * error code like 0x2726. */
s32 crypto_time_parse_us(CryptoParsedTime *out, s32 type, u8 *data, u32 len) {
    s32 ret;
    s32 frac;
    s32 tzh;
    s32 tzm;
    s32 tzs;
    CryptoTimeGlobals *ctx;
    u32 *t;

    frac = 0;
    ctx = crypto_get_globals();
    ret = 0;
    tzh = 0;
    tzm = 0;
    tzs = 0;

    if (data == 0 || out == 0) {
        ret = 0x2721;
        goto end;
    }
    t = &out->hi;
    if (type == 1 || type == 2 || type == 6) {
        s32 notleap = 0;
        CryptoTimeFieldSet fa = D_L39_00478D68_004F0878;
        SslBigNum *bn;
        SslBigNum *bn2;
        SslBigNum tmp;
        u8 buf[8];
        s32 n;
        s32 year, month, day, hour, min, sec;
        s32 c;
        s32 leap;

        bn = BN_new();
        if (bn == 0) {
            ret = 0x2715;
            goto end;
        }
        if (type == 2) {
            fa.f[0].width = 4;
            fa.f[6].width = 1;
        } else if (type == 6) {
            fa.f[0].width = 4;
            fa.f[1].sep = fa.f[2].sep = fa.f[3].sep = fa.f[4].sep = fa.f[5].sep = ':';
        }
        n = crypto_time_parse_fields_us(data, len, fa.f, 10);
        year = fa.f[0].val;
        month = fa.f[1].val;
        day = fa.f[2].val;
        hour = fa.f[3].val;
        min = fa.f[4].val;
        sec = fa.f[5].val;
        c = fa.f[6].sep;
        if (type == 1) {
            if (n < 5) {
                ret = 0x2726;
                goto end;
            }
            if (year < 50) {
                year += 100;
            }
            year += 1900;
            if (n == 5) {
                sec = 0;
                c = fa.f[5].sep;
            } else if (n == 7) {
                tzs = fa.f[5].sep;
                tzh = sec;
                tzm = fa.f[6].val;
            } else if (n == 8) {
                tzh = fa.f[6].val;
                tzs = c;
                tzm = fa.f[7].val;
            }
            BN_set_word(bn, year);
        } else if (type == 6) {
            if (n != 6) {
                ret = 0x2724;
                goto end;
            }
            c = 'Z';
            BN_set_word(bn, year);
        } else {
            if (n < 7) {
                ret = 0x2724;
                goto end;
            }
            frac = fa.f[6].val;
            c = fa.f[7].sep;
            if (n == 9) {
                tzh = fa.f[7].val;
                tzs = c;
                tzm = fa.f[8].val;
            }
            BN_set_word(bn, year);
        }
        leap = 0;
        if (BN_mod_word(bn, 400) == 0 || (BN_mod_word(bn, 4) == 0 && BN_mod_word(bn, 100) != 0)) {
            leap = 1;
        } else {
            notleap = bn->neg == 0;
        }
        if (month > 12) {
            ret = 0x2726;
            goto end;
        }
        if (ctx->days[leap][month] < ctx->days[leap][month - 1] + day) {
            ret = 0x2726;
            goto end;
        }
        if (hour > 23 || min > 59 || sec > 60 || tzh > 12 || tzm > 59) {
            ret = 0x2726;
            goto end;
        }
        if (tzs != '+' && tzs != '-') {
            s32 u = (ctype_flags_us[c] & 2) ? c - 0x20 : c;
            if (u != 'Z') {
                ret = 0x2726;
                goto end;
            }
        }
        if (sec == 60) {
            sec = 59;
        }
        bn2 = func_L39_004FC380_004F0878(bn);
        if (bn2 == 0) {
            ret = 0x2715;
            goto end;
        }
        BN_sub_word(bn, 1970);
        if (bn->neg == 0) {
            BN_sub_word(bn2, 1);
        }
        BN_mul_word(bn, 365);
        BN_div_word(bn2, 4);
        BN_add(bn, bn, bn2);
        BN_div_word(bn2, 25);
        BN_sub(bn, bn, bn2);
        BN_div_word(bn2, 4);
        BN_add(bn, bn, bn2);
        BN_sub_word(bn, 477);
        if (notleap && bn->neg != 0) {
            BN_add_word(bn, 1);
        }
        BN_add_word(bn, ctx->days[leap][month - 1]);
        BN_add_word(bn, day - 1);
        BN_mul_word(bn, 24);
        BN_add_word(bn, hour);
        BN_mul_word(bn, 60);
        BN_add_word(bn, min);
        BN_mul_word(bn, 60);
        BN_add_word(bn, sec);
        BN_init(&tmp);
        BN_copy(&tmp, bn);
        BN_mask_bits(&tmp, 0x40);
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
        buf[4] = buf[5] = buf[6] = buf[7] = 0;
        BN_bn2bin(&tmp, &buf[8 - (BN_num_bits(&tmp) + 7) / 8]);
        BN_free(&tmp);
        t[1] = (unsigned long)buf[7] | ((unsigned long)buf[6] << 8) | ((unsigned long)buf[5] << 16) | ((unsigned long)buf[4] << 24);
        t[0] = (unsigned long)buf[3] | ((unsigned long)buf[2] << 8) | ((unsigned long)buf[1] << 16) | ((unsigned long)buf[0] << 24);
        if (bn->neg != 0) {
            t[0] = ~t[0];
            t[1] = ~t[1] + 1;
            if (t[1] == 0) {
                t[0]++;
            }
        }
        t[2] = frac * 100000000;
        BN_free(bn);
        BN_free(bn2);
        {
            s32 off = (tzh * 60 + tzm) * 60;
            if (tzs == '+') {
                off = -off;
            }
            crypto_time_add_ms(out, out, off * 1000);
        }
    } else if (type == 3) {
        u8 *p;
        u8 *q;
        u32 i;

        if (len > 8) {
            ret = 0x2726;
            goto end;
        }
        t[2] = 0;
        t[1] = 0;
        t[0] = 0;
        p = data + len - 1;
        q = (u8 *)&t[1];
        *q++ = *p--;
        i = 0;
        if (p >= data) {
            do {
                if (++i >= 4) {
                    break;
                }
                *q++ = *p--;
            } while (p >= data);
        }
        if (p >= data) {
            q = (u8 *)&t[0];
            *q++ = *p--;
            i = 0;
            if (p >= data) {
                do {
                    if (++i >= 4) {
                        break;
                    }
                    *q++ = *p--;
                } while (p >= data);
            }
        }
    } else {
        ret = 0x2724;
        goto end;
    }
end:
    return ret;
}
/* localdecomp:end func_L39_004F0878 */

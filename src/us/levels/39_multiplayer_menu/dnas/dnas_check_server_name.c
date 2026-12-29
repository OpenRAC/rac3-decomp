#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern s32 dnas_random(void);
extern s32 mp_strcmp_us(char *, char *);

/* localdecomp:start func_L39_004BA560 */
#include "dnas.h"

extern void *x509_subject_name(void);
extern void X509_NAME_oneline(void *, void *, s32);
extern s32 func_L39_004BBD08_004BA560(void *);
extern void *func_L39_004BBD50_004BA560(void *, s32);
extern s32 func_L39_004BBD98_004BA560(void *, s32, s32 *, s64 *, s32 *, char **, s32 *);
extern char *x509_attribute_label(s32, s64, s32);
extern void dnas_block_driver_us(s32, s32, s32, u32);
extern void mp_strncpy_us(void *, void *, s32);
extern char D_L39_004751A8[];
extern char D_L39_004751B8[];

static __inline__ void fill_random_004BA760(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = dnas_random() / 2147483647.0f * 256.0f;
    }
}

/* Check the subject name in cert against the expected DNAS gateway. Return zero for a match or
   -1. */
s32 dnas_check_server_name_us(void) {
    u8 buf[0x2000];
    u8 host[0x100];
    s32 a;
    s64 b;
    s32 c;
    char *d;
    s32 e;
    void *ctx;
    s32 n;
    s32 i;
    s32 ret;
    char *name;

    ctx = x509_subject_name();
    X509_NAME_oneline(ctx, buf, 0x2000);
    n = func_L39_004BBD08_004BA560(ctx);
    for (i = 0; i < n; i++) {
        if (func_L39_004BBD98_004BA560(func_L39_004BBD50_004BA560(ctx, i), 0, &a, &b, &c, &d, &e)) {
            name = x509_attribute_label(a, b, 0);
            if (mp_strcmp_us(name ? name : D_L39_004751A8, D_L39_004751B8) == 0) {
                break;
            }
        }
    }
    if (i == n) {
        ret = -1;
    } else {
        DNAS_BEGIN(func_L39_004BA560, 0, func_L39_004BD150);
        mp_strncpy_us(host, ASIA_OR(DNAS_STRING("gate1.jp.dnas.playstation.org"), DNAS_STRING("gate1.us.dnas.playstation.org")), 0x100);
        DNAS_END(func_L39_004BA560, 0, func_L39_004BD150);
        ret = 0;
        if (mp_strcmp_us(d, host) != 0) {
            ret = -1;
        }
    }
    fill_random_004BA760(buf, 0x2000);
    fill_random_004BA760(host, 0x100);
    return ret;
}
/* localdecomp:end func_L39_004BA560 */

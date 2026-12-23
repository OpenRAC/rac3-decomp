#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ssl/ssl_read_clock.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* declared by functions of L39_004EC830.c, which this file was cut from */
extern s32 mp_memcmp(void *, void *, s32);
typedef struct {
    s32 type;
    s32 save_type;
    s32 references;
    void *rsa;
} SslPrivateKey;
typedef struct {
    void *x509;
    SslPrivateKey *privatekey;
} SslCertPkey;
typedef struct {
    s32 pad0;
    SslCertPkey *key;
    s32 valid;
    u8 padC[0x40 - 0xC];
    SslCertPkey pkeys[5];
} SslCert;
extern void *ssl_dispatch_public_key(void *);
extern s32 ssl_cert_type(void *, void *);
extern s32 ssl_copy_key_parameters(void *, void *);
extern void err_clear_error(void);
extern s32 rsa_get_flags(void *);
extern s32 ssl_dispatch_key_check(void *, void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern s32 crypto_add_lock(s32 *, s32, s32, const char *, s32);
extern void ERR_put_error(s32, s32, s32, const char *, s32);
extern char ssl_key_ref_source[];

/* localdecomp:start func_L39_004ECA10 */
extern s32 sce_cd_read_clock(u8 *);
extern s32 bcd_to_decimal(u8 *);
extern s32 calendar_day_of_year(s32, s32, s32);
extern s32 calendar_epoch_seconds(s32 *);

/* ssl_read_clock: Read the console clock and convert the packed calendar to seconds from the
 * epoch. Return -1 on a clock error. */
s32 ssl_read_clock(void) {
    u8 bcd[8];
    s32 calendar[7];

    if (sce_cd_read_clock(bcd) == 0 || bcd[0] != 0) {
        return -1;
    }
    do {
        /* The clock gives a two-digit year relative to 2000. The calendar uses 1900. */
        calendar[5] = bcd_to_decimal(bcd + 7) + 100;
        calendar[4] = bcd_to_decimal(bcd + 6) - 1;
        calendar[3] = bcd_to_decimal(bcd + 5);
    } while (0);
    do { calendar[2] = bcd_to_decimal(bcd + 3); } while (0);
    do { calendar[1] = bcd_to_decimal(bcd + 2); } while (0);
    calendar[0] = bcd_to_decimal(bcd + 1);
    calendar[6] = calendar_day_of_year(calendar[5] + 0x76C, calendar[4], calendar[3]);
    return calendar_epoch_seconds(calendar);
}
/* localdecomp:end func_L39_004ECA10 */

/* localdecomp:start func_L39_004ECAB8 */
/* bcd_to_decimal: Return the decimal value of the two packed digits at byte. */
s32 bcd_to_decimal(u8 *byte) {
    u8 packed;

    packed = *byte;
    return ((packed >> 4) * 0xA) + (packed & 0xF);
}
/* localdecomp:end func_L39_004ECAB8 */

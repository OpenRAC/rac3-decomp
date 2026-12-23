#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ssl/ssl_set_pkey.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* declared by functions of L39_004EC830.c, which this file was cut from */
extern s32 mp_memcmp(void *, void *, s32);

/* localdecomp:start func_L39_004EC870 */
/* OpenSSL's ssl_set_pkey (ssl/ssl_rsa.c of a 0.9.x with the pktmp form and no EVP_PKEY_free(pktmp)) */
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

/* ssl_set_pkey: Install a reference to key in the appropriate slot of cert and invalidate cached
 * checks. Return 1 on success or zero for an unsupported or mismatched key. */
s32 ssl_set_pkey(SslCert *cert, SslPrivateKey *key)
{
    s32 slot, accepted = 0, bad = 0;

    slot = ssl_cert_type(0, key);
    if (slot < 0) {
        ERR_put_error(0x14, 0xC2, 0xF7, 0, 0);
        return 0;
    }

    if (cert->pkeys[slot].x509 != 0) {
        SslPrivateKey *public_key;
        public_key = ssl_dispatch_public_key(cert->pkeys[slot].x509);
        ssl_copy_key_parameters(public_key, key);
        err_clear_error();

        /* The two `pktmp = 0;` below (in two arms that accept the key) are dead stores: pktmp is not
         * read after EVP_PKEY_copy_parameters. Retail's register order needs the jumps they leave behind.
         * cse1's delete_trivially_dead_insns keeps them, because pktmp has another use (ok has none, so
         * every ok store dies there and the jump pass after cse1 already removes ok's arms); gcse, loop
         * and cse2 keep them too, so these two arms keep their jumps through the jump passes. flow's life
         * analysis (propagate_block: insn_dead_p) then deletes the stores, which leaves two jumps to the
         * `if (bad)` test in sched1's stream. sched1 recounts every live length (haifa-sched.c
         * find_post_sched_live, update_reg_usage), so c goes from 67 to 69 insns while &c->pkeys[i] (born
         * after `if (bad)`) stays at 17, and global.c's allocno_compare (floor_log2(refs) * refs / live)
         * takes &c->pkeys[i] (3 / 17 = 1764) before c (6 / 69 = 1739): $s4 and $s5 as in retail. jump2
         * ("remove jumps to .+1 left by dead-store-elimination", toplev.c) deletes both jumps after sched2,
         * so no word is left. One store gives c 68 insns, a tie at 1764 that c wins as the lower pseudo (12
         * differences). Precedent: rac2 src/pal/game/00335118-g8.c (a dead arm store that flow deletes and
         * jump2 tidies, there for retail's allocation order too), rac3 `hero_help_track`
         * (src/levels/shared/L01_004DF428.c) and `shuttle_fly_path` (flow drops the dead stores, jump2 the
         * leftover branch). */
        if ((key->type == 6) && (rsa_get_flags(key->rsa) & 1))
            accepted = 1;
        else if (!ssl_dispatch_key_check(cert->pkeys[slot].x509, key)) {
            /* The two fixed DH slots differ by the certificate signing algorithm. */
            if ((slot == 3) || (slot == 4)) {
                slot = (slot == 3) ? 4 : 3;
                if (cert->pkeys[slot].x509 == 0) {
                    public_key = 0;
                    accepted = 1;
                } else {
                    if (!ssl_dispatch_key_check(cert->pkeys[slot].x509, key))
                        bad = 1;
                    else
                        accepted = 1;
                }
            } else
                bad = 1;
        } else {
            public_key = 0;
            accepted = 1;
        }
    } else
        accepted = 1;

    if (bad) {
        ssl_dispatch_cert_free(cert->pkeys[slot].x509);
        cert->pkeys[slot].x509 = 0;
        return 0;
    }

    if (cert->pkeys[slot].privatekey != 0)
        ssl_dispatch_key_free(cert->pkeys[slot].privatekey);
    crypto_add_lock(&key->references, 1, 10, ssl_key_ref_source, 0x11A);
    cert->pkeys[slot].privatekey = key;
    cert->key = &(cert->pkeys[slot]);

    cert->valid = 0;
    return 1;
}
/* localdecomp:end func_L39_004EC870 */

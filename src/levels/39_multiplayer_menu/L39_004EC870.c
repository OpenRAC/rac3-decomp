#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* declared by functions of L39_004EC830.c, which this file was cut from */
extern s32 func_11D2EC(void *, void *, s32);

/* localdecomp:start func_L39_004EC870 */
/* OpenSSL's ssl_set_pkey (ssl/ssl_rsa.c of a 0.9.x with the pktmp form and no EVP_PKEY_free(pktmp)) */
typedef struct {
    s32 type;
    s32 save_type;
    s32 references;
    void *rsa;
} PKEY_004EC870;
typedef struct {
    void *x509;
    PKEY_004EC870 *privatekey;
} CPK_004EC870;
typedef struct {
    s32 pad0;
    CPK_004EC870 *key;
    s32 valid;
    u8 padC[0x40 - 0xC];
    CPK_004EC870 pkeys[5];
} CERT_004EC870;

extern void *func_L39_004BBDE0(void *);
extern s32 func_L39_004EB798(void *, void *);
extern s32 func_L39_004CBFC8(void *, void *);
extern void func_L39_004DE0C8(void);
extern s32 func_L39_004EABF0(void *);
extern s32 func_L39_004BC3D8(void *, void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004BC420(void *);
extern s32 func_L39_004BECF0(s32 *, s32, s32, const char *, s32);
extern void func_L39_004BC6C8(s32, s32, s32, const char *, s32);
extern char D_L39_00477860[];

/* ssl_set_pkey: Install a reference to key in the appropriate slot of cert and invalidate cached
 * checks. Return 1 on success or zero for an unsupported or mismatched key. */
s32 func_L39_004EC870(CERT_004EC870 *cert, PKEY_004EC870 *key)
{
    s32 slot, accepted = 0, bad = 0;

    slot = func_L39_004EB798(0, key);
    if (slot < 0) {
        func_L39_004BC6C8(0x14, 0xC2, 0xF7, 0, 0);
        return 0;
    }

    if (cert->pkeys[slot].x509 != 0) {
        PKEY_004EC870 *public_key;
        public_key = func_L39_004BBDE0(cert->pkeys[slot].x509);
        func_L39_004CBFC8(public_key, key);
        func_L39_004DE0C8();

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
         * jump2 tidies, there for retail's allocation order too), rac3 func_L01_004E1638
         * (src/levels/shared/L01_004DF428.c) and func_L05_0032A4D8 (flow drops the dead stores, jump2 the
         * leftover branch). */
        if ((key->type == 6) && (func_L39_004EABF0(key->rsa) & 1))
            accepted = 1;
        else if (!func_L39_004BC3D8(cert->pkeys[slot].x509, key)) {
            /* The two fixed DH slots differ by the certificate signing algorithm. */
            if ((slot == 3) || (slot == 4)) {
                slot = (slot == 3) ? 4 : 3;
                if (cert->pkeys[slot].x509 == 0) {
                    public_key = 0;
                    accepted = 1;
                } else {
                    if (!func_L39_004BC3D8(cert->pkeys[slot].x509, key))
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
        func_L39_004BBBA0(cert->pkeys[slot].x509);
        cert->pkeys[slot].x509 = 0;
        return 0;
    }

    if (cert->pkeys[slot].privatekey != 0)
        func_L39_004BC420(cert->pkeys[slot].privatekey);
    func_L39_004BECF0(&key->references, 1, 10, D_L39_00477860, 0x11A);
    cert->pkeys[slot].privatekey = key;
    cert->key = &(cert->pkeys[slot]);

    cert->valid = 0;
    return 1;
}
/* localdecomp:end func_L39_004EC870 */

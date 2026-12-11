/* k9 a4 (2026-12-10, eighth shift): still 12. b4's last lead, the Sony 2.9-ee-991111-01 compiler, is closed: its i686
 * Linux cc1 (rac3-toolchains/ee-gcc-2.9-991111-01) runs on the Mac in a linux/386 container (docker run --platform
 * linux/386 debian:bookworm, the toolchain and the worktree mounted), and for this draft under -O2 -G8
 * -fno-strict-aliasing its .s is byte for byte the same as 2.9-ee's (@ee29). So the $s4/$s5 order (c 6/67 vs
 * &pkeys[i] 3/17) is not a compiler difference between the two Sony builds; it stays a source or flag question.
 */
/* k9 b4 retake4 (2026-12-10): still 12. New this round: the 2.9-ee compile runs on the Mac (tools/regalloc.py
 * --flags "@ee29 -O2 -G8 -fno-strict-aliasing"; only the Mac ee-as step fails), so the RTL was dumped (-da) and
 * every variant diffed against a target .s (ours with $20/$21 swapped outside the save slots).
 * - Allocation: pkey 0.429 s0, i 0.357 s1, i*8 0.269 s2, c+0x40 0.200 s3, then c (6 refs / 67 insns, 0.179) before
 *   &pkeys[i] (3 / 17, 0.176); retail has &pkeys[i] in s4 and c in s5, so c must land in (0.100, 0.176): with 6
 *   refs that is 69..119 live insns, and the extra insns must sit where c is live and &pkeys[i] is not (entry, the
 *   DH arm, the final block; +k in both ranges never flips it: 12(17+k) < 3(67+k) has no k >= 0).
 * - flow.c (2.9-ee source in the rac1 sister archive, ee29linux/work/source/ee/gcc) counts live length only on real
 *   insns, refs weighted by loop depth; the ok stores die in cse1's delete_trivially_dead_insns, so ok's arms leave
 *   no jumps for flow to count.
 * - Same numbers and same code (-dl): 32 spellings (nested call, K&R, prototypes removed, u32 RSA_flags, string
 *   literal file name, c->pkeys + i, privatekey local, (void) cast, ternary as != 3, j temp, if/else chains,
 *   inverted x509 test, assignment in the i test, bad = !check, (i >= 3 && i <= 4), empty blocks, return (1)).
 * - Same code under 30 flag sets (-O3, -fstrict-aliasing, -fno-cse-follow-jumps, -fno-thread-jumps, -g, -fno-defer-pop,
 *   -fno-function-cse, -fno-sched-interblock/-spec, ...); worse: -fno-gcse 94, -fno-regmove 49, -O1 124 (local rows).
 * - do { } while (0) groups (rac2 0034F068 precedent) around each region: 28-74 on box2 (LOOP notes end cse1's
 *   blocks, so the pkeys[i] addresses are no longer shared).
 * - Not tried: Sony 2.9-ee-991111-01 (@991111-01): its cc1.exe is installed neither on box2 nor on the Mac (only a
 *   Linux ELF in rac3-toolchains/ee-gcc-2.9-991111-01, which needs a Linux VM). A compiler-side difference is the
 *   one lead left, since no source shape moves the -dl numbers. */
/* c9 (2026-12-07): 12 under its @ee29 @eeas -O2 -G8 -fno-strict-aliasing line with 2.9-ee under wibo, under Wine and
 * natively on Windows, so unlike func_L39_004ED888 (same compiler, same library) it does not depend on the heap. */
/* w2 (2026-12-02): 12 diff (@ee29, cut 0x4EC870-0x4ECA10). OpenSSL ssl_set_pkey: 0.9.1c has CRYPTO_add at line 281 with the nested two-line call (0.9.2b 264, 0.9.3/0.9.3a 246); the pktmp form is one line longer than 0.9.1c, fitting retail's 282. Still 12: nested call, `i==4||i==3`, no outer else ok=1, -O3, -fomit-frame-pointer. Worse: ternary as if/else 42, c->key->privatekey 40, -fno-schedule-insns 19, x509 local 78. */
/* s2 (2026-11-30, no closer): compared with the public OpenSSL sources (github.com/openssl/openssl tags). ssl/ssl_rsa.c of SSLeay 0.9.1b / OpenSSL 0.9.1c has this function without EVP_PKEY_free(pktmp), as EVP_PKEY_copy_parameters(X509_get_pubkey(c->pkeys[i].x509),pkey), K&R style, with CRYPTO_add at line 281 (retail passes 282); 0.9.3 and later have the pktmp form at line 246. Other files do not fit 0.9.1c (ssl_cert_free's CRYPTO_add: retail line 79, 0.9.1c 108), so Sony's tree is not one release. Under the ee29 line (in-memory override): the nested call, a K&R definition, static, every callee return type, the bad test as != 0, key/valid store order: all 12 with the same -dl numbers (c 6 refs / 67 insns, the pkeys[i] address 3 / 17; retail needs c at 69 insns or more, or 5 refs). A function placed before it in the file does not change them. */
/* r2d (2026-11-30): rechecked under the ee29 line through an in-memory flag override (12, only $s4/$s5); OpenSSL 0.9.6's text has EVP_PKEY_free(pktmp) after EVP_PKEY_copy_parameters, retail has none (the third call takes no argument: ERR_clear_error), so the library is an earlier 0.9.x. Tried the bad path through `goto err` to a shared `return 0` (12) and braces/NULL casts (12). */
/* PAL near miss (k6 a5, 2026-11-26): OpenSSL 0.9.6's ssl_set_pkey (ssl/ssl_rsa.c), written as its source.
 * Sony's library code: it needs Sony's 2.9-ee (`@ee29 @eeas -O2 -G8 -fno-strict-aliasing`, the line of the
 * other OpenSSL files of level 39), not the SN line of L39_004EC830.c, which gives 99-100 differences.
 * With that line (tried by cutting L39_004EC830.c into L39_004EC830.c / L39_004EC870.c (@ee29) /
 * L39_004ECA10.c (SN), all of whose other functions still matched): 12 differences, only $s4/$s5 swapped
 * between `c` and &c->pkeys[i]. tools/regalloc.py: `c` (refs 6, live 67, priority 0.179) is allocated
 * just ahead of the pkeys[i] address (refs 3, live 17, 0.176); retail has them the other way round.
 * Tried without effect: pktmp at function scope or inline, ok/bad assigned late, int return, the
 * valid/key store order, -G0. Without `ok` (dead code) it is 99. */
#include "common.h"
/* localdecomp:start func_L39_004EC870 */
/* OpenSSL's ssl_set_pkey (ssl/ssl_rsa.c, 0.9.6) */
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

s32 func_L39_004EC870(CERT_004EC870 *c, PKEY_004EC870 *pkey)
{
    s32 i, ok = 0, bad = 0;

    i = func_L39_004EB798(0, pkey);
    if (i < 0) {
        func_L39_004BC6C8(0x14, 0xC2, 0xF7, 0, 0);
        return 0;
    }

    if (c->pkeys[i].x509 != 0) {
        PKEY_004EC870 *pktmp;
        pktmp = func_L39_004BBDE0(c->pkeys[i].x509);
        func_L39_004CBFC8(pktmp, pkey);
        func_L39_004DE0C8();

        if ((pkey->type == 6) && (func_L39_004EABF0(pkey->rsa) & 1))
            ok = 1;
        else if (!func_L39_004BC3D8(c->pkeys[i].x509, pkey)) {
            if ((i == 3) || (i == 4)) {
                i = (i == 3) ? 4 : 3;
                if (c->pkeys[i].x509 == 0)
                    ok = 1;
                else {
                    if (!func_L39_004BC3D8(c->pkeys[i].x509, pkey))
                        bad = 1;
                    else
                        ok = 1;
                }
            } else
                bad = 1;
        } else
            ok = 1;
    } else
        ok = 1;

    if (bad) {
        func_L39_004BBBA0(c->pkeys[i].x509);
        c->pkeys[i].x509 = 0;
        return 0;
    }

    if (c->pkeys[i].privatekey != 0)
        func_L39_004BC420(c->pkeys[i].privatekey);
    func_L39_004BECF0(&pkey->references, 1, 10, D_L39_00477860, 0x11A);
    c->pkeys[i].privatekey = pkey;
    c->key = &(c->pkeys[i]);

    c->valid = 0;
    return 1;
}
/* localdecomp:end func_L39_004EC870 */

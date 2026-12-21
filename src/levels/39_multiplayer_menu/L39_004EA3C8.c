#include "common.h"

/* localdecomp:start func_L39_004EA3C8 */
void func_L39_004EACC8(void *);
void func_L39_004EACD8(void *);
void func_L39_004EACE8(void *);
void func_L39_004EACF8(void *);
extern u8 D_L39_004ED578[];
extern u8 D_L39_004ED6A8[];
extern u8 D_L39_004EEBC0[];
extern u8 D_L39_004EED58[];

/* rsa_register_sign_methods: Register RSA signing and verification callbacks for digest and
 * octet string forms. Return 1. */
s32 func_L39_004EA3C8(void) {
    func_L39_004EACC8(D_L39_004EEBC0);
    func_L39_004EACE8(D_L39_004EED58);
    func_L39_004EACD8(D_L39_004ED578);
    func_L39_004EACF8(D_L39_004ED6A8);
    return 1;
}
/* localdecomp:end func_L39_004EA3C8 */

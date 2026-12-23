#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004EA3C8 */
void rsa_set_sign_callback(void *);
void rsa_set_octet_sign_callback(void *);
void rsa_set_verify_callback(void *);
void rsa_set_octet_verify_callback(void *);
extern u8 rsa_octet_sign_callback_entry[];
extern u8 rsa_octet_verify_callback_entry[];
extern u8 rsa_sign_callback_entry[];
extern u8 rsa_verify_callback_entry[];

/* rsa_register_sign_methods: Register RSA signing and verification callbacks for digest and
 * octet string forms. Return 1. */
s32 rsa_register_sign_methods(void) {
    rsa_set_sign_callback(rsa_sign_callback_entry);
    rsa_set_verify_callback(rsa_verify_callback_entry);
    rsa_set_octet_sign_callback(rsa_octet_sign_callback_entry);
    rsa_set_octet_verify_callback(rsa_octet_verify_callback_entry);
    return 1;
}
/* localdecomp:end func_L39_004EA3C8 */

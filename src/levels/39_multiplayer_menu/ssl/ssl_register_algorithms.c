#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ssl/ssl_register_algorithms.h"

/* localdecomp:start func_L39_004C32C8 */
extern void *evp_des_cbc(void);
extern void *evp_des_ede3_cbc(void);
extern void *evp_rc4(void);
extern void *evp_rc2_cbc(void);
extern void *evp_digest_registration_first(void);
extern void *evp_digest_registration_second(void);
extern void *evp_digest_registration_third(void);
extern void *evp_digest_registration_last(void);
extern void evp_add_cipher(void *);
extern void evp_add_digest(void *);
extern void evp_add_digest_alias(char *, char *);
extern void dsa_register_default_methods(void);
extern void dh_register_default_method(void);
extern void rsa_register_sign_methods(void);
extern s32 ssl_enable_algorithms(s32);
extern char ssl_digest_alias_pair_target[];
extern char ssl_digest_alias_pair_first[];
extern char ssl_digest_alias_pair_second[];
extern char ssl_digest_single_alias_target[];
extern char ssl_digest_single_alias[];

/* ssl_register_algorithms: Install the available ciphers, digests and aliases and mark supported
 * families. Return 1. */
s32 ssl_register_algorithms(void) {
    evp_add_cipher(evp_des_cbc());
    evp_add_cipher(evp_des_ede3_cbc());
    evp_add_cipher(evp_rc4());
    evp_add_cipher(evp_rc2_cbc());
    evp_add_digest(evp_digest_registration_first());
    evp_add_digest(evp_digest_registration_second());
    evp_add_digest_alias(ssl_digest_alias_pair_target, ssl_digest_alias_pair_first);
    evp_add_digest_alias(ssl_digest_alias_pair_target, ssl_digest_alias_pair_second);
    evp_add_digest(evp_digest_registration_third());
    evp_add_digest_alias(ssl_digest_single_alias_target, ssl_digest_single_alias);
    evp_add_digest(evp_digest_registration_last());
    dsa_register_default_methods();
    ssl_enable_algorithms(2);
    dh_register_default_method();
    ssl_enable_algorithms(1);
    rsa_register_sign_methods();
    return 1;
}
/* localdecomp:end func_L39_004C32C8 */

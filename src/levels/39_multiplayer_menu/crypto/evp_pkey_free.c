#include "common.h"
#include "names/levels/level_39.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L39_004E1200 */
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void evp_pkey_free_data(void *);
extern void CRYPTO_free(void *);
extern char evp_key_reference_source[];

/* struct CheckpointLiveRecord a reference to key. On final release destroy the algorithm data and free the wrapper. */
void evp_pkey_free(void *key) {
    if (key == 0) {
        return;
    }
    if (crypto_add_lock((u8 *)key + 8, -1, 0xA, evp_key_reference_source, 0xF2) > 0) {
        return;
    }
    evp_pkey_free_data(key);
    CRYPTO_free(key);
}
/* localdecomp:end func_L39_004E1200 */

/* localdecomp:start func_L39_004E1268 */
extern void rsa_free(s32);
extern void dsa_free(s32);
extern void dh_free(s32);

typedef struct EvpPkey {
    s32 type;
    s32 original_type;
    s32 references;
    s32 data;
} EvpPkey;

/* Dispatch the destructor for the RSA, DSA or DH data in wrapper. */
void evp_pkey_free_data(void *wrapper) {
    EvpPkey *key = wrapper;
    switch (key->type) {
    case 6:
    case 0x13:
        rsa_free(key->data);
        break;
    case 0x42:
    case 0x46:
    case 0x71:
    case 0x74:
        dsa_free(key->data);
        break;
    case 0x1C:
        dh_free(key->data);
        break;
    }
}
/* localdecomp:end func_L39_004E1268 */

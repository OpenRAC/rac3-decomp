#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004C1BE8.c, which this file was cut from */
typedef struct { u8 pad[0x28]; } Ssl2CipherEntry;
extern Ssl2CipherEntry ssl2_cipher_table[];

/* localdecomp:start func_L39_004C1DC8 */
typedef struct Ssl2Cipher {
    s32 valid;
    char *name;
    u64 id;
    u8 pad10[0x28 - 0x10];
} Ssl2Cipher;
extern s32 ssl2_sort_ciphers_once __attribute__((section(".data")));
extern Ssl2Cipher *ssl2_sorted_ciphers[];
extern s32 ssl_cipher_id_compare(const void *, const void *);
extern void mp_qsort(void *, s32, s32, void *);
extern void *obj_bsearch(void *, void *, s32, s32, void *);

/* ssl2_get_cipher_by_char: Decode three bytes through the sorted SSLv2 cipher index. Return a
 * valid match or null. */
Ssl2Cipher *ssl2_get_cipher_by_char(const u8 *bytes) {
    Ssl2Cipher lookup, *probe = &lookup, **cpp;
    u64 id;
    s32 i;

    if (ssl2_sort_ciphers_once) {
        ssl2_sort_ciphers_once = 0;
        for (i = 0; i < 8; i++) { ssl2_sorted_ciphers[i] = (Ssl2Cipher *)&ssl2_cipher_table[i]; }
        mp_qsort(ssl2_sorted_ciphers, 8, 4, ssl_cipher_id_compare);
    }
    id = 0x02000000L | ((u64)bytes[0] << 16) | ((u64)bytes[1] << 8) | (u64)bytes[2];
    lookup.id = id;
    cpp = obj_bsearch(&probe, ssl2_sorted_ciphers, 8, 4, ssl_cipher_id_compare);
    if (cpp == 0 || !(*cpp)->valid) {
        return 0;
    }
    return *cpp;
}
/* localdecomp:end func_L39_004C1DC8 */

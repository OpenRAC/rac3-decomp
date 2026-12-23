#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/des3_set_decrypt_key.h"

/* declared by functions of L39_004F4FD8.c, which this file was cut from */
extern void des_set_key_decrypt(void);
extern void des_set_key_schedule(void *schedule, void *key);

/* localdecomp:start func_L39_004F5750 */
extern void des_set_key_decrypt_004F5750(void *, void *);
extern void des_set_key_schedule(void *schedule, void *key);
/* des3_set_decrypt_key: Builds a three-key DES (EDE) key schedule of 0x180 bytes for decryption from a 24-byte key: the last key part goes first. Calls `des_set_key_decrypt` for the first and last 8 bytes and `des_set_key_schedule` for the middle one. Returns 0.
 * Parameters: p is the schedule, q the key. */
s32 des3_set_decrypt_key(u8 *schedule, u8 *key) {
    des_set_key_decrypt_004F5750(schedule + 0x100, key);
    des_set_key_schedule(schedule + 0x80, key + 8);
    des_set_key_decrypt_004F5750(schedule, key + 0x10);
    return 0;
}
/* localdecomp:end func_L39_004F5750 */

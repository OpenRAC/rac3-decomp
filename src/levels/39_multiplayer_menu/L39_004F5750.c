#include "common.h"

/* declared by functions of L39_004F4FD8.c, which this file was cut from */
extern void func_L39_004F63B8(void);
extern void func_L39_004F6420(void *schedule, void *key);

/* localdecomp:start func_L39_004F5750 */
extern void func_L39_004F63B8_004F5750(void *, void *);
extern void func_L39_004F6420(void *schedule, void *key);
/* des3_set_decrypt_key: Builds a three-key DES (EDE) key schedule of 0x180 bytes for decryption from a 24-byte key: the last key part goes first. Calls func_L39_004F63B8 for the first and last 8 bytes and func_L39_004F6420 for the middle one. Returns 0.
 * Parameters: p is the schedule, q the key. */
s32 func_L39_004F5750(u8 *schedule, u8 *key) {
    func_L39_004F63B8_004F5750(schedule + 0x100, key);
    func_L39_004F6420(schedule + 0x80, key + 8);
    func_L39_004F63B8_004F5750(schedule, key + 0x10);
    return 0;
}
/* localdecomp:end func_L39_004F5750 */

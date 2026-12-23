#include "common.h"

/* declared by functions of L39_004F4FD8.c, which this file was cut from */
extern void func_L39_004F63B8(void);
extern void func_L39_004F6420(void *schedule, void *key);

/* localdecomp:start func_L39_004F57E8 */
/* des3_set_encrypt_key: Builds a three-key DES (EDE) key schedule of 0x180 bytes for encryption from a 24-byte key: func_L39_004F6420 for key parts 1 and 3, func_L39_004F63B8 for key part 2. Returns 0.
 * Parameters: s is the schedule, key the 24 key bytes. */
s32 func_L39_004F57E8(u8 *schedule, u8 *key) {
    func_L39_004F6420(schedule, key);
    ((void (*)(void *, void *))func_L39_004F63B8)(schedule + 0x80, key + 8);
    func_L39_004F6420(schedule + 0x100, key + 0x10);
    return 0;
}
/* localdecomp:end func_L39_004F57E8 */

#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C2470 */
typedef struct {
    u8 pad0[0x28];
} SslCipher;

extern SslCipher ssl3_cipher_table[];

/* ssl3_cipher_at: Return the cipher at preference index in the reversed table or null outside
 * it. */
u32 ssl3_cipher_at(u32 index) {
    if (index < 0x23) {
        return (u32)&ssl3_cipher_table[(s32)(0x22 - index)];
    }
    return 0;
}
/* localdecomp:end func_L39_004C2470 */

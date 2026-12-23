#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004CA2E8 */
typedef struct { u8 pad[8]; unsigned long key; } SslCipherIdView;

/* ssl_cipher_code_compare: Compare cipher IDs without their version byte. Return -1, zero or 1. */
s32 ssl_cipher_code_compare(SslCipherIdView **left, SslCipherIdView **right) {
    unsigned long mask = 0xFFFFFF;
    unsigned long first = (*left)->key;
    unsigned long second = (*right)->key;
    first &= mask;
    second &= mask;
    if (first == second) {
        return 0;
    }
    return (second < first) ? 1 : -1;
}
/* localdecomp:end func_L39_004CA2E8 */

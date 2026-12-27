#include "common.h"
#include "names/levels/level_39.h"
#include "structs/ssl2_types.h"

/* localdecomp:start func_L39_004C1BE8 */
void ssl2_init_method();
extern u8 ssl2_common_methods[];

/* Initialize and return the shared SSLv2 method table. */
void *ssl2_base_method(void) {
    ssl2_init_method();
    return ssl2_common_methods;
}
/* localdecomp:end func_L39_004C1BE8 */

/* localdecomp:start func_L39_004C1C10 */
/* Return the eight entries in the SSLv2 cipher table. */
s32 ssl2_cipher_count(void) {
    return 8;
}
/* localdecomp:end func_L39_004C1C10 */

/* localdecomp:start func_L39_004C1C18 */
extern Ssl2CipherEntry ssl2_cipher_table[];

/* Return the SSLv2 cipher at preference index or null outside the table. */
Ssl2CipherEntry *ssl2_cipher_at(u32 index) {
    if (index >= 8) {
        return 0;
    }
    return &ssl2_cipher_table[7 - index];
}
/* localdecomp:end func_L39_004C1C18 */

/* localdecomp:start func_L39_004C1C50 */
typedef struct {
    u8 _p0[0x48];
    s32 pending;
} Ssl2PendingState;

typedef struct {
    u8 _p0[0x50];
    Ssl2PendingState *ssl2;
} Ssl2PendingConnection;

/* Return the unread byte count in the SSLv2 record of ssl. */
s32 ssl2_pending(Ssl2PendingConnection *ssl) {
    return ssl->ssl2->pending;
}
/* localdecomp:end func_L39_004C1C50 */

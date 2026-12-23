#include "common.h"

/* localdecomp:start func_L39_004C1BE8 */
void func_L39_004C1BA8();
extern u8 D_L39_00464A68[];

/* ssl2_base_method: Initialize and return the shared SSLv2 method table. */
void *func_L39_004C1BE8(void) {
    func_L39_004C1BA8();
    return D_L39_00464A68;
}
/* localdecomp:end func_L39_004C1BE8 */

/* localdecomp:start func_L39_004C1C10 */
/* ssl2_cipher_count: Return the eight entries in the SSLv2 cipher table. */
s32 func_L39_004C1C10(void) {
    return 8;
}
/* localdecomp:end func_L39_004C1C10 */

/* localdecomp:start func_L39_004C1C18 */
typedef struct { u8 pad[0x28]; } S_004C1C18;
extern S_004C1C18 D_L39_00464928[];

/* ssl2_cipher_at: Return the SSLv2 cipher at preference index or null outside the table. */
S_004C1C18 *func_L39_004C1C18(u32 index) {
    if (index >= 8) {
        return 0;
    }
    return &D_L39_00464928[7 - index];
}
/* localdecomp:end func_L39_004C1C18 */

/* localdecomp:start func_L39_004C1C50 */
typedef struct {
    u8 _p0[0x48];
    s32 pending;
} Ssl2State_004C1C50;

typedef struct {
    u8 _p0[0x50];
    Ssl2State_004C1C50 *ssl2;
} SslConnection_004C1C50;

/* ssl2_pending: Return the unread byte count in the SSLv2 record of ssl. */
s32 func_L39_004C1C50(SslConnection_004C1C50 *ssl) {
    return ssl->ssl2->pending;
}
/* localdecomp:end func_L39_004C1C50 */

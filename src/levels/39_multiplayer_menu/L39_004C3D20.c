#include "common.h"

/* localdecomp:start func_L39_004C3D20 */
typedef struct SslReadConnection_004C3D20 SslReadConnection_004C3D20;
typedef struct SslReadMethod_004C3D20 {
    char _p0[0x18];
    s32 (*read)(SslReadConnection_004C3D20 *arg0);
} SslReadMethod_004C3D20;
struct SslReadConnection_004C3D20 {
    char _p0[0x8];
    SslReadMethod_004C3D20 *method;
    char _pC[0x18 - 0xC];
    s32 rwstate;
    char _p1C[0x2C - 0x1C];
    s32 shutdown;
};

/* from rac4-decomp's func_L00_004FFB20, renamed */
/* ssl_read: Return the protocol read result for ssl, or zero after a received shutdown. */
s32 func_L39_004C3D20(SslReadConnection_004C3D20 *ssl) {
    if ((ssl->shutdown & 2) == 0) {
        return ssl->method->read(ssl);
    }
    ssl->rwstate = 1;
    return 0;
}
/* localdecomp:end func_L39_004C3D20 */

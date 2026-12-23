#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C3D20 */
typedef struct SslReadConnection SslReadConnection;
typedef struct SslReadMethod {
    char _p0[0x18];
    s32 (*read)(SslReadConnection *arg0);
} SslReadMethod;
struct SslReadConnection {
    char _p0[0x8];
    SslReadMethod *method;
    char _pC[0x18 - 0xC];
    s32 rwstate;
    char _p1C[0x2C - 0x1C];
    s32 shutdown;
};

/* from rac4-decomp's func_L00_004FFB20, renamed */
/* ssl_read: Return the protocol read result for ssl, or zero after a received shutdown. */
s32 ssl_read(SslReadConnection *ssl) {
    if ((ssl->shutdown & 2) == 0) {
        return ssl->method->read(ssl);
    }
    ssl->rwstate = 1;
    return 0;
}
/* localdecomp:end func_L39_004C3D20 */

#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C3D60 */
/* OpenSSL's SSL_write: shutdown & SSL_SENT_SHUTDOWN -> rwstate = SSL_NOTHING, SSLerr, method->ssl_write */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
typedef struct SslWriteConnection SslWriteConnection;
typedef struct SslWriteMethod {
    char _p0[0x20];
    s32 (*ssl_write)(SslWriteConnection *s, const void *buf, s32 num);
} SslWriteMethod;
struct SslWriteConnection {
    char _p0[0x8];
    SslWriteMethod *method;
    char _pC[0x18 - 0xC];
    s32 rwstate;
    char _p1C[0x2C - 0x1C];
    s32 shutdown;
};

/* SSL_write: Write num bytes from buf with the active ssl method. Return its result or -1 after
 * shutdown. */
s32 SSL_write(SslWriteConnection *ssl, const void *buf, s32 num) {
    if (ssl->shutdown & 1) {
        ssl->rwstate = 1;
        ERR_put_error(0x14, 0xD1, 0xCF, 0, 0);
        return -1;
    }
    return ssl->method->ssl_write(ssl, buf, num);
}
/* localdecomp:end func_L39_004C3D60 */

/* localdecomp:start func_L39_004C3DC0 */
/* OpenSSL's SSL_shutdown (with an extra options bit 0x40000 that allows it during the handshake) */
typedef struct SslShutdownConnection SslShutdownConnection;
typedef struct SslShutdownMethod {
    char _p0[0x24];
    s32 (*ssl_shutdown)(SslShutdownConnection *s);
} SslShutdownMethod;
struct SslShutdownConnection {
    char _p0[0x8];
    SslShutdownMethod *method;
    char _pC[0x100 - 0xC];
    unsigned long options;
};
extern s32 SSL_state(SslShutdownConnection *);

/* SSL_shutdown: Run the shutdown method of ssl or return 1 if no handshake is active. */
s32 SSL_shutdown(SslShutdownConnection *ssl) {
    if (ssl != 0 && (!(SSL_state(ssl) & 0x3000) || (ssl->options & 0x40000))) {
        return ssl->method->ssl_shutdown(ssl);
    }
    return 1;
}
/* localdecomp:end func_L39_004C3DC0 */

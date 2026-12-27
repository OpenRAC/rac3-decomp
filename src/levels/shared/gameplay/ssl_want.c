#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} SslWantSsl;


/* localdecomp:start func_L39_004C4EF0 */
/*
 * Returns the word of an SSL connection: what it is waiting on (2 write, 3 read, 4 certificate
 * lookup, as the error classification reads it).
 */
s32 ssl_want(SslWantSsl *ssl) {
    return (ssl->unk_18);
}
/* localdecomp:end func_L39_004C4EF0 */

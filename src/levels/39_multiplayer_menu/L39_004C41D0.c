#include "common.h"

/* localdecomp:start func_L39_004C41D0 */
typedef struct {
    char _p0[0x3C];
    s32 (*encode_cipher)(void *, u8 *);
} SslEncodeCipherListView_004C41D0;
typedef struct {
    char _p0[0x8];
    SslEncodeCipherListView_004C41D0 *method;
} SslEncodeCipherListView2_004C41D0;
typedef struct {
    s32 count;
    void **items;
} SslEncodeCipherListView3_004C41D0;

/* ssl_encode_cipher_list: Write list to buf using the cipher format of ssl. Return the number of
 * bytes written. */
s32 func_L39_004C41D0(SslEncodeCipherListView2_004C41D0 *ssl, SslEncodeCipherListView3_004C41D0 *list, u8 *buf) {
    u8 *start;
    s32 i;

    if (list == 0) {
        return 0;
    }
    start = buf;
    for (i = 0; i < list->count; i++) {
        s32 n = ssl->method->encode_cipher(list->items[i], buf);
        if (buf != 0) {
            buf += n;
        }
    }
    return buf - start;
}
/* localdecomp:end func_L39_004C41D0 */

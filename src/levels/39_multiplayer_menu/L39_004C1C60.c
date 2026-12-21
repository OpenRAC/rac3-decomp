#include "common.h"

/* localdecomp:start func_L39_004C1C60 */
/* OpenSSL ssl2_new (s2_lib.c), without the record buffers */
extern void *func_L39_004BEED8(s32);
extern void *func_11D534(void *, s32, s32);
extern void func_L39_004C1D38(void *);

typedef struct {
    u8 _p0[0x30];
    void *read_buffer;
    void *write_buffer;
} Ssl2State_004C1C60;

typedef struct {
    u8 _p0[0x50];
    Ssl2State_004C1C60 *ssl2;
} SslConnection_004C1C60;

/* ssl2_new: Allocate and initialize SSLv2 state for ssl. Return 1 on success or zero. */
s32 func_L39_004C1C60(SslConnection_004C1C60 *ssl) {
    Ssl2State_004C1C60 *state = func_L39_004BEED8(0x130);
    if (state != 0) {
        func_11D534(state, 0, 0x130);
        state->read_buffer = 0;
        state->write_buffer = 0;
        ssl->ssl2 = state;
        func_L39_004C1D38(ssl);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004C1C60 */

/* localdecomp:start func_L39_004C1CC8 */
/* OpenSSL ssl2_free (s2_lib.c) */
extern void func_L39_004BEF28(void *);
extern void *func_11D534(void *, s32, s32);

typedef struct {
    u8 _p0[0x30];
    void *read_buffer;
    void *write_buffer;
} Ssl2State_004C1CC8;

typedef struct {
    u8 _p0[0x50];
    Ssl2State_004C1CC8 *ssl2;
} SslConnection_004C1CC8;

/* ssl2_free: Release both record buffers and the SSLv2 state of ssl. */
void func_L39_004C1CC8(SslConnection_004C1CC8 *ssl) {
    Ssl2State_004C1CC8 *state = ssl->ssl2;
    if (state->read_buffer != 0) {
        func_L39_004BEF28(state->read_buffer);
    }
    if (state->write_buffer != 0) {
        func_L39_004BEF28(state->write_buffer);
    }
    func_11D534(state, 0, 0x130);
    func_L39_004BEF28(state);
    ssl->ssl2 = 0;
}
/* localdecomp:end func_L39_004C1CC8 */

/* localdecomp:start func_L39_004C1D38 */
/* OpenSSL ssl2_clear (s2_lib.c) */
extern void *func_11D534(void *, s32, s32);

typedef struct {
    s32 two_byte_header;
    s32 clear_text;
    u8 _p8[0x28];
    u8 *rbuf;
    u8 *wbuf;
    u8 _p38[0x10];
    s32 pending;
    u8 _p4C[0x130 - 0x4C];
} Ssl2ClearView_004C1D38;

typedef struct {
    s32 version;
    u8 _p4[0x44];
    u8 *packet;
    u32 packet_length;
    Ssl2ClearView_004C1D38 *s2;
} SSL_004C1D38;

/* ssl2_clear: Reset connection to clear text SSLv2, preserving its two allocated record buffers. */
void func_L39_004C1D38(void *connection) {
    SSL_004C1D38 *ssl = connection;
    Ssl2ClearView_004C1D38 *s2;
    u8 *rbuf, *wbuf;

    s2 = ssl->s2;

    rbuf = s2->rbuf;
    wbuf = s2->wbuf;

    func_11D534(s2, 0, sizeof(*s2));

    s2->rbuf = rbuf;
    s2->wbuf = wbuf;
    s2->clear_text = 1;
    ssl->packet = s2->rbuf;
    ssl->version = 2;
    ssl->packet_length = 0;
    ssl->s2->pending = 0;
}
/* localdecomp:end func_L39_004C1D38 */

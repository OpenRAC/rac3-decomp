#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ssl2/ssl2_new.h"

/* localdecomp:start func_L39_004C1C60 */
/* OpenSSL ssl2_new (s2_lib.c), without the record buffers */
extern void *CRYPTO_malloc(s32);
extern void *mp_memset(void *, s32, s32);
extern void ssl2_clear(void *);

typedef struct {
    u8 _p0[0x30];
    void *read_buffer;
    void *write_buffer;
} Ssl2NewState;

typedef struct {
    u8 _p0[0x50];
    Ssl2NewState *ssl2;
} Ssl2NewConnection;

/* ssl2_new: Allocate and initialize SSLv2 state for ssl. Return 1 on success or zero. */
s32 ssl2_new(Ssl2NewConnection *ssl) {
    Ssl2NewState *state = CRYPTO_malloc(0x130);
    if (state != 0) {
        mp_memset(state, 0, 0x130);
        state->read_buffer = 0;
        state->write_buffer = 0;
        ssl->ssl2 = state;
        ssl2_clear(ssl);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004C1C60 */

/* localdecomp:start func_L39_004C1CC8 */
/* OpenSSL ssl2_free (s2_lib.c) */
extern void CRYPTO_free(void *);
extern void *mp_memset(void *, s32, s32);

typedef struct {
    u8 _p0[0x30];
    void *read_buffer;
    void *write_buffer;
} Ssl2FreeState;

typedef struct {
    u8 _p0[0x50];
    Ssl2FreeState *ssl2;
} Ssl2FreeConnection;

/* ssl2_free: Release both record buffers and the SSLv2 state of ssl. */
void ssl2_free(Ssl2FreeConnection *ssl) {
    Ssl2FreeState *state = ssl->ssl2;
    if (state->read_buffer != 0) {
        CRYPTO_free(state->read_buffer);
    }
    if (state->write_buffer != 0) {
        CRYPTO_free(state->write_buffer);
    }
    mp_memset(state, 0, 0x130);
    CRYPTO_free(state);
    ssl->ssl2 = 0;
}
/* localdecomp:end func_L39_004C1CC8 */

/* localdecomp:start func_L39_004C1D38 */
/* OpenSSL ssl2_clear (s2_lib.c) */
extern void *mp_memset(void *, s32, s32);

typedef struct {
    s32 two_byte_header;
    s32 clear_text;
    u8 _p8[0x28];
    u8 *rbuf;
    u8 *wbuf;
    u8 _p38[0x10];
    s32 pending;
    u8 _p4C[0x130 - 0x4C];
} Ssl2ClearState;

typedef struct {
    s32 version;
    u8 _p4[0x44];
    u8 *packet;
    u32 packet_length;
    Ssl2ClearState *s2;
} Ssl2ClearConnection;

/* ssl2_clear: Reset connection to clear text SSLv2, preserving its two allocated record buffers. */
void ssl2_clear(void *connection) {
    Ssl2ClearConnection *ssl = connection;
    Ssl2ClearState *s2;
    u8 *rbuf, *wbuf;

    s2 = ssl->s2;

    rbuf = s2->rbuf;
    wbuf = s2->wbuf;

    mp_memset(s2, 0, sizeof(*s2));

    s2->rbuf = rbuf;
    s2->wbuf = wbuf;
    s2->clear_text = 1;
    ssl->packet = s2->rbuf;
    ssl->version = 2;
    ssl->packet_length = 0;
    ssl->s2->pending = 0;
}
/* localdecomp:end func_L39_004C1D38 */

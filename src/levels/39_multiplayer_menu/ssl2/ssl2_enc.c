#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004EAD18 */
typedef struct {
    u8 pad0[0x44];
    u32 read_length;
    u8 pad48[4];
    u32 write_length;
    u8 pad50[0xC];
    u8 *data;
} Ssl2State_004EAD18;
typedef struct {
    u8 pad0[0x50];
    Ssl2State_004EAD18 *ssl2;
    u8 pad54[0x1C];
    void *read_cipher;
    u8 pad74[8];
    void *write_cipher;
} SslConnection_004EAD18;
extern u32 evp_cipher_ctx_block_size(void *);
extern void method_call_finish_b(void *, u8 *, u8 *, s32);

/* ssl2_enc: Transform the current SSL 2 record in place if a cipher is active. Use the write
 * state for send and the read state otherwise. */
void ssl2_enc(SslConnection_004EAD18 *ssl, s32 send) {
    void *ctx;
    unsigned long length;

    if (send) {
        ctx = ssl->write_cipher;
        length = ssl->ssl2->write_length;
    } else {
        ctx = ssl->read_cipher;
        length = ssl->ssl2->read_length;
    }
    if (ctx == 0) {
        return;
    }
    if (evp_cipher_ctx_block_size(ctx) == 8) {
        length = (length + 7) / 8 * 8;
    }
    method_call_finish_b(ctx, ssl->ssl2->data, ssl->ssl2->data, length);
}
/* localdecomp:end func_L39_004EAD18 */

/* localdecomp:start func_L39_004EADC0 */
typedef struct {
    u8 pad0[0x48];
    s32 read_length;
    s32 pad4C;
    s32 write_length;
    s32 read_data;
    s32 write_data;
    u8 pad5C[0x64 - 0x5C];
    s32 read_secret;
    s32 write_secret;
    u8 pad6C[0xD8 - 0x6C];
    u64 read_sequence;
    u64 write_sequence;
} Ssl2MacState;

typedef struct {
    u8 pad0[0x50];
    Ssl2MacState *s2;
    u8 pad54[0x6C - 0x54];
    void *read_ctx;
    void *enc;
    void *pad74;
    void *write_ctx;
} Ssl2MacConnection;

extern s32 evp_digest_init(void *, void *);
extern s32 evp_cipher_ctx_key_length(void *);
extern void evp_digest_update(void *, void *, s32);
extern void evp_digest_final(void *, void *, void *);

/* ssl2_mac: Hash the selected secret, record data and four-byte sequence number into md. Use the
 * write side of ssl for send. */
void ssl2_mac(Ssl2MacConnection *ssl, u8 *md, s32 send) {
    void *digest;
    u8 sequence[4], *cursor, *secret, *data;
    u64 number;
    u32 length;

    if (send) {
        digest = ssl->write_ctx;
        number = ssl->s2->write_sequence;
        secret = (u8 *)ssl->s2->write_secret;
        length = ssl->s2->write_length;
        data = (u8 *)ssl->s2->write_data;
    } else {
        digest = ssl->read_ctx;
        number = ssl->s2->read_sequence;
        secret = (u8 *)ssl->s2->read_secret;
        length = ssl->s2->read_length;
        data = (u8 *)ssl->s2->read_data;
    }
    cursor = sequence;
    *(cursor++) = (u8)((number >> 24) & 0xff);
    *(cursor++) = (u8)((number >> 16) & 0xff);
    *(cursor++) = (u8)((number >> 8) & 0xff);
    *(cursor++) = (u8)(number & 0xff);
    evp_digest_init(digest, 0);
    evp_digest_update(digest, secret, evp_cipher_ctx_key_length(ssl->enc));
    evp_digest_update(digest, data, length);
    evp_digest_update(digest, sequence, 4);
    evp_digest_final(digest, md, 0);
}
/* localdecomp:end func_L39_004EADC0 */

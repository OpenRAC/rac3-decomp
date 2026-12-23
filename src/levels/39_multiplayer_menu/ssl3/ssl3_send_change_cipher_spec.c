#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EB0B0 */
typedef struct {
    s32 pad0;
    u8 *data;
} SslBuffer;

typedef struct {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[8];
    SslBuffer *init_buf;
    s32 init_num;
    s32 init_off;
} SslConnection;

extern s32 ssl3_do_write(void *, s32);

/* ssl3_send_change_cipher_spec: Prepare the single byte 1 in build_state and write the
 * ChangeCipherSpec record, resuming from write_state. */
void ssl3_send_change_cipher_spec(SslConnection *ssl, s32 build_state, s32 write_state) {
    if (ssl->state == build_state) {
        *ssl->init_buf->data = 1;
        ssl->init_num = 1;
        ssl->state = write_state;
        ssl->init_off = 0;
    }
    ssl3_do_write(ssl, 0x14);
}
/* localdecomp:end func_L39_004EB0B0 */

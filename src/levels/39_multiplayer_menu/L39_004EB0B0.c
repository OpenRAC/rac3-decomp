#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EB0B0 */
typedef struct {
    s32 pad0;
    u8 *data;
} Ssl3SendChangeCipherSpecView_004EB0B0;

typedef struct {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[8];
    Ssl3SendChangeCipherSpecView_004EB0B0 *init_buf;
    s32 init_num;
    s32 init_off;
} Ssl3SendChangeCipherSpecView2_004EB0B0;

extern s32 func_L39_004CA180(void *, s32);

/* ssl3_send_change_cipher_spec: Prepare the single byte 1 in build_state and write the
 * ChangeCipherSpec record, resuming from write_state. */
void func_L39_004EB0B0(Ssl3SendChangeCipherSpecView2_004EB0B0 *ssl, s32 build_state, s32 write_state) {
    if (ssl->state == build_state) {
        *ssl->init_buf->data = 1;
        ssl->init_num = 1;
        ssl->state = write_state;
        ssl->init_off = 0;
    }
    func_L39_004CA180(ssl, 0x14);
}
/* localdecomp:end func_L39_004EB0B0 */

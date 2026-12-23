#include "common.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void func_L39_004EACC8_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void func_L39_004EACD8_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void func_L39_004EACE8_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EC768 */
extern s32 func_L39_004BC2B8(void);
extern s32 D_L39_0046D42C __attribute__((section(".data")));
extern u8 D_L39_00477848[];

/* ssl_get_ex_data_x509_store_ctx_idx: Reserve the certificate verification slot used to recover
 * the SSL connection. Return its cached index or the allocation result. */
s32 func_L39_004EC768(void) {
    s32 index = D_L39_0046D42C;

    if (index < 0) {
        index = ((s32 (*)(s32, void *, s32, s32, s32))func_L39_004BC2B8)(0, D_L39_00477848, 0, 0, 0);
        D_L39_0046D42C = index;
    }
    return index;
}
/* localdecomp:end func_L39_004EC768 */

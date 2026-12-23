#include "common.h"
#include "names/levels/level_39.h"

typedef struct S_00504410 {
    u8 pad[0x20];
    u8 *f20;
    void (*f24)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} S_00504410;

/* localdecomp:start func_L39_00504B50 */
extern s32 EVP_EncryptInit(void);
extern s32 EVP_DecryptInit(void);

/* from rac4-decomp's func_L00_00540960, renamed */
/* EVP_CipherInit: Starts encryption or decryption: enc below 0 means keep the mode stored in the context (+4); a non-zero mode calls EVP_EncryptInit, zero calls EVP_DecryptInit.
 * Parameters: arg0 the context, arg1 the cipher, arg2 the key, arg3 the IV, arg4 the mode. */
void EVP_CipherInit(s32 *ctx, s32 cipher, s32 key, s32 iv, s32 enc) {
    if (enc < 0) {
        enc = ctx[1];
    }
    if (enc != 0) {
        EVP_EncryptInit();
    } else {
        EVP_DecryptInit();
    }
}
/* localdecomp:end func_L39_00504B50 */

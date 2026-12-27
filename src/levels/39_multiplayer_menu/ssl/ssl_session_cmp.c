#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ssl/ssl_session_cmp.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EC830 */
extern s32 mp_memcmp(void *, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
} SslSessionCmpLeft;

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
} SslSessionCmpRight;



/*
 * Compare session versions, ID lengths and ID bytes. Return zero for a matching cache key and
 * nonzero otherwise.
 */
s32 ssl_session_cmp(u8 *left, u8 *right) {
    if (*(s32 *)left != *(s32 *)right || ((SslSessionCmpLeft *)left)->unk_44 != ((SslSessionCmpRight *)right)->unk_44) {
        return 1;
    }
    return mp_memcmp(left + 0x48, right + 0x48, ((SslSessionCmpLeft *)left)->unk_44);
}
/* localdecomp:end func_L39_004EC830 */

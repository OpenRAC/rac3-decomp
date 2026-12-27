#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_004E5210.c, which this file was cut from */
void rsa_set_sign_callback_004EACC8(s32 a0) __asm__("func_L39_004EACC8");
void rsa_set_octet_sign_callback_004EACD8(s32 a0) __asm__("func_L39_004EACD8");
void rsa_set_verify_callback_004EACE8(s32 a0) __asm__("func_L39_004EACE8");

/* localdecomp:start func_L39_004EC800 */
/* Return the first four session ID bytes as a little-endian cache hash. */
unsigned long ssl_session_hash(struct SslSessionHashRecord *session) {
    return (unsigned long)session->unk_48 | (u32)(session->unk_49 << 8) | ((unsigned long)session->unk_4A << 16) | ((unsigned long)session->unk_4B << 24);
}
/* localdecomp:end func_L39_004EC800 */

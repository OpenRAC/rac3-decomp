#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004C24C8 */
extern void *CRYPTO_malloc(s32);
extern void mp_memset(void *, s32, s32);
extern s32 evp_md_ctx_new(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);

typedef struct SslConnection SslConnection;
typedef struct {
    s32 version;
    s32 create;
    void (*clear)(SslConnection *);
} SslMethod;
struct SslConnection {
    u8 pad0[8];
    SslMethod *vt;
    u8 padC[0x48];
    u8 *ssl3;
};

/* Allocate SSLv3 state and both handshake digests for ssl. Return 1 on success or zero. */
s32 ssl3_new(SslConnection *ssl) {
    struct CryptoAttrsNewAttrs *state = CRYPTO_malloc(0x198);

    if (state == 0 || (mp_memset(state, 0, 0x198), (state->unk_F8 = evp_md_ctx_new()) == 0)) {
        ERR_put_error(0x14, 0x93, 0x21, 0, 0);
        return 0;
    }
    do {
        if ((state->unk_FC = evp_md_ctx_new()) != 0) {
            ssl->ssl3 = state;
            ssl->vt->clear(ssl);
            return 1;
        }
        ERR_put_error(0x14, 0x93, 0x21, 0, 0);
        return 0;
    } while (0);
}
/* localdecomp:end func_L39_004C24C8 */

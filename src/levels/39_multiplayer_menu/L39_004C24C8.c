#include "common.h"

/* localdecomp:start func_L39_004C24C8 */
extern void *func_L39_004BEED8(s32);
extern void func_0011D534(void *, s32, s32);
extern s32 func_L39_004DE940(void);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

typedef struct Ssl3NewView_004C24C8 Ssl3NewView_004C24C8;
typedef struct {
    s32 version;
    s32 create;
    void (*clear)(Ssl3NewView_004C24C8 *);
} Ssl3NewView2_004C24C8;
struct Ssl3NewView_004C24C8 {
    u8 pad0[8];
    Ssl3NewView2_004C24C8 *vt;
    u8 padC[0x48];
    u8 *ssl3;
};

/* ssl3_new: Allocate SSLv3 state and both handshake digests for ssl. Return 1 on success or
 * zero. */
s32 func_L39_004C24C8(Ssl3NewView_004C24C8 *ssl) {
    u8 *state = func_L39_004BEED8(0x198);

    if (state == 0 || (func_0011D534(state, 0, 0x198), (*(s32 *)(state + 0xF8) = func_L39_004DE940()) == 0)) {
        func_L39_004BC6C8(0x14, 0x93, 0x21, 0, 0);
        return 0;
    }
    do {
        if ((*(s32 *)(state + 0xFC) = func_L39_004DE940()) != 0) {
            ssl->ssl3 = state;
            ssl->vt->clear(ssl);
            return 1;
        }
        func_L39_004BC6C8(0x14, 0x93, 0x21, 0, 0);
        return 0;
    } while (0);
}
/* localdecomp:end func_L39_004C24C8 */

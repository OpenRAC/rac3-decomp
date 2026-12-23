#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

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

/* localdecomp:start func_L39_00504528 */
extern void *mp_memset(void *, s32, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *CRYPTO_malloc(s32);

/* EVP_ENCODE_CTX_new: Allocates a zeroed 0x60-byte base64 encoder/decoder context (num, length, 80 bytes of line data, line number, expect-newline flag).
 * Returns it, or 0 when out of memory (ERR reason 0x21). */
void *func_L39_00504528(void) {
    void *p = CRYPTO_malloc(0x60);
    if (p == 0) {
        ERR_put_error(6, 0x72, 0x21, 0, 0);
        return 0;
    }
    mp_memset(p, 0, 0x60);
    return p;
}
/* localdecomp:end func_L39_00504528 */

/* localdecomp:start func_L39_00504588 */
extern void CRYPTO_free(void *);

/* EVP_ENCODE_CTX_free: Frees a base64 context.
 * Parameter p is the context. */
void func_L39_00504588(void *ctx) {
    CRYPTO_free(ctx);
}
/* localdecomp:end func_L39_00504588 */

LINKER_REMNANT("asm/levels", func_L39_00504590);

LINKER_REMNANT("asm/levels", func_L39_00504598);

LINKER_REMNANT("asm/levels", func_L39_005045A0);

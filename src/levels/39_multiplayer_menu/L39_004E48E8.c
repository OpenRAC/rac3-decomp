#include "common.h"

/* localdecomp:start func_L39_004E48E8 */
extern void *func_L39_004BEED8(s32);
extern void *func_L39_004BEF00(void *, s32, s32);
typedef struct { s32 pad0; s32 pad4; s32 cap; void *data; } CryptoAttrsReserveView_004E48E8;
/* crypto_attrs_reserve: Ensure space in attrs for count pointers. Return zero on success or 1 on
 * allocation failure. */
s32 func_L39_004E48E8(CryptoAttrsReserveView_004E48E8 *attrs, s32 count) {
    void *items;
    if (count <= attrs->cap || count <= 0) {
        return 0;
    }
    if (attrs->data == 0) {
        items = func_L39_004BEED8(count * 4);
    } else {
        items = func_L39_004BEF00(attrs->data, count * 4, attrs->cap * 4);
    }
    if (items == 0) return 1;
    attrs->data = items;
    attrs->cap = count;
    return 0;
}
/* localdecomp:end func_L39_004E48E8 */

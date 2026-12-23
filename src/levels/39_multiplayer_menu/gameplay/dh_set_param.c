#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004DD340 */
typedef struct DhParamsHandleView {
    char _p0[0x4];
    s32 params;
} DhParamsHandleView;
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);

/* dh_set_param: Store length bytes of data for DH parameter id in group 0x12. Return the store
 * status. */
s32 dh_set_param(void *dh, s32 id, void *data, s32 length) {
    return crypto_attrs_set(((DhParamsHandleView *)dh)->params, 0x12, id, 2, (s32)data, length, 0x12);
}
/* localdecomp:end func_L39_004DD340 */

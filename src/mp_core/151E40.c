#include "common.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00151E40(s32 index, u8 *key);
/* --- end of declarations from other files --- */

extern KeyStore *D_001A1DDC;
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00151E00(const u32 *);

/* localdecomp:start func_00151E40 */
s32 func_00151E40(s32 index, u8 *key) {
    s32 status = 0;

    if (index == (s32)0x80000000) {
        if (func_00151E00(D_001A1DDC->primary)) {
            status = -3;
        }
        if (key) {
            func_0011D380(key, D_001A1DDC->primary, 64);
        }
    } else if (index == -1) {
        if (func_00151E00(D_001A1DDC->peer)) {
            status = -3;
        }
        if (key) {
            func_0011D380(key, D_001A1DDC->peer, 64);
        }
    } else {
        if (func_00151E00(D_001A1DDC->secondary)) {
            status = -3;
        }
        if (key) {
            func_0011D380(key, D_001A1DDC->secondary, 64);
        }
    }
    if (key && status) {
        func_0011D534(key, 0, 64);
    }
    return status;
}
/* localdecomp:end func_00151E40 */

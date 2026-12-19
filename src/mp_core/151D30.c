#include "common.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern KeyStore *D_001A1DDC;
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00151D30 */
void func_00151D30(s32 index, const void *key) {
    if (index == -1) {
        if (key) {
            func_0011D380(D_001A1DDC->peer, key, sizeof(D_001A1DDC->peer));
        } else {
            func_0011D534(D_001A1DDC->peer, 0, sizeof(D_001A1DDC->peer));
        }
    } else if (index == (s32)0x80000000) {
        if (key) {
            func_0011D380(D_001A1DDC->primary, key, sizeof(D_001A1DDC->primary));
        } else {
            func_0011D534(D_001A1DDC->primary, 0, sizeof(D_001A1DDC->primary));
        }
    } else {
        if (key) {
            func_0011D380(D_001A1DDC->secondary, key, sizeof(D_001A1DDC->secondary));
        } else {
            func_0011D534(D_001A1DDC->secondary, 0, sizeof(D_001A1DDC->secondary));
        }
    }
}
/* localdecomp:end func_00151D30 */

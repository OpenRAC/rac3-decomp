#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00160F28 */
void func_00160F28(AddressRecord *record, u32 address) {
    func_0011D534(record, 0, sizeof(*record));
    record->type = 0;
    record->address[0] = address >> 24;
    record->address[1] = address >> 16;
    record->address[2] = address >> 8;
    record->address[3] = address;
}
/* localdecomp:end func_00160F28 */

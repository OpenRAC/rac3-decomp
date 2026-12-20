#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00167978();
/* --- end of declarations from other files --- */

typedef struct {
    u8 data[12];
} AddressBytes;

extern u8 *func_00162610(u8 *);

/* localdecomp:start func_00167978 */
s32 func_00167978(DmeBlock *handle, AddressBytes *out) {
    if (handle && handle->size) {
        const AddressBytes *src = (const AddressBytes *)func_00162610((u8 *)handle);
        *out = *src;
        return 0;
    }
    return 10;
}
/* localdecomp:end func_00167978 */

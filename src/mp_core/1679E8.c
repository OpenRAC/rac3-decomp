#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_00167A98(u8 *, const PacketAddress *);
/* --- end of declarations from other files --- */

extern u8 *func_00162610(u8 *record);

/* localdecomp:start func_001679E8 */
s32 func_001679E8(u8 *record, const PacketAddress *address) {
    if (!record) {
        return 1;
    }
    __builtin_memcpy(func_00162610(record), address, sizeof(*address));
    return 0;
}
/* localdecomp:end func_001679E8 */

/* localdecomp:start func_00167A40 */
s32 func_00167A40(u8 *record, PacketAddress *address) {
    if (!record) {
        return 1;
    }
    __builtin_memcpy(address, func_00162610(record) + 12, sizeof(*address));
    return 0;
}
/* localdecomp:end func_00167A40 */

/* localdecomp:start func_00167A98 */
s32 func_00167A98(u8 *record, const PacketAddress *address) {
    if (!record) {
        return 1;
    }
    __builtin_memcpy(func_00162610(record) + 12, address, sizeof(*address));
    return 0;
}
/* localdecomp:end func_00167A98 */

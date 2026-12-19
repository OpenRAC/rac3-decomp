#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00126160(s32, ThreadStatus *);
extern void *func_0011D534(void *, s32, u32);
typedef struct { u32 words[7]; } SifTransfer;
extern s32 func_001522A8(DmeBuffer *, u32, u16);
extern void func_001264E0(s32);
extern void func_00129970(SifTransfer *, void *, void *, s32, s32);

/* localdecomp:start func_0016A030 */
s32 func_0016A030(s32 *outCount) {
    ThreadStatus entry;
    s32 i;
    s32 count = 0;

    if (outCount == 0) {
        return 2;
    }

    *outCount = 0;
    for (i = 0; i < 256; i++) {
        if (func_00126160(i, &entry) == -1)
            continue;
        if (entry.status != 0)
            continue;
        if (entry.field18 != 0 || entry.field0C != 0)
            count++;
    }
    *outCount = count;
    return 0;
}
/* localdecomp:end func_0016A030 */

/* localdecomp:start func_0016A0C8 */
s32 func_0016A0C8(s32 handle, ThreadStatus *output, u32 capacity, u32 *written) {
    ThreadStatus record;
    s32 status;

    if (!written) {
        return 2;
    }
    *written = 0;
    if (!output) {
        return 2;
    }
    if (capacity < sizeof(ThreadStatus)) {
        return 2;
    }

    func_0011D534(&record, 0, sizeof(ThreadStatus));
    status = func_00126160(handle, &record);
    if (status != -1) {
        *output = record;
        *written = sizeof(ThreadStatus);
    }
    return 0;
}
/* localdecomp:end func_0016A0C8 */

/* localdecomp:start func_0016A1B0 */
s32 func_0016A1B0(void *context, s32 index, DmeBuffer *entry) {
    SifTransfer request;

    if (entry == 0) {
        return 4;
    }
    if (func_001522A8(entry, index, 0x40) != 0) {
        return 3;
    }
    if (entry->data == 0) {
        return 3;
    }

    func_0011D534(&request, 0, sizeof(request));
    func_001264E0(0);
    func_00129970(&request, context, entry->data, index, 0);
    func_001264E0(0);
    return 0;
}
/* localdecomp:end func_0016A1B0 */

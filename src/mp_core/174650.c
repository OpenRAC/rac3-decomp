#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef void (*StreamHandler_174650)(s32 client, s32 index, u8 *data, s32 length);

typedef struct {
    u8 pad00[0xD8];
    u32 count;
    u8 padDC[0xF550 - 0xDC];
    StreamHandler_174650 first[16];
    StreamHandler_174650 second[16];
    StreamHandler_174650 third[16];
} Session_174650;

extern Session_174650 *D_001A1B70;

/* localdecomp:start func_00174650 */
/* Adds a set of three stream handlers to the session; its index goes to *out. */
s32 func_00174650(s32 *out, StreamHandler_174650 first, StreamHandler_174650 second, StreamHandler_174650 third) {
    Session_174650 *session;
    s32 index;

    if (D_001A1B70->count >= 0x10) {
        return 0x16;
    }
    if (out == 0) {
        return 0x17;
    }
    *out = -1;
    session = D_001A1B70;
    index = session->count;
    *out = index;
    session->first[index] = first;
    session->second[index] = second;
    session->third[index] = third;
    D_001A1B70->count++;
    return 0;
}
/* localdecomp:end func_00174650 */

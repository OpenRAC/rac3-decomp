#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001729D8(s8 channel, DmeConnection *session, u32 type, u32 code, s32 size, void *data, DmeRecipients *recipients);
/* --- end of declarations from other files --- */

extern ClientInfo *func_0014A490(DmeConnection *, s32);
extern s32 func_0014CB98(s8, DmeConnection *, s32, s32, s32, s32, void *);

/* localdecomp:start func_001729D8 */
s32 func_001729D8(s8 channel, DmeConnection *session, u32 type, u32 code, s32 size, void *data, DmeRecipients *recipients) {
    s32 result = 0;
    s32 i;

    if (type > 5) {
        return 23;
    }
    if (code > 255) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (data == 0) {
        return 23;
    }
    if (session == 0) {
        return 23;
    }
    if (session->state == 4) {
        return 15;
    }

    if (recipients->last >= 0) {
        i = recipients->first;
        while (i <= recipients->last) {
            if (i != session->index) {
                if (func_0014A490(session, i)) {
                    if (((s8)recipients->bits[i >> 3] >> (i & 7)) & 1) {
                        if (func_0014CB98(channel, session, i, type, code, size, data) != 0)
                            result = 13;
                    }
                }
            }
            ++i;
        }
    }
    return result;
}
/* localdecomp:end func_001729D8 */

#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[8];
    s32 status;
    u8 pad0c[8];
    s32 value;
} ResultData;
typedef struct {
    u8 pad0[0x18];
    ResultData *data;
} ResultNode;
typedef struct {
    u8 pad0[0x2C];
    ResultNode *result;
} ResultOwner;

/* localdecomp:start func_00149C48 */
s32 func_00149C48(ResultOwner *owner, s32 *out) {
    s32 status = 0;

    *out = 0;
    if (owner->result) {
        ResultData *data = owner->result->data;

        status = data->status;
        if (!status) {
            *out = data->value;
        }
    }
    return status;
}
/* localdecomp:end func_00149C48 */

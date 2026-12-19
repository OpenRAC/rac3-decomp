#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001634E0();
/* --- end of declarations from other files --- */

typedef struct {
    s32 state;
    s32 count;
    s32 flags;
} PeerStateWords;
typedef struct {
    u8 pad[0x184];
    PeerStateWords *state;
} PeerReset;
extern void func_00164700(DmeService *, s32 *, s32 *);

/* localdecomp:start func_001634E0 */
s32 func_001634E0(PeerReset *ctx, s32 *out) {
    s32 status = 0;
    s32 detail = -2;
    PeerStateWords *state;

    if (!out) {
        return 2;
    }
    *out = -2;
    if (!ctx) {
        return 2;
    }
    func_00164700((DmeService *)ctx, &status, &detail);
    if (status) {
        return 9;
    }
    state = ctx->state;
    *out = 0;
    state->state = 7;
    state->count = 0;
    state->flags = 0;
    return 0;
}
/* localdecomp:end func_001634E0 */

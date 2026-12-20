#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00168CE0();
/* --- end of declarations from other files --- */

typedef struct {
    s32 state;
    u8 pad04[12];
    DmeWriteCursor in;
    DmeWriteCursor out;
} PeerQueue;

extern void func_00161F20(DmeWriteCursor *);

/* localdecomp:start func_00168CE0 */
s32 func_00168CE0(PeerQueue *queue) {
    if (!queue) {
        return 3;
    }
    if (queue->state != 4) {
        queue->state = 1;
        func_00161F20(&queue->in);
        func_00161F20(&queue->out);
    }
    return 0;
}
/* localdecomp:end func_00168CE0 */

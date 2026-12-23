#include "common.h"

typedef struct Node_0066C470 {
    s32 f00;
    u8 pad[124];
} Node_0066C470;

/* localdecomp:start func_L39_0066C470 */
extern Node_0066C470 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, void *, s32, void *, Node_0066C470 *);
extern s32 D_001A5DF8[];

/* Queues a destroy message (type 2) for a UID. */
void func_L39_0066C470(void *uid) {
    Node_0066C470 *msg;

    msg = func_L39_0066C2B8();
    if (msg != 0) {
        msg->f00 = func_L39_0066C280(2, uid, D_001A5DF8[0], uid, msg);
    }
}
/* localdecomp:end func_L39_0066C470 */

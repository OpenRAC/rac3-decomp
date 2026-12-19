#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00178538();
/* --- end of declarations from other files --- */

extern s32 func_001521C0(void *);
typedef struct {
    u8 pad0[0x24];
    void (*release)(void *);
    u8 pad28[0x14];
    void *context;
} ReleaseNode;

/* localdecomp:start func_00178538 */
void func_00178538(ReleaseNode *node) {
    if (node) {
        if (node->release) {
            node->release(node->context);
        }
        func_001521C0(&node);
    }
}
/* localdecomp:end func_00178538 */

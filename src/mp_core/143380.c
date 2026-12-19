#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00143380);

/* localdecomp:start func_00143388 */
typedef struct {
    void *func;
    void *arg;
    void *gp;
} Handler_00143388;

typedef struct {
    u8 pad00[0xC];
    Handler_00143388 handlers[1];
} HandlerTable_00143388;

typedef struct {
    u8 pad00[0x40];
    HandlerTable_00143388 *table;
} HandlerOwner_00143388;

void *func_00143388(HandlerOwner_00143388 *owner, s32 index, void *func, void *arg) {
    HandlerTable_00143388 *table = owner->table;
    void *old = table->handlers[index].func;
    void *gp;

    table->handlers[index].func = func;
    table->handlers[index].arg = arg;
    /* The handler keeps the caller's $gp. */
    __asm__ __volatile__("move %0, $gp" : "=r"(gp));
    table->handlers[index].gp = gp;
    return old;
}
/* localdecomp:end func_00143388 */
LINKER_REMNANT("asm/mp_core/remnants", func_001433C0);

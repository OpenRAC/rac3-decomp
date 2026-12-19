#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
/* --- end of declarations from other files --- */

typedef void (*Handler)(void *, u8);
typedef struct { u8 pad[0xF590]; Handler handlers[16]; Handler completion[16]; } Manager;
extern Manager *D_001A1B70;
extern ObjectSlot *func_0016F130(u32);
extern s32 func_0016F1E0(s32 *, DmeConnection *);
extern void func_0014C228(void *);
extern s32 func_00151638(DmeRing *);

/* localdecomp:start func_00173BF0 */
s32 func_00173BF0(DmeConnection *message, s32 unused, void *context, u8 *id) {
    s32 value = 0x100;
    ObjectSlot *entry;
    Handler handler;

    if (!message) {
        return -1;
    }
    entry = func_0016F130(*id);
    if (!entry) {
        return 1;
    }
    if (entry->state == 2) {
        handler = D_001A1B70->handlers[entry->type];
        if (handler)
            handler(context, *id);
        func_0016F1E0(&value, message);
        if (message->index == value && entry->enabled && D_001A1B70->completion[entry->type]) {
            entry->active = 1;
        } else {
            entry->state = 1;
            if (entry->allocated) {
                func_0014C228(&entry->destination);
                func_00151638(&entry->buffer);
                entry->destination = 0;
                entry->size = 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end func_00173BF0 */

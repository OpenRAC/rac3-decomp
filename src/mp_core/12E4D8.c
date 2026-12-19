#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct Alarm_12E4D8 {
    struct Alarm_12E4D8 *next;
    volatile s32 id;
    void *handler;
    void *arg;
} Alarm_12E4D8;
extern Alarm_12E4D8 *D_001CA5C0;
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
extern s32 func_0012DE88();

/* localdecomp:start func_0012E4D8 */
s32 func_0012E4D8(s32 id) {
    Alarm_12E4D8 *p;
    s32 intr;

    p = (Alarm_12E4D8 *)(((u32)id >> 8) << 4);
    intr = func_0012CD60();
    if (id < 0 || ((id ^ p->id) & 0xFF) != 0) {
        if (intr)
            func_0012CDB0();
        return 0x80008002;
    }
    func_0012DE88(p->id);
    p->next = D_001CA5C0;
    D_001CA5C0 = p;
    p->id = 0;
    if (intr)
        func_0012CDB0();
    return 0;
}
/* localdecomp:end func_0012E4D8 */

#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    void *value;
    s32 mode;
} LobbyEvent;

extern void *D_001A30DC;
extern s16 D_001A30E0;
extern void func_0017FCB0(void *);
extern LobbyEventCallback func_0017DDD8(void);
extern void *func_0017DDE8(void);

/* localdecomp:start func_0017DD30 */
void func_0017DD30(LobbyEvent *event) {
    if (event->mode == 1) {
        D_001A30DC = event->value;
        if (D_001A30E0 == 1) {
            func_0017FCB0(D_001A30DC);
        }
    } else {
        D_001A30DC = event->value;
    }

    if (func_0017DDD8() != 0) {
        func_0017DDD8()(D_001A30DC, func_0017DDE8());
    }
}
/* localdecomp:end func_0017DD30 */

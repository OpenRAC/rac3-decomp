#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0017DE10);
/* localdecomp:start func_0017DE30 */
/* The reply handlers a client registers when it connects to the lobby. The
 * callbacks arrive as integers: under type-based aliasing their loads do not
 * wait for the pointer stores, which is how PAL schedules them. */
typedef void (*LobbyCallback_0017DE30)(void *, void *);
typedef struct {
    s32 callback;
    void *context;
} LobbyHandler_0017DE30;

extern s16 D_001A30D8;
extern LobbyCallback_0017DE30 D_001EB570[124];
extern void *D_001EB380[124];
extern void func_0017DA68(s32 value);
extern s32 func_00182610(void);

s32 func_0017DE30(LobbyHandler_0017DE30 *handlers, s32 *result) {
    if (D_001A30D8 == 1) {
        *result = -1;
        return -19;
    }
    func_0017DA68(0);
    D_001EB570[27] = (LobbyCallback_0017DE30)handlers[0].callback;
    D_001EB380[27] = handlers[0].context;
    D_001EB570[73] = (LobbyCallback_0017DE30)handlers[1].callback;
    D_001EB380[73] = handlers[1].context;
    D_001EB570[31] = (LobbyCallback_0017DE30)handlers[2].callback;
    D_001EB380[31] = handlers[2].context;
    D_001EB570[0] = (LobbyCallback_0017DE30)handlers[3].callback;
    D_001EB380[0] = handlers[3].context;
    D_001EB570[52] = (LobbyCallback_0017DE30)handlers[4].callback;
    D_001EB380[52] = handlers[4].context;
    if (func_00182610() != 0) {
        *result = -1;
        return -1;
    }
    D_001A30D8 = 1;
    *result = 0;
    return 0;
}
/* localdecomp:end func_0017DE30 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017DF18);

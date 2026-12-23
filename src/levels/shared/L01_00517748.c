#include "common.h"

/* localdecomp:start func_L01_00517748 */
extern s32 func_L01_00517748();
extern s32 func_003E6DE8(void *);
extern void *func_003E6C08();
extern s32 func_003E6DE8();

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2E60;
extern S_3E2E60 D_L01_001E15E0;
extern s32 func_003E62C8();
/* Queues a screen to run next in the place currently being run on the GUI manager's page.
   Returns 1 when queued, else 0. */
s32 func_L01_00517748(s32 screen) {
    S_3E2E60 *manager;
    s32 result = 0;
    s32 page;
    if (D_L01_001E15E0.x4) manager = &D_L01_001E15E0;
    else manager = func_003E6C08(&D_L01_001E15E0);
    page = func_003E6DE8(manager);
    if (page) result = func_003E62C8(page, screen);
    return result;
}
/* localdecomp:end func_L01_00517748 */

LINKER_REMNANT("asm/levels", func_L01_005177B8);

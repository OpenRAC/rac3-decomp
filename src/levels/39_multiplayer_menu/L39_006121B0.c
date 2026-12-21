#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_006121B0;

/* localdecomp:start func_L39_006121B0 */
/*
 * gui_slot_release_mp: Releases a GUI slot on the multiplayer menu's manager (see gui_slot_release_mp): hands the
 * page the manager is on to func_L39_0060F298 with the slot number a. Returns 1 if there was a
 * page, else 0.
 */
extern S_006121B0 D_L39_0024CD50;
extern void *func_003E6C08();
extern s32 func_003E6DE8(void *);
extern s32 func_L39_0060F298(void *, s32);

s32 func_L39_006121B0(s32 slot) {
    s32 released;
    void *manager;
    s32 page;

    released = 0;
    if (D_L39_0024CD50.f4 != 0) {
        manager = &D_L39_0024CD50;
    } else {
        manager = func_003E6C08(&D_L39_0024CD50);
    }
    page = func_003E6DE8(manager);
    if (page != 0) {
        func_L39_0060F298(page, slot);
        released = 1;
    }
    return released;
}
/* localdecomp:end func_L39_006121B0 */

#include "common.h"

typedef struct { s32 a; s32 b; } S_5138B0;

/* localdecomp:start func_L01_00517830 */
extern S_5138B0 D_L01_001E15E0[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E6398(void *, s32);

/* Cancels the given screen place on the GUI manager's current page (flags it and drops its
   queued screen). Returns 1 when that place had a screen and was not already flagged. */
s32 func_L01_00517830(s32 place) {
    S_5138B0 *manager;
    s32 result = 0;
    s32 page;
    if (D_L01_001E15E0[0].b) manager = D_L01_001E15E0;
    else manager = func_003E6C08(D_L01_001E15E0);
    page = func_003E6DE8(manager);
    if (page) result = func_003E6398((void *)page, place);
    return result;
}
/* localdecomp:end func_L01_00517830 */

/* localdecomp:start func_L01_005178A0 */
extern S_5138B0 D_L01_001E15E0[];
extern void *func_003E6C08();
extern s32 func_003E6DE8();
extern s32 func_003E5CC0(s32);
/* Writes to place_out the screen place currently being run on the GUI manager's page. Returns 1
   when there is a page, else 0 and it is untouched. */
s32 func_L01_005178A0(s32 *place_out) {
    S_5138B0 *manager = D_L01_001E15E0;
    s32 page;
    s32 result = 0;
    { S_5138B0 *t; if (manager->b != 0) t = manager; else t = func_003E6C08(manager); page = func_003E6DE8(t); }
    if (page) { result = 1; *place_out = func_003E5CC0(page); }
    return result;
}
/* localdecomp:end func_L01_005178A0 */

LINKER_REMNANT("asm/levels", func_L01_00517910);

/* localdecomp:start func_L01_00517918 */
extern S_5138B0 D_L01_001E15E0[];
extern s32 func_L01_00517918();
extern s32 func_003E6DE8(void *);
extern void *func_003E6C08();
extern s32 func_003E6DE8();

typedef struct { s32 a; s32 b; } S_3E3040;
extern void func_003E5DC0(void *, s32);
/* Releases the reference held in a GUI slot (below 35) and runs the manager's cleanup passes.
   Returns 1 when the manager's page exists. */
s32 func_L01_00517918(s32 slot) {
    S_3E3040 *manager = ((S_3E3040 *)&D_L01_001E15E0);
    void *page;
    s32 result = 0;
    { S_3E3040 *t; if (manager->b != 0) t = manager; else t = func_003E6C08(); page = func_003E6DE8(t); }
    if (page) { func_003E5DC0(page, slot); result = 1; }
    return result;
}
/* localdecomp:end func_L01_00517918 */

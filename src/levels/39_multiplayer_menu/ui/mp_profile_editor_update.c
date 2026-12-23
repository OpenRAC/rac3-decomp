#include "common.h"

/* localdecomp:start func_L39_006B7DB0 */
extern s32 D_001DDA64_sda;

extern void func_L39_006B7340(s32);
extern void func_L39_006B7410(s32);
extern void func_L39_006B7490(s32);
extern s32 func_L39_006B7958(s32, s32 *);
extern void func_L39_006B7CD8(s32);
extern s32 func_L39_006B7D80(s32);

/* mp_profile_editor_update: (screen, event) Dispatch the load, edit, save and exit states.
 * Return the input handler's result or zero while waiting. */
s32 func_L39_006B7DB0(s32 screen, s32 event)
{
    s32 result = 0;

    /* States 0 to 2 prepare the record. State 3 edits it and 6 and 7 finish. */
    switch (D_001DDA64_sda) {
    case 0:
        func_L39_006B7340(screen);
        break;
    case 1:
        func_L39_006B7410(screen);
        break;
    case 2:
        func_L39_006B7490(screen);
        break;
    case 3:
        result = func_L39_006B7958(screen, &event);
        break;
    case 6:
        func_L39_006B7CD8(screen);
        break;
    case 7:
        result = func_L39_006B7D80(screen);
        break;
    case 4:
    case 5:
        break;
    }
    return result;
}
/* localdecomp:end func_L39_006B7DB0 */

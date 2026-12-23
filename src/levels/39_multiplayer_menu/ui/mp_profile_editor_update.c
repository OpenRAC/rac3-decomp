#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_profile_editor_update.h"

/* localdecomp:start func_L39_006B7DB0 */
extern s32 mp_profile_editor_state;

extern void mp_profile_editor_begin(s32);
extern void mp_profile_editor_request_load(s32);
extern void mp_profile_editor_finish_load(s32);
extern s32 mp_profile_editor_edit(s32, s32 *);
extern void mp_profile_editor_save(s32);
extern s32 mp_profile_editor_exit(s32);

/* mp_profile_editor_update: (screen, event) Dispatch the load, edit, save and exit states.
 * Return the input handler's result or zero while waiting. */
s32 mp_profile_editor_update(s32 screen, s32 event)
{
    s32 result = 0;

    /* States 0 to 2 prepare the record. State 3 edits it and 6 and 7 finish. */
    switch (mp_profile_editor_state) {
    case 0:
        mp_profile_editor_begin(screen);
        break;
    case 1:
        mp_profile_editor_request_load(screen);
        break;
    case 2:
        mp_profile_editor_finish_load(screen);
        break;
    case 3:
        result = mp_profile_editor_edit(screen, &event);
        break;
    case 6:
        mp_profile_editor_save(screen);
        break;
    case 7:
        result = mp_profile_editor_exit(screen);
        break;
    case 4:
    case 5:
        break;
    }
    return result;
}
/* localdecomp:end func_L39_006B7DB0 */

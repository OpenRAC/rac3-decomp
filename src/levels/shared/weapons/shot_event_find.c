#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_weapons.h"

/* declared by functions of L39_0066DF40.c, which this file was cut from */
extern struct ShotEventActiveList *shot_event_active_list;

/* localdecomp:start func_L39_0066E338 */

/* Returns the active shot event whose ID is id, or 0. */
struct ShotEventActiveList *shot_event_find(s32 id) {
    struct ShotEventActiveList *shot = ((struct ShotEventActiveList * *)&shot_event_active_list)[0];
    while (shot != 0) {
        if (shot->unk_58 == id) {
            return shot;
        }
        shot = shot->next;
    }
    return 0;
}
/* localdecomp:end func_L39_0066E338 */

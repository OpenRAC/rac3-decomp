#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0066DF40.c, which this file was cut from */
typedef struct ShotEventNode {
    u8 pad[32];
    struct ShotEventNode *prev;
    struct ShotEventNode *next;
} ShotEventNode;
extern ShotEventNode *shot_event_active_list;

/* localdecomp:start func_L39_0066E338 */
extern ShotEventNode *shot_event_active_list;
typedef struct ShotEvent { u8 pad[36]; struct ShotEvent *next; u8 pad2[48]; s32 id; } ShotEvent;

/* Returns the active shot event whose ID is id, or 0. */
ShotEvent *shot_event_find(s32 id) {
    ShotEvent *shot = ((ShotEvent * *)&shot_event_active_list)[0];
    while (shot != 0) {
        if (shot->id == id) {
            return shot;
        }
        shot = shot->next;
    }
    return 0;
}
/* localdecomp:end func_L39_0066E338 */

#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L19_003DF530 */
typedef struct {
    u8 pad0[0x156];
    s8 state;
} P_3DF530;

typedef struct {
    u8 pad0[0x70];
    P_3DF530 *params;
    u8 pad74[0x86 - 0x74];
    s16 busy;
} O_3DF530;


extern struct GameCameras game_cameras[];

/* from rac4-decomp's func_L00_0058E210 */
void teleport_camera_request_exit(s32 index) {
    struct GameCameras *entry = game_cameras + index;
    O_3DF530 *object = entry->object;
    if (object->busy == 0) {
        object->params->state = 4;
    }
}
/* localdecomp:end func_L19_003DF530 */

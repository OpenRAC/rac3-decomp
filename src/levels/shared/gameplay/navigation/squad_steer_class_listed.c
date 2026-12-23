#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct SquadOffsetVars {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} SquadOffsetVars;

/* localdecomp:start func_L39_00557E18 */
extern s32 squad_steer_classes;
/* Returns 1 if the value is one of the five words at `squad_steer_classes` (moby classes, going by the
   caller), else 0. */
s32 squad_steer_class_listed(s32 class_id) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if ((&squad_steer_classes)[i] == class_id) return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00557E18 */

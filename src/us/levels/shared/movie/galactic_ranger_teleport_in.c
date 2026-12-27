#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003CA050 */
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00437698(u8 *, s32, f32 *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x550];
    /* 0x550 */ u8 *unk_550;
} GalacticRangerTeleportInVars;


/* Spawns an effect from the moby's position with fixed parameters and colours, and a second one at
 * the point from the attached moby (vars+0x550) when set. */
void galactic_ranger_teleport_in_us(struct Moby *object) {
    GalacticRangerTeleportInVars *vars = object->pvar;
    f32 position[4];

    teleport_fade_start(object, &object->position, &object->rotation,
                       0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
    if (vars->unk_550 != 0) {
        func_L01_00437698(object, 0, position);
        teleport_fade_start(vars->unk_550, (u8 *)position, &object->rotation,
                           0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
    }
}
/* localdecomp:end func_L01_003CA050 */

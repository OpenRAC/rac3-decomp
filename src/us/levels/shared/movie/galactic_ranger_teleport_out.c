#include "common.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x68];
    u8 *vars;
} GalacticRangerTeleportMobyUs;

typedef struct {
    u8 pad0[0x491];
    u8 active;
    u8 pad492[0x550 - 0x492];
    u8 *child;
} GalacticRangerTeleportVarsUs;

/* localdecomp:start func_L01_003CA118 */
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Starts the same two-colour effect on the moby and on its child, sets the active flag in its vars,
 * and switches the moby to state 3. */
void galactic_ranger_teleport_out_us(GalacticRangerTeleportMobyUs *object) {
    GalacticRangerTeleportVarsUs *vars = (GalacticRangerTeleportVarsUs *)object->vars;
    teleport_fade_start((u8 *)object, (u8 *)object + 0x10, (u8 *)object + 0xF0,
                       1, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
    teleport_fade_start(vars->child, vars->child + 0x10, vars->child + 0xF0,
                       1, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
    vars->active = 1;
    moby_set_state(object, 3, -1);
}
/* localdecomp:end func_L01_003CA118 */

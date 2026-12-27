#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
extern f32 megaturret_gravity_us;
__asm__(".extern D_L01_001DCEF0, 4");
extern void projectile_gravity(void *, void *, f32);
extern s32 func_L01_003F8448(void *, void *, s32, void *, s32);
/* localdecomp:start func_L01_0032EA90 */
void megaturret_turret_sink_us(struct Moby *object) {
    vu0_q previous = *(vu0_q *)&object->position;
    struct MegaturretVars *vars = object->pvar;
    vec_add_ba(&object->position, &object->position, vars);
    projectile_gravity(&object->position, vars, megaturret_gravity_us * 0.000277777785f * 0.1f);
    if (func_L01_003F8448(&previous, &object->position, 16, object, 0)) object->state = 8;
}

/* localdecomp:end func_L01_0032EA90 */

#include "common.h"
#include "names/us/levels/level_05.h"
#include "pvars/daxx.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_0035EFA0 */
extern void func_L05_0043E4A0(u8 *, u8 *, f32, f32, f32, f32, s32);
extern f32 func_L05_00405B68(f32, f32);

/* Per-frame step of a moby: sets its scale from its class to half and eases its heading angle
 * toward the direction of a target point stored in its vars. */
void teleporting_shooter_face_target_us(struct Moby *object) {
    struct TeleportingShooterVars *vars = object->pvar;
    f32 direction;
    object->scale = object->pclass->scale * 0.5f;
    direction = func_L05_00405B68(vars->target_info.position.x - object->position.x,
                                   vars->target_info.position.y - object->position.y);
    {
        f32 scale = DEG_TO_RAD(0.5f) * NTSC_FRAME_TIME;
        func_L05_0043E4A0(&object->rotation.z, vars->rate, direction,
                           scale, scale, DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME, 0);
    }
}
/* localdecomp:end func_L05_0035EFA0 */

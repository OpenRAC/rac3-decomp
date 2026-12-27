#include "common.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_0034EBF8 */
void camera_end_current(s32, s32);
void camera_volume_remove(s32, s32);

/* Releases the hover vehicle's chase camera volume if it has one, otherwise ends the current
   scripted camera. */
void vehicle_camera_end(struct Moby *moby) {
    s32 volume;
    struct VehicleL24Vars *pvars;

    pvars = moby->pvar;
    volume = pvars->volume;
    if (volume != 0) {
        camera_volume_remove(0, volume);
        pvars->volume = 0;
        return;
    }
    camera_end_current(0, 3);
}
/* localdecomp:end func_L24_0034EBF8 */

/* localdecomp:start func_L24_0034EC40 */
#include "vu0.h"
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L24_001DD3D0, 4");
extern f32 museum_hover_scale;

/* Initializes the hover vehicle: joint hooks, health 100, scale, zero velocity and timers, then
   sets its first state. */
void vehicle_init(struct Moby *moby) {
    struct VehicleL24Vars *pvars = moby->pvar;
    joint_layer_hook(moby, 0, pvars->layer);
    joint_layer_hook(moby, 1, &pvars->layer[64]);
    pvars->damage.max_health = 100;
    pvars->damage.health = 100.0f;
    pvars->damage.life_state = 1;
    pvars->damage.look_distance = 0x1E;
    pvars->damage.look_height = 0x20;
    qzero(&pvars->direction);
    qzero(&pvars->unk_110);
    qzero(&pvars->unk_120);
    pvars->unk_144 = 0;
    pvars->unk_14C = 0;
    moby->scale = moby->pclass->scale * 0.1f * museum_hover_scale;
    pvars->unk_140 = 0;
    pvars->unk_148 = 0;
    pvars->last_z = moby->position.z;
    pvars->timer_166 = 0;
    pvars->timer_168 = 0;
    pvars->timer_16A = 0;
    pvars->target = 0;
    pvars->target_height = 0;
    pvars->unk_164 = 0;
    moby_set_state(moby, 0, 1);
}
/* localdecomp:end func_L24_0034EC40 */

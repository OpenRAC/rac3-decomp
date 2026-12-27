#include "common.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003C5DB0 */
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_tyhrranosis[];

/* Sets up the enemy data of a moby with 1 health and, when it is drawn and near the camera,
   probes the ground under it. */
void one_health_enemy_init(struct Moby *moby) {
    struct OneHealthEnemyVars *pvars;

    pvars = moby->pvar;
    pvars->life_state = 3;
    pvars->health = 1.0f;
    pvars->max_health = 1;
    pvars->unk_40 = 0;
    pvars->suckable = 0;
    pvars->riftable = 0;
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x1E;
        }
    }
    pvars->look_distance = 0x28;
    pvars->look_height = 0x60;
}
/* localdecomp:end func_L09_003C5DB0 */

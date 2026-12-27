#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/florana.h"


/* localdecomp:start func_L30_0034C300 */
extern struct Moby *moby_spawn(s32, s32);
extern float fast_atan2(float, float);
extern float vec_length_xy(char *);

/* Spawns a vid-comic shot (class 0x1614) at a position with the given velocity, shooter, two
   light colors and damage, facing the way it flies. Returns the moby, or 0 when no slot is free. */
struct Moby *vidcomic_shot_spawn(struct Moby *shooter, struct FloranaEnemyProjectileVars *velocity, char *position, s32 color_a, s32 color_b, float damage) {
    struct Moby *moby = moby_spawn(0x1614, 0x80);
    struct VidcomicShot2Vars *pvars;
    float horizontal;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        pvars = moby->pvar;
        moby->light = shooter->light;
        *(vu0_q *)&moby->position = *(vu0_q *)position;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        pvars->unk_10 = 200;
        pvars->unk_1C = -1;
        pvars->shooter = shooter;
        pvars->damage = damage;
        pvars->color_a = color_a;
        pvars->color_b = color_b;
        pvars->unk_28 = -1;
        pvars->unk_2C = 0;
        moby->rotation.z = fast_atan2(*(float *)velocity, velocity->from.y);
        horizontal = vec_length_xy(velocity);
        moby->rotation.y = -fast_atan2(horizontal, velocity->from.z);
    }
    return moby;
}
/* localdecomp:end func_L30_0034C300 */

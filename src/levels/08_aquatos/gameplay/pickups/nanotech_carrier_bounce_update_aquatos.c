#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L08_0034B508 */
#include "vu0.h"
extern struct CollResult coll_result;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void moby_remove(void *);

/* Updates a falling, bouncing moby that carries another moby along. It moves by the velocity at
   the start of its pvars, bounces off the world at 0.75 of the speed, then applies gravity and
   tumbles. It removes itself once it nearly stops after a bounce, when the carried moby (class
   0x326) is gone, or when it leaves the level bounds. */
void nanotech_carrier_bounce_update_aquatos(struct Moby *moby)
{
    struct NanotechCarrierBounceUpdateAquatosVars *pvars = moby->pvar;
    vu0_v4 next_pos;
    s32 hit;
    struct Moby *carried_moby;

    vec_add_ab(&next_pos, &moby->position, pvars);
    hit = coll_line(&moby->position, &next_pos, 0, pvars->unk_18, 0);
    if (hit == 0) {
        next_pos.z += 0.3f;
        hit = coll_sphere_push(&next_pos, 0, pvars->unk_18, 0.3f);
        next_pos.z -= 0.3f;
    } else {
        *(vu0_q *)&coll_result.corrected = *(vu0_q *)&coll_result.pos;
        coll_result.corrected.z += 0.3f;
    }
    if (hit != 0) {
        *(vu0_q *)&moby->position = *(vu0_q *)&coll_result.corrected;
        moby->position.z -= 0.3f;
        vec_reflect((f32 *)pvars, (f32 *)pvars, (f32 *)&coll_result.normal);
        vec_scale(pvars, pvars, 0.75f);
        if (vec_length(pvars) < 0.01f) {
            moby_remove(moby);
            return;
        }
    } else {
        moby->position = next_pos;
    }
    pvars->unk_00.z -= pvars->unk_10;
    moby->rotation.y = angle_add(moby->rotation.y, pvars->angle);
    carried_moby = &pvars->carried_moby->bsphere;
    if (carried_moby == 0 || carried_moby->oclass != 0x326 || carried_moby->state == 0xFE || carried_moby->state == 0xFD
        || moby->position.x < 2.0f || 1021.0f < moby->position.x
        || moby->position.y < 2.0f || 1021.0f < moby->position.y
        || moby->position.z < 2.0f || 1021.0f < moby->position.z) {
        moby_remove(moby);
    } else {
        carried_moby->position = moby->position;
        pvars->carried_moby->rotation = moby->rotation;
    }
}
/* localdecomp:end func_L08_0034B508 */

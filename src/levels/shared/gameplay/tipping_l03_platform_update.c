#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B0F10 */
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_facing_target(struct Moby *a0);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void tipping_platform_tilt(struct Moby *);

/* Update of a tipping platform (probably): on the first frame records its facing and a point
   ahead of it; afterwards it turns toward that point and tips under the hero. */
void tipping_l03_platform_update(struct Moby *moby) {
    struct TippingPlatformVars *vars;
    vu0_v4 to_target;
    f32 target_yaw;

    vars = moby->pvar;
    switch (moby->state) {
    case 0:
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        vars->unk_20 = moby->matrix[0];
        moby_set_facing_target(moby);
        if (moby->oclass == 0x1DD1) {
            moby->scale = moby->pclass->scale * 1.25f;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        vec_sub_ba(&to_target, &vars->unk_10, &moby->position);
        target_yaw = fast_atan2(to_target.x, to_target.y);
        angle_approach(&moby->rotation.z, target_yaw, vars, 0.0012566372f, 0.0025132743f, 0.14660767f, 0);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        tipping_platform_tilt(moby);
        break;
    }
}
/* localdecomp:end func_L03_003B0F10 */

/* localdecomp:start func_L03_003B1018 */
extern struct Hero hero;
extern f32 vec3_dot(void *, void *);
extern f32 spring_step_scalar(f32 *x, f32 *y, f32 a, f32 b, f32 c);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* While the hero stands on the moby, springs its pitch toward a tilt set by where he stands and
   carries him round with it; otherwise springs it back level. */
void tipping_platform_tilt(struct Moby *moby) {
    struct TippingPlatformVars *vars;
    vu0_v4 to_hero;
    vu0_v4 offset;
    f32 tilt;
    struct Hero *ratchet;

    ratchet = &hero;
    vars = moby->pvar;
    if (ratchet->ground_moby == moby && ratchet->ground_frames != 0) {
        vec_sub_ba(&to_hero, &ratchet->pos, &moby->position);
        tilt = vec3_dot(&to_hero, moby->matrix) * 0.34906584f;
        if (vars->unk_08 != 0 && tilt < 0.08726646f && -0.08726646f < tilt) {
            vars->unk_08 = 0;
            vars->velocity = (0.0f < tilt) ? 0.013962635f : -0.013962635f;
        }
        tilt = spring_step_scalar(&moby->rotation.y, &vars->velocity, tilt, 1.0f, 0.96f);
        vec_sub_ba(&offset, &hero.pos, &moby->position);
        vec_rotate_axis(&offset, &offset, &moby->matrix[1], tilt);
        vec_add_ba(&hero.pos, &offset, &moby->position);
    } else {
        spring_step_scalar(&moby->rotation.y, &vars->velocity, 0.0f, 1.0f, 0.96f);
        vars->unk_08 = 1;
    }
}
/* localdecomp:end func_L03_003B1018 */

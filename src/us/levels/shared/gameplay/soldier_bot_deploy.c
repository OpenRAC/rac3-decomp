#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "pvars/soldier_bot.h"

/* localdecomp:start func_L05_00359248 */

extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut_us(void *, s32, s32);

/* Places a moby and its linked moby at pos with a yaw of f12, copies flags from their classes, sets
 * speeds and scale to half, stores a2, then enters state 8 and cuts both to anim 0x11. */
void soldier_bot_deploy_us(struct Moby *self, vu0_q *pos, s32 a2, f32 f12) {
    f32 v[4] __attribute__((aligned(16)));
    struct SoldierBotVars *s;

    qzero(v);
    v[2] = f12;
    s = self->pvar;
    *(vu0_q *)&self->position = *pos;
    *(vu0_q *)&self->rotation = *(vu0_q *)v;
    mat3_from_euler_vu0_us(&self->matrix[0], v);
    *(vu0_q *)&s->torso->position = *pos;
    *(vu0_q *)&s->torso->rotation = *(vu0_q *)v;
    mat3_from_euler_vu0_us(s->torso->matrix, v);
    self->mode_flags &= 0xFFBE;
    self->mode_flags |= self->pclass->mode_flags & 0x1000;
    self->collision = self->pclass->collision;
    s->torso->mode_flags &= 0xFFBE;
    s->torso->mode_flags |= ((struct SoldierBotDeployRecord *)s->torso->pclass)->unk_44 & 0x1000;
    s->torso->collision = ((struct SoldierBotDeployRecord *)s->torso->pclass)->collision;
    s->torso->state = 0xC;
    s->torso->mode_flags &= 0xFFFD;
    s->torso->mode_flags &= 0xFFFB;
    s->grow = 0.5f;
    self->scale = self->pclass->scale * s->grow;
    s->torso->scale = ((struct SoldierBotDeployRecord *)s->torso->pclass)->unk_24 * s->grow;
    *(s32 *)&s->deployer = a2;
    vec_scale_us(&s->walker.velocity, &self->matrix[0], 0.06666667f);
    *(s32 *)&s->walker.ground_z = 0;
    s->walker.ground_moby = 0;
    s->walker.ground_surface = 0;
    s->walker.velocity.z = 0.033333335f;
    qzero(&s->walker.ground_normal);
    s->walker.ground_material = -1;
    moby_set_state(self, 8, 5);
    moby_anim_cut_us(self, 0x11, 1);
    moby_anim_cut_us(s->torso, 0x11, 1);
}
/* localdecomp:end func_L05_00359248 */

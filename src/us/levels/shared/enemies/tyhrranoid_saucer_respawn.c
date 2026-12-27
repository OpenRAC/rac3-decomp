#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L01_003A5730 */
#include "vu0.h"
/* Puts the saucer back at its start position and yaw, makes it visible and collidable again, and
   restarts it (following its entry path if it has one). */
void tyhrranoid_saucer_respawn_us(TyhrranoidSaucerUpdateView *obj) {
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
    struct Moby *m = (struct Moby *)obj;
    struct TyhrranoidSaucerVars *v = m->pvar;
    struct MobyClass *model;
    s32 value;
    v->damage.unk_2E = 0;
    v->damage.unk_30 = 0;
    v->damage.infected = 0;
    qzero(&m->rotation);
    model = m->pclass;
    m->scale = model->scale;
    m->position = v->point2;
    m->rotation.z = v->rotation_z;
    m->mode_flags &= 0xFFBE;
    m->mode_flags |= model->mode_flags & 0x1000;
    value = model->collision;
    m->mode_flags &= 0xFFFD;
    m->collision = value;
    if (m->cur_seq != 2) moby_anim_blend_us(obj, 2, 0, 10);
    moby_set_state(obj, 6, 3);
    if (v->map_path_index != -1) moby_set_state(obj, 8, -1);
}
/* localdecomp:end func_L01_003A5730 */

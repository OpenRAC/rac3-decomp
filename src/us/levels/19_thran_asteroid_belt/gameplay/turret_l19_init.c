#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"

#include "vu0.h"
extern void turret_l19_init_us(struct Moby *);
extern void moby_anim_cut_us(void *, s32, s32);

/* localdecomp:start func_L19_003CCD90 */
extern vu0_v4 D_L19_001E8E60_003CCD90;
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void joint_layer_hook(void *, s32, void *);

/* Initializes the moby's vars (small counters and constants), snaps it to a stored position if a
 * coll_line along its direction hits, then sets up an anim cut and two joint blocks via
 * `joint_layer_hook`. */
void turret_l19_init_us(struct Moby *obj) {
    struct TurretL19Vars *p = obj->pvar;
    vu0_v4 a;
    vu0_v4 b;

    p->damage.look_distance = 0xA;
    p->damage.look_height = 2;
    p->damage.aim_height = 0.3f;
    p->damage.life_state = 3;
    p->damage.hit_sound = 0;
    p->damage.suckable = 0;
    p->damage.riftable = 0;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 1;
        p->damage.health = 1.0f;
    }
    vec_add_ab(&a, &obj->position, &obj->matrix[2]);
    vec_scale_us(&b, &obj->matrix[2], -10.0f);
    vec_add_ab(&b, &b, &obj->position);
    if (coll_line_us(&a, &b, 0, obj, 0) != 0)
        *(vu0_v4 *)&obj->position = D_L19_001E8E60_003CCD90;
    p->unk_118 = 0;
    moby_anim_cut_us(obj, 2, 0);
    moby_point_position_us(obj, 1, &p->unk_130);
    vec_sub_ba(&p->unk_130, &p->unk_130, &obj->position);
    vec_scale_us(&p->unk_130, &obj->matrix[2], vec3_dot_us(&p->unk_130, &obj->matrix[2]));
    vec_add_ba(&p->unk_130, &p->unk_130, &obj->position);
    joint_layer_hook(obj, 2, &p->layer);
    joint_layer_hook(obj, 0, &p->layer.rotation);
}
/* localdecomp:end func_L19_003CCD90 */

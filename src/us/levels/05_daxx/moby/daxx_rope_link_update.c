#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "pvars/daxx.h"
#include "structs/daxx_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `tether_link_update` in src/levels/05_daxx/weapons/lobbed_l05_shot_update.c.
 * Constants changed from PAL to NTSC-U: 0.0004 -> 0.000277778.
 */
#include "vu0.h"
#include "structs/moby_types.h"
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L05_00361198 */
__asm__(".extern D_L05_001DDA68, 4");
__asm__(".extern D_L05_001DDA6C, 4");
__asm__(".extern D_L05_001DDA70, 4");
__asm__(".extern D_L05_001DDA74, 4");
extern f32 daxx_rope_link_length_us;
extern f32 daxx_rope_gravity_us;
extern f32 daxx_rope_start_stiffness_us;
extern f32 daxx_rope_end_stiffness_us;
void moby_links_init(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);


/* Updates a rope-like moby: follows or springs toward two linked mobys, then turns its pitch and
 * yaw toward the end moby using angle_add and angle_sub. */
void daxx_rope_link_update_us(struct Moby *o) {
    vu0_v4 t;
    vu0_v4 u;
    vu0_v4 w;
    struct DaxxRopeLinkVars *v;
    struct DaxxRopeLinkLinked *a;
    f32 d;
    f32 ang;

    moby_links_init(o);
    v = o->pvar;
    if (o->state != 1) {
        return;
    }
    if (v->unk_10 == 0) {
        a = v->linked_8;
        if ((*(u8 **)&a->bsphere[104])[0x10] == 1) {
            vec_set_length_us(&t, &a->matrix, daxx_rope_link_length_us);
            vec_add_ba(&o->position, (u8 *)v->linked_8 + 0x10, &t);
            d = vec_distance_xy_us(&o->position, (u8 *)v->linked_C + 0x10);
            ang = fast_atan2_us(d, ((struct Moby *)v->linked_C)->position.z - o->position.z);
            o->rotation.y = angle_add_us(o->rotation.y, angle_sub_us(-ang, o->rotation.y) * 0.1f);
            ang = fast_atan2_us(((struct Moby *)v->linked_C)->position.x - o->position.x,
                                ((struct Moby *)v->linked_C)->position.y - o->position.y);
            o->rotation.z = angle_add_us(o->rotation.z, angle_sub_us(ang, o->rotation.z) * 0.1f);
        } else {
            vec_sub_ba(&t, (u8 *)v->linked_C + 0x10, &o->position);
            vec_set_length_us(&t, &t, (vec_length_us(&t) - daxx_rope_link_length_us) * daxx_rope_end_stiffness_us);
            vec_sub_ba(&u, (u8 *)v->linked_8 + 0x10, &o->position);
            vec_set_length_us(&u, &u, (vec_length_us(&u) - daxx_rope_link_length_us) * daxx_rope_start_stiffness_us);
            vec_add_ba(&w, &t, &u);
            w.z -= daxx_rope_gravity_us * 0.000277777785f;
            vec_add_ab(&o->position, &o->position, &w);
            d = vec_distance_xy_us(&o->position, (u8 *)v->linked_C + 0x10);
            ang = fast_atan2_us(d, ((struct Moby *)v->linked_C)->position.z - o->position.z);
            o->rotation.y = angle_add_us(o->rotation.y, angle_sub_us(-ang, o->rotation.y) * 0.1f);
            ang = fast_atan2_us(((struct Moby *)v->linked_C)->position.x - o->position.x,
                                ((struct Moby *)v->linked_C)->position.y - o->position.y);
            o->rotation.z = angle_add_us(o->rotation.z, angle_sub_us(ang, o->rotation.z) * 0.1f);
        }
    } else {
        a = v->linked_C;
        if (a->oclass == 0x16C7) {
            vec_set_length_us(&t, &a->unk_D0, daxx_rope_link_length_us);
            vec_add_ba(&o->position, (u8 *)v->linked_C + 0x10, &t);
            o->rotation = ((struct Moby *)v->linked_C)->rotation;
            o->rotation.y = angle_add_us(o->rotation.y, DEG_TO_RAD(90.0f));
        }
        if (((struct TetherLinkLinked8 *)v->linked_8)->oclass == 0x16C7) {
            *(vu0_q *)&o->position = ((DaxxRopeLinkVarsLinked8 *)v->linked_8)->unk_10;
            *(vu0_q *)&o->rotation = ((DaxxRopeLinkVarsLinked8 *)v->linked_8)->unk_F0;
            o->rotation.z = angle_add_us(o->rotation.z, DEG_TO_RAD(90.0f));
        }
    }
}
/* localdecomp:end func_L05_00361198 */

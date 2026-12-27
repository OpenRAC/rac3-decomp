#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L39_005FF198 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);

/* Writes the up direction at a point into a2: the hero's body up while he is on a magnetic
   surface and that surface is still below the point, otherwise straight up (0, 0, 1). */
void gravity_up_mp(struct MpHero *ratchet, vu0_v4 *point, vu0_v4 *up) {
    vu0_v4 start;
    vu0_v4 end;

    if (ratchet != 0 && ratchet->magnet_mode != 0) {
        *up = ratchet->body_moby->matrix[2];
        vec_set_length(&start, up, 0.1f);
        vec_add_ba(&start, &start, point);
        vec_set_length(&end, up, -6.0f);
        vec_add_ba(&end, &end, point);
        if (coll_line(&start, &end, 2, 0, 0) != 0 && collision_hit_material() == 2) {
            return;
        }
    }
    __asm__ __volatile__(
        "vmr32.xyzw $vf1, $vf0\n"
        "sqc2 $vf1, 0(%0)\n"
        : : "r"(up) : "memory");
}
/* localdecomp:end func_L39_005FF198 */

/* localdecomp:start func_L39_005FF270 */
#include "vu0.h"


extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern struct CollResult coll_result;
extern vu0_q coll_hit_point_mp;
extern vu0_q coll_hit_position;
extern vu0_v4 coll_hit_normal;
extern void gravity_up_mp(struct MpHero *, vu0_v4 *, vu0_v4 *);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_reflect(f32 *, f32 *, f32 *);
extern s32 coll_sphere_push(f32, void *, s32, u8 *);


/* Moves a projectile's collision test one step and resolves any hit: returns 0 for no hit or an
   ignored moby class, 1 when it bounced off a steep surface or a type-5 moby, 2 when it came to
   rest. The hit moby, material and normal are written back into the record. */
s32 projectile_collide_step_mp(struct ProjectileCollideStepShot *shot, s32 a1)
{
    vu0_v4 up;
    vu0_v4 sweep_end;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 *pp;
    vu0_q q1, q2;
    s32 result = 0;
    s32 hit_kind;
    s32 i;
    struct MpHero *owner;
    f32 len;

    gravity_up_mp(mp_player_objects[a1], (vu0_v4 *)((u8 *)shot->moby + 0x10), &up);
    if (shot->unk_58 != 0) {
        vec_set_length(&sweep_end, (u8 *)shot->moby + 0xE0, shot->unk_5C);
        pp = &sweep_end;
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(sweep_end));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(shot->sweep_end));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(sweep_end) : "j"(q1));
    } else {
        sweep_end = shot->sweep_end;
        pp = &sweep_end;
    }
    owner = mp_player_objects[a1];
    a1 = -1;
    if (owner != 0) {
        a1 = owner->team;
    }
    player_moby_lists_coll_on(a1);
    if (coll_sphere_push(shot->unk_3C, pp, shot->unk_4C, shot->moby)) {
        hit_kind = 1;
    } else if (coll_line(shot, &shot->sweep_end, shot->unk_4C, shot->moby, 0) != 0) {
        hit_kind = 2;
    } else {
        hit_kind = 0;
    }
    player_moby_lists_coll_off();
    shot->moby = 0;
    if (hit_kind != 0) {
        shot->unk_54 = collision_hit_material();
        if (coll_result.moby != 0) {
            for (i = 0; i < shot->unk_38; i++) {
                if (coll_result.moby->oclass == ((s32 *)shot->unk_34)[i]) {
                    return 0;
                }
            }
            shot->moby = coll_result.moby;
        }
        if (hit_kind == 1) {
            *(vu0_q *)&shot->sweep_end = coll_hit_position;
        } else {
            *(vu0_q *)&shot->sweep_end = coll_hit_point_mp;
        }
        vec_scale(shot, &coll_hit_normal, 1.0f / 1024.0f);
        vec_set_length(shot, shot, 1.0f);
        if (vec3_dot(&up, shot) < shot->unk_44
            || (shot->moby != 0 && *(*(u8 **)&((struct Moby *)shot->moby)->pclass + 0x46) == 5
                && shot->unk_50 != 0)) {
            vec_reflect(&shot->unk_20.x, &shot->unk_20.x, (f32 *)shot);
            result = 1;
            len = vec3_dot(&shot->unk_20, shot);
            vec_scale(&a, shot, len);
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(a));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(shot->unk_20));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
            __asm__("sqc2 %1, %0" : "=m"(b) : "j"(q1));
            vec_scale(&shot->unk_20, &a, shot->scale);
            __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(shot->unk_20));
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(b));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(q1) : "j"(q1), "j"(q2));
            __asm__("sqc2 %1, %0" : "=m"(shot->unk_20) : "j"(q1));
        } else {
            result = 2;
            *(vu0_q *)&shot->sweep_end = coll_hit_point_mp;
        }
    }
    return result;
}
/* localdecomp:end func_L39_005FF270 */

LINKER_REMNANT("asm/levels", func_L39_005FF528);

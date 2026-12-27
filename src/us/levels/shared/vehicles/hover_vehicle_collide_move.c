#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_match.h"

extern s32 current_level_mp_us;

/* localdecomp:start func_L39_00543220 */
#include "vu0.h"



extern u8 *mp_hover_vehicle_mobys_us[2] __attribute__((section(".sdata")));
extern f32 D_L39_0024AFEC_00543220 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFEC_00543220, 4");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern u8 *coll_query_moby_list_us[];
extern struct Moby *mp_moby_instances_us;
__asm__(".extern D_L39_0024C05C, 16");
extern u8 *level_cuboids_mp_us;
extern u8 *mp_level_paths_us;
extern struct CollResult coll_result_mp_us;

extern void vehicle_restore_position(void *);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern u8 *moby_get_guber(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern f32 dist2_xy(void *, void *);
extern void segment_closest_point_xy(void *, void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 coll_sphere_cast(void *, void *, s32, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 func_L01_003FBAF8(void *, s32, f32);

/* Moves a vehicle by its velocity with collision: pushes it back toward its allowed area, keeps
   it between its height limits and away from the other vehicle of the pair, slides and bounces it
   off what it hits, and clamps it to the level bounds. Returns 1 if it hit something. */
s32 hover_vehicle_collide_move_us(void *arg) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    u8 *list[12];
    vu0_v4 v90;
    s32 ret;
    s32 flag;
    s32 tries;
    s32 all;
    s32 n;
    struct Moby *a;
    struct HoverVehicleVars *s;
    u8 *opp;
    struct Moby *tbl;
    s32 *slots;
    s32 cnt;
    s32 i;
    f32 f;
    f32 f2;

    a = arg;
    ret = 0;
    opp = 0;
    s = a->pvar;
    vehicle_restore_position(a);
    flag = 0;
    qzero(&v20);
    tries = 0;
    all = 1;
    if (mp_match_settings_ptr_us != 0) {
        if (mp_match_settings_ptr_us->options.nodes == 0) {
            all = 0;
        }
    }
    {
        struct HoverVehicleCollideMoveRecord *q = s->unk_384;
        if (q != 0) {
            struct VehicleRecord *r = q->unk_2D8;
            if (r != 0 && r->unk_1A14 != 0) {
                if (mp_hover_vehicle_mobys_us[0] == (u8 *)a && mp_hover_vehicle_mobys_us[1] != 0) {
                    opp = mp_hover_vehicle_mobys_us[1];
                } else if (mp_hover_vehicle_mobys_us[1] == (u8 *)a && mp_hover_vehicle_mobys_us[0] != 0) {
                    opp = mp_hover_vehicle_mobys_us[0];
                }
            }
        }
    }

    n = 0;
    cnt = ball_damage_us(&a->position, 0, a, 0, 4.5f);
    slots = (s32 *)s->part_slots;
    for (i = 0; i < cnt; i++) {
        u8 *m = moby_get_guber(coll_query_moby_list_us[i]);
        if (m != 0) {
            u32 k = (*(u32 *)m & 0x0F000000) >> 24;
            if (k == 0 || k == 2) {
                ((struct Moby *)coll_query_moby_list_us[i])->collision = 0;
                list[n++] = coll_query_moby_list_us[i];
            }
        }
    }
    {
        struct Moby *t = mp_moby_instances_us;
        s32 *p = slots;
        for (i = 0; i < 18; i++, p++) {
            if (*p != -1) {
                struct Moby *e = &t[*p];
                if (all != 0 || e->oclass != 0x10C6) {
                    e->collision = e->pclass->collision;
                }
            }
        }
    }
    if (s->unk_3BC != 0) {
        if (s->cuboid_index != -1 && point_in_cuboid_us(&a->position, s->cuboid_index, 0) == 0) {
            vec_sub_ba(&v20, level_cuboids_mp_us + s->cuboid_index * 128 + 0x30, &a->position);
            v20.z = 0.0f;
            vec_set_length_us(&v20, &v20, 0.00025f);
            vec_add_ab(&s->drift_velocity, &s->drift_velocity, &v20);
        } else if (s->zone != -1 && point_in_shape_group(&a->position, s->zone) == 0) {
            struct HoverVehicleCollideMoveGrp *grp = (struct HoverVehicleCollideMoveGrp *)(mp_level_paths_us + (s->zone * 0x30 + 0x20));
            s32 j;
            s32 best = -1;
            s32 second = -1;
            f32 bestd = 999999.0f;
            f32 secondd = 999999.0f;
            for (j = 0; j < grp->unk_12; j++) {
                f32 d = dist2_xy(level_cuboids_mp_us + (grp->unk_20)[j] * 128 + 0x30, &a->position);
                if (d < bestd) {
                    second = best;
                    secondd = bestd;
                    bestd = d;
                    best = j;
                } else if (d < secondd) {
                    secondd = d;
                    second = j;
                }
            }
            segment_closest_point_xy(&v90, level_cuboids_mp_us + best * 128 + 0x30, level_cuboids_mp_us + second * 128 + 0x30, &a->position);
            vec_sub_ba(&v20, &v90, &a->position);
            v20.z = 0.0f;
            vec_set_length_us(&v20, &v20, 0.00025f);
            vec_add_ab(&s->drift_velocity, &s->drift_velocity, &v20);
        } else {
            s->drift_velocity.x -= s->drift_velocity.x * 0.075f;
            if (fabs_asm(s->drift_velocity.x) < 0.01f) {
                s->drift_velocity.x = 0.0f;
            }
            s->drift_velocity.y -= s->drift_velocity.y * 0.075f;
            if (fabs_asm(s->drift_velocity.y) < 0.01f) {
                s->drift_velocity.y = 0.0f;
            }
            s->drift_velocity.z -= s->drift_velocity.z * 0.075f;
            if (fabs_asm(s->drift_velocity.z) < 0.01f) {
                s->drift_velocity.z = 0.0f;
            }
        }
        vec_add_ab(&s->drift_offset, &s->drift_offset, &s->drift_velocity);
        if (a->position.z > s->position_z) {
            a->position.z = s->position_z;
            if (0.0f < s->drift_offset.z) {
                s->drift_offset.z = 0.0f;
            }
        } else if (a->position.z < s->scale) {
            s->drift_offset.z += 0.0097222226f;
        }
        if (s->unk_3BC != 0) {
            v20 = s->drift_offset;
        }
        if (s->unk_3BC != 0) {
            a->position.z += 0.5f;
        }
    }
    vec_add_ba(&v0, &a->position, &v20);
    if (opp != 0 && opp[0xBC] != 7 && opp[0xBC] != 9 && opp[0xBC] != 10) {
        vec_sub_ab(&v20, &v0, opp + 0x10);
        if (vec_length_us(&v20) < 5.0f) {
            vec_set_length_us(&v20, &v20, 5.0f);
            vec_add_ba(&v0, &v20, opp + 0x10);
        }
    }
    vec_sub_ab(&v40, &v0, &a->position);
again:
    f = coll_sphere_cast(&a->position, &v0, 0x84, a, 2.5f);
    if (0.0f <= f && f < 1.0f) {
hit:
        vec_set_length_us(&v30, &coll_result_mp_us.normal, 1.0f);
        vec_scale_us(&v90, &v30, 0.008f);
        vec_add_ab(&a->position, &a->position, &v90);
        if (f == 0.0f) {
            if (tries == 0 || (tries < 3 && 0.0f < vec3_dot_us(&v50, &v30))) {
                v50 = v30;
                flag = 0;
                tries++;
                goto again;
            }
        }
        f2 = vec3_dot_us(&v40, &v30);
        ret = 1;
        vec_scale_us(&v20, &v30, f2 * -1.01f);
        vec_add_ba(&s->drift_offset, &s->drift_offset, &v20);
        vec_scale_us(&v10, &v40, f);
        vec_add_ab(&a->position, &a->position, &v10);
        if (current_level_mp_us == 0x2B || current_level_mp_us == 0x35) {
            if ((u8 *)coll_result_mp_us.moby != 0 && ((struct HoverVehicleCollideMoveRecord2 *)coll_result_mp_us.moby)->oclass == 0x1B23) {
                s->drift_offset.z += D_L39_0024AFEC_00543220 * 0.00027777778f;
                if (a->position.z < ((struct HoverVehicleCollideMoveRecord2 *)coll_result_mp_us.moby)->unk_18) {
                    a->position.z = ((struct HoverVehicleCollideMoveRecord2 *)coll_result_mp_us.moby)->unk_18 + 0.15f;
                }
            }
        }
        {
            struct HoverVehicleCollideMoveRecord *q = (struct HoverVehicleCollideMoveRecord *)s->unk_384;
            if (q != 0) {
                struct Moby *m = (struct Moby *)(u8 *)coll_result_mp_us.moby;
                if (m != 0 && q->unk_2D8 == 0 && q->unk_2DC == 0
                    && (m->oclass == 0x10C6 || m->oclass == 0x1A47)) {
                    vec3_cross_us(&v90, &coll_result_mp_us.normal, &a->matrix[0]);
                    if (0.0f < v90.z) {
                        vec_scale_us(&v90, &v90, -0.027222223f);
                    } else {
                        vec_scale_us(&v90, &v90, 0.027222223f);
                    }
                    vec_add_ab(&s->drift_offset, &s->drift_offset, &v90);
                    s->drift_offset.z -= 0.008166667f;
                }
            }
        }
        if (s->drift_offset.z < 0.0f) {
            struct Moby *m = (struct Moby *)(u8 *)coll_result_mp_us.moby;
            if (m == 0 || m->oclass == 0x10C6 || m->oclass == 0x1A47) {
                s->drift_offset.z = 0.0f;
            }
        }
        if (flag == 0) {
            vec_scale_us(&v40, &s->drift_offset, 1.0f - f);
            vec_add_ba(&v90, &a->position, &v40);
            f = coll_sphere_cast(&a->position, &v90, 0x84, a, 2.5f);
            if (f < 1.0f) {
                if (0.0f <= f) {
                    flag = 1;
                    goto hit;
                }
            } else {
                vec_add_ab(&a->position, &a->position, &v40);
            }
        }
    } else {
        vec_add_ab(&a->position, &a->position, &v40);
    }
    {
        s32 k;
        for (k = 0; k < 4; k++) {
            s32 moved = 0;
            if (coll_sphere_push(&a->position, 4, (u8 *)a, 2.5f) != 0) {
                *(vu0_q *)&a->position = *(vu0_q *)&coll_result_mp_us.corrected;
                moved = 1;
            }
            if (func_L01_003FBAF8(&a->position, 0, 2.5f) != 0) {
                *(vu0_q *)&a->position = *(vu0_q *)&coll_result_mp_us.corrected;
                moved = 1;
            }
            if (moved == 0) {
                break;
            }
        }
    }
    if (s->unk_3BC != 0) {
        a->position.z -= 0.5f;
    }
    if (a->position.x < 10.0f) a->position.x = 10.0f;
    if (1013.0f < a->position.x) a->position.x = 1013.0f;
    if (a->position.y < 10.0f) a->position.y = 10.0f;
    if (1013.0f < a->position.y) a->position.y = 1013.0f;
    if (a->position.z < 10.0f) a->position.z = 10.0f;
    if (1013.0f < a->position.z) a->position.z = 1013.0f;
    tbl = mp_moby_instances_us;
    for (i = 0; i < 18; i++) {
        s32 idx = slots[i];
        if (idx != -1) {
            struct Moby *e = &tbl[idx];
            if (all != 0 || e->oclass != 0x10C6) {
                e->collision = 0;
            }
        }
    }
    if (n > 0) {
        u8 **p = list;
        for (i = n; i != 0; i--) {
            struct Moby *m = (struct Moby *)*p++;
            m->collision = m->pclass->collision;
        }
    }
    s->position2_z = a->position.z;
    s->start_position = a->position;
    return ret;
}
/* localdecomp:end func_L39_00543220 */

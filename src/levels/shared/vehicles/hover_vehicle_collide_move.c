#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "pvars/shared_vehicles.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_match.h"

/* declared by functions of L39_00543818.c, which this file was cut from */
extern s32 current_level_mp;

/* localdecomp:start func_L39_00543AA8 */
#include "vu0.h"



extern u8 *mp_hover_vehicle_mobys[2] __attribute__((section(".sdata")));
extern f32 mp_hover_vehicle_lift_strength __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AEDC, 4");
extern struct MpMatchSettings *mp_match_settings_ptr;
extern u8 *coll_query_moby_list[];
extern struct Moby *mp_moby_instances;
__asm__(".extern D_L39_0024BF5C, 16");
extern u8 *mp_level_cuboids;
extern u8 *mp_level_paths;
extern struct CollResult coll_result;

extern void vehicle_restore_position(void *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern u8 *moby_get_guber(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern f32 dist2_xy(void *, void *);
extern void segment_closest_point_xy(void *, void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 coll_sphere_cast(void *, void *, s32, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 func_L01_003FDCA0(void *, s32, f32);

/* Moves a vehicle by its velocity with collision: pushes it back toward its allowed area, keeps
   it between its height limits and away from the other vehicle of the pair, slides and bounces
   it off what it hits, and clamps it to the level bounds. Returns 1 if it hit something. */
s32 hover_vehicle_collide_move(void *moby) {
    vu0_v4 next_pos;
    vu0_v4 v10;
    vu0_v4 step;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    u8 *nearby[12];
    vu0_v4 v90;
    s32 ret;
    s32 flag;
    s32 retries;
    s32 include_10c6;
    s32 nearby_saved;
    struct Moby *self;
    struct HoverVehicleVars *pvars;
    u8 *other_vehicle;
    struct Moby *tbl;
    s32 *part_slots;
    s32 nearby_count;
    s32 i;
    f32 fraction;
    f32 impact;

    self = moby;
    ret = 0;
    other_vehicle = 0;
    pvars = self->pvar;
    vehicle_restore_position(self);
    flag = 0;
    qzero(&step);
    retries = 0;
    include_10c6 = 1;
    if (mp_match_settings_ptr != 0) {
        if (mp_match_settings_ptr->options.nodes == 0) {
            include_10c6 = 0;
        }
    }
    {
        struct HoverVehicleCollideMoveRecord *q = pvars->unk_384;
        if (q != 0) {
            struct VehicleRecord *r = q->unk_2D8;
            if (r != 0 && r->unk_1A14 != 0) {
                if (mp_hover_vehicle_mobys[0] == (u8 *)self && mp_hover_vehicle_mobys[1] != 0) {
                    other_vehicle = mp_hover_vehicle_mobys[1];
                } else if (mp_hover_vehicle_mobys[1] == (u8 *)self && mp_hover_vehicle_mobys[0] != 0) {
                    other_vehicle = mp_hover_vehicle_mobys[0];
                }
            }
        }
    }

    nearby_saved = 0;
    /* Nearby players and units, and the vehicle's own parts, have their collision switched off
       for the sweep and restored afterwards. */
    nearby_count = ball_damage(&self->position, 0, self, 0, 4.5f);
    part_slots = (s32 *)pvars->part_slots;
    for (i = 0; i < nearby_count; i++) {
        u8 *m = moby_get_guber(coll_query_moby_list[i]);
        if (m != 0) {
            u32 k = (*(u32 *)m & 0x0F000000) >> 24;
            if (k == 0 || k == 2) {
                ((struct Moby *)coll_query_moby_list[i])->collision = 0;
                nearby[nearby_saved++] = coll_query_moby_list[i];
            }
        }
    }
    {
        struct Moby *t = mp_moby_instances;
        s32 *p = part_slots;
        for (i = 0; i < 18; i++, p++) {
            if (*p != -1) {
                struct Moby *e = &t[*p];
                if (include_10c6 != 0 || e->oclass != 0x10C6) {
                    e->collision = e->pclass->collision;
                }
            }
        }
    }
    if (pvars->unk_3BC != 0) {
        if (pvars->cuboid_index != -1 && point_in_cuboid(&self->position, pvars->cuboid_index, 0) == 0) {
            vec_sub_ba(&step, mp_level_cuboids + pvars->cuboid_index * 128 + 0x30, &self->position);
            step.z = 0.0f;
            vec_set_length(&step, &step, 0.0003f);
            vec_add_ab(&pvars->drift_velocity, &pvars->drift_velocity, &step);
        } else if (pvars->zone != -1 && point_in_shape_group(&self->position, pvars->zone) == 0) {
            struct HoverVehicleCollideMoveGrp *grp = (struct HoverVehicleCollideMoveGrp *)(mp_level_paths + (pvars->zone * 0x30 + 0x20));
            s32 j;
            s32 best = -1;
            s32 second = -1;
            f32 bestd = 999999.0f;
            f32 secondd = 999999.0f;
            for (j = 0; j < grp->unk_12; j++) {
                f32 d = dist2_xy(mp_level_cuboids + (grp->unk_20)[j] * 128 + 0x30, &self->position);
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
            segment_closest_point_xy(&v90, mp_level_cuboids + best * 128 + 0x30, mp_level_cuboids + second * 128 + 0x30, &self->position);
            vec_sub_ba(&step, &v90, &self->position);
            step.z = 0.0f;
            vec_set_length(&step, &step, 0.0003f);
            vec_add_ab(&pvars->drift_velocity, &pvars->drift_velocity, &step);
        } else {
            pvars->drift_velocity.x -= pvars->drift_velocity.x * 0.09f;
            if (fabs_asm(pvars->drift_velocity.x) < 0.01f) {
                pvars->drift_velocity.x = 0.0f;
            }
            pvars->drift_velocity.y -= pvars->drift_velocity.y * 0.09f;
            if (fabs_asm(pvars->drift_velocity.y) < 0.01f) {
                pvars->drift_velocity.y = 0.0f;
            }
            pvars->drift_velocity.z -= pvars->drift_velocity.z * 0.09f;
            if (fabs_asm(pvars->drift_velocity.z) < 0.01f) {
                pvars->drift_velocity.z = 0.0f;
            }
        }
        vec_add_ab(&pvars->drift_offset, &pvars->drift_offset, &pvars->drift_velocity);
        if (self->position.z > pvars->position_z) {
            self->position.z = pvars->position_z;
            if (0.0f < pvars->drift_offset.z) {
                pvars->drift_offset.z = 0.0f;
            }
        } else if (self->position.z < pvars->scale) {
            pvars->drift_offset.z += 0.014f;
        }
        if (pvars->unk_3BC != 0) {
            step = pvars->drift_offset;
        }
        if (pvars->unk_3BC != 0) {
            self->position.z += 0.5f;
        }
    }
    vec_add_ba(&next_pos, &self->position, &step);
    if (other_vehicle != 0 && other_vehicle[0xBC] != 7 && other_vehicle[0xBC] != 9 && other_vehicle[0xBC] != 10) {
        vec_sub_ab(&step, &next_pos, other_vehicle + 0x10);
        if (vec_length(&step) < 5.0f) {
            vec_set_length(&step, &step, 5.0f);
            vec_add_ba(&next_pos, &step, other_vehicle + 0x10);
        }
    }
    vec_sub_ab(&v40, &next_pos, &self->position);
again:
    fraction = coll_sphere_cast(&self->position, &next_pos, 0x84, self, 2.5f);
    if (0.0f <= fraction && fraction < 1.0f) {
hit:
        vec_set_length(&v30, &coll_result.normal, 1.0f);
        vec_scale(&v90, &v30, 0.008f);
        vec_add_ab(&self->position, &self->position, &v90);
        if (fraction == 0.0f) {
            if (retries == 0 || (retries < 3 && 0.0f < vec3_dot(&v50, &v30))) {
                v50 = v30;
                flag = 0;
                retries++;
                goto again;
            }
        }
        impact = vec3_dot(&v40, &v30);
        ret = 1;
        vec_scale(&step, &v30, impact * -1.01f);
        vec_add_ba(&pvars->drift_offset, &pvars->drift_offset, &step);
        vec_scale(&v10, &v40, fraction);
        vec_add_ab(&self->position, &self->position, &v10);
        if (current_level_mp == 0x2B || current_level_mp == 0x35) {
            if ((u8 *)coll_result.moby != 0 && ((struct HoverVehicleCollideMoveRecord2 *)coll_result.moby)->oclass == 0x1B23) {
                pvars->drift_offset.z += mp_hover_vehicle_lift_strength * 0.00040000002f;
                if (self->position.z < ((struct HoverVehicleCollideMoveRecord2 *)coll_result.moby)->unk_18) {
                    self->position.z = ((struct HoverVehicleCollideMoveRecord2 *)coll_result.moby)->unk_18 + 0.15f;
                }
            }
        }
        {
            struct HoverVehicleCollideMoveRecord *q = (struct HoverVehicleCollideMoveRecord *)pvars->unk_384;
            if (q != 0) {
                struct Moby *m = (struct Moby *)(u8 *)coll_result.moby;
                if (m != 0 && q->unk_2D8 == 0 && q->unk_2DC == 0
                    && (m->oclass == 0x10C6 || m->oclass == 0x1A47)) {
                    vec3_cross(&v90, &coll_result.normal, &self->matrix[0]);
                    if (0.0f < v90.z) {
                        vec_scale(&v90, &v90, -0.0392f);
                    } else {
                        vec_scale(&v90, &v90, 0.0392f);
                    }
                    vec_add_ab(&pvars->drift_offset, &pvars->drift_offset, &v90);
                    pvars->drift_offset.z -= 0.011760001f;
                }
            }
        }
        if (pvars->drift_offset.z < 0.0f) {
            struct Moby *m = (struct Moby *)(u8 *)coll_result.moby;
            if (m == 0 || m->oclass == 0x10C6 || m->oclass == 0x1A47) {
                pvars->drift_offset.z = 0.0f;
            }
        }
        if (flag == 0) {
            vec_scale(&v40, &pvars->drift_offset, 1.0f - fraction);
            vec_add_ba(&v90, &self->position, &v40);
            fraction = coll_sphere_cast(&self->position, &v90, 0x84, self, 2.5f);
            if (fraction < 1.0f) {
                if (0.0f <= fraction) {
                    flag = 1;
                    goto hit;
                }
            } else {
                vec_add_ab(&self->position, &self->position, &v40);
            }
        }
    } else {
        vec_add_ab(&self->position, &self->position, &v40);
    }
    {
        s32 k;
        for (k = 0; k < 4; k++) {
            s32 moved = 0;
            if (coll_sphere_push(&self->position, 4, (u8 *)self, 2.5f) != 0) {
                *(vu0_q *)&self->position = *(vu0_q *)&coll_result.corrected;
                moved = 1;
            }
            if (func_L01_003FDCA0(&self->position, 0, 2.5f) != 0) {
                *(vu0_q *)&self->position = *(vu0_q *)&coll_result.corrected;
                moved = 1;
            }
            if (moved == 0) {
                break;
            }
        }
    }
    if (pvars->unk_3BC != 0) {
        self->position.z -= 0.5f;
    }
    if (self->position.x < 10.0f) self->position.x = 10.0f;
    if (1013.0f < self->position.x) self->position.x = 1013.0f;
    if (self->position.y < 10.0f) self->position.y = 10.0f;
    if (1013.0f < self->position.y) self->position.y = 1013.0f;
    if (self->position.z < 10.0f) self->position.z = 10.0f;
    if (1013.0f < self->position.z) self->position.z = 1013.0f;
    tbl = mp_moby_instances;
    for (i = 0; i < 18; i++) {
        s32 idx = part_slots[i];
        if (idx != -1) {
            struct Moby *e = &tbl[idx];
            if (include_10c6 != 0 || e->oclass != 0x10C6) {
                e->collision = 0;
            }
        }
    }
    if (nearby_saved > 0) {
        u8 **p = nearby;
        for (i = nearby_saved; i != 0; i--) {
            struct Moby *m = (struct Moby *)*p++;
            m->collision = m->pclass->collision;
        }
    }
    pvars->position2_z = self->position.z;
    pvars->start_position = self->position;
    return ret;
}
/* localdecomp:end func_L39_00543AA8 */

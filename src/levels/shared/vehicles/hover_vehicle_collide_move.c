#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

/* declared by functions of L39_00543818.c, which this file was cut from */
extern s32 current_level_mp;

/* localdecomp:start func_L39_00543AA8 */
#include "vu0.h"

typedef struct {
    u8 pad00[0x24];
    u8 *p24;
    u8 pad28[0x70];
    s32 f98;
    u8 pad9C[0xE];
    s16 fAA;
    u8 padAC[0x54];
} MpHoverMobyInstance;

typedef struct {
    u8 pad00[0x18];
    u8 *m18;
    u8 pad1C[0x14];
    vu0_v4 v30;
    vu0_v4 v40;
} MpHoverCollResult;

extern u8 *mp_hover_vehicle_mobys[2] __attribute__((section(".sdata")));
extern f32 mp_hover_vehicle_lift_strength __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AEDC, 4");
extern u8 *mp_match_settings_ptr;
extern u8 *coll_query_moby_list[];
extern MpHoverMobyInstance *mp_moby_instances;
__asm__(".extern D_L39_0024BF5C, 16");
extern u8 *mp_level_cuboids;
extern u8 *mp_level_paths;
extern MpHoverCollResult coll_result;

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
    u8 *self;
    u8 *pvars;
    u8 *other_vehicle;
    MpHoverMobyInstance *tbl;
    s32 *part_slots;
    s32 nearby_count;
    s32 i;
    f32 fraction;
    f32 impact;

    self = moby;
    ret = 0;
    other_vehicle = 0;
    pvars = *(u8 **)(self + 0x68);
    vehicle_restore_position(self);
    flag = 0;
    qzero(&step);
    retries = 0;
    include_10c6 = 1;
    if (mp_match_settings_ptr != 0) {
        if (((s8 *)mp_match_settings_ptr)[0x18F] == 0) {
            include_10c6 = 0;
        }
    }
    {
        u8 *q = *(u8 **)(pvars + 0x384);
        if (q != 0) {
            u8 *r = *(u8 **)(q + 0x2D8);
            if (r != 0 && r[0x1A14] != 0) {
                if (mp_hover_vehicle_mobys[0] == self && mp_hover_vehicle_mobys[1] != 0) {
                    other_vehicle = mp_hover_vehicle_mobys[1];
                } else if (mp_hover_vehicle_mobys[1] == self && mp_hover_vehicle_mobys[0] != 0) {
                    other_vehicle = mp_hover_vehicle_mobys[0];
                }
            }
        }
    }

    nearby_saved = 0;
    /* Nearby players and units, and the vehicle's own parts, have their collision switched off
       for the sweep and restored afterwards. */
    nearby_count = ball_damage(self + 0x10, 0, self, 0, 4.5f);
    part_slots = (s32 *)(pvars + 0x308);
    for (i = 0; i < nearby_count; i++) {
        u8 *m = moby_get_guber(coll_query_moby_list[i]);
        if (m != 0) {
            u32 k = (*(u32 *)m & 0x0F000000) >> 24;
            if (k == 0 || k == 2) {
                *(s32 *)(coll_query_moby_list[i] + 0x98) = 0;
                nearby[nearby_saved++] = coll_query_moby_list[i];
            }
        }
    }
    {
        MpHoverMobyInstance *t = mp_moby_instances;
        s32 *p = part_slots;
        for (i = 0; i < 18; i++, p++) {
            if (*p != -1) {
                MpHoverMobyInstance *e = &t[*p];
                if (include_10c6 != 0 || e->fAA != 0x10C6) {
                    e->f98 = *(s32 *)(e->p24 + 0x10);
                }
            }
        }
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        if (*(s32 *)(pvars + 0x3EC) != -1 && point_in_cuboid(self + 0x10, *(s32 *)(pvars + 0x3EC), 0) == 0) {
            vec_sub_ba(&step, mp_level_cuboids + *(s32 *)(pvars + 0x3EC) * 128 + 0x30, self + 0x10);
            step.z = 0.0f;
            vec_set_length(&step, &step, 0.0003f);
            vec_add_ab(pvars + 0x3F0, pvars + 0x3F0, &step);
        } else if (*(s32 *)(pvars + 0x43C) != -1 && point_in_shape_group(self + 0x10, *(s32 *)(pvars + 0x43C)) == 0) {
            u8 *grp = mp_level_paths + (*(s32 *)(pvars + 0x43C) * 0x30 + 0x20);
            s32 j;
            s32 best = -1;
            s32 second = -1;
            f32 bestd = 999999.0f;
            f32 secondd = 999999.0f;
            for (j = 0; j < *(s16 *)(grp + 0x12); j++) {
                f32 d = dist2_xy(mp_level_cuboids + (*(s32 **)(grp + 0x20))[j] * 128 + 0x30, self + 0x10);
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
            segment_closest_point_xy(&v90, mp_level_cuboids + best * 128 + 0x30, mp_level_cuboids + second * 128 + 0x30, self + 0x10);
            vec_sub_ba(&step, &v90, self + 0x10);
            step.z = 0.0f;
            vec_set_length(&step, &step, 0.0003f);
            vec_add_ab(pvars + 0x3F0, pvars + 0x3F0, &step);
        } else {
            *(f32 *)(pvars + 0x3F0) -= *(f32 *)(pvars + 0x3F0) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F0)) < 0.01f) {
                *(f32 *)(pvars + 0x3F0) = 0.0f;
            }
            *(f32 *)(pvars + 0x3F4) -= *(f32 *)(pvars + 0x3F4) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F4)) < 0.01f) {
                *(f32 *)(pvars + 0x3F4) = 0.0f;
            }
            *(f32 *)(pvars + 0x3F8) -= *(f32 *)(pvars + 0x3F8) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F8)) < 0.01f) {
                *(f32 *)(pvars + 0x3F8) = 0.0f;
            }
        }
        vec_add_ab(pvars + 0x290, pvars + 0x290, pvars + 0x3F0);
        if (*(f32 *)(self + 0x18) > *(f32 *)(pvars + 0x300)) {
            *(f32 *)(self + 0x18) = *(f32 *)(pvars + 0x300);
            if (0.0f < *(f32 *)(pvars + 0x298)) {
                *(f32 *)(pvars + 0x298) = 0.0f;
            }
        } else if (*(f32 *)(self + 0x18) < *(f32 *)(pvars + 0x304)) {
            *(f32 *)(pvars + 0x298) += 0.014f;
        }
        if (*(s32 *)(pvars + 0x3BC) != 0) {
            *(vu0_q *)&step = *(vu0_q *)(pvars + 0x290);
        }
        if (*(s32 *)(pvars + 0x3BC) != 0) {
            *(f32 *)(self + 0x18) += 0.5f;
        }
    }
    vec_add_ba(&next_pos, self + 0x10, &step);
    if (other_vehicle != 0 && other_vehicle[0xBC] != 7 && other_vehicle[0xBC] != 9 && other_vehicle[0xBC] != 10) {
        vec_sub_ab(&step, &next_pos, other_vehicle + 0x10);
        if (vec_length(&step) < 5.0f) {
            vec_set_length(&step, &step, 5.0f);
            vec_add_ba(&next_pos, &step, other_vehicle + 0x10);
        }
    }
    vec_sub_ab(&v40, &next_pos, self + 0x10);
again:
    fraction = coll_sphere_cast(self + 0x10, &next_pos, 0x84, self, 2.5f);
    if (0.0f <= fraction && fraction < 1.0f) {
hit:
        vec_set_length(&v30, &coll_result.v40, 1.0f);
        vec_scale(&v90, &v30, 0.008f);
        vec_add_ab(self + 0x10, self + 0x10, &v90);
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
        vec_add_ba(pvars + 0x290, pvars + 0x290, &step);
        vec_scale(&v10, &v40, fraction);
        vec_add_ab(self + 0x10, self + 0x10, &v10);
        if (current_level_mp == 0x2B || current_level_mp == 0x35) {
            if (coll_result.m18 != 0 && *(s16 *)(coll_result.m18 + 0xAA) == 0x1B23) {
                *(f32 *)(pvars + 0x298) += mp_hover_vehicle_lift_strength * 0.00040000002f;
                if (*(f32 *)(self + 0x18) < *(f32 *)(coll_result.m18 + 0x18)) {
                    *(f32 *)(self + 0x18) = *(f32 *)(coll_result.m18 + 0x18) + 0.15f;
                }
            }
        }
        {
            u8 *q = *(u8 **)(pvars + 0x384);
            if (q != 0) {
                u8 *m = coll_result.m18;
                if (m != 0 && *(s32 *)(q + 0x2D8) == 0 && *(s32 *)(q + 0x2DC) == 0
                    && (*(s16 *)(m + 0xAA) == 0x10C6 || *(s16 *)(m + 0xAA) == 0x1A47)) {
                    vec3_cross(&v90, &coll_result.v40, self + 0xC0);
                    if (0.0f < v90.z) {
                        vec_scale(&v90, &v90, -0.0392f);
                    } else {
                        vec_scale(&v90, &v90, 0.0392f);
                    }
                    vec_add_ab(pvars + 0x290, pvars + 0x290, &v90);
                    *(f32 *)(pvars + 0x298) -= 0.011760001f;
                }
            }
        }
        if (*(f32 *)(pvars + 0x298) < 0.0f) {
            u8 *m = coll_result.m18;
            if (m == 0 || *(s16 *)(m + 0xAA) == 0x10C6 || *(s16 *)(m + 0xAA) == 0x1A47) {
                *(f32 *)(pvars + 0x298) = 0.0f;
            }
        }
        if (flag == 0) {
            vec_scale(&v40, pvars + 0x290, 1.0f - fraction);
            vec_add_ba(&v90, self + 0x10, &v40);
            fraction = coll_sphere_cast(self + 0x10, &v90, 0x84, self, 2.5f);
            if (fraction < 1.0f) {
                if (0.0f <= fraction) {
                    flag = 1;
                    goto hit;
                }
            } else {
                vec_add_ab(self + 0x10, self + 0x10, &v40);
            }
        }
    } else {
        vec_add_ab(self + 0x10, self + 0x10, &v40);
    }
    {
        s32 k;
        for (k = 0; k < 4; k++) {
            s32 moved = 0;
            if (coll_sphere_push(self + 0x10, 4, self, 2.5f) != 0) {
                *(vu0_q *)(self + 0x10) = *(vu0_q *)&coll_result.v30;
                moved = 1;
            }
            if (func_L01_003FDCA0(self + 0x10, 0, 2.5f) != 0) {
                *(vu0_q *)(self + 0x10) = *(vu0_q *)&coll_result.v30;
                moved = 1;
            }
            if (moved == 0) {
                break;
            }
        }
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(self + 0x18) -= 0.5f;
    }
    if (*(f32 *)(self + 0x10) < 10.0f) *(f32 *)(self + 0x10) = 10.0f;
    if (1013.0f < *(f32 *)(self + 0x10)) *(f32 *)(self + 0x10) = 1013.0f;
    if (*(f32 *)(self + 0x14) < 10.0f) *(f32 *)(self + 0x14) = 10.0f;
    if (1013.0f < *(f32 *)(self + 0x14)) *(f32 *)(self + 0x14) = 1013.0f;
    if (*(f32 *)(self + 0x18) < 10.0f) *(f32 *)(self + 0x18) = 10.0f;
    if (1013.0f < *(f32 *)(self + 0x18)) *(f32 *)(self + 0x18) = 1013.0f;
    tbl = mp_moby_instances;
    for (i = 0; i < 18; i++) {
        s32 idx = part_slots[i];
        if (idx != -1) {
            MpHoverMobyInstance *e = &tbl[idx];
            if (include_10c6 != 0 || e->fAA != 0x10C6) {
                e->f98 = 0;
            }
        }
    }
    if (nearby_saved > 0) {
        u8 **p = nearby;
        for (i = nearby_saved; i != 0; i--) {
            u8 *m = *p++;
            *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
        }
    }
    *(f32 *)(pvars + 0x368) = *(f32 *)(self + 0x18);
    *(vu0_q *)(pvars + 0x420) = *(vu0_q *)(self + 0x10);
    return ret;
}
/* localdecomp:end func_L39_00543AA8 */

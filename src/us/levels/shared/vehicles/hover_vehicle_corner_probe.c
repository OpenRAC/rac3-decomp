#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/vehicles_types.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `hover_vehicle_corner_collide` in
 * src/levels/shared/vehicles/hover_vehicle_gunner_anim_update.c: 1/60.0f for 0.02f.
 */
/* localdecomp:start func_L09_003C6D40 */

extern vu0_v4 hover_vehicle_corner_offsets_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE950, 4");
extern vu0_v4 D_L09_001DE960[] __attribute__((section(".sdata")));
extern vu0_v4 D_L09_001DE970[] __attribute__((section(".sdata")));
extern vu0_v4 hover_vehicle_shot_damage[] __attribute__((section(".sdata")));
extern f32 annihilation_alt_damage_scale_us;
__asm__(".extern D_L09_001DAA30, 4");
extern s32 level_current_us;
extern u8 annihilation_alt_scale_flag_us[];
extern void *hero_moby[];
extern u8 coll_result_tyhrranosis_us[];
extern vu0_v4 coll_resolved_position_tyhrranosis_us;
extern f32 challenge_damage_scale_by_level_us[];
extern u8 zero_vector_tyhrranosis_us[8];

extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern s32 moby_is_class_500_to_540_us(void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern s32 challenge_mode_active(void);
extern f32 *moby_damage_record_us(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1A];
    /* 0x1A */ u16 oclass;
} HoverVehicleCornerProbeRecord;


typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 *moby;
    /* 0x1C */ u8 pad_1C[0x2C];
    /* 0x48 */ f32 unk_48;
} HoverVehicleCornerProbeData;


typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} HoverVehicleCornerProbeUnk718;


/* Collides one corner of the hover vehicle with the world: sweeps a sphere along its velocity,
   damages or notifies what it hits, slides the velocity off the surface and adds the impact to
   that corner's push. Returns 1 if it touched anything. */
s32 hover_vehicle_corner_collide_us(struct Moby *m, vu0_v4 *result, vu0_v4 *velocity, vu0_v4 *hit, s32 *unused, s32 side, vu0_v4 *origin,
                      f32 speed, f32 unusedf, f32 radius) {
    vu0_v4 delta, pos, end, tmp, normal, nearpos;
    u8 record[0x30] __attribute__((aligned(16)));
    struct HoverVehicleVars *d = m->pvar;
    struct HoverVehicleMotion2 *aux = d->motion;
    struct Moby *object;
    s32 touched = 0, pass = 0, damaged;
    s32 mode = 0;
    f32 frac, damage, dotx, doty, dotz, length;
    f32 *hp;

    vec_rotate_by_matrix_us(&tmp, &hover_vehicle_corner_offsets_us[side], m->matrix);
    vec_add_ba(&pos, &tmp, &m->position);
    *(vu0_q *)origin = *(vu0_q *)&pos;
    vec_add_ab(&tmp, &pos, velocity);
    *unused = 0;
    delta = *velocity;
    damaged = 0;
    vec_add_ab(&end, &pos, &delta);
    frac = coll_sphere_cast(&pos, &end, 1.0f, 0x84, m);
    if (frac <= 0.0f) {
        if (coll_sphere_push(&pos, 4, m, 1.0f)) {
            vec_sub_ab(&tmp, &coll_resolved_position_tyhrranosis_us, &pos);
            vec_add_ba(result, result, &tmp);
        }
        goto final;
    }
    if (!(frac < 1.0f)) {
        goto final;
    }
again:
    if (m->state == 3) {
        qzero(&aux->unk_C0);
        *(s32 *)&aux->length = 0;
    }
    touched = 1;
    *(vu0_q *)hit = *(vu0_q *)&((struct CollResult *)coll_result_tyhrranosis_us)->pos;
    d->touched = touched;
    object = ((HoverVehicleCornerProbeData *)({ u8 *c_ = coll_result_tyhrranosis_us; c_; }))->moby;
    if (object) {
        if (moby_is_class_500_to_540_us(object)) {
            damage_queue_add(((struct CollResult *)coll_result_tyhrranosis_us)->moby, m, 0x10000, coll_result_tyhrranosis_us + 0x20, zero_vector_tyhrranosis_us, 5.0f);
            damaged = 1;
        } else if (!pass) {
            object = ((HoverVehicleCornerProbeData *)({ u8 *c_ = coll_result_tyhrranosis_us; c_; }))->moby;
            if (object->oclass == 0x1BAE || object->oclass == 0x1E58) {
                damage = speed / ((HoverVehicleCornerProbeUnk718 *)(*(u8 **)&d->unk_718[8]))->unk_0C * 40.0f + 60.0f;
                if (challenge_mode_active()) {
                    if (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0) {
                        damage *= annihilation_alt_damage_scale_us;
                    } else {
                        damage *= challenge_damage_scale_by_level_us[level_current_us];
                    }
                }
                damage_queue_add((((HoverVehicleCornerProbeData *)({ u8 *c_ = coll_result_tyhrranosis_us; c_; }))->moby), m, 1, coll_result_tyhrranosis_us + 0x20, velocity, damage);
                damaged = 1;
            } else if ((u8 *)object->pclass && object->pclass->kind == 5) {
                hp = moby_damage_record_us(object);
                if (hp && *hp > 0.0f) {
                    damage = 3.0f;
                    if (level_current_us == 9) {
                        damage = speed / (((HoverVehicleCornerProbeUnk718 *)(*(u8 **)&d->unk_718[8]))->unk_0C * 0.016666668f) * 17.0f + damage;
                    } else {
                        damage = speed / (((HoverVehicleCornerProbeUnk718 *)(*(u8 **)&d->unk_718[8]))->unk_0C * 0.016666668f) * 80.0f + 20.0f;
                    }
                    if (challenge_mode_active()) {
                        if (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0) {
                            damage *= annihilation_alt_damage_scale_us;
                        } else {
                            damage *= challenge_damage_scale_by_level_us[level_current_us];
                        }
                    }
                    tmp = *velocity;
                    tmp.z = 0.0f;
                    vec_scale_us(&tmp, &tmp, 5.0f);
                    vec_sub_ba(&nearpos, ((HoverVehicleCornerProbeData *)({ u8 *c_ = coll_result_tyhrranosis_us; c_; }))->moby + 0x10, &m->position);
                    vec_set_length_us(&nearpos, &nearpos, 1.0f);
                    if (vec3_dot_us(&m->matrix[1], &nearpos) > 0.0f) {
                        vec_scale_us(&nearpos, &m->matrix[1], 0.5f);
                    } else {
                        vec_scale_us(&nearpos, &m->matrix[1], -0.5f);
                    }
                    vec_add_ab(&tmp, &tmp, &nearpos);
                    tmp.w = 5627.9248f;
                    damage_info_fill(record, hero_moby[0], 0x10000, damage, &tmp);
                    damaged = 1;
                    record[0x18] = 10;
                    record[0x19] = 2;
                    ((HoverVehicleCornerProbeRecord *)record)->oclass = m->oclass;
                    damage_queue((((HoverVehicleCornerProbeData *)({ u8 *c_ = coll_result_tyhrranosis_us; c_; }))->moby), record);
                    *hp -= damage;
                    if (*hp < 0.0f) {
                        *hp = 0.0f;
                    }
                }
            }
        }
        ((HoverVehicleCornerProbeData *)({ u8 *c_ = coll_result_tyhrranosis_us; c_; }))->unk_48 = 0.0f;
    }
    if (((HoverVehicleCornerProbeData *)({ u8 *c_ = coll_result_tyhrranosis_us; c_; }))->unk_48 > 0.0f && level_current_us != 24) {
        ((struct CollResult *)coll_result_tyhrranosis_us)->normal.z = 0.0f;
    }
    vec_set_length_us(&normal, coll_result_tyhrranosis_us + 0x40, 1.0f);
    dotx = vec3_dot_us(&normal, m->matrix);
    doty = vec3_dot_us(&normal, &m->matrix[1]);
    dotz = vec3_dot_us(&normal, &m->matrix[2]);
    if (side == 0) {
        if (dotx < 0.0f && doty > 0.0f && m->matrix[2].z < 0.707f) {
            vec_scale_us(&normal, m->matrix, -1.0f);
        } else if (dotx > 0.0f && doty < 0.0f) {
            vec_scale_us(&normal, &m->matrix[1], -1.0f);
        } else if (dotz > 0.5f && doty > 0.0f) {
            normal = m->matrix[2];
        }
    } else if (side == 2) {
        if (dotx > 0.0f && doty > 0.0f) {
            vec_scale_us(&normal, m->matrix, 1.0f);
        } else if (dotx < 0.0f && doty < 0.0f) {
            vec_scale_us(&normal, &m->matrix[1], -1.0f);
        } else if (dotz > 0.5f && doty > 0.0f) {
            normal = m->matrix[2];
        }
    } else if (side == 1) {
        if (dotx < 0.0f && doty < 0.0f && m->matrix[2].z < 0.707f) {
            vec_scale_us(&normal, m->matrix, -1.0f);
        } else if (dotx > 0.0f && doty > 0.0f) {
            vec_scale_us(&normal, &m->matrix[1], 1.0f);
        } else if (dotz > 0.5f && doty < 0.0f) {
            normal = m->matrix[2];
        }
    } else if (side == 3) {
        if (dotx > 0.0f && doty < 0.0f) {
            vec_scale_us(&normal, m->matrix, 1.0f);
        } else if (dotx < 0.0f && doty > 0.0f) {
            vec_scale_us(&normal, &m->matrix[1], 1.0f);
        } else if (dotz > 0.5f && doty < 0.0f) {
            normal = m->matrix[2];
        }
    }
    damage = vec3_dot_us(&delta, &normal) * -1.01f;
    vec_scale_us(&end, &delta, frac);
    vec_add_ba(&pos, &pos, &end);
    vec_scale_us(&tmp, &normal, damage * (1.0f - frac));
    vec_add_ba(result, result, &tmp);
    vec_scale_us(&tmp, &normal, damage);
    if (!damaged) {
        vec_add_ab(velocity, velocity, &tmp);
    }
    if (mode == 12 && velocity->z > 0.0f) {
        velocity->z = 0.0f;
    }
    length = vec_length_us(velocity);
    if (speed < length) {
        vec_scale_us(velocity, velocity, speed / length);
        length = speed;
    } else if (length < speed) {
        speed = length;
    }
    if (aux->length > 0.0f) {
        aux->length = length;
    } else if (length < speed) {
        aux->length = -length;
    }
    vec4_transform_us(&tmp, &normal, aux);
    vec_scale_us(&tmp, &tmp, length * 0.01f);
    vec_add_ba((u8 *)&d->unk_440[544] + side * 16, (u8 *)&d->unk_440[544] + side * 16, &tmp);
    if (!pass) {
        vec_scale_us(&delta, velocity, 1.0f - frac);
        vec_add_ab(&end, &pos, &delta);
        frac = coll_sphere_cast(&pos, &end, radius, 0x84, m);
        if (frac < 1.0f && frac >= 0.0f) {
            pass = 1;
            goto again;
        }
    }
final:
    *(vu0_q *)record = *(vu0_q *)&pos;
    switch (side) {
    case 0:
        vec_rotate_by_matrix_us(&tmp, hover_vehicle_shot_damage, m->matrix);
        break;
    case 1:
        vec_rotate_by_matrix_us(&tmp, D_L09_001DE970, m->matrix);
        break;
    case 2:
        vec_rotate_by_matrix_us(&tmp, D_L09_001DE960, m->matrix);
        break;
    case 3:
        vec_rotate_by_matrix_us(&tmp, &hover_vehicle_corner_offsets_us[0], m->matrix);
        break;
    }
    vec_add_ab(&nearpos, &tmp, &m->position);
    frac = coll_sphere_cast(&nearpos, record, 1.0f, 0x84, m);
    if (frac > 0.0f) {
        vec_sub_ba(&tmp, &nearpos, record);
        vec_scale_us(&tmp, &tmp, 1.0f - frac);
        vec_add_ba(result, result, &tmp);
    }
    return touched;
}
/* localdecomp:end func_L09_003C6D40 */

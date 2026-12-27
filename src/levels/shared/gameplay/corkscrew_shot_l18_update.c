#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L18_00320C30 */
#include "vu0.h"


extern struct CollisionResult collision_result;

extern f32 fast_atan2(f32, f32);
extern f32 angle_spring_step(f32, f32, f32 *, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern f32 vec_length(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern s32 random_next(void);

/* Update of a projectile that corkscrews around a point moving towards its aim point, trailing
   smoke. It narrows the spiral when something is in the way, and explodes into pieces on a hit
   or removes itself when its time runs out. */
void corkscrew_shot_l18_update(struct Moby *moby) {
    struct CorkscrewShotVars *pvars;
    vu0_v4 prev_pos;
    vu0_v4 bounce_dir;
    vu0_v4 point;
    vu0_v4 forward;
    vu0_v4 to_aim;
    s32 hit;
    f32 radius;

    if (moby == 0) {
        return;
    }
    pvars = moby->pvar;
    if (pvars == 0) {
        return;
    }
    bounce_dir = (vu0_v4){0};
    bounce_dir.z = 0.16000001f;
    moby->scale += (moby->pclass->scale - moby->scale) * 0.060000002f;
    pvars->length += (1.2f - pvars->length) * 0.120000005f * 1.44f;
    vec_sub_ab(&to_aim, &pvars->unk_10, &moby->position);
    if (pvars->timer < 0xCC) {
        f32 len;

        moby->rotation.z = angle_spring_step(moby->rotation.z, fast_atan2(to_aim.x, to_aim.y), (f32 *)&pvars->target_3C,
                                               0.037699115f, 0.0f, 0.0f);
        len = vec_length_xy(&to_aim);
        moby->rotation.y = angle_spring_step(moby->rotation.y, -fast_atan2(len, to_aim.z), (f32 *)&pvars->target_40,
                                               0.037699115f, 0.0f, 0.0f);
        vec_sub_ab(&to_aim, &pvars->unk_10, &pvars->unk_20);
        len = vec_length(&to_aim);
        if (len < 6.0f) {
            pvars->radius *= len / 6.0f;
        } else {
            pvars->radius += 0.120000005f;
        }
    }
    {
        {
            vu0_v4 offset;
            vu0_v4 random_dir;
            f32 rotation[16];

            dir_from_angles(&forward, pvars->length, moby->rotation.z, -moby->rotation.y);
            random_dir = (vu0_v4){0};
            random_dir.x = rand_range(-1.0f, 1.0f);
            random_dir.y = rand_range(-1.0f, 1.0f);
            random_dir.z = rand_range(-1.0f, 1.0f);
            offset = random_dir;
            vec_set_length(&offset, &offset, rand_range(0.1f, 0.2f) * 0.020000001f);
            vec_set_length(&point, &forward, -rand_range(0.002f, 0.020000001f));
            vec_add_ba(&offset, &offset, &point);
            vec_set_length(&point, &forward, rand_range(0.0f, 1.0f) * pvars->length);
            vec_add_ab(&point, &point, &moby->position);
            {
                s32 life = (rand_int(0x1C, 0x28) * 5 + 2) / 6;

                particle_spawn_smoke_puff(&point, &offset, 0x6F00AFFF, 0x100000FF, life, 0x28, rand_int(0x28, 0x46), 1);
            }
            prev_pos = moby->position;
            vec_add_ba(&pvars->unk_20, &pvars->unk_20, &forward);
            pvars->unk_48 = angle_add(pvars->unk_48, pvars->unk_50);
            pvars->unk_4C = angle_add(pvars->unk_4C, pvars->unk_54);
            pvars->unk_48 = angle_add(pvars->unk_48, fast_sin(pvars->unk_4C) * 0.075f);
            if (0.7f < pvars->radius) {
                pvars->radius = 0.7f;
            }
            hit = 0;
            for (;;) {
                offset.y = pvars->radius * fast_sin(pvars->unk_48) * fast_cos(pvars->unk_4C);
                offset.z = pvars->radius * fast_cos(pvars->unk_48) * fast_cos(pvars->unk_4C);
                offset.x = offset.w = 0.0f;
                matrix_from_angles(rotation, &moby->rotation);
                vec4_transform(&offset, &offset, rotation);
                vec_add_ba(&moby->position, &pvars->unk_20, &offset);
                if (coll_line(&prev_pos, &moby->position, 6, pvars->owner, 0) != 0) {
                    radius = pvars->radius * 0.7f;
                    pvars->radius = radius;
                    hit = 1;
                } else {
                    break;
                }
                if (!(0.1f < radius)) {
                    break;
                }
            }
            if (hit) {
                moby->rotation.z = fast_atan2(moby->position.x - prev_pos.x, moby->position.y - prev_pos.y);
                moby->rotation.y = -fast_atan2(vec_distance_xy(&prev_pos, &moby->position), moby->position.z - prev_pos.z);
                pvars->target_3C = 0;
                pvars->target_40 = 0;
            }
        }
    }
    if (moby->position.x < 0.0f || moby->position.y < 0.0f || moby->position.z < 0.0f) {
        moby_remove(moby);
        return;
    }
    {
        CorkscrewDamageRecord damage_info;

        damage_info.owner = pvars->owner;
        damage_info.flags = 0x1030001;
        damage_info.unk_1C = pvars->damage;
        damage_info.dir = forward;
        damage_info.unk_20 = 1;
        set_vector_length_xy(&damage_info, &damage_info, 1.0f);
        damage_info.dir.z = 1.0f;
        damage_info.dir.w = 5627.9248f;
        damage_info.unk_18 = 3;
        damage_info.unk_19 = 3;
        damage_info.oclass = moby->oclass;
        damage_info.unk_28 = pvars->unk_60;
        if (coll_line(&prev_pos, &moby->position, 0, pvars->owner, &damage_info) != 0) {
            struct CollisionResult *collision = &collision_result;

            if (collision->hit != 0) {
                if (collision->hit != pvars->owner && collision->hit->oclass != 0x1092) {
                    moby->class_byte = 2;
                    moby->position = collision->pos;
                    vec_reflect(&bounce_dir, &forward, &collision->nrm);
                    vec_set_length(&bounce_dir, &bounce_dir, 0.040000003f);
                    blast_pieces_spawn(moby, &bounce_dir, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0,
                                      0x1010001);
                    moby_remove(moby);
                    return;
                }
            } else if (collision->count > 0) {
                moby->class_byte = 1;
                moby->position = collision->pos;
                vec_reflect(&bounce_dir, &forward, &collision->nrm);
                vec_set_length(&bounce_dir, &bounce_dir, 0.040000003f);
                blast_pieces_spawn(moby, &bounce_dir, 0, 0.0f, pvars->damage, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1,
                                  -1, 0, 0x1010001);
                moby_remove(moby);
                return;
            }
        } else if (timer_tick(&pvars->timer) != 0) {
            moby_remove(moby);
            return;
        }
    }
    if (pvars->timer % 0x1B == 0) {
        if (random_next() & 1) {
            pvars->unk_50 *= rand_range(-0.7f, -1.5f);
        }
        if (random_next() & 1) {
            pvars->unk_54 *= rand_range(-0.6f, -1.6f);
        }
    }
}
/* localdecomp:end func_L18_00320C30 */

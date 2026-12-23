#include "common.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_00320C30 */
#include "vu0.h"

typedef struct {
    u8 p0[0x18];
    u8 *hit;
    s32 n1C;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 nrm;
} CorkscrewShotHit;

typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 w20;
    u8 p24[4];
    s32 w28;
} CorkscrewShotDamageRecord;

extern CorkscrewShotHit collision_result;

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
extern s32 func_0013D3E0(void);

/* Update of a projectile that corkscrews around a point moving towards its aim point, trailing
   smoke. It narrows the spiral when something is in the way, and explodes into pieces on a hit
   or removes itself when its time runs out. */
void corkscrew_shot_l18_update(u8 *moby) {
    u8 *pvars;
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
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0) {
        return;
    }
    bounce_dir = (vu0_v4){0};
    bounce_dir.z = 0.16000001f;
    *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) - *(f32 *)(moby + 0x2C)) * 0.060000002f;
    *(f32 *)(pvars + 0x38) += (1.2f - *(f32 *)(pvars + 0x38)) * 0.120000005f * 1.44f;
    vec_sub_ab(&to_aim, pvars + 0x10, moby + 0x10);
    if (*(s32 *)(pvars + 0x34) < 0xCC) {
        f32 len;

        *(f32 *)(moby + 0xF8) = angle_spring_step(*(f32 *)(moby + 0xF8), fast_atan2(to_aim.x, to_aim.y), (f32 *)(pvars + 0x3C),
                                               0.037699115f, 0.0f, 0.0f);
        len = vec_length_xy(&to_aim);
        *(f32 *)(moby + 0xF4) = angle_spring_step(*(f32 *)(moby + 0xF4), -fast_atan2(len, to_aim.z), (f32 *)(pvars + 0x40),
                                               0.037699115f, 0.0f, 0.0f);
        vec_sub_ab(&to_aim, pvars + 0x10, pvars + 0x20);
        len = vec_length(&to_aim);
        if (len < 6.0f) {
            *(f32 *)(pvars + 0x44) *= len / 6.0f;
        } else {
            *(f32 *)(pvars + 0x44) += 0.120000005f;
        }
    }
    {
        {
            vu0_v4 offset;
            vu0_v4 random_dir;
            f32 rotation[16];

            dir_from_angles(&forward, *(f32 *)(pvars + 0x38), *(f32 *)(moby + 0xF8), -*(f32 *)(moby + 0xF4));
            random_dir = (vu0_v4){0};
            random_dir.x = rand_range(-1.0f, 1.0f);
            random_dir.y = rand_range(-1.0f, 1.0f);
            random_dir.z = rand_range(-1.0f, 1.0f);
            offset = random_dir;
            vec_set_length(&offset, &offset, rand_range(0.1f, 0.2f) * 0.020000001f);
            vec_set_length(&point, &forward, -rand_range(0.002f, 0.020000001f));
            vec_add_ba(&offset, &offset, &point);
            vec_set_length(&point, &forward, rand_range(0.0f, 1.0f) * *(f32 *)(pvars + 0x38));
            vec_add_ab(&point, &point, moby + 0x10);
            {
                s32 life = (rand_int(0x1C, 0x28) * 5 + 2) / 6;

                particle_spawn_smoke_puff(&point, &offset, 0x6F00AFFF, 0x100000FF, life, 0x28, rand_int(0x28, 0x46), 1);
            }
            prev_pos = *(vu0_v4 *)(moby + 0x10);
            vec_add_ba(pvars + 0x20, pvars + 0x20, &forward);
            *(f32 *)(pvars + 0x48) = angle_add(*(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x50));
            *(f32 *)(pvars + 0x4C) = angle_add(*(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x54));
            *(f32 *)(pvars + 0x48) = angle_add(*(f32 *)(pvars + 0x48), fast_sin(*(f32 *)(pvars + 0x4C)) * 0.075f);
            if (0.7f < *(f32 *)(pvars + 0x44)) {
                *(f32 *)(pvars + 0x44) = 0.7f;
            }
            hit = 0;
            for (;;) {
                offset.y = *(f32 *)(pvars + 0x44) * fast_sin(*(f32 *)(pvars + 0x48)) * fast_cos(*(f32 *)(pvars + 0x4C));
                offset.z = *(f32 *)(pvars + 0x44) * fast_cos(*(f32 *)(pvars + 0x48)) * fast_cos(*(f32 *)(pvars + 0x4C));
                offset.x = offset.w = 0.0f;
                matrix_from_angles(rotation, moby + 0xF0);
                vec4_transform(&offset, &offset, rotation);
                vec_add_ba(moby + 0x10, pvars + 0x20, &offset);
                if (coll_line(&prev_pos, moby + 0x10, 6, *(void **)(pvars + 0x30), 0) != 0) {
                    radius = *(f32 *)(pvars + 0x44) * 0.7f;
                    *(f32 *)(pvars + 0x44) = radius;
                    hit = 1;
                } else {
                    break;
                }
                if (!(0.1f < radius)) {
                    break;
                }
            }
            if (hit) {
                *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0x10) - prev_pos.x, *(f32 *)(moby + 0x14) - prev_pos.y);
                *(f32 *)(moby + 0xF4) = -fast_atan2(vec_distance_xy(&prev_pos, moby + 0x10), *(f32 *)(moby + 0x18) - prev_pos.z);
                *(s32 *)(pvars + 0x3C) = 0;
                *(s32 *)(pvars + 0x40) = 0;
            }
        }
    }
    if (*(f32 *)(moby + 0x10) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        moby_remove(moby);
        return;
    }
    {
        CorkscrewShotDamageRecord damage_info;

        damage_info.owner = *(void **)(pvars + 0x30);
        damage_info.flags = 0x1030001;
        damage_info.f1C = *(f32 *)(pvars + 0x5C);
        damage_info.dir = forward;
        damage_info.w20 = 1;
        set_vector_length_xy(&damage_info, &damage_info, 1.0f);
        damage_info.dir.z = 1.0f;
        damage_info.dir.w = 5627.9248f;
        damage_info.b18 = 3;
        damage_info.b19 = 3;
        damage_info.oclass = *(u16 *)(moby + 0xAA);
        damage_info.w28 = *(s32 *)(pvars + 0x60);
        if (coll_line(&prev_pos, moby + 0x10, 0, *(void **)(pvars + 0x30), &damage_info) != 0) {
            CorkscrewShotHit *collision = &collision_result;

            if (collision->hit != 0) {
                if (collision->hit != *(u8 **)(pvars + 0x30) && *(s16 *)(collision->hit + 0xAA) != 0x1092) {
                    moby[0xBC] = 2;
                    *(vu0_v4 *)(moby + 0x10) = collision->pos;
                    vec_reflect(&bounce_dir, &forward, &collision->nrm);
                    vec_set_length(&bounce_dir, &bounce_dir, 0.040000003f);
                    blast_pieces_spawn(moby, &bounce_dir, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1, -1, 0,
                                      0x1010001);
                    moby_remove(moby);
                    return;
                }
            } else if (collision->n1C > 0) {
                moby[0xBC] = 1;
                *(vu0_v4 *)(moby + 0x10) = collision->pos;
                vec_reflect(&bounce_dir, &forward, &collision->nrm);
                vec_set_length(&bounce_dir, &bounce_dir, 0.040000003f);
                blast_pieces_spawn(moby, &bounce_dir, 0, 0.0f, *(f32 *)(pvars + 0x5C), 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, 0, 1, 1,
                                  -1, 0, 0x1010001);
                moby_remove(moby);
                return;
            }
        } else if (timer_tick(pvars + 0x34) != 0) {
            moby_remove(moby);
            return;
        }
    }
    if (*(s32 *)(pvars + 0x34) % 0x1B == 0) {
        if (func_0013D3E0() & 1) {
            *(f32 *)(pvars + 0x50) *= rand_range(-0.7f, -1.5f);
        }
        if (func_0013D3E0() & 1) {
            *(f32 *)(pvars + 0x54) *= rand_range(-0.6f, -1.6f);
        }
    }
}
/* localdecomp:end func_L18_00320C30 */

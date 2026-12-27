#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `vehicle_type0_suspension`. Constants changed from PAL to NTSC-U: 38 -> 46; 9
 * -> 11; 0.04 -> 0.0333333; 37 -> 45.
 */
/* localdecomp:start func_L39_0052D998 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x18];
    u8 *unk_18;
    u8 pad1C[4];
    vu0_v4 unk_20;
    vu0_v4 unk_30;
    vu0_v4 unk_40;
} S_0052DF20;

extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);
extern void hero_clear_attacker_mp(u8 *);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec4_transform_us(void *, void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);

__asm__(".extern D_L39_002440A0, 16");
extern vu0_v4 world_up_mp_us __attribute__((section(".sdata")));
extern S_0052DF20 D_L39_0025F840_0052D998;
extern vu0_v4 coll_hit_normal_mp_us;
extern f32 vehicle_type0_suspension_lengths_us[] __attribute__((section(".sdata")));
extern const f32 vehicle_type0_suspension_ground_offsets_us[] __attribute__((section(".sdata")));
extern const f32 vehicle_type0_suspension_air_offsets_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AC50_0052D998, 4");
extern vu0_v4 D_L39_0024AC50_0052D998[] __attribute__((section(".sdata")));

/* Returns the body-space offset of suspension corner idx. */
static __inline__ vu0_v4 *wheel_offset_0052DF20(s32 idx) {
    return &D_L39_0024AC50_0052D998[idx];
}

/* Hover suspension: casts a ray down from each of the four corners and pushes and tilts the
   vehicle by how compressed each is. Water-like or deadly surface types eject the occupants, and
   certain moby classes underneath clear the record flag 0x800. */
void vehicle_type0_suspension_us(MpHoverVehicleSuspensionUpdateView *a0) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 normal;
    vu0_v4 tmp;
    vu0_v4 gravity;
    vu0_v4 push;
    struct VehicleType0SuspensionRecord *veh;
    struct Moby *moby;
    s32 i;
    s32 was_flag;
    s32 can_flag;
    s32 local;
    s32 n_free;
    s32 hit;
    s32 id;
    f32 sum;
    f32 gap;
    f32 rest;
    f32 k;
    f32 ratio;

    was_flag = a0->unk_713;
    can_flag = 1;
    veh = a0->unk_6D0;
    sum = 0.0f;
    moby = veh->moby;
    local = ((s32)veh->unk_2F8 >> 2) & 1;
    vec_scale_us(&gravity, &world_up_mp_us, -0.002f);
    qzero(&normal);
    if (a0->unk_7A8 != 0) {
        moby->position.z += a0->unk_7A4;
        a0->unk_7A8 = 0;
    }
    a0->unk_713 = 0;
    veh->unk_300 = 1;
    if (local != 0) can_flag = 1;
    n_free = 4;
    for (i = 0; i < 4; i++) {
        tmp = *wheel_offset_0052DF20(i);
        vec_rotate_by_matrix_us(&from, &tmp, moby->matrix);
        vec_add_ab(&from, &from, &moby->position);
        to = from;
        from.z += 1.5f;
        to.z -= vehicle_type0_suspension_lengths_us[i];
        if (coll_line_us(&from, &to, 0xC24, moby, 0) != 0) {
            hit = collision_hit_material_us();
            n_free--;
            if (D_L39_0025F840_0052D998.unk_18 != 0) {
                id = ((struct Moby *)D_L39_0025F840_0052D998.unk_18)->oclass;
            } else {
                id = -1;
            }
            if (id >= 0 && local != 0) {
                if (id == 0x1B23 || id == 0x19AF || id == 0x19B2 || id == 0x1A29) {
                    can_flag = 0;
                }
            }
            if (D_L39_0025F840_0052D998.unk_18 == 0 || id != 0x10C4) {
                if (hit == 0xD || hit == 3 || hit == 0xB) {
                    if (0.0f < veh->unk_308) {
                        a0->unk_710 |= 8;
                        if (moby->class_byte != 9 && moby->class_byte != 10) {
                            if (veh->ratchet_2D8 != 0) {
                                hero_clear_attacker_mp(veh->ratchet_2D8);
                            }
                            if (veh->ratchet_2DC != 0) {
                                hero_clear_attacker_mp(veh->ratchet_2DC);
                            }
                        }
                        if (local != 0) {
                            vehicle_guber_event_new(veh, -1, 0xE, -1);
                        }
                    }
                }
            }
            tmp = coll_hit_normal_mp_us;
            vec_set_length_us(&normal, &tmp, 1.0f);
            if (normal.z < 0.707f) {
                continue;
            }
            if (a0->unk_715 == 1 && a0->unk_71A >= 0x2E && hit == 5) {
                a0->unk_713 = 1;
            }
            veh->unk_300 = 0;
            vec_sub_ba(&tmp, &D_L39_0025F840_0052D998.unk_20, &from);
            gap = vec_length_us(&tmp) - 1.5f;
            if (gap < 0.0f) {
                moby->position.z -= gap;
                gap = 0.0f;
            }
            rest = vehicle_type0_suspension_ground_offsets_us[i] - gap;
            vec4_transform_us(&push, &normal, veh->unk_1B0);
            gap = vehicle_type0_suspension_lengths_us[i] - gap;
            ratio = gap / vehicle_type0_suspension_lengths_us[i];
            k = gap * 0.025f;
            if (a0->unk_713 != 0 && i >= 2 && a0->unk_71A >= 0x2E) {
                k *= 0.5f;
            }
            vec_scale_us(&tmp, &push, k);
            vec_add_ba(&a0->unk_660[i], &a0->unk_660[i], &tmp);
            vec_scale_us(&tmp, &world_up_mp_us, k * (ratio * 0.275f * ratio));
            vec_add_ab(&a0->unk_6A0, &a0->unk_6A0, &tmp);
            a0->unk_6B0[i] = rest;
        } else {
            if (was_flag == 0 || veh->unk_302 >= 11) {
                vec_add_ab(&a0->unk_660[i], &a0->unk_660[i], &gravity);
            }
            approach_float_us(&a0->unk_6B0[i], vehicle_type0_suspension_air_offsets_us[i], 0.0333333351f);
        }
        sum += vehicle_type0_suspension_lengths_us[i] - a0->unk_6B0[i];
    }
    if (n_free >= 2 && local != 0) {
        veh->unk_2F8 &= ~0x800;
    }
    if (was_flag != 0 && veh->unk_300 != 0 && veh->unk_302 < 0x2D) {
        a0->unk_713 = 1;
    }
    if (a0->unk_754 == 0) {
        a0->unk_7A8 = 1;
        approach_float_us(&a0->unk_7A4, (1.0f - sum * 0.25f / vehicle_type0_suspension_lengths_us[0]) * -0.8f, 0.0333333351f);
        moby->position.z -= a0->unk_7A4;
    }
    if (local != 0 && can_flag != 0) {
        veh->unk_2F8 |= 0x800;
    } else {
        veh->unk_2F8 &= ~0x800;
    }
}
/* localdecomp:end func_L39_0052D998 */

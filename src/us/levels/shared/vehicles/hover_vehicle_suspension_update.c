#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L09_003C6758 */
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern void hero_death_done_us(void);
extern void hover_vehicle_reset(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_set_state(void *, int, int);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec4_transform_us(void *, void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern vu0_v4 world_up_axis_tyhrranosis_us __attribute__((section(".sdata")));
__asm__(".extern D_L09_001D9BA0, 16");
extern f32 hover_vehicle_probe_lengths_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001E2338, 16");
extern vu0_v4 hover_vehicle_probe_offsets_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE910, 4");
extern u8 coll_result_tyhrranosis_us[];
extern f32 hover_vehicle_probe_rest_heights_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DEA08, 16");
extern f32 hover_vehicle_probe_droops_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE9F8, 16");
extern struct Hero hero_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 *unk_18;
} HoverVehicleSuspensionUpdateColl;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u8 *unk_18;
} HoverVehicleSuspensionUpdateCollView;


typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} HoverVehicleSuspensionUpdateUnk71C;


/* the vehicle's four probe offsets */
static __inline__ vu0_v4 *probe_003C6758(s32 i) {
    return &hover_vehicle_probe_offsets_us[i];
}

/* the last collision query's result */
static __inline__ u8 *coll_003C6758(void) {
    return coll_result_tyhrranosis_us;
}

/* the probes' ground depths in the vehicle's state */
static __inline__ f32 *depth_003C6758(struct HoverVehicleSuspensionRecord *h) {
    return (f32 *)h->unk_6B0;
}

/* Hover suspension: casts four probes down from the vehicle's corners and pushes it up and tilts
   it by how compressed each is. Landing on certain surface types sends the vehicle back to its
   spawn point, ejecting the hero. */
void hover_vehicle_suspension_update_us(struct HoverVehicleSuspensionRecord *h) {
    vu0_v4 start, end, force, sample, gravity, local;
    s32 i;
    s32 offset;
    s32 was;
    struct HoverVehicleSuspensionMotion *params;
    struct HoverVehicleSuspensionBody *body;
    f32 total;

    total = 0.0f;
    params = h->motion;
    was = h->was;
    body = params->vehicle;
    vec_scale_us(&gravity, &world_up_axis_tyhrranosis_us, -0.002f);
    qzero(&force);
    if (h->unk_7A8) {
        body->position.z += h->unk_7A4;
        h->unk_7A8 = 0;
    }
    h->was = 0;
    params->unk_128 = 1;
    for (i = 0, offset = 0; i < 4; offset += 4, i++) {
        s32 material, type;
        f32 distance, depth, fraction, strength;
        struct Moby *obj;
        u8 *coll;
        sample = *probe_003C6758(i);
        vec_rotate_by_matrix_us(&start, &sample, body->unk_C0);
        vec_add_ab(&start, &start, &body->position);
        end = start;
        start.z += 1.5f;
        end.z -= hover_vehicle_probe_lengths_us[i];
        if (coll_line_us(&start, &end, 0xC24, body, 0)) {
            material = collision_hit_material_us();
            type = -1;
            coll = coll_003C6758();
            obj = ((HoverVehicleSuspensionUpdateColl *)coll)->unk_18;
            if (obj) {
                type = obj->oclass;
            }
            if (type >= 0) {
                if (type == 0x1ADE) {
                    goto missed;
                }
                if (type == 0x1BAE) {
                    damage_queue_add(obj, body, 1, coll + 0x20, params->push,
                                      params->unk_138 / ((HoverVehicleSuspensionUpdateUnk71C *)(*(u8 **)&h->unk_71C[4]))->unk_0C * 40.0f + 60.0f);
                }
            }
            if (!((HoverVehicleSuspensionUpdateCollView *)coll_003C6758())->unk_18 || type != 0x10C4) {
                if (material == 1 || material == 13 || material == 3 || material == 11) {
                    if (params->unk_130 > 0.0f) {
                        h->unk_710 |= 8;
                        if (((HoverVehicleSuspensionUpdateHero *)&hero_us)[0].unk_19E0 == body) {
                            struct Moby *p;
                            hero_us.camera_request = 0;
                            ((HoverVehicleSuspensionUpdateHero *)&hero_us)[0].unk_19E4 = -1;
                            ((HoverVehicleSuspensionUpdateHero *)&hero_us)[0].unk_19E0 = 0;
                            p = hero_us.body_moby;
                            p->collision = p->pclass->collision;
                            hero_death_done_us();
                        }
                        hover_vehicle_reset(body);
                        body->position = params->position;
                        body->rotation = params->rotation;
                        mat3_from_euler_vu0_us(body->unk_C0, &body->rotation);
                        moby_set_state(body, 1, -1);
                        return;
                    }
                }
            }
            *(vu0_q *)&sample = *(vu0_q *)&((struct CollResult *)coll_result_tyhrranosis_us)->normal;
            vec_set_length_us(&force, &sample, 1.0f);
            if (force.z < 0.707f) {
                continue;
            }
            if (h->unk_715 == 1 && h->unk_71A >= 0x2E && material == 5) {
                h->was = 1;
            }
            params->unk_128 = 0;
            vec_sub_ba(&sample, coll_result_tyhrranosis_us + 0x20, &start);
            distance = vec_length_us(&sample) - 1.5f;
            if (distance < 0.0f) {
                body->position.z -= distance;
                distance = 0.0f;
            }
            depth = *(f32 *)((u8 *)hover_vehicle_probe_rest_heights_us + offset) - distance;
            vec4_transform_us(&local, &force, params);
            strength = hover_vehicle_probe_lengths_us[i] - distance;
            fraction = strength / hover_vehicle_probe_lengths_us[i];
            strength *= 0.025f;
            if (h->was && i >= 2 && h->unk_71A >= 0x2E) {
                strength *= 0.5f;
            }
            vec_scale_us(&sample, &local, strength);
            vec_add_ba((u8 *)&h->unk_00[1632] + i * 16, (u8 *)&h->unk_00[1632] + i * 16, &sample);
            vec_scale_us(&sample, &world_up_axis_tyhrranosis_us, strength * (fraction * 0.275f * fraction));
            vec_add_ab(&h->unk_6A0, &h->unk_6A0, &sample);
            *(f32 *)((u8 *)depth_003C6758(h) + offset) = depth;
        } else {
        missed:
            if (!was || params->unk_12A >= 11) {
                vec_add_ab((u8 *)&h->unk_00[1632] + i * 16, (u8 *)&h->unk_00[1632] + i * 16, &gravity);
            }
            approach_float_us((f32 *)h->unk_6B0 + i, *(f32 *)((u8 *)hover_vehicle_probe_droops_us + offset), 0.033333335f);
        }
        total += hover_vehicle_probe_lengths_us[i] - *(f32 *)((u8 *)depth_003C6758(h) + offset);
    }
    if (was && params->unk_128 && params->unk_12A < 0x2D) {
        h->was = 1;
    }
    if (h->unk_754 == 0) {
        h->unk_7A8 = 1;
        approach_float_us(&h->unk_7A4, (1.0f - total * 0.25f / hover_vehicle_probe_lengths_us[0]) * -0.8f, 0.033333335f);
        body->position.z -= h->unk_7A4;
    }
}
/* localdecomp:end func_L09_003C6758 */

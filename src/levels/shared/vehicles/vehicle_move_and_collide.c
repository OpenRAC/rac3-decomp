#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_move_and_collide.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct VehicleMoby {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} VehicleMoby;
typedef struct VehiclePvars {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} VehiclePvars;

/* declared by functions of L18_003514B8.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L18_00351548 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) V_00351548;

extern s32 challenge_mode_active(void);
extern void joint_layer_hook(void *, s32, void *);
extern void mat3_identity(void *);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_align_to_up(u8 *);
extern s32 level_current;
extern s32 level_current_00351548;
__asm__(".extern D_001D545C_00351548, 16");
extern u8 annihilation_alt_scale_flag[];
extern f32 vehicle_health_scale_annihilation_alt;
extern f32 vehicle_health_scale_by_level[];
extern u128_t vehicle_default_up __attribute__((section(".sdata")));
extern s32 level_custom_gravity_vehicle;
extern V_00351548 vehicle_gravity_center __attribute__((section(".sdata")));

/* Initializes the vehicle: clears its motion, sets health by level (scaled in challenge mode),
   sets up its joints and, on round worlds, its up direction from the planet's center. */
void vehicle_state_init(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 health_scale;
    s32 level_id;
    s32 level_id2;
    s32 i;
    V_00351548 up;

    health_scale = 1.0f;
    (*(u8 **)(moby + 0x24))[0x46] = 13;
    *(s32 *)(pvars + 0x350) = 0;
    qzero(pvars + 0x290);
    *(s32 *)(pvars + 0x354) = 0;
    qzero(pvars + 0x2A0);
    qzero(pvars + 0x2B0);
    qzero(pvars + 0x3F0);
    if (challenge_mode_active() != 0) {
        level_id = level_current;
        health_scale = level_id == 7 && annihilation_alt_scale_flag[0] ? vehicle_health_scale_annihilation_alt : vehicle_health_scale_by_level[level_id];
    }
    level_id2 = level_current_00351548;
    if (level_id2 == 0x12) {
        s32 n = health_scale * 400.0f;
        *(s16 *)(pvars + 0x34) = n;
        *(f32 *)(pvars + 0x30) = n;
    } else if (level_id2 == 0x14) {
        *(s16 *)(pvars + 0x34) = 400;
        *(f32 *)(pvars + 0x30) = 400.0f;
    } else if (level_id2 == 0x1A) {
        s32 n = health_scale * 300.0f;
        *(s16 *)(pvars + 0x34) = n;
        *(f32 *)(pvars + 0x30) = n;
    } else if (level_id2 == 0x1D) {
        s32 n = health_scale * 100.0f;
        *(s16 *)(pvars + 0x34) = n;
        *(f32 *)(pvars + 0x30) = n;
    } else {
        s32 n = health_scale * 150.0f;
        *(s16 *)(pvars + 0x34) = n;
        *(f32 *)(pvars + 0x30) = n;
    }
    pvars[0x3E] = 3;
    pvars[0x38] = 1;
    pvars[0x58] = 30;
    pvars[0x5A] = 32;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.8f;
    *(f32 *)(pvars + 0x368) = *(f32 *)(moby + 0x18);
    qzero(pvars + 0x2C0);
    *(f32 *)(pvars + 0x390) = 0.05235988f;
    *(s32 *)(pvars + 0x3AC) = -1;
    *(s32 *)(pvars + 0x3D4) = 8;
    *(s32 *)(pvars + 0x3D8) = 21;
    *(s32 *)(pvars + 0x3DC) = 5;
    *(s32 *)(pvars + 0x3E0) = 50;
    *(f32 *)(pvars + 0x388) = 0.0f;
    *(f32 *)(pvars + 0x38C) = 0.0f;
    *(f32 *)(pvars + 0x394) = 0.0f;
    *(f32 *)(pvars + 0x39C) = 0.0f;
    *(f32 *)(pvars + 0x398) = 0.0f;
    *(f32 *)(pvars + 0x3A0) = 0.0f;
    *(f32 *)(pvars + 0x360) = 0.0f;
    *(f32 *)(pvars + 0x364) = 0.0f;
    *(f32 *)(pvars + 0x3A4) = 0.0f;
    *(f32 *)(pvars + 0x3A8) = 0.0f;
    pvars[0x380] = 0;
    pvars[0x381] = 0;
    *(s32 *)(pvars + 0x3B8) = 0;
    *(s16 *)(pvars + 0x37E) = 0;
    *(s32 *)(pvars + 0x374) = 0;
    *(s32 *)(pvars + 0x378) = 0;
    *(s16 *)(pvars + 0x37C) = 0;
    *(s32 *)(pvars + 0x3E4) = 0;
    *(s32 *)(pvars + 0x3E8) = 0;
    for (i = 0; i < 2; i++) {
        if (pvars[0x91 + i * 0x40] == 0) {
            joint_layer_hook(moby, i + 4, pvars + 0x90 + i * 0x40);
        }
        if (pvars[0x111 + i * 0x40] == 0) {
            joint_layer_hook(moby, i + 2, pvars + 0x110 + i * 0x40);
        }
        if (pvars[0x191 + i * 0x40] == 0) {
            joint_layer_hook(moby, i + 9, pvars + 0x190 + i * 0x40);
        }
    }
    mat3_identity(pvars + 0x2D0);
    *(u128_t *)(pvars + 0x3C0) = vehicle_default_up;
    *(s32 *)(pvars + 0x3BC) = level_custom_gravity_vehicle == 0;
    if (*(s32 *)(pvars + 0x3BC) == 0) {
        vec_sub_ab(&up, moby + 0x10, &vehicle_gravity_center);
        vec_set_length(&up, &up, 1.0f);
        *(u128_t *)(pvars + 0x3C0) = *(u128_t *)&up;
        vehicle_align_to_up(moby);
    }
    if (*(f32 *)(pvars + 0x444) <= 0.0f) {
        *(f32 *)(pvars + 0x444) = 3.0f;
    }
    if (*(s32 *)(pvars + 0x80) > 0) {
        void *vtable = class_vtable_get_kind0(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x80) = -1;
        pvars[0x8E] = 1;
        pvars[0x8F] = 9;
        ((void (*)(void *))(*(void **)vtable))(moby);
    } else {
        moby_set_state(moby, 0, 1);
    }
    *(u128_t *)(pvars + 0x420) = *(u128_t *)(moby + 0x10);
    *(u128_t *)(pvars + 0x2D0) = *(u128_t *)(moby + 0xC0);
    *(u128_t *)(pvars + 0x2E0) = *(u128_t *)(moby + 0xD0);
    *(u128_t *)(pvars + 0x2F0) = *(u128_t *)(moby + 0xE0);
}
/* localdecomp:end func_L18_00351548 */

/* localdecomp:start func_L18_00351908 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00351908;
typedef struct {
    V_00351908 r[3];
} VehicleCollideBasis;
typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *list;
    u8 pad24[0xC];
} VehicleCollidePath;
typedef struct {
    u8 pad0[0x20];
    VehicleCollidePath paths[1];
} VehicleCollidePathSet;
typedef struct {
    u8 pad0[4];
    void (*begin)(void);
    void (*end)(void);
} VehicleCollideHooks;

extern u8 *hero_moby[];
typedef struct {
    u8 pad0[0x24];
    u8 *cls;
    u8 pad28[0x70];
    s32 x98;
    u8 pad9C[0x64];
} VehicleCollideMoby;
extern VehicleCollideMoby *vehicle_moby_instances;
__asm__(".extern D_L18_001E009C, 16");
extern u8 *vehicle_level_cuboids;
__asm__(".extern D_L18_001E0180, 16");
extern VehicleCollidePathSet *vehicle_level_paths;
__asm__(".extern D_L18_001DFD4C, 16");
extern V_00351908 coll_resolved_position_vehicle;
extern V_00351908 coll_hit_normal_vehicle;
typedef struct {
    u8 pad0[0x19E0];
    void *x19E0;
    u8 pad19E4[0xBE0];
    s32 x25C4;
} VehicleCollideHeroView;
extern VehicleCollideHeroView hero;

extern VehicleCollideHooks *class_vtable_get(s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vehicle_align_to_up(u8 *);
extern void vehicle_restore_position(u8 *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern f32 dist2_xy(void *, void *);
extern void segment_closest_point_xy(void *, void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void raycast_to_gravity_center_front(void *, void *, s32, void *, f32);
extern f32 coll_sphere_cast(void *, void *, s32, f32, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 func_L01_003FDCA0(void *, s32, f32);

/* Moves the vehicle by its velocity: applies wind or boundary pushes, limits height (or distance
   from the planet's center), sweeps a sphere for collisions and slides along what it hits, then
   clamps it inside the world. Returns 1 if it struck something. */
s32 vehicle_move_and_collide(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_00351908 destination;
    V_00351908 t10;
    V_00351908 tmp;
    V_00351908 hit_normal;
    V_00351908 movement;
    V_00351908 prev_normal;
    V_00351908 t60;
    V_00351908 radial;
    V_00351908 t80;
    V_00351908 t90;
    s32 ret = 0;
    s32 second_pass = 0;
    s32 bounce_count = 0;
    s32 rider_blocked = 0;
    VehicleCollideHooks *hooks;
    vu0_q start;
    s32 *part_ids;
    s32 i = 0;
    s32 k = 0;
    f32 distance = 0.0f;
    f32 hit_fraction = 0.0f;
    f32 into_wall = 0.0f;
    s32 j = 0;

    if (moby[0x20] != 5) {
        u8 *p = hero_moby[0];
        if (*(s32 *)(p + 0x9C) != 0 || *(s32 *)(p + 0x98) != 0) {
            rider_blocked = 1;
            *(s32 *)(p + 0x9C) = -1;
        }
    }
    hooks = class_vtable_get(0x1E6F, 0, 12);
    if (hooks != 0) {
        hooks->begin();
    }
    part_ids = (s32 *)(pvars + 0x308);
    vehicle_restore_position(moby);
    for (k = 0; k < 18; k++) {
        if (part_ids[k] != -1) {
            VehicleCollideMoby *m = &vehicle_moby_instances[part_ids[k]];
            m->x98 = *(s32 *)(m->cls + 0x10);
        }
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        if (*(s32 *)(pvars + 0x3EC) != -1 && point_in_cuboid(moby + 0x10, *(s32 *)(pvars + 0x3EC), 0) == 0) {
            vec_sub_ba(&tmp, vehicle_level_cuboids + ((*(s32 *)(pvars + 0x3EC) << 7) + 0x30), moby + 0x10);
            tmp.z = 0.0f;
            vec_set_length(&tmp, &tmp, 0.0003f);
            vec_add_ab(pvars + 0x3F0, pvars + 0x3F0, &tmp);
        } else if (*(s32 *)(pvars + 0x43C) != -1 && point_in_shape_group(moby + 0x10, *(s32 *)(pvars + 0x43C)) == 0) {
            VehicleCollidePath *e = &vehicle_level_paths->paths[*(s32 *)(pvars + 0x43C)];
            s32 best = -1;
            s32 second = -1;
            f32 d1 = 999999.0f;
            f32 d2 = 999999.0f;
            for (i = 0; i < e->count; i++) {
                f32 dist = dist2_xy(vehicle_level_cuboids + (e->list[i] << 7) + 0x30, moby + 0x10);
                if (dist < d1) {
                    second = best;
                    d2 = d1;
                    d1 = dist;
                    best = i;
                } else if (dist < d2) {
                    d2 = dist;
                    second = i;
                }
            }
            segment_closest_point_xy(&t90, vehicle_level_cuboids + (best << 7) + 0x30, vehicle_level_cuboids + (second << 7) + 0x30, moby + 0x10);
            vec_sub_ba(&tmp, &t90, moby + 0x10);
            tmp.z = 0.0f;
            vec_set_length(&tmp, &tmp, 0.0003f);
            vec_add_ab(pvars + 0x3F0, pvars + 0x3F0, &tmp);
        } else {
            *(f32 *)(pvars + 0x3F0) = *(f32 *)(pvars + 0x3F0) - *(f32 *)(pvars + 0x3F0) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F0)) < 0.01f) {
                *(f32 *)(pvars + 0x3F0) = 0.0f;
            }
            *(f32 *)(pvars + 0x3F4) = *(f32 *)(pvars + 0x3F4) - *(f32 *)(pvars + 0x3F4) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F4)) < 0.01f) {
                *(f32 *)(pvars + 0x3F4) = 0.0f;
            }
            *(f32 *)(pvars + 0x3F8) = *(f32 *)(pvars + 0x3F8) - *(f32 *)(pvars + 0x3F8) * 0.09f;
            if (fabs_asm(*(f32 *)(pvars + 0x3F8)) < 0.01f) {
                *(f32 *)(pvars + 0x3F8) = 0.0f;
            }
        }
        vec_add_ab(pvars + 0x290, pvars + 0x290, pvars + 0x3F0);
        if (*(f32 *)(moby + 0x18) > *(f32 *)(pvars + 0x300)) {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0x300);
            if (0.0f < *(f32 *)(pvars + 0x298)) {
                *(f32 *)(pvars + 0x298) = 0.0f;
            }
        } else if (*(f32 *)(moby + 0x18) < *(f32 *)(pvars + 0x304)) {
            if (hero.x25C4 == 0x31 && hero.x19E0 == moby) {
                *(f32 *)(pvars + 0x298) += 0.024f;
            }
        }
    } else {
        vec_sub_ab(&tmp, moby + 0x10, &vehicle_gravity_center);
        distance = vec_length(&tmp);
        vec_scale(&radial, &tmp, 1.0f / distance);
        if (distance < *(f32 *)(pvars + 0x304)) {
            vec_scale(&t60, &radial, *(f32 *)(pvars + 0x304));
            vec_add_ab(moby + 0x10, &vehicle_gravity_center, &t60);
        } else if (*(f32 *)(pvars + 0x300) < distance) {
            vec_scale(&t60, &radial, *(f32 *)(pvars + 0x300));
            vec_add_ab(moby + 0x10, &vehicle_gravity_center, &t60);
        }
        raycast_to_gravity_center_front(&t60, moby + 0x10, 0, moby, 3.0f);
        vec_scale(&tmp, &radial, 1.9f);
        vec_add_ab(&t60, &t60, &tmp);
        *(V_00351908 *)(pvars + 0x3C0) = radial;
        vehicle_align_to_up(moby);
        *(VehicleCollideBasis *)(moby + 0xC0) = *(VehicleCollideBasis *)(pvars + 0x2D0);
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        tmp = *(V_00351908 *)(pvars + 0x290);
    } else {
        vec_rotate_by_matrix(&tmp, pvars + 0x290, pvars + 0x2D0);
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0x18) += 0.5f;
    } else {
        vec_scale(&t80, &radial, 0.5f);
        vec_add_ab(moby + 0x10, moby + 0x10, &t80);
    }
    {
        vu0_q qv, qp, qt, qa, qr;
        __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(tmp));
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "j"(qp), "j"(qv));
        __asm__("lqc2 %0, %1" : "=j"(start) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("sqc2 %1, %0" : "=m"(destination) : "j"(qt));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(destination));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(start));
        __asm__("sqc2 %1, %0" : "=m"(movement) : "j"(qr));
    }
/* Sweep the sphere towards the destination; on a hit, remove the velocity into the surface. */
retry:
    hit_fraction = coll_sphere_cast(moby + 0x10, &destination, 0x84, 2.5f, moby);
    if (0.0f <= hit_fraction && hit_fraction < 1.0f) {
    collide:
        vec_set_length(&hit_normal, &coll_hit_normal_vehicle, 1.0f);
        vec_scale(&t90, &hit_normal, 0.008f);
        vec_add_ab(moby + 0x10, moby + 0x10, &t90);
        if (hit_fraction == 0.0f) {
            if (bounce_count == 0 || (bounce_count < 3 && 0.0f < vec3_dot(&prev_normal, &hit_normal))) {
                bounce_count++;
                second_pass = 0;
                prev_normal = hit_normal;
                goto retry;
            }
        }
        into_wall = vec3_dot(&movement, &hit_normal);
        vec_scale(&tmp, &hit_normal, into_wall * -1.01f);
        vec_add_ba(pvars + 0x290, pvars + 0x290, &tmp);
        vec_scale(&t10, &movement, hit_fraction);
        vec_add_ab(moby + 0x10, moby + 0x10, &t10);
        ret = 1;
        if (*(f32 *)(pvars + 0x298) < 0.0f) {
            *(f32 *)(pvars + 0x298) = 0.0f;
        }
        if (second_pass == 0) {
            vec_scale(&movement, pvars + 0x290, 1.0f - hit_fraction);
            vec_add_ba(&t90, moby + 0x10, &movement);
            hit_fraction = coll_sphere_cast(moby + 0x10, &t90, 0x84, 2.5f, moby);
            if (hit_fraction < 1.0f) {
                if (0.0f <= hit_fraction) {
                    second_pass = 1;
                    goto collide;
                }
            } else {
                vec_add_ab(moby + 0x10, moby + 0x10, &movement);
            }
        }
    } else {
        vec_add_ab(moby + 0x10, moby + 0x10, &movement);
    }
    for (j = 0; j < 4; j++) {
        s32 hit = 0;
        if (coll_sphere_push(moby + 0x10, 4, moby, 2.5f)) {
            *(V_00351908 *)(moby + 0x10) = coll_resolved_position_vehicle;
            hit = 1;
        }
        if (func_L01_003FDCA0(moby + 0x10, 0, 2.5f)) {
            *(V_00351908 *)(moby + 0x10) = coll_resolved_position_vehicle;
            hit = 1;
        }
        if (!hit) {
            break;
        }
    }
    if (*(s32 *)(pvars + 0x3BC) != 0) {
        *(f32 *)(moby + 0x18) -= 0.5f;
    } else {
        vec_sub_ab(moby + 0x10, moby + 0x10, &t80);
    }
    if (*(f32 *)(moby + 0x10) < 10.0f) {
        *(f32 *)(moby + 0x10) = 10.0f;
    }
    if (1013.0f < *(f32 *)(moby + 0x10)) {
        *(f32 *)(moby + 0x10) = 1013.0f;
    }
    if (*(f32 *)(moby + 0x14) < 10.0f) {
        *(f32 *)(moby + 0x14) = 10.0f;
    }
    if (1013.0f < *(f32 *)(moby + 0x14)) {
        *(f32 *)(moby + 0x14) = 1013.0f;
    }
    if (*(f32 *)(moby + 0x18) < 10.0f) {
        *(f32 *)(moby + 0x18) = 10.0f;
    }
    if (1013.0f < *(f32 *)(moby + 0x18)) {
        *(f32 *)(moby + 0x18) = 1013.0f;
    }
    for (k = 0; k < 18; k++) {
        if (part_ids[k] != -1) {
            VehicleCollideMoby *m = &vehicle_moby_instances[part_ids[k]];
            m->x98 = 0;
        }
    }
    if (rider_blocked != 0 && moby[0x20] != 5) {
        *(s32 *)(hero_moby[0] + 0x9C) = 0;
    }
    if (hooks != 0) {
        hooks->end();
    }
    *(f32 *)(pvars + 0x368) = *(f32 *)(moby + 0x18);
    *(V_00351908 *)(pvars + 0x420) = *(V_00351908 *)(moby + 0x10);
    return ret;
}
/* localdecomp:end func_L18_00351908 */

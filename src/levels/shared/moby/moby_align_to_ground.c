#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_align_to_ground.h"

typedef int Q_003CAE68 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *pDC;
} HoverSoundSlot;
typedef struct {
    u8 pad0[0xC0];
    f32 v270[4];
    u8 padD0[0x58];
    s16 h128;
} HoverVehicleSoundMotion;
typedef struct {
    u8 pad0[0x6B0];
    f32 f6B0[4];
    u8 pad6C0[0x10];
    HoverVehicleSoundMotion *p6D0;
    u8 pad6D4[0x78];
    f32 f74C;
    u8 pad750[0x28];
    s32 h778;
    s32 h77C;
    s32 h780;
    s32 h784;
    s32 state788;
    s16 h78C;
    u8 pad78E[2];
    f32 f790[4];
    s16 h7A0;
    s16 h7A2;
} HoverVehicleSoundPvars;
typedef struct {
    u8 pad0[0x68];
    HoverVehicleSoundPvars *sub;
    u8 pad6C[0x50];
    u8 bBC;
    u8 padBD[0x3B];
    f32 fF8;
} HoverVehicleSoundMoby;

/* declared by functions of L09_003CAC70.c, which this file was cut from */
extern s32 level_current;
extern f32 vec_distance_squared(void *, void *);
extern void hover_vehicle_reset(u8 *);
extern void hover_vehicle_seat_hero(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L09_003CB6C0 */
#include "vu0.h"

extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern u8 coll_hit_normal[];

/* Tilts the moby to match the ground: casts a ray from one unit up its up axis to one unit down
   and, on a hit, takes the surface normal as its new up axis and rebuilds its rotation. */
void moby_align_to_ground(u8 *moby) {
    vu0_v4 normal;
    vu0_v4 from;
    vu0_v4 to;

    from = *(vu0_v4 *)(moby + 0x10);
    vec_add_ba(&from, &from, moby + 0xE0);
    to = *(vu0_v4 *)(moby + 0x10);
    vec_scale(&normal, moby + 0xE0, -2.0f);
    vec_add_ab(&to, &to, &normal);
    if (coll_line(&from, &to, 4, moby, 0) != 0) {
        vec_set_length(&normal, coll_hit_normal, 1.0f);
        *(vu0_v4 *)(moby + 0xE0) = normal;
        vec3_cross(moby + 0xD0, moby + 0xC0, moby + 0xE0);
        vec3_cross(moby + 0xC0, moby + 0xE0, moby + 0xD0);
        matrix_to_angles(moby + 0xC0, moby + 0xF0);
    }
}
/* localdecomp:end func_L09_003CB6C0 */

/* localdecomp:start func_L09_003CB7B0 */
#include "vu0.h"

typedef int Q_003CB7B0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x1C];
    u16 h44;
    u8 b46;
} HoverVehicleMobyClass;
typedef struct {
    u8 pad0[0xC0];
    Q_003CB7B0 qC0;
    u8 padD0[0x10];
    Q_003CB7B0 qE0;
    Q_003CB7B0 qF0;
    void *p100;
    u8 pad104[0x20];
    s16 h124;
    u8 pad126[4];
    s16 h12A;
    u8 pad12C[2];
    s16 h12E;
    u8 pad130[8];
    f32 f138;
} HoverVehicleMotion;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x3E];
} HoverVehicleJointLayer;
typedef struct HoverVehiclePvars {
    f32 *p0;
    u8 pad4[0x2C];
    f32 f30;
    s16 h34;
    u8 pad36[8];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x1E];
    u8 b62;
    u8 pad63[0x16D];
    s32 w1D0;
    u8 pad1D4[0xA];
    u8 b1DE;
    u8 b1DF;
    HoverVehicleJointLayer slots[17];
    u8 pad620[0x30];
    f32 f650;
    f32 f654;
    f32 f658;
    u8 pad65C[0x74];
    HoverVehicleMotion *p6D0;
    u8 pad6D4[8];
    f32 f6DC;
    u8 pad6E0[0x30];
    u16 h710;
    u8 pad712[3];
    u8 b715;
    u8 pad716[0xA];
    void *p720;
    u8 pad724[0x34];
    s32 w758;
    s32 w75C;
    s16 h760;
    s16 h762;
    s32 w764[5];
    s32 w778;
    s32 w77C;
    s32 w780;
    s32 w784;
    s32 w788;
    u8 pad78C[4];
    s32 w790[4];
    u8 pad7A0[0x14];
    s32 w7B4[7];
    s32 w7D0;
} HoverVehiclePvars;
typedef struct HoverVehicleMoby {
    u8 pad0[0x10];
    f32 pos[4] __attribute__((aligned(16)));
    u8 b20;
    u8 pad21[3];
    HoverVehicleMobyClass *p24;
    u8 pad28[4];
    f32 f2C;
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x32];
    HoverVehiclePvars *sub;
    u8 pad6C[3];
    u8 b6F;
    u8 pad70[0x26];
    s16 h96;
    s32 w98;
    u8 pad9C[0x20];
    u8 bBC;
    u8 padBD[0x33];
    Q_003CB7B0 qF0;
} HoverVehicleMoby;

extern HoverVehicleMoby *moby_array;
extern s32 game_mode_current;
extern u8 annihilation_alt_scale_flag __attribute__((section(".data")));
extern f32 annihilation_alt_health_scale;
extern f32 challenge_health_scale_by_level[];
extern f32 hover_vehicle_max_health;
extern f32 hover_vehicle_max_health_level18;
extern HoverVehicleMotion hover_vehicle_motion_low[];
extern HoverVehicleMotion hover_vehicle_motion_high[];
extern u8 D_L09_002BB320[];
extern u8 D_L09_002BB3AC[];
extern s32 hero_state[];
extern u8 camera_transform_tyhrranosis[];
extern struct { u8 pad[0x1A4]; u32 w1A4; } *hero_pad;

extern s32 level_chunk_is_current_at(void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 challenge_mode_active(void);
extern void moby_set_state(u8 *, s32, s32);
extern void fill_words(void *, s32, s32);
extern void hover_vehicle_reset(u8 *);
extern void moby_align_to_ground(u8 *);
extern void joint_layer_hook(void *, s32, void *);
extern void (**class_vtable_get_kind0(s32, s32))(void *);
extern void hover_vehicle_gunner_anim_update(void *);
extern void hover_vehicle_seat_hero(u8 *);
extern void hover_vehicle_physics_update(void *);
extern void hover_vehicle_parts_update(void *);
extern void hover_vehicle_driver_fire(void *);
extern void hover_vehicle_dismount_hero(u8 *);
extern void hover_vehicle_try_mount(u8 *);
extern void hero_death_done(void);
extern void hover_vehicle_auto_turret_update(void *);
extern void hover_vehicle_damage_update(void *);
extern void skill_point_award(s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* Update function of the hover vehicle: hides or restores it, sets it up on first run, then by
   state (parked, driven, coasting after being left, respawning) runs mounting, physics, weapons,
   the gunner, damage and sounds. */
void hover_vehicle_update(HoverVehicleMoby *vehicle) {
    HoverVehiclePvars *pvars;
    HoverVehicleMotion *motion;
    HoverVehicleMoby *gunner;
    f32 health_scale;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    void (**handler)(void *);

    if (level_chunk_is_current_at(vehicle->pos) == 0) {
        return;
    }
    pvars = vehicle->sub;
    if (pvars->b62 == 1) {
        moby_remove(vehicle);
        return;
    }
    if (game_mode_current == 2) {
        if ((*(u8 *)&vehicle->h34 ^ 1) & 1) {
            vehicle->w98 = 0;
            vehicle->h34 = (vehicle->h34 | 0x41) & ~0x1000;
            moby_sounds_stop(vehicle, 1);
            pvars->w7D0 = 1;
        }
    } else if (pvars->w7D0 != 0) {
        vehicle->h34 &= ~0x41;
        vehicle->h34 |= vehicle->p24->h44 & 0x1000;
        vehicle->w98 = vehicle->p24->w10;
        pvars->w7D0 = 0;
    }
    motion = pvars->p6D0;
    switch (vehicle->b20) {
    case 0:
        for (i = 0; i < 7; i++) {
            if (pvars->w7B4[i] != -1) {
                HoverVehicleMoby *q = &moby_array[pvars->w7B4[i]];
                q->w98 = 0;
                q->h34 |= 0x41;
            }
        }
        vehicle->p24->b46 = 13;
        pvars->p0 = &vehicle->sub->f30;
        vehicle->h34 |= 0x5020;
        health_scale = 1.0f;
        if (challenge_mode_active()) {
            v = level_current;
            if (v == 7 && annihilation_alt_scale_flag != 0) {
                health_scale = annihilation_alt_health_scale;
            } else {
                health_scale = challenge_health_scale_by_level[v];
            }
        }
        if (level_current == 0x12) {
            pvars->f30 = hover_vehicle_max_health_level18 * health_scale;
            pvars->h34 = pvars->f30;
        } else if (level_current == 0x14) {
            pvars->f30 = 200.0f * health_scale;
            pvars->h34 = pvars->f30;
        } else {
            pvars->f30 = hover_vehicle_max_health * health_scale;
            pvars->h34 = pvars->f30;
        }
        pvars->b3E = 3;
        pvars->f40 = 0.95f;
        vehicle->h32 = 0x1FF;
        vehicle->b30 = 0xFF;
        if (pvars->w758 != -1) {
            gunner = &moby_array[pvars->w758];
            moby_set_state((u8 *)gunner, 1, -1);
            gunner->h34 |= 0x100;
            gunner->f2C = gunner->p24->f24 * 0.78f;
        }
        if (vehicle->pos[2] < 600.0f) {
            fill_words(hover_vehicle_motion_low, 0, 0x140);
            pvars->p6D0 = hover_vehicle_motion_low;
        } else {
            fill_words(hover_vehicle_motion_high, 0, 0x140);
            pvars->p6D0 = hover_vehicle_motion_high;
        }
        pvars->p6D0->h124 = 0;
        pvars->p6D0->p100 = vehicle;
        pvars->h760 = 0;
        pvars->w764[0] = 0;
        pvars->w764[1] = 0;
        pvars->w764[2] = 0;
        pvars->w764[3] = 0;
        pvars->w764[4] = 0;
        pvars->h762 = 0;
        pvars->w778 = -1;
        pvars->w77C = -1;
        pvars->w780 = -1;
        pvars->w784 = -1;
        pvars->w788 = 2;
        for (n = 3; n >= 0; n--) {
            pvars->w790[n] = 0;
        }
        pvars->w75C = 0;
        pvars->f6DC = vehicle->pos[2];
        if (level_current == 0x15CC || level_current == 0xBC2 || level_current == 0x18) {
            pvars->b715 = 0;
            pvars->p720 = D_L09_002BB320;
        } else {
            pvars->b715 = 1;
            pvars->p720 = D_L09_002BB3AC;
        }
        hover_vehicle_reset((u8 *)vehicle);
        moby_align_to_ground((u8 *)vehicle);
        pvars->p6D0->qE0 = *(Q_003CB7B0 *)vehicle->pos;
        pvars->p6D0->qF0 = vehicle->qF0;
        vehicle->f2C = vehicle->p24->f24 * 0.75f;
        for (j = 0; j < 17; j++) {
            if ((pvars->slots + j)->b1 == 0) {
                joint_layer_hook(vehicle, j, pvars->slots + j);
            }
        }
        if (pvars->w1D0 > 0) {
            handler = class_vtable_get_kind0(0x19E1, 0x6C);
            pvars->w1D0 = -1;
            pvars->b1DE = 5;
            pvars->b1DF = 0;
            (*handler)(vehicle);
        } else {
            if (pvars->w758 != -1) {
                hover_vehicle_gunner_anim_update(vehicle);
            }
            moby_set_state((u8 *)vehicle, 1, -1);
        }
        break;
    case 2:
        hover_vehicle_seat_hero((u8 *)vehicle);
        hover_vehicle_physics_update(vehicle);
        hover_vehicle_parts_update(vehicle);
        if (pvars->w758 == -1) {
            hover_vehicle_driver_fire(vehicle);
        }
        if (hero_pad->w1A4 & 0x10) {
            hover_vehicle_dismount_hero((u8 *)vehicle);
        }
        break;
    case 3:
        if (__builtin_fabsf(pvars->p6D0->f138) < 0.001f && __builtin_fabsf(pvars->f650) < 0.001f
            && __builtin_fabsf(pvars->f654) < 0.001f && __builtin_fabsf(pvars->f658) < 0.001f) {
            motion->f138 = 0.0f;
            qzero(&motion->qC0);
            moby_set_state((u8 *)vehicle, 1, -1);
        } else {
            hover_vehicle_physics_update(vehicle);
            hover_vehicle_parts_update(vehicle);
        }
    case 1:
        hover_vehicle_try_mount((u8 *)vehicle);
        break;
    case 4:
        if (vehicle->bBC == 0) {
            if (hero_state[0] == 0x31) {
                hover_vehicle_dismount_hero((u8 *)vehicle);
                hero_death_done();
            }
            moby_set_state((u8 *)vehicle, 1, -1);
            if (pvars->w758 != -1) {
                HoverVehicleMoby *q = &moby_array[pvars->w758];
                q->h34 &= ~0x41;
                q->h34 |= q->p24->h44 & 0x1000;
                q->w98 = q->p24->w10;
            }
        }
        break;
    }
    if (pvars->w758 != -1) {
        if (pvars->h710 & 4) {
            hover_vehicle_auto_turret_update(vehicle);
        }
        hover_vehicle_gunner_anim_update(vehicle);
    }
    hover_vehicle_damage_update(vehicle);
    vehicle->h96++;
    if (pvars->p6D0 != 0) {
        if (pvars->p6D0->h12A != 0) {
            pvars->p6D0->h12E = pvars->p6D0->h12A;
        }
        if (level_current == 0x12 && pvars->p6D0->h12A == 0 && pvars->p6D0->h12E > 100) {
            skill_point_award(0);
        }
    }
    if (vehicle->b31 != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis, vehicle->pos) < 484.0f) {
            moby_ground_probe(vehicle);
            vehicle->b6F = 20;
        }
    }
    hover_vehicle_sounds((HoverVehicleSoundMoby *)vehicle);
}
/* localdecomp:end func_L09_003CB7B0 */

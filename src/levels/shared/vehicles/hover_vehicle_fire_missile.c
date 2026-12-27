#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_fire_missile.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00545740 */
#include "vu0.h"


__asm__(".extern D_L39_0024AED8, 4");
extern f32 hover_vehicle_missile_damage;
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void vec_scale(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern u8 *homing_l39_projectile_spawn(s32 a0, void *a1, void *a2, s32 a3, s32 a4, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 shot_event_send(void *, s32, void *, s32, void *);


/* Fires one of the driver's two alternating shots from a vehicle, aimed along its heading and
   velocity; does nothing without a driver. A local shot (shooter_id -1) also sends the network
   event and starts the cooldown. */
void hover_vehicle_fire_missile(struct Moby *moby, u8 *target, u32 shooter_id) {
    vu0_v4 muzzle;
    vu0_v4 aim = {0.0f, 0.0f, 0.0f, 0.0f};
    vu0_v4 off;
    f32 m[16] __attribute__((aligned(16)));
    vu0_v4 o;
    struct HoverVehicleVars *pvars = moby->pvar;
    struct Moby *shot;
    struct HoverVehicleFireMissileRecord *g;
    struct VehicleRecord *p;
    u8 *rot;
    f32 yaw;
    f32 pitch;

    if ((s32)((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2D8 == 0) {
        return;
    }
    vec_sub_ba(&aim, target, &moby->position);
    rot = moby->matrix;
    yaw = fast_atan2(aim.x, aim.y);
    pitch = -fast_atan2(vec_length_xy(&aim), aim.z);
    aim = moby->matrix[0];
    vec_scale(&off, &pvars->drift_offset, 3.0f);
    vec_add_ab(&aim, &aim, &off);
    yaw = fast_atan2(aim.x, aim.y);
    pitch = -fast_atan2(vec_length_xy(&aim), aim.z);
    moby_point_position(moby, pvars->joint, &muzzle);
    matrix_transpose_rotation(m, rot);
    vec4_transform(&o, &pvars->drift_offset, m);
    shot = homing_l39_projectile_spawn((s32)moby, &muzzle, target, shooter_id, 0, yaw, pitch, o.x, hover_vehicle_missile_damage);
    if (shot == 0) {
        return;
    }
    shot->guber = *((HoverVehicleVarsUnk384 *)pvars->unk_384)->unk_2D8;
    if (shooter_id == 0xFFFFFFFF) {
        g = pvars->unk_384;
        p = g->unk_2D8;
        if (p == 0) {
            p = g->unk_2DC;
        }
        if (p != 0) {
            ((HoverVehicleFireMissileVars *)shot->pvar)->unk_60 = shot_event_send(p, 8, shot, 0, target);
        }
        pvars->timer_37E = 0xC;
    }
    pvars->joint ^= 1;
}
/* localdecomp:end func_L39_00545740 */

/* localdecomp:start func_L39_00545918 */
#include "vu0.h"

extern u8 *mp_active_pad;
extern struct MpMatchSettings *mp_staging_match_settings;
extern unsigned int hover_gunner_bomb_rumble;
extern u8 mp_game_cameras[];
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern int rumble_start_id(unsigned int, int);
extern s32 timer_tick_short(s16 *);
extern void hover_vehicle_fire_missile_00545918(u8 *a0, u8 *a1, u32 a2);

typedef struct {
    /* 0x000 */ u8 pad_00[0x1A0];
    /* 0x1A0 */ s32 unk_1A0;
} HoverVehicleFireMissilePad;


/* Driver's weapon update of a vehicle: draws the crosshair far along the camera's view, fires
   while the button is held if there is ammunition (8 shots), and reloads one shot every 21
   frames. */
void hover_vehicle_driver_weapon(struct Moby *moby) {
    vu0_v4 aim_point;
    struct HoverVehicleVars *pvars = moby->pvar;
    HoverVehicleFireMissilePad *pad = mp_active_pad;
    u8 *camera = mp_game_cameras;
    s32 local_index = 0;
    struct VehicleRecord *p;

    if (pvars->unk_384 != 0 && (p = ((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2D8) != 0) {
        pad = p->unk_2534;
        camera = p->camera;
        local_index = p->player;
    }
    moby->collision = 0;
    vec_scale(&aim_point, camera + 0x380, 250.0f);
    vec_add_ab(&aim_point, &aim_point, &moby->position);
    reticle_marker_add(local_index, moby, 0xFF0FFF0F, &aim_point, 0x23, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (pvars->timer > 0) {
        if (++pvars->counter > 10) {
            pvars->counter = 10;
        }
    } else {
        pvars->counter = 0;
    }
    if ((pad->unk_1A0 & 0x28) && pvars->unk_384 != 0
        && ((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2D8 != 0 && ((HoverVehicleDropBombRecord2Unk2D8 *)((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2D8)->unk_320 == 0
        && pvars->timer_37E == 0 && pvars->timer > 0 && pvars->counter >= 3) {
        if (mp_staging_match_settings->options.unlimited_ammo == 0) {
            pvars->timer -= 1;
        }
        pvars->timer2 = 0x15;
        if (pvars->unk_384 != 0 && (p = ((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2D8) != 0 && p->unk_1A14 != 0) {
            rumble_start_id(hover_gunner_bomb_rumble, (s32)p->unk_2534);
        }
        hover_vehicle_fire_missile_00545918(moby, (u8 *)&aim_point, 0xFFFFFFFF);
    }
    timer_tick_short(&pvars->timer_37E);
    if (--pvars->timer2 <= 0 && pvars->timer < 8) {
        pvars->timer2 = 0x15;
        pvars->timer += 1;
    }
    moby->collision = moby->pclass->collision;
}
/* localdecomp:end func_L39_00545918 */

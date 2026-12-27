#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/shared_gameplay_records.h"

/*
 * NTSC-U version of `vehicle_weapon_update` in src/levels/shared/vehicles/vehicle_hover_bob.c.
 * Constants changed from PAL to NTSC-U: 21 -> 25.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/weapon.h"
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L18_00352A50 */
extern void reticle_marker_add(s32, u8 *, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void rumble_start_id(s32, s32);
extern void vehicle_fire_shot_us(u8 *, f32 *, u32);
extern s32 timer_tick_short_us(u8 *);
extern u8 game_camera_block_l18_us[];
extern u8 *hero_pad_us;
extern s32 vehicle_fire_rumble_id_us;
__asm__(".extern D_L18_001DD360, 4");

static __inline__ u8 *Ent_00353658(s32 off) {
    return game_camera_block_l18_us + off;
}

/* struct WeaponRow control while the vehicle is ridden: places the reticle 250 units along the camera's
   forward row, and fires when a fire button is held, the cooldown is over and the charge count is
   positive. The count at pvar +0x3D4 climbs by one every 25 frames up to 8. Collision is switched
   off while this runs. */
void vehicle_weapon_update_us(struct Moby *a0) {
    f32 v[4];
    struct VehicleVars *s;
    struct Pad *g;
    s32 x;
    s32 n;
    s32 m;

    g = hero_pad_us;
    a0->collision = 0;
    s = a0->pvar;
    vec_scale_us(v, Ent_00353658(0x380), 250.0f);
    vec_add_ab(v, v, &a0->position);
    reticle_marker_add(0, a0, 0xFF0FFF0F, v, 0x23, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    if (s->count > 0) {
        s->unk_3E4 = s->unk_3E4 + 1;
        if (s->unk_3E4 >= 0xB) {
            s->unk_3E4 = 0xA;
        }
    } else {
        s->unk_3E4 = 0;
    }
    if ((g->held & 0x28) != 0 && s->timer_37E == 0 && s->count > 0 && s->unk_3E4 >= 3) {
        x = vehicle_fire_rumble_id_us;
        s->timer_3D8 = 0x19;
        rumble_start_id(x, 0);
        vehicle_fire_shot_us(a0, v, 0xFFFFFFFF);
    }
    timer_tick_short_us(&s->timer_37E);
    m = s->timer_3D8 - 1;
    s->timer_3D8 = m;
    if (m <= 0) {
        n = s->count;
        if (n < 8) {
            s->timer_3D8 = 0x19;
            s->count = n + 1;
        }
    }
    a0->collision = a0->pclass->collision;
}
/* localdecomp:end func_L18_00352A50 */

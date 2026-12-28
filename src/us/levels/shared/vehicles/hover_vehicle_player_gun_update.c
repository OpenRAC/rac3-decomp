#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/enemy.h"

/* localdecomp:start func_L09_003C53D8 */
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, f32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern void moby_point_position_us(void *, int, void *);
extern f32 vec_distance_us(void *, void *);
extern f32 *moby_damage_record_us(void *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void dir_from_angles_us(void *, float, float, float);
extern s32 challenge_mode_active(void);
extern void vehicle_bullet_spawn(void *, void *, void *, s32, f32);
extern void moby_play_sound_us(s32, s32, void *);
extern void timer_tick_short_us(void *);
extern void rumble_start_id(s32, s32);
extern struct Pad *hero_pad_us;
extern u8 camera_transform_tyhrranosis_us[];
extern s32 level_current_us;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_damage_scale_by_level_us[];
extern f32 annihilation_alt_damage_scale_us;
__asm__(".extern D_L09_001DAA30, 4");
extern s16 D_L09_001DE9BC;
__asm__(".extern D_L09_001DE9BC, 2");
extern f32 hover_vehicle_shot_damage_us;
__asm__(".extern D_L09_001DE9C0, 4");
extern s32 hover_vehicle_fire_rumble_us;
__asm__(".extern D_L09_001DE900, 4");


/* Player-fired gun of the hover vehicle: aim-assists from the muzzle, marks the chosen target on
   screen, and on the fire button spawns a bullet from alternate muzzle points. */
void hover_vehicle_driver_fire_us(struct Moby *obj) {
    vu0_v4 from;
    vu0_v4 dir;
    vu0_v4 aim;
    vu0_v4 end;
    vu0_v4 at;
    struct HoverVehicleVars *p;
    struct HoverVehicleMotion2 *q;
    u8 *t;
    struct DamageRecord *r;
    f32 d;
    f32 k;
    f32 f;

    p = obj->pvar;
    q = p->motion;
    aim = obj->matrix[0];
    obj->collision = 0;
    vec_scale_us(&from, &obj->matrix[2], 0.5f);
    vec_add_ab(&from, &from, &obj->position);
    t = gun_aim_target(&from, &aim, DEG_TO_RAD(7.0f), DEG_TO_RAD(5.0f), 40.0f, DEG_TO_RAD(10.0f), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, &at,
                          0, 0, 0, 1, 0, 1, -1, 0);
    obj->collision = obj->pclass->collision;
    moby_point_position_us(obj, p->unk_762 ? 0x12 : 0x11, &from);
    if (t != 0) {
        d = vec_distance_us(camera_transform_tyhrranosis_us, t + 0x10) / 150.0f;
        r = moby_damage_record_us(t);
        k = r ? r->aim_height : 0.1f;
        vec_scale_us(&end, t + 0xE0, k);
        vec_add_ba(&end, t + 0x10, &end);
        reticle_marker_add(0, obj, 0xFF0FFF0F, &end, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), 0.0f, 90.0f,
                          0.5f, 0.5f, 40.0f, 40.0f);
        vec_sub_ab(&dir, &end, &from);
        vec_set_length_us(&dir, &dir, q->length + 1.50000012f);
    } else {
        dir_from_angles_us(&dir, q->length + 1.50000012f, obj->rotation.z, obj->rotation.y + 0.03f);
    }
    if ((hero_pad_us->held & 0x28) && p->timer_716 <= 0) {
        p->timer_716 = D_L09_001DE9BC;
        p->unk_762 ^= 1;
        f = 12.0f;
        if (level_current_us != 0x12) {
            f = hover_vehicle_shot_damage_us;
        }
        if (challenge_mode_active()) {
            if (level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0) {
                f *= annihilation_alt_damage_scale_us;
            } else {
                f *= challenge_damage_scale_by_level_us[level_current_us];
            }
        }
        vehicle_bullet_spawn(obj, &from, &dir, 0x10001, f);
        moby_play_sound_us(3, 0, obj);
        rumble_start_id(hover_vehicle_fire_rumble_us, 0);
    }
    timer_tick_short_us(&p->timer_716);
}
/* localdecomp:end func_L09_003C53D8 */

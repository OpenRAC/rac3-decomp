#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003C46C8 */
extern void timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern u8 camera_position_l05_us[];

/* Steps an enemy moby: ticks its timers, counts frames, applies hit reactions, triggers
 * `moby_ground_probe` when the hero is near, pulses its colour with a rotating angle, and drives two
 * joint layers. */
void machine_gun_enemy_post_update_us(struct Moby *obj) {
    struct MachineGunEnemyVars *sub = obj->pvar;
    u16 t;
    f32 r;

    timer_tick_us(&sub->timer_2F0);
    timer_tick_short_us(sub->unk_2F4);
    t = obj->state_time;
    if (t <= 0xFFFE) {
        obj->state_time = t + 1;
    }
    joint_layer_target_scale_by_flag_us(obj, sub->unk_260, 4, 1, 2.5f);
    if (obj->in_view != 0) {
        if (vec_distance_squared(camera_position_l05_us, &obj->position) < 1024.0f) {
            moby_ground_probe(obj);
            obj->shadow_range = 0x1E;
        }
    }
    r = angle_add_us(sub->unk_42C, (DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME));
    sub->unk_42C = r;
    obj->glow_color = colour_lerp_us(0x80A0A0A0, 0x60101010, (fast_sin_us(r) + 1.0f) * 0.5f);
    joint_layer_drive(obj, &sub->layer_300, 0, 0.03f, 0.3f);
    joint_layer_drive(obj, &sub->layer_380, 1, 0.03f, 0.3f);
}
/* localdecomp:end func_L05_003C46C8 */

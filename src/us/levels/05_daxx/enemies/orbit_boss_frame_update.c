#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "structs/globals_enemies.h"

/*
 * NTSC-U version of `orbit_boss_frame_update`. Constants changed from PAL to NTSC-U: 0.000288 ->
 * 0.0002; 0.00144 -> 0.001.
 */
/* localdecomp:start func_L05_003AF1E0 */
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern void sound_stop_us(s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 orbit_boss_joint_index(s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern void orbit_boss_thrusters_emit(struct Moby *);
extern void orbit_boss_take_damage(struct Moby *);
extern struct CameraPosition camera_position_l05_us;
__asm__(".extern D_L05_001E2780, 16");

/* Per-frame update of a boss-like moby: starts or stops a looping sound, registers with the enemy
 * roster and calls enemy_find_target, drives two joint layers, and applies the camera distance and
 * a shake. */
void orbit_boss_frame_update_us(u8 *a0) {
    struct Moby *p = a0;
    struct OrbitBossFrameVars *q = p->pvar;
    u8 *r;
    s32 i;

    if (q->sound == -1) {
        if ((((u8)p->mode_flags ^ 1) & 1)) {
            q->sound = class_sound_play(0, 4, p, 0x1A13);
        }
    } else {
        if (p->mode_flags & 1) {
            sound_stop_us(q->sound);
            q->sound = -1;
        }
    }
    if ((((u8)p->mode_flags ^ 1) & 1)) {
        if (p->state < 0x11) {
            orbit_boss_take_damage(p);
        }
    }
    enemy_roster_add(p, 3);
    i = 0;
    { f32 c = 100.0f; enemy_find_target(p, c, c, 1.0f, -1, 0, 0, 0, 0, 1, 0, 0, 0); }
    r = &q->unk_36[298];
    do {
        s32 v = orbit_boss_joint_index(i, 2);
        i++;
        joint_layer_drive(p, r, v, 0.000199999995f, 0.00100000005f);
        r += 0x80;
    } while (i < 2);
    if (camera_position_l05_us.unk_144) {
        camera_set_distance(0, 0, 9.0f, 0.003f);
    }
    if ((u32)(p->state - 6) < 11) {
        hud_l01_health_gauge_show(7, 0, q->health / (f32)q->max_health);
    }
    if ((((u8)p->mode_flags ^ 1) & 1)) {
        if (p->state < 0x11) {
            orbit_boss_thrusters_emit(p);
        }
    }
}
/* localdecomp:end func_L05_003AF1E0 */

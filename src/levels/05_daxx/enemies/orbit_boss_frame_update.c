#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/05_daxx/enemies/orbit_boss_frame_update.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B1100 */
extern s32 class_sound_play_003B1100(s32, s32, u8 *, s32);
extern void sound_stop(s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 orbit_boss_joint_index(s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern void orbit_boss_thrusters_emit(u8 *);
extern void orbit_boss_take_damage(u8 *);
typedef struct { u8 pad[0x144]; s32 v; } S_003B1100;
extern S_003B1100 camera_position;
__asm__(".extern D_L05_001E2700, 16");

/* Per-frame work of the orbiting boss: keeps its loop sound on while it is shown, takes hits,
   updates targeting and joint layers, shows its health gauge during the fight and emits its
   thruster flames. */
void orbit_boss_frame_update(u8 *moby) {
    u8 *self = moby;
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *joint_layer;
    s32 i;

    if (*(s32 *)(pvars + 0x2B0) == -1) {
        if (((self[0x34] ^ 1) & 1)) {
            *(s32 *)(pvars + 0x2B0) = class_sound_play_003B1100(0, 4, self, 0x1A13);
        }
    } else {
        if (*(u16 *)(self + 0x34) & 1) {
            sound_stop(*(s32 *)(pvars + 0x2B0));
            *(s32 *)(pvars + 0x2B0) = -1;
        }
    }
    if (((self[0x34] ^ 1) & 1)) {
        if (self[0x20] < 0x11) {
            orbit_boss_take_damage(self);
        }
    }
    enemy_roster_add(self, 3);
    i = 0;
    { f32 c = 100.0f; enemy_find_target(self, c, c, 1.0f, -1, 0, 0, 0, 0, 1, 0, 0, 0); }
    joint_layer = pvars + 0x160;
    do {
        s32 v = orbit_boss_joint_index(i, 2);
        i++;
        joint_layer_drive(self, joint_layer, v, 0.000288f, 0.0014400001f);
        joint_layer += 0x80;
    } while (i < 2);
    if (camera_position.v) {
        camera_set_distance(0, 0, 9.0f, 0.003f);
    }
    if ((u32)(self[0x20] - 6) < 11) {
        hud_l01_health_gauge_show(7, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
    }
    if (((self[0x34] ^ 1) & 1)) {
        if (self[0x20] < 0x11) {
            orbit_boss_thrusters_emit(self);
        }
    }
}
/* localdecomp:end func_L05_003B1100 */

/* localdecomp:start func_L05_003B12E8 */
extern u8 orbit_boss_fight_active;
extern u8 *moby_array;
__asm__(".extern D_L05_001DAF30, 16");
__asm__(".extern D_L05_001DFB9C, 16");

extern void moby_sounds_stop(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* First-frame setup of the orbiting boss: initial orbit radius and height, health, phase 1 and
   timers; hides it and its third child moby without collision, then moves to state 1. */
void orbit_boss_init(u8 *moby) {
    u8 *self = moby;
    u8 *pvars;
    f32 scale;

    if (self[0x20] == 0) {
        orbit_boss_fight_active = 0;
        scale = *(f32 *)(*(u8 **)(self + 0x24) + 0x24) * 0.5f;
        *(s16 *)(self + 0x32) = 0x80;
        *(u16 *)(self + 0x34) &= 0xBFFF;
        *(f32 *)(self + 0x2C) = scale;
        pvars = *(u8 **)(self + 0x68);
        *(s32 *)(pvars + 0x2B0) = -1;
        self[0xBC] = 0;
        pvars[0x2B8] = 1;
        *(f32 *)(pvars + 0x280) = 5.5f;
        *(f32 *)(pvars + 0x28C) = 22.0f;
        *(s16 *)(pvars + 0x2B6) = 120;
        pvars[0x58] = 50;
        pvars[0x5A] = 160;
        pvars[0x2C0] = 0;
        pvars[0x2BA] = 0;
        pvars[0x2BE] = 0;
        pvars[0x2BF] = 0;
        *(s32 *)(pvars + 0x270) = 0;
        pvars[0x2B9] = 0;
        *(s32 *)(pvars + 0x298) = 0;
        *(s32 *)(pvars + 0x29C) = 0;
        if (*(s16 *)(pvars + 0x34) == 0) {
            *(s16 *)(pvars + 0x34) = 0xF0;
            *(f32 *)(pvars + 0x30) = 240.0f;
        }
        pvars[0x64] = 0;
        pvars[0x3E] = 3;
        pvars[0x3F] = 0;
        {
            s32 off = *(s32 *)(pvars + 0x2A8) << 8;
            u8 *child;
            child = moby_array + off;
            *(f32 *)(pvars + 0x40) = -2.0f;
            *(s32 *)(child + 0x98) = 0;
            *(u16 *)(child + 0x34) = (*(u16 *)(child + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(child, 1);
        }
        *(s32 *)(self + 0x98) = 0;
        *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(self, 1);
        moby_set_state(self, 1, -1);
    }
}
/* localdecomp:end func_L05_003B12E8 */

/* localdecomp:start func_L05_003B1450 */
extern void *damage_queue_get(void *a, s32 b, s32 c);
extern f32 moby_hit_damage(void *a, void *b);
extern void moby_hit_flash_start_front(void *a, void *b);
extern s32 class_sound_play(s32 a, s32 b, void *c, s32 d);
extern void moby_set_state(void *, s32, s32);
extern void moby_colour_pulse_update(void *a, void *b);
extern s32 orbit_boss_damaged_thruster_count;
__asm__(".extern D_001DE7A0_sda, 4");

/* Applies a queued hit to the orbiting boss: flashes it, lowers its health (not for hit type
   10), records how many thrusters sputter, raises the phase at each quarter of health lost and
   switches to the death state at zero. */
void orbit_boss_take_damage(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    f32 damage;
    f32 health;

    pvars = *(u8 **)(moby + 0x68);
    hit = damage_queue_get(moby, -1, 0);
    damage = moby_hit_damage(moby, hit);
    moby[0xA8] = 0xFF;
    if ((*(u16 *)(moby + 0x34) & 0x4000) && 0.0f < damage) {
        if (hit[0x28] != 10) {
            health = *(f32 *)(pvars + 0x30) - damage;
            *(f32 *)(pvars + 0x30) = health;
            orbit_boss_damaged_thruster_count = 5 - (s32)(health * 10.0f / (f32)*(s16 *)(pvars + 0x34));
        }
        pvars[0x137] = 0xFF;
        moby_hit_flash_start_front(moby, pvars + 0x130);
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            class_sound_play(4, 0, moby, 0x1A13);
            moby_set_state(moby, 0x11, -1);
        } else {
            s32 phase = pvars[0x2B8];
            if (*(f32 *)(pvars + 0x30) < (f32)*(s16 *)(pvars + 0x34) * (1.0f - (f32)phase * 0.25f)) {
                pvars[0x2B8] = phase + 1;
            }
        }
    }
    moby_colour_pulse_update(moby, pvars + 0x130);
}
/* localdecomp:end func_L05_003B1450 */

#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/05_daxx/enemies/orbit_boss_frame_update.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "structs/shared_audio_records.h"
#include "vu0.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L05_003B1100 */
extern s32 class_sound_play_003B1100(s32, s32, struct Moby *, s32);
extern void sound_stop(s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 orbit_boss_joint_index(s32, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern void orbit_boss_thrusters_emit(struct Moby *);
extern void orbit_boss_take_damage(struct Moby *);
extern struct CameraPosition camera_position;
__asm__(".extern D_L05_001E2700, 16");

/* Per-frame work of the orbiting boss: keeps its loop sound on while it is shown, takes hits,
   updates targeting and joint layers, shows its health gauge during the fight and emits its
   thruster flames. */
void orbit_boss_frame_update(struct Moby *moby) {
    struct Moby *self = moby;
    struct OrbitBossVars *pvars = self->pvar;
    u8 *joint_layer;
    s32 i;

    if (pvars->sound == -1) {
        if ((((u8)self->mode_flags ^ 1) & 1)) {
            pvars->sound = class_sound_play_003B1100(0, 4, self, 0x1A13);
        }
    } else {
        if (self->mode_flags & 1) {
            sound_stop(pvars->sound);
            pvars->sound = -1;
        }
    }
    if ((((u8)self->mode_flags ^ 1) & 1)) {
        if (self->state < 0x11) {
            orbit_boss_take_damage(self);
        }
    }
    enemy_roster_add(self, 3);
    i = 0;
    { f32 c = 100.0f; enemy_find_target(self, c, c, 1.0f, -1, 0, 0, 0, 0, 1, 0, 0, 0); }
    joint_layer = &pvars->unk_150[16];
    do {
        s32 v = orbit_boss_joint_index(i, 2);
        i++;
        joint_layer_drive(self, joint_layer, v, 0.000288f, 0.0014400001f);
        joint_layer += 0x80;
    } while (i < 2);
    if (camera_position.unk_144) {
        camera_set_distance(0, 0, 9.0f, 0.003f);
    }
    if ((u32)(self->state - 6) < 11) {
        hud_l01_health_gauge_show(7, 0, pvars->damage.health / (f32)pvars->damage.max_health);
    }
    if ((((u8)self->mode_flags ^ 1) & 1)) {
        if (self->state < 0x11) {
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
void orbit_boss_init(struct Moby *moby) {
    struct Moby *self = moby;
    struct OrbitBossVars *pvars;
    f32 scale;

    if (self->state == 0) {
        orbit_boss_fight_active = 0;
        scale = self->pclass->scale * 0.5f;
        self->draw_dist = 0x80;
        self->mode_flags &= 0xBFFF;
        self->scale = scale;
        pvars = self->pvar;
        pvars->sound = -1;
        self->class_byte = 0;
        pvars->phase = 1;
        pvars->pos_x = 5.5f;
        pvars->radius = 22.0f;
        pvars->unk_2B6 = 120;
        pvars->damage.look_distance = 50;
        pvars->damage.look_height = 160;
        pvars->unk_2C0 = 0;
        pvars->state = 0;
        pvars->unk_2BE = 0;
        pvars->unk_2BF = 0;
        pvars->goal = 0;
        pvars->unk_2B9 = 0;
        *(s32 *)&pvars->angle = 0;
        pvars->unk_29C = 0;
        if (pvars->damage.max_health == 0) {
            pvars->damage.max_health = 0xF0;
            pvars->damage.health = 240.0f;
        }
        pvars->damage.riftable = 0;
        pvars->damage.life_state = 3;
        pvars->damage.suckable = 0;
        {
            s32 off = pvars->moby_index << 8;
            struct OrbitBossRecord *child;
            child = moby_array + off;
            pvars->damage.aim_height = -2.0f;
            child->collision = 0;
            child->mode_flags = (child->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(child, 1);
        }
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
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
extern void moby_colour_pulse_update(void *a, void *b);
extern s32 orbit_boss_damaged_thruster_count;
__asm__(".extern D_001DE7A0_sda, 4");

/* Applies a queued hit to the orbiting boss: flashes it, lowers its health (not for hit type
   10), records how many thrusters sputter, raises the phase at each quarter of health lost and
   switches to the death state at zero. */
void orbit_boss_take_damage(struct Moby *moby) {
    struct OrbitBossVars *pvars;
    u8 *hit;
    f32 damage;
    f32 health;

    pvars = moby->pvar;
    hit = damage_queue_get(moby, -1, 0);
    damage = moby_hit_damage(moby, hit);
    moby->hit = 0xFF;
    if ((moby->mode_flags & 0x4000) && 0.0f < damage) {
        if (hit[0x28] != 10) {
            health = pvars->damage.health - damage;
            pvars->damage.health = health;
            orbit_boss_damaged_thruster_count = 5 - (s32)(health * 10.0f / (f32)pvars->damage.max_health);
        }
        pvars->pulse.to[0] = 0xFF;
        moby_hit_flash_start_front(moby, &pvars->pulse);
        if (pvars->damage.health <= 0.0f) {
            class_sound_play(4, 0, moby, 0x1A13);
            moby_set_state(moby, 0x11, -1);
        } else {
            s32 phase = pvars->phase;
            if (pvars->damage.health < (f32)pvars->damage.max_health * (1.0f - (f32)phase * 0.25f)) {
                pvars->phase = phase + 1;
            }
        }
    }
    moby_colour_pulse_update(moby, &pvars->pulse);
}
/* localdecomp:end func_L05_003B1450 */

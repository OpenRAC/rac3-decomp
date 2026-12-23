#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_00341D88 */
extern s32 func_L01_00452FB0(u8 *, u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void enemy_select_aim_target(u8 *, s32, s32, s32, f32, f32);
extern f32 hero_position[];

/* Hit handling for the beam enemy: a hit sends it to state 3 (dying), otherwise it is kept on
   the roster and target search; finally locks its y to the hero's, keeping it on the
   side-scrolling plane (probably). */
void vidcomic_beam_walker_take_hit(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        if (moby[0x20] != 3 && moby[0x20] != 0x42) {
            moby_set_state(moby, 3, -1);
        }
    }
    if (moby[0x20] != 3 && moby[0x20] != 0x42) {
        enemy_select_aim_target(moby, *(s32 *)(pvars + 0x290), 0, 0, 16.0f, 8.0f);
    }
    *(f32 *)(moby + 0x14) = hero_position[1];
}
/* localdecomp:end func_L30_00341D88 */

/* localdecomp:start func_L30_00341E38 */
extern void moby_point_position(u8 *, s32, u8 *);
extern s32 vidcomic_beam_spawn(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Sets up the beam enemy: hit reaction and walker settings scaled by its size, its home
   position, and the beam between joints 2 and 3. */
void vidcomic_beam_walker_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 size_scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);

    pvars[0x170] = 3;
    pvars[0x1A8] = moby[0x95];
    pvars[0x38] = 3;
    *(f32 *)(pvars + 0xA4) = size_scale * 0.05f;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.4f;
    *(f32 *)(pvars + 0x74) = size_scale * 0.25f;
    *(f32 *)(pvars + 0x70) = size_scale * 0.5f;
    *(f32 *)(pvars + 0x78) = 0.4f;
    *(f32 *)(pvars + 0x7C) = 0.4f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0x84) = 0.25132743f;
    *(f32 *)(pvars + 0x88) = 0.25132743f;
    *(f32 *)(pvars + 0xA0) = 0.5235988f;
    *(u128_t *)(pvars + 0x240) = *(u128_t *)(moby + 0x10);
    *(f32 *)(pvars + 0x90) = size_scale * 0.0012f;
    *(f32 *)(pvars + 0x94) = size_scale * 0.0012f;
    *(f32 *)(pvars + 0x98) = size_scale * 0.24000001f;
    *(f32 *)(pvars + 0x84) = 0.010053097f;
    *(f32 *)(pvars + 0x88) = 0.010053097f;
    *(f32 *)(pvars + 0x8C) = 0.50265485f;
    *(s32 *)(pvars + 0xA8) |= 0x10;
    moby_point_position(moby, 2, pvars + 0x2B0);
    moby_point_position(moby, 3, pvars + 0x2C0);
    *(s32 *)(pvars + 0x2A0) = vidcomic_beam_spawn(pvars + 0x2B0, moby, pvars + 0x2C0, 0x32, 0x32, 0x14, 5, 0xFF0808,
                                            0.2f, 0.22f, 0.1f, 1.3f, 0xFF0808, 1, -1, 1);
    *(s32 *)(pvars + 0x298) = 0;
}
/* localdecomp:end func_L30_00341E38 */

/* localdecomp:start func_L30_00342030 */
extern void joint_layer_hook(void *, s32, void *);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_sub(f32, f32);

/* Hooks a joint layer on the moby's point 0 once and spins it about axis 2 by 10 degrees a
   frame. */
void vidcomic_beam_walker_spin_joint(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (pvars[0x251] == 0) {
        joint_layer_hook(moby, 0, pvars + 0x250);
    }
    quat_from_axis_rotation(pvars + 0x260, 2, *(f32 *)(pvars + 0x29C));
    *(f32 *)(pvars + 0x29C) = angle_sub(*(f32 *)(pvars + 0x29C), 0.17453293f);
}
/* localdecomp:end func_L30_00342030 */

/* localdecomp:start func_L30_00342090 */
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);

/* Damages everything within 1 unit of the given point on the moby's behalf, with the strength
   taken from the byte at pvars +0x44. The second argument is not used. */
void vidcomic_beam_walker_damage_point(u8 *moby, s32 damage, u8 *center) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    ball_damage_pushed(moby, center, 0x10001, 0, 1, 0, 1.0f, (f32)pvars[0x44], 0.0f);
}
/* localdecomp:end func_L30_00342090 */

/* localdecomp:start func_L30_003420E0 */
#include "vu0.h"
extern f32 hero_position[];
__asm__(".extern D_L30_001DCE24, 4");
extern s32 vidcomic_bomber_anim_blend_frames;
__asm__(".extern D_L30_001DCE30, 2");
extern s16 vidcomic_bomber_default_health;
__asm__(".extern D_L30_001DCE38, 4");
extern f32 vidcomic_bomber_charge_accel;
extern u8 zero_vector[8];
extern u8 hero[];
extern s32 moby_state_entered(u8 *);
extern void moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void vidcomic_bomber_fall(u8 *);
extern s32 vidcomic_bomber_snap_to_ground(u8 *);
extern void vidcomic_bomber_burst(u8 *);
extern f32 vec_distance(void *, void *);
extern void vidcomic_ball_damage(u8 *, s32, s32, s32, u128_t *, s32, f32, f32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vidcomic_bomber_take_hit(u8 *);


/* Update of a vid-comic enemy that patrols, attacks and then rushes the hero, exploding when
   close (state 4). State 0x42 is dead: it returns home and is removed, or hides until its home
   has left the view and come back. */
void vidcomic_bomber_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 flags;

    switch (moby[0x20]) {
    case 0x42:
        if (moby_state_entered(moby)) {
            *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x50);
            moby_play_sound(2, 0, moby);
            flags = *(s32 *)(pvars + 0x84);
            *(s32 *)(pvars + 0x84) = flags & ~4;
            if ((flags & 2) || ((pvars[0x84] ^ 1) & 1)) {
                moby_remove(moby);
                return;
            }
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        if (vidcomic_point_in_view(moby + 0x10, 1.5f) != 0) {
            flags = *(s32 *)(pvars + 0x84);
            if (flags & 1) {
                if (flags & 4) {
                u8 *class_data;
                *(u16 *)(moby + 0x34) &= 0xFFBE;
                class_data = *(u8 **)(moby + 0x24);
                *(u16 *)(moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
                *(s32 *)(moby + 0x98) = *(s32 *)(class_data + 0x10);
                moby_set_state(moby, 0, -1);
                }
            }
        } else {
            *(s32 *)(pvars + 0x84) |= 4;
        }
        break;
    case 1:
        if (moby_state_entered(moby) && moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, (vidcomic_bomber_anim_blend_frames * 5 + 2) / 6);
        }
        vidcomic_bomber_fall(moby);
        if (vidcomic_bomber_snap_to_ground(moby)) {
            vidcomic_bomber_burst(moby);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) && moby[0x43] != 5) {
            moby_anim_blend(moby, 5, 0, (vidcomic_bomber_anim_blend_frames * 5 + 2) / 6);
        }
        if (__builtin_fabsf(hero_position[0] - *(f32 *)(moby + 0x10)) <= *(f32 *)(pvars + 0x78)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 0:
        if (*(s16 *)(pvars + 4) <= 0) {
            *(s16 *)(pvars + 4) = vidcomic_bomber_default_health;
        }
        *(s16 *)(pvars + 0x4C) = 4;
        *(s16 *)(pvars + 0x4E) = 0xF;
        *(f32 *)pvars = (f32)*(s16 *)(pvars + 4);
        *(u128_t *)(pvars + 0x50) = *(u128_t *)(moby + 0x10);
        *(f32 *)(pvars + 0x70) = *(f32 *)(moby + 0x2C) * 1.6f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(f32 *)(pvars + 0x74) = *(f32 *)(moby + 0x2C) * 1.6f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        *(s32 *)(pvars + 0x80) = 0;
        if (*(s32 *)(pvars + 0x84) & 2) {
            moby_set_state(moby, 5, -1);
        } else {
            qzero(pvars + 0x60);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) && moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, (vidcomic_bomber_anim_blend_frames * 5 + 2) / 6);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) && moby[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, (vidcomic_bomber_anim_blend_frames * 5 + 2) / 6);
        }
        {
            f32 speed = *(f32 *)(pvars + 0x60);
            *(f32 *)(pvars + 0x60) = hero_position[0] < *(f32 *)(moby + 0x10) ? speed - vidcomic_bomber_charge_accel : speed + vidcomic_bomber_charge_accel;
        }
        vidcomic_bomber_fall(moby);
        if (vec_distance(hero + 0x80, moby + 0x10) < *(f32 *)(pvars + 0x7C)) {
            vidcomic_ball_damage(moby, (s32)zero_vector, 1, -1, 0, 0, (f32)pvars[0x14], *(f32 *)(pvars + 0x7C) * 1.5f);
            explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, *(f32 *)(pvars + 0x7C) / 3.0f, 1.0f, 0.0f, 0.0f,
                              1, 1, 0, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_set_state(moby, 0x42, -1);
        }
        break;
    case 5:
        moby_state_entered(moby);
        moby_set_state(moby, 1, -1);
        break;
    }
    vidcomic_bomber_take_hit(moby);
}
/* localdecomp:end func_L30_003420E0 */

/* localdecomp:start func_L30_00342600 */
extern f32 hero_position_y[];
__asm__(".extern D_L30_001DCE34, 4");
extern s32 vidcomic_bomber_hit_cooldown_frames;
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 vidcomic_point_in_view(void *, f32);

/* Damage handling for the exploding enemy: a hit takes its damage from the health at pvars +0
   and flashes it, exploding it at zero. Also pins its y to the hero's and, for respawning ones,
   retires it once it leaves the view. */
void vidcomic_bomber_take_hit(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    f32 damage;

    timer_tick(pvars + 0x80);
    moby_colour_pulse_update(moby, pvars + 0x40);
    hit = (u8 *)damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (damage > 0.0f && moby[0x20] != 0x42 && *(s32 *)(pvars + 0x80) == 0) {
            pvars[0x47] = 0xFF;
            *(f32 *)pvars -= damage;
            moby_hit_flash_start_front(moby, pvars + 0x40);
            *(s32 *)(pvars + 0x80) = vidcomic_bomber_hit_cooldown_frames;
            if (*(f32 *)pvars <= 0.0f) {
                explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, *(f32 *)(pvars + 0x7C) / 3.0f, 1.0f, 0.0f, 0.0f,
                                  1, 1, 0, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                  0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                moby_set_state(moby, 0x42, -1);
            }
        }
    }
    *(f32 *)(moby + 0x14) = hero_position_y[0];
    if (moby[0x20] != 0x42 && (*(s32 *)(pvars + 0x84) & 1) && !vidcomic_point_in_view(moby + 0x10, 1.5f)) {
        moby_set_state(moby, 0x42, -1);
    }
}
/* localdecomp:end func_L30_00342600 */

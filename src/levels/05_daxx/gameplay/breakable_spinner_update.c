#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/05_daxx/gameplay/breakable_spinner_update.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L05_0035F360 */
typedef struct { u8 pad[0x90]; f32 spin_speeds[4]; s32 min_duration[4]; s32 max_duration[4]; } BreakableSpinnerVars;
extern u8 *moby_array_sda;
__asm__(".extern D_001DFB9C_sda, 4");
extern s32 timer_tick_short(void *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 func_0013D3E0(void);
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage(void *, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vec_jitter(f32 *, f32);
extern void small_blast_spawn(void *, void *, s32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove(void *);
extern void moby_colour_pulse_update(void *, void *);

/* Update of a breakable spinning moby. It copies the X rotation of the moby at pvars+0x80, or
   without one turns at a random one of four speeds and directions for a random time. Hits take
   health (pvars+0x30); at zero, or when the moby at pvars+0x84 is gone or no longer has the
   needed mode bits, it blows up and is removed. */
void breakable_spinner_update(u8 *moby) {
    u8 *pvars;
    u8 *other;
    BreakableSpinnerVars *spin_table;
    s32 link_id;
    s32 leader_id;
    s32 hit;
    s32 destroyed;
    s32 choice;
    s32 choice_offset;
    s32 duration;
    f32 value;
    f32 hit_damage;
    f32 velocity[4];
    f32 *velocity_ptr;

    pvars = *(u8 **)(moby + 0x68);
    spin_table = (BreakableSpinnerVars *)pvars;
    if (moby[0x20] == 0) {
        link_id = *(s32 *)(pvars + 0x84);
        if (link_id != -1) {
            other = moby_array_sda + (link_id << 8);
            if (other == 0 || other[0x20] == 0xFE || other[0x20] == 0xFD || *(u16 *)(other + 0x7C) == 0 || *(s16 *)(pvars + 0x8E) == 0) {
                *(s32 *)(pvars + 0x84) = -1;
            }
        }
        *(u16 *)(moby + 0x7C) = *(u16 *)(moby + 0x7C) | 1;
    }

    leader_id = *(s32 *)(pvars + 0x80);
    if (leader_id == -1 || (other = (u8 *)((leader_id << 8) + (s32)moby_array_sda), other[0x20] == 0xFE) || other[0x20] == 0xFD) {
        *(s32 *)(pvars + 0x80) = -1;
        if (moby[0x20] == 0 || timer_tick_short(pvars + 0x8C) != 0) {
            choice = rand_int(0, 3);
            choice_offset = choice << 2;
            value = spin_table->spin_speeds[choice] * 0.017453292f * 0.020000001f;
            *(f32 *)(pvars + 0x88) = value;
            if (func_0013D3E0() & 1) {
                *(f32 *)(pvars + 0x88) = -*(f32 *)(pvars + 0x88);
            }
            duration = rand_int(spin_table->min_duration[choice], spin_table->max_duration[choice]);
            *(s16 *)(pvars + 0x8C) = (duration * 5 + 2) / 6;
            moby_set_state(moby, 1, -1);
        }
        *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x88));
    } else {
        *(f32 *)(moby + 0xF0) = *(f32 *)(other + 0xF0);
    }

    moby_set_state(moby, 1, -1);
    destroyed = 0;
    hit = damage_queue_get(moby, -1, 0);
    hit_damage = moby_hit_damage(moby, hit);
    if (hit != 0 && hit_damage != 0.0f) {
        *(f32 *)(moby + 0xF4) = rand_range(-0.05235988f, 0.05235988f);
        moby_hit_flash_start_front(moby, pvars + 0x70);
        value = *(f32 *)(pvars + 0x30) - hit_damage;
        *(f32 *)(pvars + 0x30) = value;
        if (value <= 0.0f) {
            *(f32 *)(pvars + 0x30) = 0.0f;
            destroyed = 1;
        }
    }

    link_id = *(s32 *)(pvars + 0x84);
    if (link_id != -1) {
        other = moby_array_sda + (link_id << 8);
        if (other == 0 || other[0x20] == 0xFE || other[0x20] == 0xFD || (*(u16 *)(other + 0x7C) & *(s16 *)(pvars + 0x8E)) == 0) {
            destroyed = 1;
            *(s32 *)(pvars + 0x84) = -1;
        }
    }

    if (destroyed != 0) {
        velocity_ptr = velocity;
        qzero(velocity_ptr);
        vec_jitter(velocity_ptr, 0.040000003f);
        small_blast_spawn(moby, moby + 0x10, -1, 0.5f, 13.0f);
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 1, velocity_ptr, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        moby_remove(moby);
    } else {
        moby_colour_pulse_update(moby, pvars + 0x70);
        moby[0xA8] = 0xFF;
    }
}
/* localdecomp:end func_L05_0035F360 */

/* localdecomp:start func_L05_0035F6E0 */
typedef int u128_35F6E0 __attribute__((mode(TI)));
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 level_current_sda;
__asm__(".extern D_001D545C_sda, 4");
extern u8 progress_flags[];
extern u8 area_deaths[];
extern u8 hero_position[];
extern u8 *hero_ground_moby;
__asm__(".extern D_001A4F3C, 16");
extern u8 *daxx_particle_textures __attribute__((section(".data")));
extern s32 *map_path_table[];
extern f32 teleporting_shooter_damage_scales[];
extern s32 teleporting_shooter_step_passed(u8 *, s32);
extern void teleporting_shooter_face_target(u8 *);
extern u8 *teleporting_shooter_find_target(u8 *, void *);
extern void thruster_flames_spawn();
extern void teleport_flash_draw(u8 *);
extern void draw_callback_add(void *, void *);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void sound_stop(s32);
extern s32 point_in_cuboid(u8 *, s32, s32);
extern f32 vec_distance(void *, void *);
extern void spline_sample_map_path(s32, s32, void *, void *, s32, f32);
extern s32 moby_state_entered(void *);
extern void moby_pose_chain(void *, s32, s32 *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern f32 fast_atan2(f32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);
extern int challenge_mode_active(void);
extern u8 *lobbed_shot_spawn(u8 *, vu0_v4 *, vu0_v4 *, s32, s32, u8, f32);
extern void moby_sounds_stop(void *, s32);

static __inline__ s32 *nodes_0035F6E0(u8 *s) {
    return (s32 *)(s + 0x80);
}

/* Update of an enemy that teleports in and fires sweeping shots while moving along the spline at
   pvars+0x54. Passing the trigger steps counted by pvars+0xC8 moves it from waiting to shooting;
   after its last stage it teleports out and is removed. Once the level's progress flag for it is
   set it is removed at once. */
void teleporting_shooter_update(u8 *moby) {
    vu0_v4 muzzle;
    vu0_v4 bone_matrix[4];
    vu0_v4 particle_pos;
    vu0_v4 aim;
    s32 bone;
    u8 *pvars;
    u8 *target;
    s32 *spline_data;
    s32 i;
    s32 j;
    s32 k;
    s32 deaths;
    s32 fire_rate;
    f32 x;
    f32 damage;

    pvars = *(u8 **)(moby + 0x68);
    if (progress_flags[moby[0xB0] + level_current * 16] & 0x80) {
        moby_remove(moby);
        return;
    }
    /* pvars+0xC9 latches which of the five trigger steps the hero has passed. */
    if (pvars[0xC9] != 31) {
        for (i = 0; i < 5; i++) {
            if (!((pvars[0xC9] >> i) & 1)) {
                if (teleporting_shooter_step_passed(moby, i)) {
                    pvars[0xC9] |= 1 << i;
                }
            }
        }
    }
    enemy_find_target(moby, 100.0f, 100.0f, 1.0f, -1, 0, 0, 0, 0, 1, 0, 0, 0);
    if (*(s32 *)(pvars + 0xD0) == -1) {
        if ((moby[0x34] ^ 1) & 1) {
            *(s32 *)(pvars + 0xD0) = class_sound_play(0, 4, moby, 0x1666);
        }
    } else if (*(u16 *)(moby + 0x34) & 1) {
        sound_stop(*(s32 *)(pvars + 0xD0));
        *(s32 *)(pvars + 0xD0) = -1;
    }
    for (j = 0; j < 4; j++) {
        if (point_in_cuboid(hero_position, nodes_0035F6E0(pvars)[j], 0)) {
            pvars[0xCB] |= 1 << j;
        }
    }
    switch (moby[0x20]) {
    case 0:
        k = -1;
        if (*(u16 *)(moby + 0x34) & 2) {
            return;
        }
        if (*(s32 *)(pvars + 0x54) != k && *map_path_table[*(s32 *)(pvars + 0x54)] >= 2) {
            u8 *n = (u8 *)map_path_table[*(s32 *)(pvars + 0x54)];
            x = vec_distance(n + 0x10, n + 0x20);
            *(f32 *)(pvars + 0xA4) = 0.0f;
            *(f32 *)(pvars + 0xA8) = *(f32 *)(pvars + 0xA0) * 0.020000001f / x;
            spline_sample_map_path(*(s32 *)(pvars + 0x54), 0, moby + 0x10, moby + 0xF0, 0, *(f32 *)(pvars + 0xA4));
        } else {
            *(f32 *)(pvars + 0xA8) = *(f32 *)(pvars + 0xA0) * 1.2f / 60.0f;
        }
        moby_set_state(moby, 1, -1);
        *(f32 *)(pvars + 0xB0) = 1.0f;
        *(f32 *)(pvars + 0xB4) = -0.4f;
        *(f32 *)(pvars + 0xB8) = -1.0f;
        *(s16 *)(pvars + 0xBC) = 60;
        pvars[0xCB] = 0;
        moby[0xBC] = 0;
        pvars[0xC9] = 0;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.5f;
        *(s16 *)(moby + 0x32) = 128;
        pvars[0xCD] = 0;
        *(u16 *)(moby + 0x34) &= 0xBFFF;
        *(s32 *)(pvars + 0xD0) = -1;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        break;
    case 1:
        if (hero_ground_moby != 0 && *(s16 *)(hero_ground_moby + 0xAA) == 0x1626) {
            break;
        }
        if ((pvars[0xC9] >> (s8)pvars[0xC8]) & 1) {
            pvars[0xC8]++;
            *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(pvars + 0x30) - *(f32 *)(moby + 0x10),
                                                 *(f32 *)(pvars + 0x34) - *(f32 *)(moby + 0x14));
            *(f32 *)(pvars + 0xA4) = 0.0f;
            *(s16 *)(pvars + 0xBE) = 50;
            pvars[0xCE] = 2;
            *(s32 *)(pvars + 0xD0) = class_sound_play(0, 4, moby, 0x1666);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            class_sound_play(2, 0, moby, 0x1666);
        }
        if (timer_tick_short(pvars + 0xBE)) {
            moby_set_state(moby, 3, -1);
        } else {
            draw_callback_add(teleport_flash_draw, moby);
        }
        break;
    case 3:
        teleporting_shooter_face_target(moby);
        if ((pvars[0xC9] >> (s8)pvars[0xC8]) & 1) {
            pvars[0xC8]++;
            *(s16 *)(pvars + 0xBE) = 50;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        teleporting_shooter_face_target(moby);
        timer_tick_short(pvars + 0xBE);
        if (*(s16 *)(pvars + 0xBE) >= 6) {
            break;
        }
        x = *(f32 *)(moby + 0x2C);
        x *= 0.0009765625f;
        bone = pvars[0xCD];
        moby_pose_chain(moby, 1, &bone, bone_matrix);
        vec_scale(&muzzle, &bone_matrix[3], x);
        *(u128_35F6E0 *)&particle_pos = *(u128_35F6E0 *)&muzzle;
        x = 3 - *(s16 *)(pvars + 0xBE) / 2;
        x *= 0.8f;
        x += 1.5f;
        x *= rand_range(0.9f, 1.1f);
        vec_jitter((f32 *)&particle_pos, 0.3f);
        {
            u8 *f = particle_spawn_on_moby(&particle_pos, moby, 0x30204080, -1, 0, x * 210000.0f, 0.0f, 10, 0, -1,
                                      0.92f, rand_below(2) ? 0xD0 : 0x30, 0);
            if (f != 0) {
                f[2] = *daxx_particle_textures;
            }
        }
        if (*(s16 *)(pvars + 0xBE) != 0) {
            break;
        }
        vec_rotate_by_matrix(&muzzle, &muzzle, moby + 0xC0);
        vec_add_ab(&muzzle, &muzzle, moby + 0x10);
        vec_sub_ab(&aim, moby + 0x10, pvars + 0x30);
        vec3_cross(&aim, &aim, moby + 0xE0);
        vec_set_length(&aim, &aim, *(f32 *)(pvars + 0xB0) * 4.0f);
        vec_add_ba(&aim, pvars + 0x30, &aim);
        vec_jitter((f32 *)&aim, 0.5f);
        target = teleporting_shooter_find_target(moby, &aim);
        if (target != 0) {
            *(f32 *)(pvars + 0xB8) = aim.z = *(f32 *)(target + 0x18) + 0.2f;
        } else if (*(f32 *)(pvars + 0xB8) > 0.0f) {
            aim.z = *(f32 *)(pvars + 0xB8);
        }
        damage = 12.0f;
        if (challenge_mode_active()) {
            damage = teleporting_shooter_damage_scales[level_current_sda] * damage;
        }
        lobbed_shot_spawn(moby, &muzzle, &aim, (s32)target, 60, 0, damage);
        class_sound_play(1, 0, moby, 0x1666);
        *(f32 *)(pvars + 0xB0) += *(f32 *)(pvars + 0xB4);
        if (*(f32 *)(pvars + 0xB0) > 1.0f) {
            *(f32 *)(pvars + 0xB0) = 1.0f;
            *(f32 *)(pvars + 0xB4) = -*(f32 *)(pvars + 0xB4);
        } else if (*(f32 *)(pvars + 0xB0) < -1.0f) {
            *(f32 *)(pvars + 0xB0) = -1.0f;
            *(f32 *)(pvars + 0xB4) = -*(f32 *)(pvars + 0xB4);
        }
        if ((pvars[0xCB] >> ((s8)pvars[0xC8] - 2)) & 1) {
            s32 n = ((s8)pvars[0xC8] - 1) * 4;
            if (*(s32 *)((u8 *)nodes_0035F6E0(pvars) + n) >= 0) {
                moby_set_state(moby, 3, -1);
            } else {
                *(s16 *)(pvars + 0xBE) = 50;
                pvars[0xCE] = 1;
                moby_set_state(moby, 8, -1);
            }
            break;
        }
        pvars[0xCD] ^= 1;
        /* More deaths in the level's first area lengthen the time between shots. The tests for
           11 and 26 can never be reached, since 6 or more is caught first. */
        deaths = *(s32 *)(area_deaths + level_current * 64);
        fire_rate = 100;
        if (deaths >= 6) {
            fire_rate = 75;
        } else if (deaths >= 11) {
            fire_rate = 50;
        } else if (deaths >= 26) {
            fire_rate = 25;
        } else if (deaths >= 2) {
            fire_rate = 95 - (deaths - 2) * 10;
        }
        pvars[0xCC] = 1;
        *(s16 *)(pvars + 0xBE) = ((6000 / fire_rate) * 5 + 2) / 6;
        break;
    case 5:
    case 6:
    case 7:
        break;
    case 8:
        if (moby_state_entered(moby)) {
            class_sound_play(2, 0, moby, 0x1666);
        }
        if (timer_tick_short(pvars + 0xBE)) {
            if (*(s32 *)(pvars + 0xD0) != -1) {
                sound_stop(*(s32 *)(pvars + 0xD0));
            }
            moby_remove(moby);
            return;
        }
        draw_callback_add(teleport_flash_draw, moby);
        break;
    }
    if (moby[0x20] >= 3 && moby[0x20] <= 6 && *(s32 *)(pvars + 0x54) != -1) {
        f32 end;
        k = *(s32 *)(pvars + 0x54);
        *(f32 *)(pvars + 0xA4) += *(f32 *)(pvars + 0xA8);
        end = (f32)(*map_path_table[k] - 1);
        if (*(f32 *)(pvars + 0xA4) < end) {
            spline_sample_map_path(k, 0, moby + 0x10, &muzzle, 0, *(f32 *)(pvars + 0xA4));
        } else {
            *(f32 *)(pvars + 0xA4) = end;
            spline_data = map_path_table[k];
            *(u128_35F6E0 *)(moby + 0x10) = ((u128_35F6E0 *)spline_data)[*spline_data];
        }
    }
    if ((moby[0x34] ^ 1) & 1) {
        thruster_flames_spawn(moby);
    }
}
/* localdecomp:end func_L05_0035F6E0 */

/* localdecomp:start func_L05_00360070 */
typedef struct {
    u8 pad0[0x58];
    s32 step_cuboids[5];
    s32 step_mobys[5];
    u8 pad80[0x4A];
    u8 attached_mask;
} TeleportingShooterVars;
typedef struct {
    u8 p0[0x35C];
    s32 a35C;
    s32 a360;
    u8 p1[0x6F0];
    s32 aA54;
    u8 p2[0x1B74];
    s32 a25CC;
} B_360070;

extern B_360070 hero;
__asm__(".extern D_001A4BE0, 16");
extern u8 hero_position[];
extern u8 *moby_array;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 point_in_cuboid(u8 *, s32, s32);

/* Returns whether the hero has passed trigger step a1 of the moby: he is in the step's cuboid,
   he has left the step's moby after being attached to it in state type 0xE, or it is his ground
   moby. A step with neither a cuboid nor a moby counts as passed. */
s32 teleporting_shooter_step_passed(u8 *moby, s32 step) {
    TeleportingShooterVars *pvars = *(TeleportingShooterVars **)(moby + 0x68);
    s32 passed;
    if (pvars->step_mobys[step] == -1 && pvars->step_cuboids[step] == -1) {
        return 1;
    }
    passed = 0;
    if (((pvars->attached_mask >> step) & 1) == 0) {
        if (pvars->step_mobys[step] != -1 && hero.aA54 == (s32)moby_array + (pvars->step_mobys[step] << 8)
            && hero.a25CC == 0xE) {
            pvars->attached_mask |= 1 << step;
        } else if (pvars->step_cuboids[step] != -1 && point_in_cuboid(hero_position, pvars->step_cuboids[step], 0)) {
            passed = 1;
        } else if (hero.a360 != 0) {
            passed = hero.a35C == (s32)moby_array + (pvars->step_mobys[step] << 8);
        }
    } else if (hero.aA54 != (s32)moby_array + (pvars->step_mobys[step] << 8)
               || hero.a25CC != 0xE) {
        passed = 1;
    }
    return passed;
}
/* localdecomp:end func_L05_00360070 */

/* localdecomp:start func_L05_003601F0 */
extern void angle_approach(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);
extern f32 fast_atan2(f32, f32);

/* Sets the moby to half its class scale and turns its yaw smoothly towards the point at
   pvars+0x30. */
void teleporting_shooter_face_target(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 target_yaw;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.5f;
    target_yaw = fast_atan2(*(f32 *)(pvars + 0x30) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x34) - *(f32 *)(moby + 0x14));
    {
        f32 turn_rate = 2.0943953132e-4f;
        angle_approach(moby + 0xF8, pvars + 0xAC, target_yaw, turn_rate, turn_rate, 0.02792526968f, 0);
    }
}
/* localdecomp:end func_L05_003601F0 */

/* localdecomp:start func_L05_00360280 */
/* Returns 1 for a moby of class 0x1684, or of class 0x15F7 whose pvars+0x70 is not -1; otherwise
   0, also for a null pointer. These are preferred as aim points. */
s32 teleporting_shooter_is_preferred_target(u8 *moby) {
    s32 class_id;
    s32 result;
    if (moby == 0) {
        return 0;
    }
    class_id = *(s16 *)(moby + 0xAA);
    if (class_id == 0x1684) {
        return 1;
    }
    result = 0;
    if (class_id == 0x15F7) {
        u8 *pvars = *(u8 **)(moby + 0x68);
        s32 x = *(s32 *)(pvars + 0x70);
        s32 m = -1;
        if (x != m) {
            return 1;
        }
    }
    return result;
}
/* localdecomp:end func_L05_00360280 */

/* localdecomp:start func_L05_003602D0 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 moby_group_total;
extern s32 moby_is_triggered(u8 *);
extern f32 dist2_xy(u8 *, void *);
extern s32 teleporting_shooter_is_preferred_target(u8 *);
/* Searches the moby group at pvars+0x50 for something to aim at near the point. A preferred
   class within 8 units across is returned at once and the point is moved onto it; otherwise
   returns the last member within 2.2 units, or 0. */
u8 *teleporting_shooter_find_target(u8 *moby, void *point) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 *member = moby_groups[*(s32 *)(pvars + 0x50)];
    u8 *best = 0;
    s32 group;
    u8 *other;
    f32 dist_sq;
    while (1) {
        group = *(s32 *)(pvars + 0x50);
        if ((group & 0xFF) == 0xFF) break;
        if (moby_group_total < group) break;
        if (member == 0) break;
        if (!((s16)member[-1] >= 0 || member == moby_groups[group])) break;
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other[0x20] != 0xFE) {
            if (other[0x20] == 0xFD) {
                member++;
                continue;
            }
            if (moby_is_triggered(other) != 0) {
                member++;
                continue;
            }
            dist_sq = dist2_xy(other + 0x10, point);
            if (teleporting_shooter_is_preferred_target(other) != 0 && dist_sq < 64.0f) {
                *(u128_t *)point = *(u128_t *)(other + 0x10);
                return other;
            }
            if (dist_sq < 4.84f) {
                best = other;
            }
        }
        member++;
    }
    return best;
}
/* localdecomp:end func_L05_003602D0 */

/* localdecomp:start func_L05_00360448 */
extern vu0_v4 camera_position;
extern f32 fast_cos(f32);
extern void moby_sounds_stop(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern void fx_warp_disc(void *, s32, s32, s32, s32, s32, s32, f32, f32);

/* Draw callback for the teleport flash: a spinning quad facing the camera that swells and fades
   with the timer at pvars+0xBE. At the midpoint it shows the moby and restores its collision
   (pvars+0xCE = 2), or hides it and stops its sounds (1). */
void teleport_flash_draw(u8 *moby) {
    vu0_v4 quad[4];
    vu0_v4 offset;
    u8 *pvars;
    f32 brightness;
    f32 size;
    s32 half_time;
    s32 alpha;
    s32 color;

    pvars = *(u8 **)(moby + 0x68);
    brightness = 1.0f - __builtin_fabsf(1.0f - (f32)(*(s16 *)(pvars + 0xBE) - 1) * 2.0f / (f32)(*(s16 *)(pvars + 0xBC) - 2));
    if (brightness < 0.0f) {
        return;
    }
    brightness = (1.0f - fast_cos(brightness * 3.1415927f)) * 0.5f;
    half_time = (f32)(*(s16 *)(pvars + 0xBC) - 2) * 0.5f;
    size = brightness * 0.6f;
    if (pvars[0xCE] != 0 && half_time >= *(s16 *)(pvars + 0xBE)) {
        if (pvars[0xCE] == 2) {
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        } else {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        pvars[0xCE] = 0;
    }
    vec_sub_ab(&quad[0], &camera_position, moby + 0x10);
    vec_set_length(&quad[0], &quad[0], *(f32 *)(moby + 0x2C) * 15.5f + 2.0f);
    vec_set_length(&quad[2], moby + 0xE0, *(f32 *)(moby + 0x2C) * 12.0f + 2.0f);
    vec3_cross(&quad[1], &quad[2], &quad[0]);
    vec_set_length(&quad[1], &quad[1], *(f32 *)(moby + 0x2C) * 26.0f + 2.0f);
    vec_set_length(&offset, &quad[2], -1.8f);
    vec_add_ba(&quad[3], moby + 0x10, &offset);
    vec_scale(&quad[0], &quad[0], 0.5f);
    vec_add_ab(&quad[3], &quad[3], &quad[0]);
    *(f32 *)(pvars + 0xC0) = angle_add(*(f32 *)(pvars + 0xC0), 0.05585054f);
    if (brightness < 0.05f) {
        alpha = (u8)(s32)(brightness * 20.0f * 127.0f);
    } else {
        alpha = 0x7F;
    }
    color = (alpha << 24) | 0x808080;
    fx_warp_disc(quad, 0x40, color, color, color, 0x4D, -1, size, *(f32 *)(pvars + 0xC0));
}
/* localdecomp:end func_L05_00360448 */

/* localdecomp:start func_L05_00360730 */
extern int abs(int);
typedef struct {
    char pad0[0x10];
    vu0_v4 pos;
    char pad20[0xC];
    f32 f2C;
    char pad30[0x90];
    char mat[0x38];
    f32 fF8;
} S_360730;

__asm__(".extern D_L05_001DD840, 8");
__asm__(".extern D_L05_001DD850, 8");
__asm__(".extern D_L05_001DD860, 8");
__asm__(".extern D_L05_001DD870, 8");
extern f32 thruster_flame_offsets_x[2];
extern f32 thruster_flame_offsets_y[2];
extern f32 thruster_flame_offsets_z[2];
extern f32 thruster_flame_sizes[2];
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 angle_add(f32, f32);
extern void thruster_flame_burst(u8 *, f32, f32);

/* Spawns the moby's thruster flames from five points across its back, mirrored left and right,
   each with its own size. */
void thruster_flames_spawn(S_360730 *moby) {
    s32 i = 0;
    vu0_v4 point;
    vu0_v4 offset;
    do {
        s32 table_index = 2 - abs(2 - i);
        *(vu0_q *)&offset = 0;
        offset.x = thruster_flame_offsets_x[table_index];
        offset.y = thruster_flame_offsets_y[table_index];
        offset.z = thruster_flame_offsets_z[table_index];
        point = offset;
        if (i >= 3) {
            point.y = -point.y;
        }
        vec_scale(&point, &point, moby->f2C);
        vec_rotate_by_matrix(&point, &point, moby->mat);
        vec_add_ba(&point, &moby->pos, &point);
        thruster_flame_burst((u8 *)&point, angle_add(moby->fF8, 3.1415927f), thruster_flame_sizes[table_index]);
        i++;
    } while (i < 5);
}
/* localdecomp:end func_L05_00360730 */

/* localdecomp:start func_L05_00360868 */
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_below(s32);
extern void particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns 4 to 8 orange flame particles at the point, thrown within 30 degrees of the yaw, scaled
   by size. */
void thruster_flame_burst(u8 *pos, f32 yaw, f32 size) {
    f32 velocity[4];
    s32 left;
    s32 lifetime;
    s32 spin_sign;
    f32 speed;
    f32 yaw_jitter;
    f32 flame_yaw;
    f32 pitch;
    f32 flame_size;

    s32 count;
    count = rand_int(4, 8);
    if (count > 0) {
        left = count;
        do {
            left--;
            speed = rand_range(15.0f, 20.0f) * 0.020000001f;
            yaw_jitter = rand_range(-0.52359879f, 0.52359879f);
            flame_yaw = angle_add(yaw, yaw_jitter);
            pitch = rand_range(-0.52359879f, 0.52359879f);
            dir_from_angles(velocity, speed, flame_yaw, pitch);
            flame_size = rand_range(2.5f, 3.0f) * size;
            lifetime = rand_int(4, 10);
            spin_sign = rand_below(2) != 0 ? 1 : -1;
            particle_spawn_flame(pos, velocity, lifetime, 0x204080, spin_sign, 110, 32, 0, flame_size * 210000.0f, flame_size * 0.75f * 210000.0f, 0.0f);
        } while (left != 0);
    }
}
/* localdecomp:end func_L05_00360868 */

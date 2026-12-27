#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/gameplay/coil_ball_burst.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_0030E630 */
extern vu0_v4 camera_position;
extern struct Hero hero_0030E630;
extern s32 level_custom_gravity_0030E630;
extern f32 coil_burst_sparkle_speed_min;
__asm__(".extern D_L01_001DC664, 4");
extern f32 coil_burst_sparkle_speed_max;
__asm__(".extern D_L01_001DC668, 4");
extern f32 coil_burst_sparkle_rise_min;
__asm__(".extern D_L01_001DC66C, 4");
extern f32 coil_burst_sparkle_rise_max;
__asm__(".extern D_L01_001DC670, 4");
extern f32 D_L01_001DC674;
__asm__(".extern D_L01_001DC674, 4");
extern f32 coil_burst_sparkle_size_min;
__asm__(".extern D_L01_001DC678, 4");
extern f32 coil_burst_sparkle_size_max;
__asm__(".extern D_L01_001DC67C, 4");
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 random_next(void);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);

/* Bursts `count` pairs of blue and gray sparkles at `pos`, thrown mostly toward the camera
   within 60 degrees of it about the up axis. Each pair is randomly one of two sparkle types, and
   a nonzero `small` picks scaled-down sparkles. */
void coil_ball_burst(u8 *pos, s32 count, s32 small) {
    vu0_v4 velocity, at, to_camera, up, temp;
    f32 sparkle_size, speed, yaw;
    s32 spin, i;
    struct Particle *sparkle;

    vec_sub_ab(&to_camera, &camera_position, pos);
    if (level_custom_gravity_0030E630 == 0) {
        to_camera.z = 0.0f;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        up.w = 1.0f;
    } else {
        vec_sub_ab(&temp, pos, &hero_0030E630.gravity_point);
        vec_set_length(&up, &temp, 1.0f);
        vec_scale(&temp, &up, vec3_dot(&up, &to_camera));
        vec_sub_ab(&to_camera, &to_camera, &temp);
    }
    for (i = 0; i < count; i++) {
        sparkle_size = rand_range(coil_burst_sparkle_size_min, coil_burst_sparkle_size_max);
        spin = rand_below(2);
        if (spin == 0) spin--;
        yaw = rand_range(-1.0471976f, 1.0471976f);
        vec_rotate_axis(&velocity, &to_camera, &up, yaw);
        speed = rand_range(coil_burst_sparkle_speed_min, coil_burst_sparkle_speed_max) * 0.020000001f;
        vec_set_length(&velocity, &velocity, speed);
        velocity.z = rand_range(coil_burst_sparkle_rise_min, coil_burst_sparkle_rise_max) * 0.020000001f;
        *(vu0_q *)&at = *(vu0_q *)pos;
        at.x += rand_range_signed(0.0f, 0.15f);
        at.y += rand_range_signed(0.0f, 0.15f);
        at.z += rand_range_signed(0.0f, 0.15f);
        if (small == 0) {
            if ((random_next() & 1) == 0) {
                vec_scale(&velocity, &velocity, 1.5f);
                sparkle = particle_spawn_sparkle(&at, 0x32, sparkle_size * 0.1f * 3.5f, sparkle_size, 0x7F800000, 0, spin, &velocity, D_L01_001DC674 * 1.44f, 1);
                if (sparkle) sparkle->draw_range = 0x74;
                sparkle = particle_spawn_sparkle(&at, 0x32, sparkle_size * 0.07f * 3.5f, sparkle_size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC674 * 1.44f, 1);
                if (sparkle) sparkle->draw_range = 0x74;
            } else {
                vec_sub_ba(&temp, &camera_position, &at);
                vec_set_length(&temp, &temp, speed);
                vec_add_ab(&velocity, &velocity, &temp);
                sparkle = particle_spawn_sparkle(&at, 0x21, sparkle_size * 0.1f * 20.5f, sparkle_size, 0x7F800000, 0, spin, &velocity, D_L01_001DC674 * 1.44f, 1);
                if (sparkle) sparkle->draw_range = 0x74;
                sparkle = particle_spawn_sparkle(&at, 0x21, sparkle_size * 0.07f * 20.5f, sparkle_size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC674 * 1.44f, 1);
                if (sparkle) sparkle->draw_range = 0x74;
            }
        } else {
            if ((random_next() & 1) == 0) {
                vec_scale(&velocity, &velocity, 1.5f);
                sparkle = particle_spawn_sparkle(&at, 0x32, sparkle_size * 0.1f * 3.0f, sparkle_size, 0x7F800000, 0, spin, &velocity, D_L01_001DC674 * 1.44f, 1);
                if (sparkle) sparkle->draw_range = 0x74;
                sparkle = particle_spawn_sparkle(&at, 0x32, sparkle_size * 0.07f * 3.0f, sparkle_size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC674 * 1.44f, 1);
                if (sparkle) sparkle->draw_range = 0x74;
            } else {
                vec_sub_ba(&temp, &camera_position, &at);
                vec_set_length(&temp, &temp, speed);
                vec_add_ab(&velocity, &velocity, &temp);
                sparkle = particle_spawn_sparkle(&at, 0x21, sparkle_size * 0.1f * 2.5f, sparkle_size, 0x7F800000, 0, spin, &velocity, D_L01_001DC674 * 1.44f, 1);
                if (sparkle) sparkle->draw_range = 0x74;
                sparkle = particle_spawn_sparkle(&at, 0x21, sparkle_size * 0.07f * 2.5f, sparkle_size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC674 * 1.44f, 1);
                if (sparkle) sparkle->draw_range = 0x74;
            }
        }
    }
}
/* localdecomp:end func_L01_0030E630 */

/* localdecomp:start func_L01_0030EAE8 */
extern s32 game_mode_current;
extern s32 frame_counter;
extern s32 pickup_sound_frame;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01_0030EAE8[];
extern s32 item_ammo[];
extern s32 hero_moby[];
extern u8 hero_position[];
extern s32 game_mode_in_cutscene(void);
extern void debris_moby_physics(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 lensq_cc2e8(void *);
extern s32 ammo_pickup_collect_test_0030EAE8(void *, s32);
extern void ammo_add(s32, s32);
extern void hud_message_count_0030EAE8(s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 spheres_intersect(void *, s32);
extern void moby_remove(void *);
extern void approach_float(void *, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void quaternion_from_axis_sine(f32, void *, void *);

/* Update of an ammo pickup. State 0 finds which item it refills from the moby's class, state 1
   drops and bounces it until the hero collects it (adding the rounds, showing the message and
   playing the sound), and state 2 flies it to the hero while it shrinks, then removes it. */
void ammo_pickup_update(struct Moby *self)
{
    struct AmmoPickupVars *pvars;
    vu0_v4 a;
    vu0_v4 b10;
    vu0_v4 c20;
    vu0_v4 d30;
    vu0_v4 e40;
    vu0_v4 f50;
    vu0_v4 g60;
    vu0_v4 h70;
    vu0_v4 i80;
    f32 s;
    f32 distance;
    s32 i;
    s32 item;
    s32 ammo_before;
    s32 rounds_added;
    s32 bounced;
    s32 nb;
    struct HeroPositionRecord *ratchet;
    u8 *hv;
    s32 *ammo;
    s32 ia;
    s32 frames_since_sound;
    u32 bb;
    struct WeaponRow *row;
    f32 move_limit_sq;
    f32 target_rise_speed;
    f32 fly_speed;
    s32 spare[8];

    pvars = self->pvar;
    if (game_mode_current == 2) {
        self->in_view = 0;
        self->mode_flags |= 1;
    } else if (game_mode_in_cutscene() == 0) {
        self->in_view = 1;
        self->mode_flags &= 0xFFFE;
    }
    switch (self->state) {
    case 0:
        self->state = 1;
        for (i = 0; i < 0x9C; i++) {
            row = weapon_table_l01_0030EAE8 + item_weapon_rows[i];
            if (*(s16 *)&row->ammo_model == self->oclass) {
                pvars->item = i;
            }
        }
        break;
    case 1:
        bounced = 0;
        /* A pickup at rest only runs physics again on one frame in 16, staggered by its address. */
        if (pvars->unk_79 >= 8 && (frame_counter & 0xF) != (((s32)self >> 8) & 0xF)) {
            bounced = 0;
        } else {
            if (pvars->unk_5C == 3 && (frame_counter & 0xF) == (((s32)self >> 8) & 0xF)) {
                qzero(pvars);
                __asm__("sqc2 vf0, %0" : "=m"(pvars->unk_10));
                pvars->unk_5C = 0;
            }
            a = pvars->unk_00;
            debris_moby_physics(self);
            move_limit_sq = pvars->move_limit_sq;
            move_limit_sq = move_limit_sq + move_limit_sq;
            distance = vec_distance_squared(&a, pvars);
            move_limit_sq = move_limit_sq * move_limit_sq;
            if (move_limit_sq < distance) {
                bounced = 1;
            }
            if (lensq_cc2e8(pvars) < 4.00000044e-06f) {
                if (lensq_cc2e8(&pvars->unk_10) < 9.00000032e-06f) {
                    pvars->unk_79 = pvars->unk_79 + 1;
                } else {
                    pvars->unk_79 = 0;
                }
            } else {
                pvars->unk_79 = 0;
            }
        }
        if (ammo_pickup_collect_test_0030EAE8(self, bounced) != 0) {
            item = pvars->item;
            ammo = &item_ammo[item];
            ammo_before = *ammo;
            ammo_add(item, pvars->rounds);
            if (ammo_before < *ammo) {
                rounds_added = *ammo - ammo_before;
                if (rounds_added == 1) {
                    row = weapon_table_l01_0030EAE8 + item_weapon_rows[item];
                    ia = *(s16 *)&row->ammo_text_one;
                } else {
                    row = weapon_table_l01_0030EAE8 + item_weapon_rows[item];
                    ia = *(s16 *)&row->ammo_text_many;
                }
                hud_message_count_0030EAE8(ia, rounds_added, -1, 0);
            }
            moby_set_state(self, 2, -1);
            qzero(pvars);
            frames_since_sound = frame_counter - pickup_sound_frame;
            pvars->unk_70 = 0.16000001f;
            if (abs_asm(frames_since_sound) >= 9) {
                moby_play_sound(0, 0, self);
                pickup_sound_frame = frame_counter;
            }
        }
        break;
    case 2:
        ratchet = hero_position;
        vec_sub_ab(&a, &self->position, ratchet);
        vec_rotate_by_matrix(&a, &a, (u8 *)ratchet - 0x40);
        target_rise_speed = 8.0f;
        if (0.0f < a.z) {
            target_rise_speed = 0.0f;
        }
        approach_float(&pvars->unk_70, target_rise_speed, 0.00960000046f);
        vec_set_length(&b10, (u8 *)ratchet - 0x60, pvars->unk_70);
        {
            vu0_q qs;
            __asm__("lqc2 $vf1, %1\n"
                    "lqc2 %0, %2\n"
                    "vadd.xyz %0, %0, $vf1\n"
                    : "=j"(qs)
                    : "m"(b10), "m"(self->position)
                    : "vf1");
            __asm__("sqc2 %1, %0" : "=m"(self->position) : "j"(qs));
        }
        vec_add_ba(&self->position, &self->position, &ratchet->unk_D0);
        fly_speed = vec_length(pvars);
        approach_float(&fly_speed, 1.28000009f, 0.00960000046f);
        vec_sub_ab(&c20, &ratchet->unk_60, &self->position);
        distance = vec_length(&c20) / fly_speed;
        if (distance < 25.0f) {
            approach_float(&self->scale, 0.0f, self->pclass->scale / 25.0f);
        }
        if (self->scale == 0.0f || distance <= 1.0f) {
            moby_remove(self);
            return;
        }
        vec_set_length(pvars, &c20, fly_speed);
        vec_add_ab(&self->position, &self->position, pvars);
        vec3_cross(&d30, (u8 *)ratchet - 0x60, pvars);
        quaternion_from_axis_sine(0.104719758f, &d30, &d30);
        h70 = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
        h70.z = 0.3f;
        vec_rotate_by_matrix(&e40, &h70, self->matrix);
        front_mat3_from_quat(&d30, &i80);
        matrix_multiply(self->matrix, &i80, self->matrix);
        vec_rotate_by_matrix(&f50, &h70, self->matrix);
        vec_sub_ba(&g60, &f50, &e40);
        vec_sub_ba(&self->position, &self->position, &g60);
        break;
    default:
        break;
    }
    if (self->state == 1 && spheres_intersect(self, hero_moby[0]) != 0) {
        bb = self->opacity;
        self->opacity = bb < 0x25 ? 0x24 : bb - 4;
    } else {
        bb = self->opacity;
        self->opacity = bb < 0x7C ? bb + 4 : 0x80;
    }
    if ((s8)self->opacity >= 0) {
        self->mode_flags |= 0x2000;
    } else {
        self->mode_flags &= 0xDFFF;
    }
}
/* localdecomp:end func_L01_0030EAE8 */

/* localdecomp:start func_L01_0030F0B0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x25F3 - 0x90];
    u8 pickup_instant;
    u8 pad25F4[0x2824 - 0x25F4];
    f32 grab_radius;
    f32 grab_height;
    u8 pad282C[0x2850 - 0x282C];
    s32 health;
} AmmoPickupHero;
typedef struct {
    u8 pad0[0x5C];
    u8 contact;
    u8 pad5D[0x68 - 0x5D];
    s32 item;
    u8 pad6C[0x74 - 0x6C];
    f32 spawn_height;
    u8 touch_timer;
} AmmoPickupVars;

extern struct Hero hero;
extern s32 level_custom_gravity;

extern struct WeaponRow weapon_table_l01[];
extern f32 gravity_height_at(void *);
extern s32 timer_tick_byte(void *);
extern f32 dist2_xy(void *, void *);

/* Returns 1 when the hero should take this ammo pickup now: at once if it has fallen 2 units
   below where it spawned or the hero has instant pickup set, otherwise only if the item has room
   and the pickup is within his pickup radius and height. A pickup that touches him while still
   in its first arc only arms a short timer. */
s32 ammo_pickup_collect_test(struct Moby *moby, s32 bounced) {
    AmmoPickupVars *pvars = moby->pvar;
    AmmoPickupHero *ratchet = &hero;
    s32 item;
    s32 ammo;
    struct WeaponRow *row;
    f32 distance_sq;

    if (ratchet->health == 0) {
        return 0;
    }
    if (level_custom_gravity ? gravity_height_at((u8 *)&moby->position) < pvars->spawn_height - 2.0f : moby->position.z < pvars->spawn_height - 2.0f) {
        return 1;
    }
    if (ratchet->pickup_instant) {
        return 1;
    }
    item = pvars->item;
    ammo = item_ammo[item];
    row = &weapon_table_l01[item_weapon_rows[item]];
    if (ammo >= row->max_ammo) {
        return 0;
    }
    if (pvars->contact != 0 || bounced != 0) {
        if (timer_tick_byte(&pvars->touch_timer) != 0) {
            AmmoPickupHero *h = &hero;

            if (h->grab_height < fabs_asm(moby->position.z - h->pos[2])) {
                return 0;
            }
            distance_sq = dist2_xy((u8 *)&moby->position, h->pos);
            if (h->grab_radius * h->grab_radius < distance_sq) {
                return 0;
            }
        }
    } else {
        AmmoPickupHero *h = &hero;

        if (fabs_asm(moby->position.z - h->pos[2]) < h->grab_height
            && dist2_xy((u8 *)&moby->position, h->pos) < h->grab_radius * h->grab_radius) {
            pvars->touch_timer = 3;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_0030F0B0 */

/* localdecomp:start func_L01_0030F288 */
extern struct Hero hero_0030F288;
extern struct WeaponRow weapon_table_l01_0030F288[];
extern s32 item_ammo_owner(s32);
extern f32 rand_angle(void);
extern void gravity_direction(void *, void *, s32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_vec_set_vertical(void *, void *, void *, s32, f32);
extern struct Moby *debris_moby_spawn(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void moby_update_bounds(void *);
extern void moby_lights_from_hero(void *);
extern void ammo_pickup_update_0030F288(void);

/* Throws a class 0xCDB ammo pickup for `item` at `pos` and returns it, or 0 if it could not be
   spawned. When `rounds` is -1 the amount comes from the item's weapon row. */
struct Moby *ammo_pickup_spawn(void *pos, s32 item, s32 rounds, s32 a3) {
    struct WeaponRow *row;
    f32 rotation[4];
    f32 velocity[4];
    f32 f20;
    struct Moby *pickup;
    struct AmmoPickupVars *pvars;
    s32 t;

    row = &weapon_table_l01_0030F288[item_weapon_rows[item_ammo_owner(item)]];
    *(vu0_q *)velocity = 0;
    velocity[2] = rand_angle();
    *(vu0_q *)rotation = *(vu0_q *)velocity;
    if (level_custom_gravity != 0) {
        gravity_direction(pos, velocity, 1);
        rotation[1] = fast_atan2(velocity[2], vec_length_xy(velocity));
        rotation[2] = fast_atan2(velocity[0], velocity[1]);
    }
    vec_random_direction_length(velocity, 0.040000003f, 0.080000006f);
    moby_vec_set_vertical(hero_0030F288.body_moby, velocity, velocity, 0, rand_range(4.0f, 8.0f) * 0.020000001f);
    f20 = rand_range(180.0f, 360.0f);
    pickup = debris_moby_spawn(hero_0030F288.body_moby, 2, 0xCDB, 0, pos, rotation, velocity, 0xFF, f20,
                          rand_range(10.0f, 15.0f), 0xB4, 0, 0x80);
    if (pickup != 0) {
        pickup->state = 1;
        pickup->update = ammo_pickup_update_0030F288;
        pvars = pickup->pvar;
        if (rounds == -1) {
            pvars->rounds = weapon_table_l01_0030F288[item_weapon_rows[item_ammo_owner(item)]].pickup_rounds;
        } else {
            pvars->rounds = rounds;
        }
        t = level_custom_gravity;
        pvars->item = item;
        pvars->unk_6C = (f32)a3;
        if (t != 0) {
            pvars->position_z = gravity_height_at(&pickup->position);
        } else {
            pvars->position_z = pickup->position.z;
        }
        moby_update_bounds(pickup);
        moby_lights_from_hero(pickup);
    }
    return pickup;
}
/* localdecomp:end func_L01_0030F288 */

LINKER_REMNANT("asm/levels", func_L01_0030F4E0);

/* localdecomp:start func_L01_0030F4E8 */
#include "vu0.h"
extern u8 weapon_table_l01_0030F4E8[];
extern s32 ammo_add_0030F4E8(s32, s32);
extern void hud_message_count(s32, s32, s32, s32);


/* Gives the pickup's rounds to its item and shows the ammo message. If any rounds fitted, it can
   switch the pickup to flying toward the hero and play the pickup sound, and it returns 1;
   otherwise, or if already flying, it returns 0. */
s32 pickup_ammo_take(struct Moby *moby) {
    struct ClassL01_0030f4e8Vars *pvars;
    s32 *ammo;
    s32 ammo_before;
    s32 rounds_added;
    f32 leftover;
    s32 frames_since_sound;
    s32 message;
    struct Moby *row;
    s32 r;

    pvars = moby->pvar;
    if (moby->state == 2) {
        return 0;
    }
    ammo = item_ammo;
    ammo_before = ammo[item_ammo_owner(pvars->item)];
    leftover = (f32)ammo_add_0030F4E8(pvars->item, pvars->rounds);
    if (ammo_before < ammo[item_ammo_owner(pvars->item)]) {
        rounds_added = ammo[item_ammo_owner(pvars->item)] - ammo_before;
        if (rounds_added == 1) {
            row = weapon_table_l01_0030F4E8 + item_weapon_rows[item_ammo_owner(pvars->item)] * 0xF0;
            message = (s16)row->occlusion;
        } else {
            row = weapon_table_l01_0030F4E8 + item_weapon_rows[item_ammo_owner(pvars->item)] * 0xF0;
            message = (s16)row->mode_flags;
        }
        hud_message_count(message, rounds_added, -1, 0);
        if (leftover < (f32)pvars->rounds) {
            moby->state = 2;
            moby->scale = moby->scale * 1.24f;
            qzero(pvars);
            pvars->fly_speed = 0.16000001f;
            frames_since_sound = frame_counter - pickup_sound_frame;
            if (abs_asm(frames_since_sound) >= 9) {
                moby_play_sound(0, 0, moby);
                pickup_sound_frame = frame_counter;
            }
        }
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
/* localdecomp:end func_L01_0030F4E8 */

/* localdecomp:start func_L01_0030F6C0 */
__asm__(".extern D_L01_001DC694, 4");
extern f32 lobbed_shot_gravity_scale;
extern u8 coll_result[];
extern u8 coll_hit_point_l01[];
extern u8 coll_hit_normal[];
extern u8 zero_vector;
extern u8 lava_gun_weapon_row[];
extern struct WeaponRow weapon_table_l01_0030F6C0[];
extern f32 rand_range_l01(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below_l01(s32);
extern f32 rand_angle_l01(void);
extern void vec_copy_unless_flag(void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern void projectile_curve_release(s32);
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale_l01(void *, void *, f32);
extern void vec_set_length_l01(void *, void *, f32);
extern void vec3_cross_l01(void *, void *, void *);
extern void vec_rotate_axis_l01(void *, void *, void *, f32);
extern struct Particle *particle_spawn_spark(void *, void *, s32, f32, f32);
extern struct Particle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 timer_tick(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void weapon_acid_mod(void *, s32, void *);
extern void projectile_impact_burst(void *, s32, void *, void *, f32);
extern void fx_sprite_draw_on_surface(void *, f32, s32, s32, f32, s32, s32, void *);
extern void effect_clear_finished_entry(void *);
extern s32 entity_slot_is_held(s32, s32);
extern void draw_callback_add(void *, void *);
extern void moby_remove_l01(void *);
extern void lobbed_item11_shot_draw(void);
extern struct Particle *particle_spawn_packed_frames(void *, void *, void *, s32, s32, u8, u8, u8, f32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1A];
    /* 0x1A */ s16 oclass;
} CoilBallBurstV60;


/* Update of item 0x11's projectile. It flies under gravity with a four-point trail, and on
   hitting the world or a moby bursts, damaging a moby that can be targeted. State 2 then shows
   the impact glow for 12 frames before the projectile is removed. */
void lobbed_item11_shot_update(struct Moby *moby)
{
    u8 *pos;
    u8 *pt;
    u8 *q0;
    s32 *kp;
    u8 *pp;
    SmokeData *q2;
    u8 *c0;
    struct CollResult *hit;
    u8 *la;
    u8 *lb;
    u8 *t;
    vu0_v4 *w;
    struct LobbedItem11ShotVars *pvars;
    u8 *q;
    struct Moby *hit_moby;
    struct Particle *smoke;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    s32 negate_spin;
    f32 spark_speed;
    f32 glow_size;
    f32 middle_size;
    f32 core_size;
    vu0_v4 previous_pos;
    vu0_v4 angles;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60[3];
    vu0_v4 spark_velocity;

    pvars = moby->pvar;
    if (moby->state != 0) {
        vec_copy_unless_flag(&moby->position, &moby->position);
        q = &pvars->phase;
        for (i = 0; i < 4; i++) {
            vec_copy_unless_flag(q, q);
            q += 0x10;
        }
    }
    switch (moby->state) {
    case 0:
        q0 = &pvars->phase;
        for (i = 0; i < 4; i++) {
            *(vu0_q *)q0 = *(vu0_q *)&moby->position;
            q0 += 0x10;
        }
        moby->state = 1;
    case 1:
        previous_pos = moby->position;
        t = &moby->position;
        i = 3;
        c0 = moby->matrix;
        projectile_curve_update(pvars->unk_78, pvars, 0);
        pt = &pvars->unk_60;
        la = &pvars->unk_20[16];
        lb = &pvars->unk_20[32];
        vec_add_ab(t, t, pvars);
        projectile_gravity(t, pvars, lobbed_shot_gravity_scale * 0.00040000002f);
        pos = t;
        for (; i > 0; i--) {
            vec3_lerp(lb, lb, la, 0.2f);
            la -= 0x10;
            lb -= 0x10;
        }
        pvars->phase = moby->position;
        pvars->angle = angle_add(pvars->angle, pvars->angle2);
        qzero(&angles);
        angles.y = pvars->angle * 0.5f;
        angles.x = pvars->angle * 0.25f;
        angles.z = pvars->angle * 0.375f;
        t = &angles;
        mat3_from_euler_vu0(c0, t);
        moby->matrix[0].x *= (fast_sin(pvars->angle) + 2.0f) * 0.4f;
        moby->matrix[1].y *= (fast_cos(pvars->angle) + 2.0f) * 0.5f;
        moby->matrix[2].z *= (fast_sin(pvars->angle) + 2.0f) * 0.75f;
        {
            s32 c = rand_int(0x7F, 0xFF);
            moby->glow_color = (c << 16) + (c << 8) + c | 0x7F000000;
        }
        vec_scale_l01(&v30, pvars, -0.125f);
        if (random_next() % 10 == 0) {
            qzero(&v50);
            v40.x = moby->position.x + rand_range_l01(-0.15f, 0.15f);
            v40.y = moby->position.y + rand_range_l01(-0.15f, 0.15f);
            v40.z = moby->position.z + rand_range_l01(-0.15f, 0.15f);
            v50.x = rand_range_l01(-0.025f, 0.025f);
            v50.y = rand_range_l01(-0.025f, 0.025f);
            v50.z = rand_range_l01(0.0f, 0.025f);
            t = &v50;
            vec_set_length_l01(t, t, 0.05f);
            particle_spawn_spark(&v40, t, 0, -1.0f, 0.0f);
        }
        if (timer_tick(pt) != 0) {
            goto kill;
        }
        if (coll_line(&previous_pos, pos, 0, moby, 0) != 0) {
            k = 1;
        } else {
            k = coll_sphere_push(pos, 0, moby, 0.05f) != 0;
        }
        if (k != 0) {
            hit = coll_result;
            hit_moby = hit->moby;
            if (hit_moby != 0) {
                if ((*(unsigned long *)&hit_moby->update_dist & ((unsigned long)0xA000 << 31)) != 0 && hit_moby != hero_moby[0] && hit_moby->oclass != 0x5C9) {
                    vec_sub_ab(&v40, &hit_moby->position, (u8 *)hero_moby[0] + 0x10);
                    vec_set_length_l01(&v40, &v40, 1.0f);
                    vec_set_length_l01(v60, v60, 0.14000002f);
                    damage_info_fill(v60, moby, 0x1110000,
                                      (weapon_table_l01_0030F6C0 + lava_gun_weapon_row[0])->damage, &v40);
                    *(vu0_q *)v60 = *(vu0_q *)&v40;
                    ((struct FireballDamage *)v60)->unk_0C = 5627.925f;
                    ((struct FireballDamage *) v60)->unk_18[0] = 5;
                    ((struct FireballDamage *)v60)->unk_20 = 1;
                    ((struct FireballDamage *) v60)->unk_18[1] = 1;
                    ((CoilBallBurstV60 *)v60)->oclass = hit->moby->oclass;
                    damage_queue(hit->moby, v60);
                    weapon_acid_mod(hit->moby, 0xA1, moby->parent);
                    hit_moby = hit->moby;
                    v50 = hit_moby->position;
                    v50.z += 5.0f;
                    moby->position = hit->pos;
                    moby->state = 2;
                    moby->mode_flags |= 0x41;
                    v40 = v50;
                    v40.z -= 10.0f;
                    pvars->roll2 = hit->normal;
                    pvars->unk_7C = 1;
                    for (i = 0; i < 3; i++) {
                        vec_set_length_l01(&spark_velocity, coll_hit_normal, rand_range_l01(0.20000002f, 0.40000004f));
                        spark_velocity.x += rand_range_l01(-0.15f, 0.15f);
                        spark_velocity.y += rand_range_l01(-0.15f, 0.15f);
                        spark_velocity.z += rand_range_l01(-0.15f, 0.15f);
                        vec_set_length_l01(&spark_velocity, &spark_velocity, rand_range_l01(0.040000003f, 0.120000005f));
                        particle_spawn_spark(pos, &spark_velocity, 0, -1.0f, 0.0f);
                    }
                } else {
                    *(vu0_q *)&moby->position = *(vu0_q *)coll_hit_point_l01;
                    moby->state = 2;
                    moby->mode_flags |= 0x41;
                    *(vu0_q *)&pvars->roll2 = ((CollHitPointL01Data *)coll_hit_point_l01)->unk_20;
                    for (i = 0; i < 6; i++) {
                        vec_set_length_l01(&v40, coll_hit_normal, rand_range_l01(0.20000002f, 0.40000004f));
                        v40.x += rand_range_l01(-0.15f, 0.15f);
                        v40.y += rand_range_l01(-0.15f, 0.15f);
                        v40.z += rand_range_l01(-0.15f, 0.15f);
                        vec_set_length_l01(&v40, &v40, rand_range_l01(0.040000003f, 0.120000005f));
                        particle_spawn_spark(pos, &v40, 0, -1.0f, 0.0f);
                    }
                }
            } else {
                moby->position = hit->pos;
                moby->mode_flags |= 0x41;
                moby->state = 2;
                pvars->roll2 = hit->normal;
                for (i = 0; i < 6; i++) {
                    vec_set_length_l01(&v40, coll_hit_normal, rand_range_l01(0.20000002f, 0.40000004f));
                    v40.x += rand_range_l01(-0.15f, 0.15f);
                    v40.y += rand_range_l01(-0.15f, 0.15f);
                    v40.z += rand_range_l01(-0.15f, 0.15f);
                    vec_set_length_l01(&v40, &v40, rand_range_l01(0.040000003f, 0.120000005f));
                    particle_spawn_spark(pos, &v40, 0, -1.0f, 0.0f);
                }
            }
            pvars->unk_60 = 0xC;
            projectile_impact_burst(moby, 0xC, pos, coll_hit_normal, 0.10000001f);
        }
        break;
    case 2:
        w = &v50;
        ((s32 *)&v40)[0] = 0x44;
        ((s32 *)&v40)[1] = 0x48;
        vec_set_length_l01(w, pvars, 2.0f);
        la = &moby->position;
        vec_add_ab(&v50, &v50, la);
        vec3_cross_l01(v60, la, &v50);
        vec_set_length_l01(v60, v60, 1.0f);
        vec_rotate_axis_l01(v60, v60, pvars, rand_angle_l01());
        spark_speed = rand_range_l01(0.010000001f, 0.060000002f);
        kp = (s32 *)&v40 + random_next() % 2;
        n = rand_int(0x19, 0x2A);
        particle_spawn_packed_frames(la, pvars, v60, *kp, n, 0, 0, 0, spark_speed, 0, 0);
        glow_size = rand_range_l01(0.75f, 1.2f);
        n = rand_int(0x3F, 0x5F);
        fx_sprite_draw_on_surface(la, glow_size, 0x103080, n, rand_angle_l01(), 0xB, 2, pvars);
        middle_size = rand_range_l01(0.75f, 1.2f) * 0.75f;
        n = rand_int(0x4F, 0x6F);
        fx_sprite_draw_on_surface(la, middle_size, 0x103080, n, rand_angle_l01(), 0xB, 2, pvars);
        core_size = rand_range_l01(0.75f, 1.2f) * 0.5f;
        n = rand_int(0x5F, 0x7F);
        fx_sprite_draw_on_surface(la, core_size, 0x103080, n, rand_angle_l01(), 0xB, 2, pvars);
        if (timer_tick(&pvars->unk_60) != 0) {
            goto kill;
        }
        if (pvars->unk_7C == 0) {
            for (i = 3, lb = &pvars->unk_20[16], t = &pvars->unk_20[32]; i > 0; i--) {
                vec3_lerp(t, t, lb, 0.2f);
                lb -= 0x10;
                t -= 0x10;
            }
        } else {
            for (i = 3, lb = &pvars->unk_20[16], t = &pvars->unk_20[32]; i > 0; i--) {
                vec3_lerp(t, t, lb, 0.5f);
                lb -= 0x10;
                t -= 0x10;
            }
        }
        pvars->phase = moby->position;
        moby->scale += 0.0005f;
        break;
    }
    if (moby->state == 1) {
        /* do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes make flow count the
         * D_001EAA00 base's refs at a deeper loop level, so global allocates it before the pos copy (retail $s6/$s7). */
        do {
        pos = &moby->position;
        for (j = 0; j < 4; j++) {
            n = rand_below_l01(5);
            negate_spin = rand_below_l01(2);
            smoke = particle_spawn_smoke(pos, 0.2f, 1.0f, 0.9f, 210000.0f, negate_spin ? -n : n, &zero_vector, 0x7F204080, 1);
            if (smoke != 0) {
                smoke->timer = 4;
                smoke->draw_range = 0x44;
                q2 = &smoke->data.smoke;
                q2->state = 2;
                q2->alpha = 0x30;
                q2->fade_frames = smoke->timer;
            }
        }
        for (j = 0; j < 3; j++) {
            n = rand_below_l01(3);
            negate_spin = rand_below_l01(2);
            smoke = particle_spawn_smoke(pos, 0.05f, 1.0f, 0.9f, 157500.0f, negate_spin ? -n : n, &zero_vector, 0x7F4080FF, 1);
            if (smoke != 0) {
                smoke->timer = 2;
                smoke->draw_range = 0x44;
                q2 = &smoke->data.smoke;
                q2->state = 2;
                q2->alpha = 0x40;
                q2->fade_frames = smoke->timer;
            }
        }
        } while (0);
        for (j = 0; j < 2; j++) {
            n = rand_below_l01(3);
            negate_spin = rand_below_l01(2);
            smoke = particle_spawn_smoke(pos, 0.05f, 1.0f, 0.9f, 105000.0f, negate_spin ? -n : n, &zero_vector, 0x7FFFFFFF, 1);
            if (smoke != 0) {
                smoke->timer = 2;
                smoke->draw_range = 0x44;
                q2 = &smoke->data.smoke;
                q2->state = 2;
                q2->alpha = 0x60;
                q2->fade_frames = smoke->timer;
            }
        }
    }
    effect_clear_finished_entry(moby);
    if (entity_slot_is_held(pvars->class_id, pvars->slot) == 0) {
    kill:
        projectile_curve_release(pvars->unk_78);
        moby_remove_l01(moby);
    } else {
        draw_callback_add(lobbed_item11_shot_draw, moby);
    }
}
/* localdecomp:end func_L01_0030F6C0 */

LINKER_REMNANT("asm/levels", func_L01_003104A0);

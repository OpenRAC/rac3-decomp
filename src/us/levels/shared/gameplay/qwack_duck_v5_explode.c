#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"
extern u8 item_weapon_rows_us[];
extern u8 blitzer_duck_swarm_timer_us[] __attribute__((section(".sdata")));
extern f32 fast_atan2_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L01_003D9008 */
extern struct GameCameraMp game_camera_us;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 *ball_touched_mobys_us[];
extern s32 carry_platform_us;
__asm__(".extern D_L01_001E24B0, 16");
extern s32 D_L01_001DDBF0_003D9008;
/* Blows up the duck: throws particles, spawns an explosion and damages every enemy (or moby with
   flag 0x4000) within 3 units for a fifth of the row damage of weapon item 0x8F, then removes its
   light and the duck. */
void qwack_duck_v5_explode_us(struct Moby *self) {
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern void particle_spawn_growing_puff_us(void *, void *, u32, u32, s32, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void particle_spawn_ash_flake_us(void *, void *, s32);
    extern void flutter_pieces_spawn_from_moby_us(void *, s32, s32, s32, s32, f32, f32);
    extern void flutter_piece_spawn_us(void *, void *, void *);
    extern void *explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern s32 ball_damage_us(void *, s32, f32, void *, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void light_remove(s32);
    extern void moby_remove_us(void *);
    vu0_v4 velocity, position;
    QwackDuckV5ExplodeDamage damage;
    struct QwackDuckV5ExplodeVars *vars = self->pvar;
    s32 i, count;

    u8 **list;
    for (i = 29; i >= 0; --i) {
        f32 speed, yaw, pitch;
        speed = rand_range_us(0.0f, 0.37f);
        yaw = rand_angle_us();
        dir_from_angles_us(&position, speed, yaw, rand_angle_us());
        position.z += rand_range_us(0.35f, 0.6f);
        vec_add_ba(&position, &position, &self->position);
        speed = rand_range_us(0.00250000018f, 0.0200000014f);
        yaw = rand_angle_us();
        dir_from_angles_us(&velocity, speed, yaw, rand_angle_us());
        particle_spawn_growing_puff_us(&position, &velocity, 0x4F7F7F7F, 0x202020, rand_int_us(30, 57), 150000.0f);
    }
    {
    u8 *place = &self->position;
    for (i = 49; i >= 0; --i) {
        f32 yaw, speed, pitch, angle;
        yaw = fast_atan2_us(game_camera_us.x - self->position.x, game_camera_us.y - self->position.y);
        rand_range_signed_us(1.0f, 2.0f);
        velocity.x = self->position.x + rand_range_signed_us(0.0f, 0.15f);
        velocity.y = self->position.y + rand_range_signed_us(0.0f, 0.15f);
        velocity.z = self->position.z + rand_range_signed_us(0.0f, 0.15f);
        speed = rand_range_us(3.0f, 7.0f);
        pitch = rand_range_signed_us(0.0f, DEG_TO_RAD(150.0f));
#ifdef VERSION_KR
        angle = angle_add_us(yaw, pitch);
        {
            f32 part = fast_cos_us(angle) * NTSC_FRAME_TIME;
            position.x = part * speed;
            part = fast_sin_us(angle) * NTSC_FRAME_TIME;
            part = part * speed;
            position.y = part;
        }
#else
        speed *= NTSC_FRAME_TIME;
        angle = angle_add_us(yaw, pitch);
        position.x = fast_cos_us(angle) * speed;
        position.y = fast_sin_us(angle) * speed;
#endif
        position.z = 0.0f;
        position.z = rand_range_us(5.0f, 10.0f) * NTSC_FRAME_TIME;
        particle_spawn_ash_flake_us(&velocity, &position, 0xAA);
    }
    flutter_pieces_spawn_from_moby_us(self, 0x4E, 0x4F, 10, 1, 1.5f, 1.2f);
    for (i = 9; i >= 0; --i) {
        f32 speed, yaw, pitch;
        speed = rand_range_us(0.0f, 0.35f);
        yaw = rand_angle_us();
        dir_from_angles_us(&position, speed, yaw, rand_angle_us());
        position.z += 0.25f;
        vec_add_ba(&position, &position, &self->position);
        { f32 next_speed = rand_range_us(0.0500000045f, 0.100000009f);
        f32 next_yaw = rand_angle_us();
        dir_from_angles_us(&velocity, next_speed, next_yaw, DEG_TO_RAD(70.0f)); }
        velocity.z = rand_range_us(3.0f, 5.0f) * NTSC_FRAME_TIME;
        flutter_piece_spawn_us(self, &position, &velocity);
    }
    explosion_spawn_us(place, 1, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 0.0f, 0.0f,
        0, 1, 1, 0, 0, 0, 0x10000, carry_platform_us, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    moby_play_sound_us(3, 0, self);
    count = ball_damage_us(place, 0, 3.0f, self, 0);
    if (count > 0) {
        s32 remaining;
        list = ball_touched_mobys_us;
        remaining = count;
        do {
            struct Moby *moby = *list;
            if (moby->pclass->kind == 5 || (moby->mode_flags & 0x4000)) {
                vec_sub_ba(&velocity, &moby->position, &self->position);
                vec_set_length_us(&velocity, &velocity, 1.0f);
                vec_set_length_us(&damage, &damage, 1.0f);
                damage_info_fill(&damage, self, 0x1010000, ((struct WeaponRow *)((u32)weapon_table_l01_us + item_weapon_rows_us[0x8F] * sizeof(struct WeaponRow)))->damage * 0.2f, &velocity);
                damage.flags = 1;
                damage.direction = velocity;
                damage.direction.w = 5627.9248046875f;
                damage.kind = 5;
                damage.mode = 3;
                damage.cls = moby->oclass;
                damage_queue(moby, &damage);
            }
            --remaining;
            ++list;
        } while (remaining);
    }
    if (vars->slot != -1) {
        light_remove(vars->slot);
        vars->slot = -1;
    }
    D_L01_001DDBF0_003D9008 = 1;
    *(s32 *)blitzer_duck_swarm_timer_us = 60;
    moby_remove_us(self);
    }
}
/* localdecomp:end func_L01_003D9008 */

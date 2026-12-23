#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L22_003BCF38 */
extern f32 fast_sin(f32);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
/* Draw callback: ramps a counter between 0 and 25 and back, and uses its sine to set the
   strength of a full-screen overlay (probably a warning pulse). */
void mylon_turret_warning_flash_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 count;
    f32 strength;
    if (*(s32 *)(pvars + 0x178) > 0) {
        count = *(s32 *)(pvars + 0x170) + 1;
        *(s32 *)(pvars + 0x170) = count;
        if (count >= 0x19) {
            *(s32 *)(pvars + 0x178) = -1;
        }
    } else {
        count = *(s32 *)(pvars + 0x170) - 1;
        *(s32 *)(pvars + 0x170) = count;
        if (count <= 0) {
            *(s32 *)(pvars + 0x178) = 1;
        }
    }
    strength = fast_sin((f32)*(s32 *)(pvars + 0x170) * 3.14159274f / 60.0f);
    fill_screen_rgba(0x7F, 0, 0, (s32)(strength * 0.85000002f * 16.0f));
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L22_003BCF38 */

/* localdecomp:start func_L22_003BCFF8 */
__asm__(".extern D_L22_001DE6C4, 4");
__asm__(".extern D_L22_001DE6C8, 4");
__asm__(".extern D_L22_001DE6CC, 4");
__asm__(".extern D_L22_001DE6D0, 4");
__asm__(".extern D_L22_001DE6D4, 4");
extern f32 mylon_turret_shot_speed;
extern s32 mylon_turret_shot_damage;
extern f32 mylon_turret_shot_turn_rate;
extern s32 mylon_turret_shot_colour;
extern f32 mylon_turret_shot_scale;
extern s32 hero_moby[];
extern u8 hero_position[];
extern u8 hero[];
__asm__(".extern D_001D545C, 16");
extern s32 level_current;
extern s32 point_in_cuboid(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void mylon_turret_warning_flash_draw(u8 *);
extern void mylon_turret_init(void *);
extern s32 moby_state_entered(void *);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 timer_tick(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern u8 *homing_projectile_spawn(void *, void *, void *, s32, s32, s32, f32, f32);
typedef struct { u8 pad[0x134]; s32 fire_delay; } MylonTurretVars;
/* Update of a turret-like moby: it wakes while the hero is in its cuboid, turns a joint toward
   the hero, fires a homing projectile after a delay and goes back to idle when the hero leaves. */
void mylon_turret_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 joint_matrix[4];
    vu0_v4 aim_end, muzzle_dir_pos, velocity;
    u8 *ratchet;
    if (*(s32 *)(pvars + 0x138) != -1 && *(s32 *)(pvars + 0x130) == 0) {
        ratchet = hero_position;
        if (point_in_cuboid(ratchet, *(s32 *)(pvars + 0x138), 0) != 0 && ratchet[0x2564] != 3) {
            *(s32 *)(pvars + 0x170) = 0;
            *(s32 *)(pvars + 0x178) = 1;
            *(s32 *)(pvars + 0x130) = 1;
        }
    }
    if (*(s32 *)(pvars + 0x130) != 0 && *(s32 *)(pvars + 0x138) != -1) {
        if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x138), 0) == 0) {
            *(s32 *)(pvars + 0x130) = 0;
            *(s32 *)(pvars + 0x13C) = 0;
        }
    }
    if (*(s32 *)(pvars + 0x130) != 0 || *(s32 *)(pvars + 0x170) != 0) {
        if (*(s32 *)(pvars + 0x130) == 0 && *(s32 *)(pvars + 0x178) != -1) *(s32 *)(pvars + 0x178) = -1;
        draw_callback2_add(mylon_turret_warning_flash_draw, moby);
    }
    switch (moby[0x20]) {
    case 0:
        mylon_turret_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) moby_anim_cut(moby, 0, 0);
        if (*(s32 *)(pvars + 0x130) != 0) moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 1) moby_anim_blend(moby, 1, 0, 5);
        if (*(s32 *)(pvars + 0x130) == 0) moby_set_state(moby, 5, -1);
        if (moby[0x60] & 2) {
            moby_anim_cut(moby, 2, 0);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            ((MylonTurretVars *)pvars)->fire_delay = 0x6E;
            if (level_current == 0x16 && *(s32 *)(pvars + 0x13C) != 0) ((MylonTurretVars *)pvars)->fire_delay = 0x32;
            moby_anim_cut(moby, 2, 0);
        }
        if (*(s32 *)(pvars + 0x130) == 0) moby_set_state(moby, 5, -1);
        {
        u8 *h = hero;
        *(f32 *)(pvars + 0x118) = fast_atan2(*(f32 *)(h + 0x80) - *(f32 *)(moby + 0x10), *(f32 *)(h + 0x84) - *(f32 *)(moby + 0x14)) - (*(f32 *)(moby + 0xF8) - 1.5707964f);
        }
        joint_layer_drive(moby, pvars + 0xB0, 0, 0.043200001f, 0.43200004f);
        if (timer_tick(pvars + 0x134) != 0) moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x13C) = 1;
            if (moby[0x43] != 3) moby_anim_blend(moby, 3, 0, 5);
            moby_joint_matrix(moby, 1, joint_matrix);
            vec_set_length(&muzzle_dir_pos, &joint_matrix[1], -2.0f);
            vec_add_ba(&muzzle_dir_pos, &muzzle_dir_pos, &joint_matrix[3]);
            vec_set_length(&aim_end, &joint_matrix[1], -120.0f);
            vec_add_ba(&aim_end, &aim_end, &joint_matrix[3]);
            vec_sub_ab(&velocity, &aim_end, &joint_matrix[3]);
            vec_set_length(&velocity, &velocity, mylon_turret_shot_speed);
            homing_projectile_spawn(moby, &joint_matrix[3], &velocity, mylon_turret_shot_damage, mylon_turret_shot_colour, hero_moby[0], mylon_turret_shot_scale, mylon_turret_shot_turn_rate);
        }
        if (moby[0x60] & 2) moby_set_state(moby, 3, -1);
        break;
    case 5:
        if (moby_state_entered(moby) != 0 && moby[0x43] != 4) moby_anim_blend(moby, 4, 0, 5);
        if (*(s32 *)(pvars + 0x130) != 0) moby_set_state(moby, 2, -1);
        if (moby[0x60] & 2) moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L22_003BCFF8 */

/* localdecomp:start func_L22_003BD410 */
void fill_words(void *, s32, s32);
void moby_point_position(void *, s32, void *);
void height_above_ground(s32, void *, s32);
extern f32 mylon_turret_point_height_offset;
__asm__(".extern D_L22_001DE6C0, 4");

/* Initializes the turret: clears its active flag, sets mode flag 0x4000, stores a raised point
   from joint 1 and zeroes two 0x80 byte blocks in pvars (probably joint layers). */
void mylon_turret_init(void *moby) {
    s32 position;
    void *pvars;

    position = moby + 0x10;
    pvars = *(void **)((u8 *)moby + 0x68);
    *(s32 *)((u8 *)pvars + 0x130) = 0;
    height_above_ground(position, moby, position);
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 0x4000);
    moby_point_position(moby, 1, pvars + 0x160);
    *(f32 *)((u8 *)pvars + 0x168) = (f32) ((*(f32 *)((u8 *)pvars + 0x168)) + mylon_turret_point_height_offset);
    fill_words(pvars + 0x30, 0, 0x80);
    fill_words(pvars + 0xB0, 0, 0x80);
}
/* localdecomp:end func_L22_003BD410 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "pvars/mylon.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"

/* localdecomp:start func_L22_003BCF38 */
extern f32 fast_sin(f32);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
/* Draw callback: ramps a counter between 0 and 25 and back, and uses its sine to set the
   strength of a full-screen overlay (probably a warning pulse). */
void mylon_turret_warning_flash_draw(struct Moby *moby) {
    struct MylonTurretVars *pvars = moby->pvar;
    s32 count;
    f32 strength;
    if (pvars->unk_178 > 0) {
        count = pvars->count + 1;
        pvars->count = count;
        if (count >= 0x19) {
            pvars->unk_178 = -1;
        }
    } else {
        count = pvars->count - 1;
        pvars->count = count;
        if (count <= 0) {
            pvars->unk_178 = 1;
        }
    }
    strength = fast_sin((f32)pvars->count * 3.14159274f / 60.0f);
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
extern struct Hero hero;
__asm__(".extern D_001D545C, 16");
extern s32 level_current;
extern s32 point_in_cuboid(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void mylon_turret_warning_flash_draw(struct Moby *);
extern void mylon_turret_init(struct Moby *);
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
typedef struct {
    /* 0x000 */ u8 pad[0x134];
    /* 0x134 */ s32 fire_delay;
} MylonTurretVars;
/* Update of a turret-like moby: it wakes while the hero is in its cuboid, turns a joint toward
   the hero, fires a homing projectile after a delay and goes back to idle when the hero leaves. */
void mylon_turret_update(struct Moby *moby) {
    struct MylonTurretVars *pvars = moby->pvar;
    vu0_v4 joint_matrix[4];
    vu0_v4 aim_end, muzzle_dir_pos, velocity;
    struct HeroPositionRecord *ratchet;
    if (pvars->cuboid_index != -1 && pvars->unk_130 == 0) {
        ratchet = hero_position;
        if (point_in_cuboid(ratchet, pvars->cuboid_index, 0) != 0 && ratchet->unk_2564 != 3) {
            pvars->count = 0;
            pvars->unk_178 = 1;
            pvars->unk_130 = 1;
        }
    }
    if (pvars->unk_130 != 0 && pvars->cuboid_index != -1) {
        if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) == 0) {
            pvars->unk_130 = 0;
            pvars->unk_13C = 0;
        }
    }
    if (pvars->unk_130 != 0 || pvars->count != 0) {
        if (pvars->unk_130 == 0 && pvars->unk_178 != -1) pvars->unk_178 = -1;
        draw_callback2_add(mylon_turret_warning_flash_draw, moby);
    }
    switch (moby->state) {
    case 0:
        mylon_turret_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) moby_anim_cut(moby, 0, 0);
        if (pvars->unk_130 != 0) moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 5);
        if (pvars->unk_130 == 0) moby_set_state(moby, 5, -1);
        if (moby->anim_flags & 2) {
            moby_anim_cut(moby, 2, 0);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->fire_delay = 0x6E;
            if (level_current == 0x16 && pvars->unk_13C != 0) pvars->fire_delay = 0x32;
            moby_anim_cut(moby, 2, 0);
        }
        if (pvars->unk_130 == 0) moby_set_state(moby, 5, -1);
        {
        struct Hero *h = &hero;
        pvars->layer.target.z = fast_atan2(h->pos.x - moby->position.x, h->pos.y - moby->position.y) - (moby->rotation.z - 1.5707964f);
        }
        joint_layer_drive(moby, &pvars->layer, 0, 0.043200001f, 0.43200004f);
        if (timer_tick(&pvars->fire_delay) != 0) moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_13C = 1;
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 5);
            moby_joint_matrix(moby, 1, joint_matrix);
            vec_set_length(&muzzle_dir_pos, &joint_matrix[1], -2.0f);
            vec_add_ba(&muzzle_dir_pos, &muzzle_dir_pos, &joint_matrix[3]);
            vec_set_length(&aim_end, &joint_matrix[1], -120.0f);
            vec_add_ba(&aim_end, &aim_end, &joint_matrix[3]);
            vec_sub_ab(&velocity, &aim_end, &joint_matrix[3]);
            vec_set_length(&velocity, &velocity, mylon_turret_shot_speed);
            homing_projectile_spawn(moby, &joint_matrix[3], &velocity, mylon_turret_shot_damage, mylon_turret_shot_colour, hero_moby[0], mylon_turret_shot_scale, mylon_turret_shot_turn_rate);
        }
        if (moby->anim_flags & 2) moby_set_state(moby, 3, -1);
        break;
    case 5:
        if (moby_state_entered(moby) != 0 && moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 5);
        if (pvars->unk_130 != 0) moby_set_state(moby, 2, -1);
        if (moby->anim_flags & 2) moby_set_state(moby, 1, -1);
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
void mylon_turret_init(struct Moby *moby) {
    s32 position;
    struct MylonTurretVars *pvars;

    position = &moby->position;
    pvars = moby->pvar;
    pvars->unk_130 = 0;
    height_above_ground(position, moby, position);
    moby->mode_flags = (u16) ((moby->mode_flags) | 0x4000);
    moby_point_position(moby, 1, pvars->unk_160);
    pvars->unk_168 = (f32) ((pvars->unk_168) + mylon_turret_point_height_offset);
    fill_words(pvars->unk_30, 0, 0x80);
    fill_words(&pvars->layer, 0, 0x80);
}
/* localdecomp:end func_L22_003BD410 */

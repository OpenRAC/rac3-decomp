#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L02_004C0358 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x90];
    vu0_q unk_90;
    u8 padA0[0x6C0 - 0xA0];
    HeroArmLayersUpdateView unk_6C0;
    vu0_v4 unk_6F0;
    union { vu0_q q; vu0_v4 v; } unk_700;
    u8 pad710[0xE78 - 0x710];
    HeroArmLayer *objs[2];
    u8 padE80[4];
    s32 unk_E84;
    u8 padE88[0x1434 - 0xE88];
    s16 unk_1434;
    u8 pad1436[0x16B0 - 0x1436];
    s32 unk_16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *unk_25C0;
    u8 pad25C4[8];
    s32 unk_25CC;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 unk_25E9;
    u8 pad25EA;
    u8 unk_25EB;
    u8 pad25EC[8];
    u8 unk_25F4;
    u8 pad25F5[0x2830 - 0x25F5];
    s32 unk_2830;
    s32 unk_2834;
} G_004C0358;
extern struct Hero hero;
__asm__(".extern D_001A4BE0, 16");
extern u8 item_weapon_rows[];
extern HeroArmLayersUpdateHeroArmLayerBuffers hero_arm_layer_buffers[];
extern u8 weapon_table_florana[];
extern HeroJointSprings hero_joint_springs;
__asm__(".extern D_L02_002F1F80, 16");
extern s32 ammo_get(s32);
extern void hero_fire_stop(void);
extern s32 hero_item_in_slot(s32);
extern void moby_anim_layer_set(void *, void *, s32, s32, s32, s32);
extern void moby_anim_layer_update(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);


/* Updates the hero's two arm animation layers (weapon sequence, blend weight, removal when
   done), then recomputes his facing matrix, forward vector and aim angles with the current
   twist. */
void hero_arm_layers_update(void) {
    s32 i;
    s32 item;
    s32 sequence;
    s32 fire_state;
    struct HeroArmLayersWeaponRow *weapon_row;
    f32 twist;
    u8 twist_matrix[0x30] __attribute__((aligned(16)));
    vu0_v4 twist_angles;
    struct Moby *body_moby;
    HeroArmLayersUpdateView *facing;

    if (hero.firing != 0 && hero.firing_held != 0 && ammo_get(-1) == 0) {
        hero_fire_stop();
    }
    for (i = 0; i < 2; i++) {
        if ((*(G_004C0358 *)&hero).objs[i] == 0) {
            continue;
        }
        (*(G_004C0358 *)&hero).objs[i]->unk_38 = hero_arm_layer_buffers[i].a;
        (*(G_004C0358 *)&hero).objs[i]->unk_3C = hero_arm_layer_buffers[i].b;
        item = hero_item_in_slot(0);
        if (item == hero.unk_2834) {
            weapon_row = weapon_table_florana + item_weapon_rows[item] * 0xF0;
            sequence = weapon_row->sequence;
            if (hero.state_type == 12) {
                sequence = weapon_row->sequence2;
            }
            if (sequence != -1 && (*(G_004C0358 *)&hero).objs[i]->unk_23 != sequence) {
                hero.rest_sequence = sequence;
                moby_anim_layer_set(hero.body_moby, (*(G_004C0358 *)&hero).objs[i], sequence, 0, 7, 1);
            }
        }
        moby_anim_layer_update(hero.body_moby, (*(G_004C0358 *)&hero).objs[i]);
        fire_state = hero.fire_layers_fade;
        if (fire_state != 0) {
            if (fire_state == 2) {
                approach_float(&(*(G_004C0358 *)&hero).objs[i]->unk_08, 0.0f, 0.3f);
            } else {
                approach_float(&(*(G_004C0358 *)&hero).objs[i]->unk_08, 0.0f, 0.08400001f);
            }
            if ((*(G_004C0358 *)&hero).objs[i]->unk_08 == 0.0f) {
                moby_anim_layer_free(hero.body_moby, &(*(G_004C0358 *)&hero).objs[i]);
                return;
            }
        } else {
            approach_float(&(*(G_004C0358 *)&hero).objs[i]->unk_08, 1.0f, 0.24000001f);
            if ((*(G_004C0358 *)&hero).objs[i]->unk_05 & 2) {
                if (hero.firing_held == 0) {
                    hero.fire_layers_fade = 1;
                    (*(G_004C0358 *)&hero).objs[i]->unk_28 = 0;
                    hero.firing = 0;
                    return;
                }
            }
        }
    }
    twist = 0.0f;
    if (hero.lockon_strafing == 0) {
        if (hero.look_cam_mode != 1 || pad_pressed_within(0x28, 2, 0, 0) == 0) {
            twist = angle_add(hero_joint_springs.chest.angles.z, hero_joint_springs.waist.angles.z);
        }
    }
    qzero(&twist_angles);
    twist_angles.z = twist;
    mat3_from_euler_vu0(twist_matrix, &twist_angles);
    facing = &(*(G_004C0358 *)&hero).unk_6C0;
    matrix_multiply(facing, facing, twist_matrix);
    body_moby = hero.body_moby;
    *facing = *(HeroArmLayersUpdateView *)body_moby->matrix;
    qzero(&hero.aim_matrix[3]);
    hero.aim_matrix[3].x = 1.0f;
    vec_rotate_by_matrix(&hero.aim_matrix[3], &hero.aim_matrix[3], &(*(G_004C0358 *)&hero).unk_6C0);
    hero.aim_angles = hero.rot;
    if (hero.gravity_mode == 0) {
        hero.aim_angles.z = angle_add(hero.aim_angles.z, twist);
    }
}
/* localdecomp:end func_L02_004C0358 */

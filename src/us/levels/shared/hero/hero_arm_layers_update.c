#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L02_004BC110 */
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
extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 item_weapon_rows_us[];
extern HeroArmLayersUpdateHeroArmLayerBuffers hero_arm_layer_buffers_us[];
extern u8 weapon_table_florana_us[];
extern HeroJointSprings hero_joint_springs_florana_us;
__asm__(".extern D_L02_002F2000, 16");
extern s32 ammo_get(s32);
extern void hero_fire_stop(void);
extern s32 hero_item_in_slot(s32);
extern void moby_anim_layer_set(void *, void *, s32, s32, s32, s32);
extern void moby_anim_layer_update(void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
} HeroArmLayersUpdateData;



/* Updates the hero's two arm animation layers (weapon sequence, blend weight, removal when done),
   then recomputes his facing matrix, forward vector and aim angles with the current twist. */
void hero_arm_layers_update_us(void) {
    s32 i;
    s32 r;
    s32 v;
    s32 s;
    struct HeroArmLayersWeaponRow *t;
    f32 f20;
    u8 m[0x30] __attribute__((aligned(16)));
    vu0_v4 vec;
    HeroArmLayersUpdateData *q;
    HeroArmLayersUpdateView *mp;

    if (hero_us.firing != 0 && hero_us.firing_held != 0 && ammo_get(-1) == 0) {
        hero_fire_stop();
    }
    for (i = 0; i < 2; i++) {
        if ((*(G_004C0358 *)&hero_us).objs[i] == 0) {
            continue;
        }
        (*(G_004C0358 *)&hero_us).objs[i]->unk_38 = hero_arm_layer_buffers_us[i].a;
        (*(G_004C0358 *)&hero_us).objs[i]->unk_3C = hero_arm_layer_buffers_us[i].b;
        r = hero_item_in_slot(0);
        if (r == hero_us.unk_2834) {
            t = weapon_table_florana_us + item_weapon_rows_us[r] * 0xF0;
            v = t->sequence;
            if (hero_us.state_type == 12) {
                v = t->sequence2;
            }
            if (v != -1 && (*(G_004C0358 *)&hero_us).objs[i]->unk_23 != v) {
                hero_us.rest_sequence = v;
                moby_anim_layer_set(hero_us.body_moby, (*(G_004C0358 *)&hero_us).objs[i], v, 0, 8, 1);
            }
        }
        moby_anim_layer_update(hero_us.body_moby, (*(G_004C0358 *)&hero_us).objs[i]);
        s = hero_us.fire_layers_fade;
        if (s != 0) {
            if (s == 2) {
                approach_float_us(&(*(G_004C0358 *)&hero_us).objs[i]->unk_08, 0.0f, 0.25f);
            } else {
                approach_float_us(&(*(G_004C0358 *)&hero_us).objs[i]->unk_08, 0.0f, 0.07f);
            }
            if ((*(G_004C0358 *)&hero_us).objs[i]->unk_08 == 0.0f) {
                moby_anim_layer_free(hero_us.body_moby, &(*(G_004C0358 *)&hero_us).objs[i]);
                return;
            }
        } else {
            approach_float_us(&(*(G_004C0358 *)&hero_us).objs[i]->unk_08, 1.0f, 0.2f);
            if ((*(G_004C0358 *)&hero_us).objs[i]->unk_05 & 2) {
                if (hero_us.firing_held == 0) {
                    hero_us.fire_layers_fade = 1;
                    (*(G_004C0358 *)&hero_us).objs[i]->unk_28 = 0;
                    hero_us.firing = 0;
                    return;
                }
            }
        }
    }
    f20 = 0.0f;
    if (hero_us.lockon_strafing == 0) {
        if (hero_us.look_cam_mode != 1 || pad_pressed_within(0x28, 2, 0, 0) == 0) {
            f20 = angle_add_us(hero_joint_springs_florana_us.chest.angles.z, hero_joint_springs_florana_us.waist.angles.z);
        }
    }
    qzero(&vec);
    vec.z = f20;
    mat3_from_euler_vu0_us(m, &vec);
    mp = &(*(G_004C0358 *)&hero_us).unk_6C0;
    matrix_multiply_us(mp, mp, m);
    q = hero_us.body_moby;
    *mp = *(HeroArmLayersUpdateView *)&q->unk_C0;
    qzero(&hero_us.aim_matrix[3]);
    hero_us.aim_matrix[3].x = 1.0f;
    vec_rotate_by_matrix_us(&hero_us.aim_matrix[3], &hero_us.aim_matrix[3], &(*(G_004C0358 *)&hero_us).unk_6C0);
    hero_us.aim_angles = hero_us.rot;
    if (hero_us.gravity_mode == 0) {
        hero_us.aim_angles.z = angle_add_us(hero_us.aim_angles.z, f20);
    }
}
/* localdecomp:end func_L02_004BC110 */

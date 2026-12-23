#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_004C0358 */
#include "vu0.h"
typedef int Q_004C0358 __attribute__((mode(TI)));
typedef struct { Q_004C0358 r[3]; } M3_004C0358;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004C0358;
typedef struct {
    u8 pad0[5];
    u8 b5;
    u8 pad6[2];
    f32 f8;
    u8 padC[0x17];
    u8 b23;
    u8 pad24[4];
    s32 w28;
    u8 pad2C[0xC];
    void *p38;
    void *p3C;
} HeroArmLayer;

typedef struct {
    u8 pad0[0x90];
    Q_004C0358 q90;
    u8 padA0[0x6C0 - 0xA0];
    M3_004C0358 m6C0;
    V4_004C0358 v6F0;
    union { Q_004C0358 q; V4_004C0358 v; } u700;
    u8 pad710[0xE78 - 0x710];
    HeroArmLayer *objs[2];
    u8 padE80[4];
    s32 wE84;
    u8 padE88[0x1434 - 0xE88];
    s16 h1434;
    u8 pad1436[0x16B0 - 0x1436];
    s32 w16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *p25C0;
    u8 pad25C4[8];
    s32 w25CC;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9;
    u8 pad25EA;
    u8 b25EB;
    u8 pad25EC[8];
    u8 b25F4;
    u8 pad25F5[0x2830 - 0x25F5];
    s32 w2830;
    s32 w2834;
} G_004C0358;
extern G_004C0358 hero;
__asm__(".extern D_001A4BE0, 16");
extern u8 item_weapon_rows[];
typedef struct { u8 a[0x600]; u8 b[0x600]; } HeroArmLayerBuffers;
extern HeroArmLayerBuffers hero_arm_layer_buffers[];
extern u8 weapon_table_florana[];
typedef struct { u8 pad0[0xF8]; f32 fF8; u8 padFC[0x1A8 - 0xFC]; f32 f1A8; } HeroJointSprings;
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
    u8 *weapon_row;
    f32 twist;
    u8 twist_matrix[0x30] __attribute__((aligned(16)));
    V4_004C0358 twist_angles;
    u8 *body_moby;
    M3_004C0358 *facing;

    if (hero.b25E9 != 0 && hero.b25EB != 0 && ammo_get(-1) == 0) {
        hero_fire_stop();
    }
    for (i = 0; i < 2; i++) {
        if (hero.objs[i] == 0) {
            continue;
        }
        hero.objs[i]->p38 = hero_arm_layer_buffers[i].a;
        hero.objs[i]->p3C = hero_arm_layer_buffers[i].b;
        item = hero_item_in_slot(0);
        if (item == hero.w2834) {
            weapon_row = weapon_table_florana + item_weapon_rows[item] * 0xF0;
            sequence = *(s32 *)(weapon_row + 0x28);
            if (hero.w25CC == 12) {
                sequence = *(s32 *)(weapon_row + 0x2C);
            }
            if (sequence != -1 && hero.objs[i]->b23 != sequence) {
                hero.w2830 = sequence;
                moby_anim_layer_set(hero.p25C0, hero.objs[i], sequence, 0, 7, 1);
            }
        }
        moby_anim_layer_update(hero.p25C0, hero.objs[i]);
        fire_state = hero.wE84;
        if (fire_state != 0) {
            if (fire_state == 2) {
                approach_float(&hero.objs[i]->f8, 0.0f, 0.3f);
            } else {
                approach_float(&hero.objs[i]->f8, 0.0f, 0.08400001f);
            }
            if (hero.objs[i]->f8 == 0.0f) {
                moby_anim_layer_free(hero.p25C0, &hero.objs[i]);
                return;
            }
        } else {
            approach_float(&hero.objs[i]->f8, 1.0f, 0.24000001f);
            if (hero.objs[i]->b5 & 2) {
                if (hero.b25EB == 0) {
                    hero.wE84 = 1;
                    hero.objs[i]->w28 = 0;
                    hero.b25E9 = 0;
                    return;
                }
            }
        }
    }
    twist = 0.0f;
    if (hero.h1434 == 0) {
        if (hero.w16B0 != 1 || pad_pressed_within(0x28, 2, 0, 0) == 0) {
            twist = angle_add(hero_joint_springs.f1A8, hero_joint_springs.fF8);
        }
    }
    qzero(&twist_angles);
    twist_angles.z = twist;
    mat3_from_euler_vu0(twist_matrix, &twist_angles);
    facing = &hero.m6C0;
    matrix_multiply(facing, facing, twist_matrix);
    body_moby = hero.p25C0;
    *facing = *(M3_004C0358 *)(body_moby + 0xC0);
    qzero(&hero.v6F0);
    hero.v6F0.x = 1.0f;
    vec_rotate_by_matrix(&hero.v6F0, &hero.v6F0, &hero.m6C0);
    hero.u700.q = hero.q90;
    if (hero.b25F4 == 0) {
        hero.u700.v.z = angle_add(hero.u700.v.z, twist);
    }
}
/* localdecomp:end func_L02_004C0358 */

#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_004C0358 (src/levels/shared/L02_004C0358.c) */
/* localdecomp:start func_L02_004BC110 */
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
extern G_004C0358 hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 item_weapon_rows_us[];
typedef struct { u8 a[0x600]; u8 b[0x600]; } HeroArmLayerBuffers;
extern HeroArmLayerBuffers hero_arm_layer_buffers_us[];
extern u8 weapon_table_florana_us[];
typedef struct { u8 pad0[0xF8]; f32 fF8; u8 padFC[0x1A8 - 0xFC]; f32 f1A8; } HeroJointSprings;
extern HeroJointSprings hero_joint_springs_florana_us;
__asm__(".extern D_L02_002F2000, 16");
extern s32 ammo_get(s32);
extern void hero_fire_stop(void);
extern s32 hero_item_in_slot(s32);
extern void moby_anim_layer_set(void *, void *, s32, s32, s32, s32);
extern void moby_anim_layer_update(void *, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 func_00389380(f32, f32);
extern void func_00388BD0(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void func_003888C8(void *, void *, void *);



void hero_arm_layers_update_us(void) {
    s32 i;
    s32 r;
    s32 v;
    s32 s;
    u8 *t;
    f32 f20;
    u8 m[0x30] __attribute__((aligned(16)));
    V4_004C0358 vec;
    u8 *q;
    M3_004C0358 *mp;

    if (hero_us.b25E9 != 0 && hero_us.b25EB != 0 && ammo_get(-1) == 0) {
        hero_fire_stop();
    }
    for (i = 0; i < 2; i++) {
        if (hero_us.objs[i] == 0) {
            continue;
        }
        hero_us.objs[i]->p38 = hero_arm_layer_buffers_us[i].a;
        hero_us.objs[i]->p3C = hero_arm_layer_buffers_us[i].b;
        r = hero_item_in_slot(0);
        if (r == hero_us.w2834) {
            t = weapon_table_florana_us + item_weapon_rows_us[r] * 0xF0;
            v = *(s32 *)(t + 0x28);
            if (hero_us.w25CC == 12) {
                v = *(s32 *)(t + 0x2C);
            }
            if (v != -1 && hero_us.objs[i]->b23 != v) {
                hero_us.w2830 = v;
                moby_anim_layer_set(hero_us.p25C0, hero_us.objs[i], v, 0, 8, 1);
            }
        }
        moby_anim_layer_update(hero_us.p25C0, hero_us.objs[i]);
        s = hero_us.wE84;
        if (s != 0) {
            if (s == 2) {
                func_003BEBF8(&hero_us.objs[i]->f8, 0.0f, 0.25f);
            } else {
                func_003BEBF8(&hero_us.objs[i]->f8, 0.0f, 0.07f);
            }
            if (hero_us.objs[i]->f8 == 0.0f) {
                moby_anim_layer_free(hero_us.p25C0, &hero_us.objs[i]);
                return;
            }
        } else {
            func_003BEBF8(&hero_us.objs[i]->f8, 1.0f, 0.2f);
            if (hero_us.objs[i]->b5 & 2) {
                if (hero_us.b25EB == 0) {
                    hero_us.wE84 = 1;
                    hero_us.objs[i]->w28 = 0;
                    hero_us.b25E9 = 0;
                    return;
                }
            }
        }
    }
    f20 = 0.0f;
    if (hero_us.h1434 == 0) {
        if (hero_us.w16B0 != 1 || pad_pressed_within(0x28, 2, 0, 0) == 0) {
            f20 = func_00389380(hero_joint_springs_florana_us.f1A8, hero_joint_springs_florana_us.fF8);
        }
    }
    qzero(&vec);
    vec.z = f20;
    func_00388BD0(m, &vec);
    mp = &hero_us.m6C0;
    func_00388EB8(mp, mp, m);
    q = hero_us.p25C0;
    *mp = *(M3_004C0358 *)(q + 0xC0);
    qzero(&hero_us.v6F0);
    hero_us.v6F0.x = 1.0f;
    func_003888C8(&hero_us.v6F0, &hero_us.v6F0, &hero_us.m6C0);
    hero_us.u700.q = hero_us.q90;
    if (hero_us.b25F4 == 0) {
        hero_us.u700.v.z = func_00389380(hero_us.u700.v.z, f20);
    }
}
/* localdecomp:end func_L02_004BC110 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003A15C8 */
typedef struct VidcomicEnemyWaitVars {
    u8 pad0[0x24];
    f32 unk_24;
} VidcomicEnemyWaitVars;

typedef struct VidcomicEnemyMobyClass {
    f32 unk_00;
    u8 pad4[0xC];
    vu0_q unk_10;
    u8 pad20[0x10];
    vu0_q unk_30;
    f32 goal_x;
    f32 goal2_x;
    u8 pad48[4];
    s32 state;
    u8 pad50[0xC];
    f32 unk_5C;
    u8 pad60[0xC];
    f32 unk_6C;
    f32 unk_70;
    u8 pad74[8];
    s32 unk_7C;
} VidcomicEnemyMobyClass;


extern f32 D_001DE8E0_sda;
__asm__(".extern D_001DE8E0_sda, 4");
extern f32 D_001DE8E4_sda;
__asm__(".extern D_001DE8E4_sda, 4");
extern f32 D_001DE8E8_sda;
__asm__(".extern D_001DE8E8_sda, 4");
extern s32 D_001DE990_sda;
__asm__(".extern D_001DE990_sda, 4");
extern f32 D_001DE998_sda;
__asm__(".extern D_001DE998_sda, 4");
extern f32 D_001DE99C_sda;
__asm__(".extern D_001DE99C_sda, 4");
extern f32 D_001DE9A0_sda;
__asm__(".extern D_001DE9A0_sda, 4");
extern f32 D_001DE9A4_sda;
__asm__(".extern D_001DE9A4_sda, 4");
extern s32 D_L30_001DF2C0_003A15C8;
__asm__(".extern D_L30_001DF2C0_003A15C8, 16");
extern f32 hero_position_us[];

extern s32 moby_state_entered(void *);
extern void moby_set_class(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern void angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 vec_angle_xz(void *);
extern f32 angle_add_us(f32, f32);
extern s32 moby_is_triggered(void *);
extern void vidcomic_enemy_set_state_us(void *, s32);

/*
 * Updates a moby that turns toward a target: on its first frame sets its class to 0x1C1A and its
 * size, then eases its angles with angle_approach according to its state (0, 1 or 2) and blends
 * the matching animation.
 */
void vidcomic_enemy_wait_update_us(struct Moby *obj) {
    VidcomicEnemyMobyClass *c = obj->pvar;
    f32 t;
    f32 a;

    if (moby_state_entered(obj) != 0) {
        moby_set_class(obj, 0x1C1A);
        refresh_moby_spatial_bounds_from_basis_us(obj);
        obj->prev_key = 0;
        obj->cur_key = 0;
        c->unk_6C = D_001DE8E0_sda * c->unk_70;
        obj->scale = c->unk_70 * ((struct VidcomicEnemyWaitVars *)obj->pclass)->unk_24;
    }
    c->unk_7C = D_L30_001DF2C0_003A15C8;
    c->unk_30 = c->unk_10;
    if ((u32)c->state < 2) {
        angle_approach(&obj->rotation.y, 0.0f, &c->goal_x, 0, D_001DE998_sda, D_001DE99C_sda, D_001DE9A4_sda);
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, 0, D_001DE990_sda);
        }
    } else if (c->state == 2) {
        t = D_001DE9A0_sda * (c->unk_5C - 0.25f);
        a = vec_angle_xz((u8 *)c + 0x20);
        a = angle_add_us(-a, -1.5707964f);
        angle_approach(&obj->rotation.y, a, &c->goal_x, 0, t * D_001DE998_sda, t * D_001DE99C_sda, t * D_001DE9A4_sda);
        angle_approach(&obj->rotation.z, D_001DE8E8_sda, &c->goal2_x, 0, t * D_001DE998_sda, t * D_001DE99C_sda, t * D_001DE9A4_sda);
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, D_001DE990_sda);
        }
    }
    if (c->state == 0) {
        angle_approach(&obj->rotation.z, c->unk_00 < 0.0f ? D_001DE8E4_sda : D_001DE8E8_sda, &c->goal2_x, 0, D_001DE998_sda, D_001DE99C_sda, D_001DE9A4_sda);
    } else if (c->state == 1) {
        angle_approach(&obj->rotation.z, hero_position_us[0] < *(f32 *)&c->unk_30 ? D_001DE8E4_sda : D_001DE8E8_sda, &c->goal2_x, 0, D_001DE998_sda, D_001DE99C_sda, D_001DE9A4_sda);
    }
    if (moby_is_triggered(obj) != 0) {
        vidcomic_enemy_set_state_us(obj, 0x42);
    }
}
/* localdecomp:end func_L30_003A15C8 */

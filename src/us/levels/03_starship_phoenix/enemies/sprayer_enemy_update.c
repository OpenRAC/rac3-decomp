#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039E470 (src/levels/03_starship_phoenix/L03_0039E470.c) */
typedef struct {
    u8 pad0[0x20]; u8 st; u8 pad21[2]; u8 b23;
    u8 pad24[0x60 - 0x24]; u8 b60;
    u8 pad61[0x68 - 0x61]; void *p68;
} SprayerMoby;
typedef struct {
    u8 pad0[0x23]; u8 b23;
} SprayerWeaponMoby;
typedef struct {
    u8 pad0[0x144]; s16 h144;
    u8 pad146[0x250 - 0x146]; void *p250;
    u8 pad254[0x268 - 0x254]; s16 h268;
    u8 pad26A[0x300 - 0x26A]; SprayerWeaponMoby *p300;
    u8 pad304[0x309 - 0x304]; u8 b309; s16 h30A; f32 f30C; u8 b310;
} SprayerVars;

/* localdecomp:start func_L03_0039CC98 */
extern void sprayer_enemy_init_us(void *);
extern void sprayer_enemy_tick_us();
extern s32 moby_state_entered(void *);
extern s32 func_003883C8(void *);
extern void sprayer_enemy_set_state_us(void *, s32);
extern void walker_step_in_place(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 enemy_l03_group_token_take(void *, void *);
extern s32 enemy_group_token_give_back(void *, void *);
extern s32 sprayer_enemy_spray(void *);
extern void sprayer_enemy_approach(void *, f32);
extern s32 func_0037E1D8(s32);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);

void sprayer_enemy_update_us(SprayerMoby *s) {
    SprayerVars *p;
    sprayer_enemy_init_us(s);
    sprayer_enemy_tick_us(s);
    p = s->p68;
    switch (s->st) {
    case 2:
        if (moby_state_entered(s)) {
            p->f30C = 1.0f / (f32)p->h268;
        }
        s->b23 = (s32)((1.0f - p->f30C * (f32)p->h268) * 128.0f);
        if (func_003883C8(&p->h268)) {
            s->b23 = 0x80;
            sprayer_enemy_set_state_us(s, 3);
        }
        if (p->p300 != 0) {
            p->p300->b23 = s->b23;
        }
        break;
    case 3:
        walker_step_in_place(s);
        sprayer_enemy_set_state_us(s, 5);
    case 4:
        if (enemy_knockback_update(s, (u8 *)p + 0x70) & 2) {
            sprayer_enemy_set_state_us(s, 5);
        }
        break;
    case 5:
        walker_step_in_place(s);
        if (func_003883C8(&p->h30A)) {
            if (p->h144 == 1) {
                if (enemy_l03_group_token_take(p->p250, s) != 0) {
                    sprayer_enemy_set_state_us(s, 6);
                } else {
                    sprayer_enemy_set_state_us(s, 8);
                }
            }
        }
        break;
    case 6:
        if (p->p300 != 0) {
            if (p->b309 < 0xFF) p->b309++;
            if (sprayer_enemy_spray(s)) p->b310 = 1;
        }
        sprayer_enemy_approach(s, 3.0f);
        if (p->b310 != 0 && p->b309 >= 0x1E) {
            sprayer_enemy_set_state_us(s, 7);
        }
        if (p->h144 != 1) {
            enemy_group_token_give_back(p->p250, s);
            sprayer_enemy_set_state_us(s, 5);
        } else if (enemy_l03_group_token_take(p->p250, s) == 0) {
            sprayer_enemy_set_state_us(s, 8);
        }
        break;
    case 7:
        sprayer_enemy_approach(s, 3.0f);
        if (s->b60 & 2) {
            p->h30A = func_0037E1D8(0x1E) + 0x3C;
            sprayer_enemy_set_state_us(s, 6);
        }
        break;
    case 8:
        sprayer_enemy_approach(s, 5.0f);
        if (p->h144 != 1) {
            sprayer_enemy_set_state_us(s, 5);
        } else if (enemy_l03_group_token_take(p->p250, s) != 0) {
            sprayer_enemy_set_state_us(s, 6);
        }
        break;
    case 1:
    default:
        break;
    }
    joint_layer_target_scale_by_flag_us(s, (u8 *)p + 0x270, 2, 1, 1.5f);
}
/* localdecomp:end func_L03_0039CC98 */

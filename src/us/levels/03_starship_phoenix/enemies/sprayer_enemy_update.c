#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ u8 unk_70[0xD4];
    /* 0x144 */ s16 target_status;
    /* 0x146 */ u8 pad146[0x250 - 0x146];
    /* 0x250 */ void *controller;
    /* 0x254 */ u8 pad254[0x268 - 0x254];
    /* 0x268 */ s16 fade_frames;
    /* 0x26A */ u8 unk_26A[0x6];
    /* 0x270 */ u8 unk_270[0x90];
    /* 0x300 */ struct Moby *weapon;
    /* 0x304 */ u8 pad304[0x309 - 0x304];
    /* 0x309 */ u8 counter;
    /* 0x30A */ s16 wait_frames;
    /* 0x30C */ f32 fade_step;
    /* 0x310 */ u8 spray_hit;
} SprayerVars;

/* localdecomp:start func_L03_0039CC98 */
extern void sprayer_enemy_init_us(void *);
extern void sprayer_enemy_tick_us();
extern s32 moby_state_entered(void *);
extern s32 timer_tick_short_us(void *);
extern void sprayer_enemy_set_state_us(void *, s32);
extern void walker_step_in_place(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 enemy_l03_group_token_take(void *, void *);
extern s32 enemy_group_token_give_back(void *, void *);
extern s32 sprayer_enemy_spray(void *);
extern void sprayer_enemy_approach(void *, f32);
extern s32 rand_below_us(s32);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);

/* Update for an enemy with a held spray weapon. Runs its state machine: fades in, takes
   knockback, waits for its turn, sprays at the target, pauses and closes in. */
void sprayer_enemy_update_us(struct Moby *s) {
    SprayerVars *p;
    sprayer_enemy_init_us(s);
    sprayer_enemy_tick_us(s);
    p = s->pvar;
    switch (s->state) {
    case 2:
        if (moby_state_entered(s)) {
            p->fade_step = 1.0f / (f32)p->fade_frames;
        }
        s->opacity = (s32)((1.0f - p->fade_step * (f32)p->fade_frames) * 128.0f);
        if (timer_tick_short_us(&p->fade_frames)) {
            s->opacity = 0x80;
            sprayer_enemy_set_state_us(s, 3);
        }
        if (p->weapon != 0) {
            p->weapon->opacity = s->opacity;
        }
        break;
    case 3:
        walker_step_in_place(s);
        sprayer_enemy_set_state_us(s, 5);
    case 4:
        if (enemy_knockback_update(s, p->unk_70) & 2) {
            sprayer_enemy_set_state_us(s, 5);
        }
        break;
    case 5:
        walker_step_in_place(s);
        if (timer_tick_short_us(&p->wait_frames)) {
            if (p->target_status == 1) {
                if (enemy_l03_group_token_take(p->controller, s) != 0) {
                    sprayer_enemy_set_state_us(s, 6);
                } else {
                    sprayer_enemy_set_state_us(s, 8);
                }
            }
        }
        break;
    case 6:
        if (p->weapon != 0) {
            if (p->counter < 0xFF) p->counter++;
            if (sprayer_enemy_spray(s)) p->spray_hit = 1;
        }
        sprayer_enemy_approach(s, 3.0f);
        if (p->spray_hit != 0 && p->counter >= 0x1E) {
            sprayer_enemy_set_state_us(s, 7);
        }
        if (p->target_status != 1) {
            enemy_group_token_give_back(p->controller, s);
            sprayer_enemy_set_state_us(s, 5);
        } else if (enemy_l03_group_token_take(p->controller, s) == 0) {
            sprayer_enemy_set_state_us(s, 8);
        }
        break;
    case 7:
        sprayer_enemy_approach(s, 3.0f);
        if (s->anim_flags & 2) {
            p->wait_frames = rand_below_us(0x1E) + 0x3C;
            sprayer_enemy_set_state_us(s, 6);
        }
        break;
    case 8:
        sprayer_enemy_approach(s, 5.0f);
        if (p->target_status != 1) {
            sprayer_enemy_set_state_us(s, 5);
        } else if (enemy_l03_group_token_take(p->controller, s) != 0) {
            sprayer_enemy_set_state_us(s, 6);
        }
        break;
    case 1:
    default:
        break;
    }
    joint_layer_target_scale_by_flag_us(s, p->unk_270, 2, 1, 1.5f);
}
/* localdecomp:end func_L03_0039CC98 */

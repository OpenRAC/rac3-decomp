#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/gameplay/obani_boss_update.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A8050;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x1C];
    u16 h44;
} ObaniBossClass;
typedef struct ObaniBossVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0xE];
    u8 b44;
    u8 b45;
    u8 b46;
    u8 pad47[0x69];
    V4_003A8050 vB0;
    s32 wC0;
    s16 hC4;
    u8 padC6[0xA];
    V4_003A8050 vD0;
    u8 padE0;
    u8 bE1;
    u8 bE2;
    u8 padE3[0x25];
    s16 h108;
    u8 pad10A[0x9A];
    f32 f1A4;
    f32 f1A8;
    f32 f1AC;
    u8 pad1B0[0x18];
    s32 w1C8;
    u8 pad1CC[0x64];
    V4_003A8050 v230;
    s32 w240;
    f32 v244[4];
    u8 pad254[0xAC];
    s8 b300;
    s8 b301;
    u8 pad302[4];
    s16 h306;
    f32 f308;
    s16 h30C;
    u8 pad30E[0xA];
    f32 f318;
} ObaniBossVars;
typedef struct ObaniBossMoby {
    u8 pad0[0x10];
    V4_003A8050 pos;
    u8 state;
    u8 pad21[2];
    u8 b23;
    ObaniBossClass *cls;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0xD];
    u8 anim;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    ObaniBossVars *pv;
    u8 pad6C[0x28];
    u8 b94;
    u8 b95;
    u8 pad96[2];
    s32 w98;
    u8 pad9C[0xC];
    u8 bA8;
    u8 padA9[0xF];
    s32 wB8;
    u8 padBC[4];
    V4_003A8050 vC0;
    V4_003A8050 vD0;
    u8 padE0[0x18];
    f32 fF8;
} ObaniBossMoby;
typedef struct {
    u8 pad0[0x25C0];
    ObaniBossMoby *m25C0;
    u8 pad25C4[0x28C];
    s32 w2850;
} ObaniBossHeroView;
typedef struct { s32 w0; s32 w4; s32 w8; } HeroHealthStats;

typedef struct S_003A80D0 {
    u8 pad00[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0xD0 - 0x36];
    u8 bD0[0x11];
    u8 bE1;
    u8 bE2;
    u8 padE3[0x280 - 0xE3];
    u8 b280[0x84];
    s16 h304;
    u8 pad306[8];
    s16 h30E;
} S_003A80D0;
typedef struct ObaniBossDamage {
    u8 pad00[0x20];
    s32 w20;
    u8 pad24[8];
    f32 amount;
} ObaniBossDamage;

/* localdecomp:start func_L21_003A8050 */
#include "vu0.h"

extern ObaniBossHeroView hero;

extern HeroHealthStats player_bolts;
extern s32 hero_health[];
extern ObaniBossMoby *hero_moby[];
extern V4_003A8050 zero_vector_phoenix_attack;
extern f32 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 16");
extern f32 obani_arena_center_y;
__asm__(".extern D_L21_001DCF44, 16");
extern s32 obani_boss_hit_mobys[];
extern s32 game_mode_current_splitters;
extern s32 obani_boss_last_hero_health;
__asm__(".extern D_L21_001E1030, 4");
extern s32 obani_boss_last_hero_health_valid;
__asm__(".extern D_L21_001E1034, 4");

extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed(f32, f32);
extern void moby_killed(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_substate(void *, s32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 lerp_int(s32, s32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(f32, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step_weaving(f32, void *, void *);
extern void walker_move_by(void *, void *);
extern void walker_set_params(f32, f32, f32, f32, void *);
extern void particle_spawn_drift(void *, void *, s32, s32, f32, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern void obani_boss_keep_in_arena(void *, void *, s32);
extern s32 func_L21_00339248(s32);
extern s32 boss_fight_line_start(s32, s32, s32);
extern void boss_fight_line_stop(s32);
extern s32 boss_fight_line_finished(s32);
extern s32 obani_boss_init(u8 *arg0);
extern void obani_boss_upkeep(void *o_);
extern void obani_boss_attack_square_draw(u8 *);
extern s32 obani_boss_is_defeated(void *);
extern void obani_bullet_spawn(void *, s32, void *, void *, f32, f32);
extern void obani_homing_shot_spawn(void *, s32, void *, void *, f32, f32);
extern void obani_shockwave_spawn(void *, void *, f32, f32);

#define FRAMES(x) (((x) * 5 + 2) / 6)

/* Per-frame update of the level's boss: reacts to the commanded mode (byte +0x95), runs the
   state machine (moves, shots, melee, hits and death), comments on the hero's health and keeps
   itself inside the arena. */
void obani_boss_update(ObaniBossMoby *moby) {
    V4_003A8050 start_position;
    V4_003A8050 point;
    V4_003A8050 velocity;
    ObaniBossVars *pvars;
    s32 hit_count;

    if (obani_boss_init(moby) != 0) {
        return;
    }
    if (moby->b95 != 9) {
        if (game_mode_current_splitters == 2) {
            moby->w98 = 0;
            moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            ObaniBossClass *c = moby->cls;
            moby->h34 &= 0xFFBE;
            moby->h34 |= c->h44 & 0x1000;
            moby->w98 = c->w10;
        }
    }
    obani_boss_upkeep(moby);
    start_position = moby->pos;
    pvars = moby->pv;
    if (obani_boss_last_hero_health_valid == 0) {
        obani_boss_last_hero_health_valid = 1;
        obani_boss_last_hero_health = hero_health[0];
    }
    switch (moby->b95) {
    case 0:
    case 1:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            if (rand_below(10) != 0) {
                moby_set_state(moby, 4, -1);
            } else {
                moby_set_state(moby, 5, -1);
            }
            if (moby->wB8 != 0 && func_L21_00339248(moby->wB8) == 0) {
                pvars->h306 = 100;
            }
        }
        break;
    case 2:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->h306 = 100;
            moby_set_state(moby, 0x13, -1);
        }
        if (moby->state == 0x13 && timer_tick_short(&pvars->h306) != 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 3:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->h306 = 0x32;
            moby_set_state(moby, 0x12, -1);
        }
        if (moby->state == 0x12 && timer_tick_short(&pvars->h306) != 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 4:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->h306 = 0x25;
            moby_set_state(moby, 0x11, -1);
        }
        if (moby->state == 0x11 && timer_tick_short(&pvars->h306) != 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 5:
        if (obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby->state == 0x18) {
            if (moby->b94 == 0x15 || moby->b94 == 0x16 || moby->b94 == 0x10 || moby->b94 == 0xB) {
                moby_set_substate(moby, 0);
            }
            break;
        }
        if (moby_substate_entered(moby) != 0) {
            pvars->h30C = 0;
            pvars->h306 = 500;
            moby_set_state(moby, 0x14, -1);
        } else {
            if (moby->state == 1) {
                moby_set_state(moby, 0x14, -1);
            } else if (moby->state == 0xD) {
                if (timer_tick_short(&pvars->h306) != 0) {
                    moby_set_state(moby, 0x10, -1);
                }
                walker_step_facing_point(moby, &pvars->vB0);
                if (vec_distance_xy(&moby->pos, &pvars->vB0) <= 5.0f) {
                    moby_set_state(moby, 0x14, -1);
                }
            } else if (moby->state == 0x14 && moby->anim == 9 && (moby->b60 & 2)) {
                moby_set_state(moby, 0x10, -1);
            } else if (moby->state == 0x10 && (moby->b60 & 2)) {
                if (pvars->h30C != 0) {
                    moby_set_state(moby, 0xB, -1);
                } else {
                    moby_set_state(moby, 1, 0);
                }
            } else if (moby->state == 0xB && (moby->b60 & 2)) {
                moby_set_state(moby, 1, 0);
            } else if ((moby->b94 == 0xE || moby->b94 == 0xF) && moby->state == 1) {
                moby_set_state(moby, 0xD, -1);
            }
        }
        break;
    case 7:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->h306 = 0x32;
            pvars->f308 = 0.02f;
            moby->h34 |= 0x808;
            pvars->bE1 = 0xFF;
            pvars->bE2 = 0xFF;
            moby_set_state(moby, 0x17, -1);
        }
        if (timer_tick_short(&pvars->h306) != 0) {
            s8 c;
            moby->b23 = 0;
            moby->f2C = moby->cls->f24;
            pvars->bE1 = 0x15;
            pvars->bE2 = 0x17;
            moby->w98 = 0;
            moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby->h34 |= 2;
            c = pvars->b301;
            if (c == 0) {
                pvars->b300 = 0;
            } else if (c == 1) {
                pvars->b300 = c;
            }
            moby->bA8 = 0xFF;
            pvars->h108 = 0;
            moby_set_state(moby, 1, 9);
            return;
        }
        moby->b23 = lerp_int(0, 0x80, pvars->h306 * pvars->f308);
        break;
    case 8:
        if (moby->state == 0x18 || obani_boss_is_defeated(moby) != 0) {
            break;
        }
        if (moby_substate_entered(moby) != 0 || moby->state == 1) {
            pvars->h306 = 100;
            pvars->f308 = 0.01f;
            moby->h34 |= 0x808;
            pvars->bE1 = 0xFF;
            pvars->bE2 = 0xFF;
            obani_boss_last_hero_health = hero_health[0];
            moby_set_state(moby, 0x17, -1);
        }
        {
            ObaniBossClass *c = moby->cls;
            moby->h34 &= 0xFFBE;
            moby->h34 |= c->h44 & 0x1000;
            moby->w98 = c->w10;
        }
        if (timer_tick_short(&pvars->h306) != 0) {
            s8 c;
            moby->b23 = 0x80;
            pvars->bE1 = 0x15;
            pvars->bE2 = 0x17;
            c = pvars->b301;
            if (c == 2) {
                pvars->b300 = c;
            } else if (c == 3) {
                pvars->b300 = c;
            }
            moby->bA8 = 0xFF;
            pvars->h108 = 0;
            moby_set_state(moby, 1, 0);
        } else {
            moby->b23 = lerp_int(0x80, 0, pvars->h306 * pvars->f308);
        }
        break;
    }
    switch (moby->state) {
    case 3:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        if (moby->b60 & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            boss_fight_line_start(moby->wB8, rand_int(10, 0x10), 1);
            moby_anim_blend(moby, 1, 0, 8);
        }
        if (timer_tick_short(&pvars->h306) != 0 || (moby->b60 & 2)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            boss_fight_line_start(moby->wB8, rand_int(10, 0x10), 1);
            moby_anim_blend(moby, 2, 0, 8);
        }
        if (moby->b60 & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(0.0036000002f, 0.060000002f, 0.010053097f, 1.0053097f, moby);
            moby_anim_blend(moby, 5, 0, 8);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(0.0108f, 0.18f, 0.010053097f, 1.0053097f, moby);
            moby_anim_blend(moby, 6, 0, 8);
        }
        break;
    case 14:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                moby_anim_blend(moby, 0x19, 6, 8);
            }
            t = moby_anim_frame_number(moby);
            if (t >= 6.0f && t <= 10.0f) {
                vec_set_length(&point, &moby->vD0, 0.13333334f);
                walker_move_by(moby, &point);
            } else if (anim_frame_reached(11.0f, moby) != 0) {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 15:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                moby_anim_blend(moby, 0x1A, 6, 8);
            }
            t = moby_anim_frame_number(moby);
            if (t >= 6.0f && t <= 10.0f) {
                vec_set_length(&point, &moby->vD0, 0.13333334f);
                vec_neg(&point, &point);
                walker_move_by(moby, &point);
            } else if (anim_frame_reached(11.0f, moby) != 0) {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 16:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                moby_anim_blend(moby, 0x14, 0, 8);
                pvars->v230 = zero_vector_phoenix_attack;
                pvars->w240 = 0;
            }
            t = moby_anim_frame_number(moby);
            if (9.0f < t && t < 19.0f) {
                vec_set_length(&point, &moby->vC0, 0.16f);
                vec_neg(&point, &point);
                walker_move_by(moby, &point);
            }
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 10, 0, 8);
        }
        angle_approach(&moby->fF8, fast_atan2(hero_moby[0]->pos.x - moby->pos.x, hero_moby[0]->pos.y - moby->pos.y),
                          &pvars->v244, pvars->f1A4 * 5.0f, pvars->f1A8 * 5.0f, pvars->f1AC + pvars->f1AC, 0);
        if (moby->anim == 10 && anim_frame_reached(12.0f, moby) != 0) {
            moby_point_position(moby, 3, &point);
            if (pvars->hC4 == 1) {
                vec_sub_ab(&velocity, &pvars->vB0, &point);
                vec_set_length(&velocity, &velocity, 0.40000004f);
            } else {
                velocity.x = fast_cos(moby->fF8) * 0.40000004f;
                velocity.y = fast_sin(moby->fF8) * 0.40000004f;
                velocity.z = 0.0f;
            }
            obani_bullet_spawn(moby, pvars->wC0, &point, &velocity, 0.0f, pvars->b45);
        }
        if (moby->b60 & 2) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 11, 0, 8);
        }
        angle_approach(&moby->fF8, fast_atan2(hero_moby[0]->pos.x - moby->pos.x, hero_moby[0]->pos.y - moby->pos.y),
                          &pvars->v244, pvars->f1A4 * 5.0f, pvars->f1A8 * 5.0f, pvars->f1AC + pvars->f1AC, 0);
        if (moby->anim == 11 && anim_frame_reached(13.0f, moby) != 0) {
            moby_point_position(moby, 3, &point);
            point.z -= 0.5f;
            if (pvars->hC4 == 1) {
                velocity.x = fast_cos(fast_atan2(pvars->vB0.x - point.x, pvars->vB0.y - point.y)) * 0.40000004f;
                velocity.y = fast_sin(fast_atan2(pvars->vB0.x - point.x, pvars->vB0.y - point.y)) * 0.40000004f;
                velocity.z = 0.0f;
            } else {
                velocity.x = fast_cos(moby->fF8) * 0.40000004f;
                velocity.y = fast_sin(moby->fF8) * 0.40000004f;
                velocity.z = 0.0f;
            }
            obani_homing_shot_spawn(moby, pvars->wC0, &point, &velocity, 0.0f, pvars->b45);
        }
        if (moby->b60 & 2) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 0x1B, 0, 8);
        }
        angle_approach(&moby->fF8, fast_atan2(hero_moby[0]->pos.x - moby->pos.x, hero_moby[0]->pos.y - moby->pos.y),
                          &pvars->v244, pvars->f1A4 * 5.0f, pvars->f1A8 * 5.0f, pvars->f1AC + pvars->f1AC, 0);
        if (moby->anim == 0x1B && anim_frame_reached(15.0f, moby) != 0) {
            f32 ang;
            moby_point_position(moby, 3, &point);
            point.z -= 0.2f;
            if (pvars->hC4 != 1) {
                ang = fast_atan2(obani_arena_center - point.x, obani_arena_center_y - point.y);
            } else {
                ang = moby->fF8;
            }
            obani_shockwave_spawn(moby, &point, ang, pvars->b46);
        }
        if (moby->b60 & 2) {
            moby_anim_blend(moby, 0, 0, 8);
        }
        break;
    case 20:
        if (moby_state_entered(moby) != 0) {
            pvars->w1C8 &= ~0x10;
            walker_set_params(0.0108f, 0.18f, 0.010053097f, 1.0053097f, moby);
            pvars->f318 = rand_range_signed(10.0f, 35.0f) * 0.017453292f;
            pvars->h30C = 0;
            pvars->h306 = 0x96;
            moby_anim_blend(moby, 7, 0, 4);
        }
        if (moby->anim == 7 && (moby->b60 & 2)) {
            moby_anim_blend(moby, 8, 0, 2);
        } else if (moby->anim == 8) {
            s32 i;
            hit_count = ball_damage_pushed_at_joint(moby, 4, 0.3f, 1, pvars->b44, 1.0f, 0, 1, 0);
            for (i = 0; i < hit_count; i++) {
                if (obani_boss_hit_mobys[i] == (s32)hero.m25C0) {
                    pvars->h30C = 1;
                }
            }
            walker_step_weaving(pvars->f318, moby, &pvars->vB0);
            draw_callback_add(obani_boss_attack_square_draw, moby);
            if ((timer_tick_short(&pvars->h306) != 0 || pvars->h30C != 0) && (moby->b60 & 2)) {
                moby_anim_blend(moby, 9, 0, 2);
            }
        }
        break;
    case 21:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                pvars->h30C = 0;
                moby_anim_blend(moby, 0xF, 0, 8);
            }
            t = moby_anim_frame_number(moby);
            if (12.0f < t && t < 18.0f) {
                s32 i;
                hit_count = ball_damage_pushed_at_joint(moby, 3, 0.3f, 1, pvars->b44, 1.0f, 0, 1, 0);
                for (i = 0; i < hit_count; i++) {
                    if (obani_boss_hit_mobys[i] == (s32)hero.m25C0) {
                        pvars->h30C = 1;
                    }
                }
            }
        }
        break;
    case 22:
        {
            f32 t;
            if (moby_state_entered(moby) != 0) {
                pvars->h30C = 0;
                moby_anim_blend(moby, 0x10, 0, 8);
            }
            t = moby_anim_frame_number(moby);
            if (13.0f < t && t < 16.0f) {
                s32 i;
                hit_count = ball_damage_pushed_at_joint(moby, 1, 0.3f, 1, pvars->b44, 1.0f, 0, 1, 0);
                for (i = 0; i < hit_count; i++) {
                    if (obani_boss_hit_mobys[i] == (s32)hero.m25C0) {
                        pvars->h30C = 1;
                    }
                }
            }
        }
        break;
    case 23:
        {
            s32 i;
            if (moby_state_entered(moby) != 0) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            for (i = 0; i < 5; i++) {
                f32 ang;
                f32 r;
                f32 sz;
                s32 col;
                s32 life;
                qzero(&velocity);
                col = 0xFF4B2FFF;
                velocity.z = rand_range(3.0f, 4.0f) * 0.020000001f;
                ang = rand_angle();
                r = rand_range(0.25f, 0.5f);
                point.x = fast_cos(ang) * r;
                point.y = fast_sin(ang) * r;
                point.z = 0.0f;
                vec_add_ba(&point, &point, &moby->pos);
                life = FRAMES(rand_int(0x1E, 0x3C));
                sz = rand_range(0.1f, 0.3f);
                if (rand_below(2) != 0) {
                    col = 0xFF4E2BFF;
                }
                particle_spawn_drift(&point, &velocity, col, life, sz, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
            }
        }
        break;
    case 24:
        {
            s32 r;
            if (moby_state_entered(moby) != 0) {
                moby->b23 = 0x80;
                if (pvars->f30 <= 0.0f) {
                    boss_fight_line_stop(moby->wB8);
                    boss_fight_line_start(moby->wB8, 0, 1);
                } else if (pvars->f30 < pvars->h34 * 0.1f) {
                    boss_fight_line_start(moby->wB8, 1, 0);
                } else if (rand_below(5) == 0) {
                    boss_fight_line_start(moby->wB8, rand_int(5, 9), 1);
                }
            }
            r = enemy_knockback_update(moby, &pvars->vD0);
            if (pvars->f30 <= 0.0f) {
                angle_approach(&moby->fF8,
                                  angle_sub(fast_atan2(obani_arena_center - moby->pos.x, obani_arena_center_y - moby->pos.y), 0.5235988f),
                                  &pvars->v244, pvars->f1A4 * 3.0f, pvars->f1A8 * 3.0f, pvars->f1AC * 3.0f, 0);
            }
            if (r & 1) {
                moby_killed(moby, 0, 3);
                if (moby->b60 & 2) {
                    moby->f48 = 0.0f;
                }
                moby_set_state(moby, 0x19, -1);
            } else if (r & 2) {
                if (moby->anim != 0) {
                    moby_anim_blend(moby, 0, 0, 2);
                }
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 25:
        if (boss_fight_line_finished(moby->wB8) != 0) {
            moby->w98 = 0;
        }
        if (moby->b60 & 2) {
            moby->f48 = 0.0f;
        }
        break;
    }
    {
        if (moby->state != 0x18 && moby->state != 0x19) {
            if (player_bolts.w8 * 0.1f <= obani_boss_last_hero_health - hero.w2850 && moby->b94 != 0x17 && moby->state != 0x17) {
                boss_fight_line_start(moby->wB8, rand_int(0x11, 0x12), 1);
                obani_boss_last_hero_health = hero.w2850;
            } else if (hero.w2850 < player_bolts.w8 * 0.1f && moby->b94 != 0x17 && moby->state != 0x17) {
                boss_fight_line_start(moby->wB8, 4, 0);
            }
        }
    }
    if (pvars->b300 == 3) {
        obani_boss_keep_in_arena(moby, &start_position, moby->state == 0x18);
    }
}
/* localdecomp:end func_L21_003A8050 */

/* localdecomp:start func_L21_003A97E8 */
extern u8 story_flags[];
extern void objectives_refresh_all(void);
extern void moby_anim_blend(void *, s32, s32, s32);
void moby_set_state(void *, s32, s32);

/* On the first frame (state 0) sets up the boss's movement and combat pvars, scales its health
   by the percentage for the current fight phase and enters state 1. Returns 1 if it did so. */
s32 obani_boss_init(u8 *moby) {
    u8 *pvars;
    s32 i;
    u8 *health_percent;

    if (moby[0x20] != 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(s16 *)(pvars + 0x108) = 0;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    pvars[0xE0] = 0x18;
    pvars[0x118] = 0xFF;
    pvars[0xE1] = 0x15;
    pvars[0xE2] = 0x17;
    pvars[0xE6] = 0x18;
    *(f32 *)(pvars + 0x10C) = 0.15f;
    pvars[0x147] = 1;
    *(f32 *)(pvars + 0xEC) = 0.3f;
    *(f32 *)(pvars + 0xF0) = 0.0200000014f;
    *(f32 *)(pvars + 0xF4) = 0.0100000007f;
    *(f32 *)(pvars + 0xF8) = 0.014f;
    *(f32 *)(pvars + 0xFC) = 0.00080000004f;
    pvars[0x14B] = 0xFF;
    *(f32 *)(pvars + 0x100) = 0.5f;
    *(f32 *)(pvars + 0x104) = 0.5f;
    pvars[0x148] = 0;
    pvars[0x149] = 0;
    pvars[0x14A] = 0;
    pvars[0x142] = 0;
    pvars[0x143] = 0;
    *(f32 *)(pvars + 0x110) = *(f32 *)(moby + 0x18) - 10.0f;
    *(f32 *)(pvars + 0x180) = 1.0f;
    *(f32 *)(pvars + 0x190) = 0.1f;
    *(f32 *)(pvars + 0x12C) = 0.2f;
    *(f32 *)(pvars + 0x194) = 0.2f;
    *(f32 *)(pvars + 0x128) = 0.01f;
    *(f32 *)(pvars + 0x17C) = 0.5f;
    *(f32 *)(pvars + 0x198) = 2.0f;
    *(f32 *)(pvars + 0x19C) = 2.0f;
    *(f32 *)(pvars + 0x1A0) = 1.30899692f;
    *(f32 *)(pvars + 0x1C0) = 3.14159274f;
    *(f32 *)(pvars + 0x1BC) = 0.00392f;
    *(f32 *)(pvars + 0x1C4) = 0.5f;
    *(f32 *)(pvars + 0x40) = 1.2f;
    pvars[0x3E] = 3;
    pvars[0x39] = 0;
    pvars[0x3F] = 0;
    pvars[0x64] = 0;

    if (story_flags[0xD5] == 0) {
        story_flags[0xD5] |= 1;
        objectives_refresh_all();
    }
    i = 0;
    health_percent = pvars + 0x310;
    for (; i < 8; i++) {
        if ((u32)i < 8 && ((story_flags[0xD5] >> i) & 1)) {
            *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) * ((f32)health_percent[i] * 0.01f);
            *(s16 *)(pvars + 0x34) = *(f32 *)(pvars + 0x30);
            break;
        }
    }
    if (*(s16 *)(pvars + 0x34) == 0 || *(f32 *)(pvars + 0x30) <= 0.0f) {
        *(s16 *)(pvars + 0x34) = 300;
        *(f32 *)(pvars + 0x30) = 300.0f;
    }
    if (pvars[0x44] == 0) {
        pvars[0x44] = 2;
    }
    if (pvars[0x45] == 0) {
        pvars[0x45] = 3;
    }
    if (pvars[0x46] == 0) {
        pvars[0x46] = 5;
    }
    pvars[0x58] = 0x28;
    pvars[0x5A] = 0x60;
    pvars[0x300] = 3;
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    moby_set_state(moby, 1, 0);
    return 1;
}
/* localdecomp:end func_L21_003A97E8 */

/* localdecomp:start func_L21_003A9B20 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_003A80D0.c */


extern u8 story_flags_short[];
extern u8 camera_position[];
extern f32 obani_arena_center;
extern f32 D_L21_001DCF50;

extern void objectives_refresh_all(void);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern ObaniBossDamage *damage_queue_get(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 timer_tick_short(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);

/* Boss upkeep: advances the fight phase flags on a fresh start, limits incoming damage so health
   cannot fall far below the phase floor, may switch to state 14 or 15 when hit in state 13
   (probably a dodge), and looks for a target. */
void obani_boss_upkeep(void *moby_arg) {
    u8 *moby = moby_arg;
    S_003A80D0 *pvars;
    ObaniBossDamage *damage;
    s32 i;
    f32 d;
    f32 k;

    pvars = *(S_003A80D0 **)(moby + 0x68);
    if ((*(unsigned long *)(moby + 0x90) & 0xFFFF00FF00000000UL) == 0) {
        for (i = 0; i < 7; i++) {
            if ((u32)i < 8 && ((story_flags_short[0xD5] >> i) & 1)) {
                u32 j;
                story_flags_short[0xD5] &= ~(1 << i);
                objectives_refresh_all();
                j = i + 1;
                if (j < 8) {
                    story_flags_short[0xD5] |= 1 << j;
                }
                objectives_refresh_all();
                break;
            }
        }
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_position, moby + 0x10) < 1024.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x1E;
        }
    }
    damage = damage_queue_get(moby, -1, 0);
    if (damage != 0) {
        f32 health = pvars->f30;
        f32 health_left = health - damage->amount;
        f32 health_floor = (f32)(pvars->h34 * pvars->h304) * 0.01f;
        if (health_left < health_floor) {
            damage->amount = (health - health_floor) + 1.0f;
        }
    }
    if (moby[0x20] == 0xD && damage != 0) {
        if (rand_below(4) == 0) {
            moby[0xA8] = 0xFF;
            moby_set_state(moby, rand_int(14, 15), -1);
        }
    }
    if (moby[0x20] != 0x17) {
        if (pvars->h30E != 0) {
            pvars->bE1 = 0xFF;
            pvars->bE2 = 0xFF;
        } else {
            pvars->bE1 = 0x15;
            pvars->bE2 = 0x17;
        }
    }
    if (pvars->f30 <= 0.0f) {
        pvars->bE1 = 0x15;
        pvars->bE2 = 0x17;
    }
    if (moby[0x20] != 0x17 || pvars->f30 <= 0.0f) {
        func_L01_00452FB0(moby, pvars->bD0, 0, 0, 0);
    }
    if (damage != 0 && damage->w20 != 0 && pvars->h30E == 0) {
        pvars->h30E = 75;
    } else {
        timer_tick_short(&pvars->h30E);
    }
    if ((*(unsigned long *)(moby + 0x30) & 0x104100000000UL) == 0x4100000000UL && *(s32 *)(moby + 0x98) == 0) {
    } else {
        if (0.0f < pvars->f30) {
            enemy_roster_add(moby, 3);
        }
    }
    enemy_find_target(moby, -1, &obani_arena_center, 0, 0, 0, 2, 0, 0, 0, D_L21_001DCF50, 10.0f, 1.0f);
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) {
        *(u16 *)(moby + 0x96) += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars->b280, 5, 1, 2.5f);
}
/* localdecomp:end func_L21_003A9B20 */

/* localdecomp:start func_L21_003A9E88 */
#include "vu0.h"

typedef int u128_003A9E88 __attribute__((mode(TI)));

typedef struct {
    u128_003A9E88 m[4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54;
    f32 x58;
    s32 x5C, x60;
    f32 x64, x68, x6C;
    long x70, x78, x80, x88;
} ObaniBossSquareQuad;

extern long fx_tex0(s32);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback: draws a textured square 1.8 units from the moby's position in each direction,
   at the height of joint 0 and turned toward it. */
void obani_boss_attack_square_draw(u8 *moby) {
    ObaniBossSquareQuad quad;
    f32 joint_position[4] __attribute__((aligned(16)));
    f32 center[4] __attribute__((aligned(16)));
    f32 corners[4][4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    s32 i;
    s32 degrees;
    f32 *corner;

    quad.x78 = fx_tex0(0x65);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0xFF00000048L;
    quad.x70 = 0;
    quad.x58 = 1.0f;
    quad.x64 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.c4C = 0xFFFF20FF;
    quad.c48 = 0xFFFF20FF;
    quad.c44 = 0xFFFF20FF;
    quad.c40 = 0xFFFF20FF;
    quad.x50 = 0;
    quad.x54 = 0;
    quad.x5C = 0;
    quad.x60 = 0;
    moby_point_position(moby, 0, joint_position);
    *(u128_003A9E88 *)center = *(u128_003A9E88 *)(moby + 0x10);
    center[2] = joint_position[2];
    corner = corners[0];
    degrees = 0;
    for (i = 0; i < 4; i++) {
        offset[0] = fast_cos(angle_add(fast_atan2(joint_position[0] - *(f32 *)(moby + 0x10), joint_position[1] - *(f32 *)(moby + 0x14)), (f32)degrees * 0.0174532924f)) * 1.8f;
        offset[1] = fast_sin(angle_add(fast_atan2(joint_position[0] - *(f32 *)(moby + 0x10), joint_position[1] - *(f32 *)(moby + 0x14)), (f32)degrees * 0.0174532924f)) * 1.8f;
        offset[2] = 0.0f;
        vec_add_ab(corner, center, offset);
        corner += 4;
        degrees += 90;
    }
    quad.m[0] = *(u128_003A9E88 *)corners[0];
    quad.m[2] = *(u128_003A9E88 *)corners[1];
    quad.m[3] = *(u128_003A9E88 *)corners[2];
    quad.m[1] = *(u128_003A9E88 *)corners[3];
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L21_003A9E88 */

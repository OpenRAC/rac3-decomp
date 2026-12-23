#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/enemies/lunger_enemy_set_state.h"
#include "vu0.h"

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

typedef struct {
    u8 pad0[0x39];
    u8 b39;
    u8 pad3A[0x6];
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59[0x1];
    u8 b5A;
    u8 pad5B[0x25];
    u8 b80;
    u8 b81;
    u8 b82;
    u8 pad83[0x3];
    u8 b86;
    u8 pad87[0x5];
    f32 f8C;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    u8 padA8[0x4];
    f32 fAC;
    u8 padB0[0x8];
    u8 bB8;
    u8 padB9[0x2F];
    u8 bE8;
    u8 bE9;
    u8 padEA[0x1];
    u8 bEB;
    u8 padEC[0x64];
    f32 f150;
    f32 f154;
    f32 f158;
    f32 f15C;
    f32 f160;
    u8 pad164[0x18];
    f32 f17C;
    f32 f180;
    f32 f184;
    s32 w188;
    u8 pad18C[0xB0];
    s32 w23C;
    u8 pad240[0x14];
    void * p254;
    void * p258;
    u8 pad25C[0x11];
    u8 b26D;
    u8 pad26E[0x92];
    s32 w300;
} SprayerInitVars;

typedef struct {
    u8 pad0[0x44]; u8 b44;
    u8 pad45[0x70 - 0x45]; u8 a70[0xC0];
    f32 target_x; f32 target_y;
    u8 pad138[0x144 - 0x138]; s16 target_status;
    u8 pad146[0x188 - 0x146]; s32 move_flags;
    u8 pad18C[0x250 - 0x18C]; void *squad_moby;
    u8 pad254[0x268 - 0x254]; s16 fade_frames; s16 queue_place; u8 pad26C[4]; u8 a270[0x80];
    u8 a2F0[0x10]; u8 *weapon;
    u8 pad304[0x30C - 0x304]; f32 fade_step; u8 a310[0x10];
} LobberVars;
typedef struct {
    u8 pad0[0x10]; f32 x; f32 y; u8 pad18[0x8]; u8 state;
    u8 pad21[2]; u8 alpha;
    u8 pad24[0x60 - 0x24]; u8 anim_flags;
    u8 pad61[0x68 - 0x61]; LobberVars *p;
    u8 pad6C[0xBC - 0x6C]; u8 bBC;
} LobberMoby;
void mat4_scale_uniform(void *, float);
void fx_ring_fan(void *, int, int, int, int, float);
void lunger_enemy_set_state(void *, s32);

typedef struct {
    u8 pad0[0x39];
    u8 b39;
    u8 pad3A[0x6];
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59[0x1];
    u8 b5A;
    u8 pad5B[0x25];
    u8 b80;
    u8 b81;
    u8 b82;
    u8 pad83[0x3];
    u8 b86;
    u8 pad87[0x5];
    f32 f8C;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    u8 padA8[0x4];
    f32 fAC;
    u8 padB0[0x8];
    u8 bB8;
    u8 padB9[0x2F];
    u8 bE8;
    u8 bE9;
    u8 padEA[0x1];
    u8 bEB;
    u8 padEC[0x64];
    f32 f150;
    f32 f154;
    f32 f158;
    f32 f15C;
    f32 f160;
    u8 pad164[0x18];
    f32 f17C;
    f32 f180;
    f32 f184;
    s32 w188;
    u8 pad18C[0xB0];
    s32 w23C;
    u8 pad240[0x14];
    void * p254;
    void * p258;
    u8 pad25C[0xE];
    s16 h26A;
    u8 pad26C[0x1];
    u8 b26D;
    u8 pad26E[0x92];
    s32 w300;
} LobberInitVars;

typedef struct {
    u8 pad[0x20];
    f32 speed, acceleration, limit;
    u8 pad2C[0xC];
    s32 flags;
} LungerMoveParams;
typedef struct {
    u8 pad[0x150];
    LungerMoveParams move;
    u8 pad18C[0x2F0 - 0x18C];
    u8 list[0x440 - 0x2F0];
    vu0_v4 destination;
    u8 pad450[0xA];
    u8 flag;
} LungerVars;
typedef struct {
    u8 pad[0x10];
    vu0_v4 pos;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0xD];
    u8 animation;
    u8 pad44[0x24];
    LungerVars *vars;
    u8 pad6C[0x54];
    vu0_v4 forward;
} LungerMoby;

/* localdecomp:start func_L03_0039FEF0 */
/* PAL port of the NTSC-U match src/us/levels/func_L03_0039E708.c */
#include "vu0.h"


extern void moby_anim_blend(void *, s32, s32, s32);
extern void enemy_group_attack_order_release(void *);
extern void enemy_group_spread_angle(void *);
extern void vec_set_length(void *, void *, f32);
extern void walker_set_params(u8*a0, f32 a, f32 b, f32 c, f32 d);
extern void initialize_moby_transform_history(void *, void *);
extern void moby_trail_add(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);

/* Enters a lunger state: sets its animation and movement speeds; state 11 also aims a
   destination 6 units ahead and starts the dash trail. Then stores the state. */
void lunger_enemy_set_state(void *moby_ptr, s32 state) {
    LungerMoby *moby = moby_ptr;
    LungerVars *pvars = moby->vars;
    vu0_v4 offset;
    void *trail;
    switch (state) {
    case 1:
        if (moby->animation != 2) moby_anim_blend(moby, 2, 0, 0);
        break;
    case 2:
        if (moby->animation != 2) moby_anim_blend(moby, 2, 0, 0);
    case 3:
        moby->flags |= 0x5000;
        break;
    case 4:
        break;
    case 5:
        enemy_group_attack_order_release(moby);
        if (moby->animation != 2) moby_anim_blend(moby, 2, 0, 2);
        break;
    case 6: {
        LungerMoveParams *m = &pvars->move;
        m->speed = 0.016f;
        m->limit = 0.16000001f;
        m->acceleration = 0.016f;
        m->flags &= ~0x10;
        if (moby->animation != 3) moby_anim_blend(moby, 3, 0, 2);
        break;
    }
    case 7:
        enemy_group_spread_angle(moby);
        if (moby->animation != 4) moby_anim_blend(moby, 4, 0, 2);
        break;
    case 8:
        if (moby->animation != 5) moby_anim_blend(moby, 5, 0, 2);
        break;
    case 9: {
        LungerMoveParams *m;
        enemy_group_spread_angle(moby);
        m = &pvars->move;
        m->speed = 0.0012f;
        m->limit = 0.060000002f;
        m->acceleration = 0.0012f;
        m->flags |= 0x10;
        if (moby->animation != 0) moby_anim_blend(moby, 0, 0, 7);
        break;
    }
    case 10:
        pvars->flag = 0;
        if (moby->animation != 6) moby_anim_blend(moby, 6, 0, 7);
        break;
    case 11:
        vec_set_length(&offset, &moby->forward, 6.0f);
        trail = pvars->list;
        vec_add_ba(&pvars->destination, &moby->pos, &offset);
        walker_set_params(moby, 0.120000005f, 1.0000001f,
                         0.0012566372f, 0.06283186f);
        pvars->move.flags |= 0x10;
        initialize_moby_transform_history(moby, trail);
        moby_trail_add(trail, 0x40, 1, 1.1f);
        moby_trail_add(trail, 0x30, 2, 1.1f);
        moby_trail_add(trail, 0x20, 3, 1.1f);
        moby_trail_add(trail, 0x10, 4, 1.1f);
        if (moby->animation != 7) moby_anim_blend(moby, 7, 0, 2);
        break;
    case 12:
        if (moby->animation != 8) moby_anim_blend(moby, 8, 0, 2);
        break;
    case 13: {
        LungerMoveParams *m = &pvars->move;
        m->speed = 0.0012f;
        m->limit = 0.060000002f;
        m->acceleration = 0.0012f;
        m->flags |= 0x10;
        if (moby->animation != 1) moby_anim_blend(moby, 1, 5, 2);
        break;
    }
    case 14: {
        LungerMoveParams *m = &pvars->move;
        m->speed = 0.00080000004f;
        m->limit = 0.040000003f;
        m->acceleration = 0.00080000004f;
        m->flags |= 0x10;
        if (moby->animation != 0) moby_anim_blend(moby, 0, 0, 2);
        break;
    }
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L03_0039FEF0 */

/* localdecomp:start func_L03_003A02B0 */
f32 fast_atan2(f32, f32);
f32 angle_sub(f32, f32);
f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
void vec_offset_by_angle_xy(f32 *, f32 *, f32, f32);
f32 challenge_enemy_steer_around(s32, void *, void *, f32);
void walker_step_weaving(void *, void *, f32);
void enemy_group_spread_angle(void *);

/* Walks the lunger towards a point 'distance' units from the target, facing the target when bit
   0x10 of pvars+0x188 is set, and staying near its squad moby. */
void lunger_enemy_approach(void *moby, f32 distance) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    f32 angle;
    void *yaw;
    if (*(s32 *)(pvars + 0x188) & 0x10) {
        yaw = (u8 *)moby + 0xF8;
        angle = fast_atan2(*(f32 *)(pvars + 0x130) - *(f32 *)((u8 *)moby + 0x10), *(f32 *)(pvars + 0x134) - *(f32 *)((u8 *)moby + 0x14));
        angle_approach(yaw, pvars + 0x204, 0, angle, *(f32 *)(pvars + 0x164), *(f32 *)(pvars + 0x168), *(f32 *)(pvars + 0x16C));
    }
    vec_offset_by_angle_xy((f32 *)(pvars + 0x440), (f32 *)(pvars + 0x130), *(f32 *)(pvars + 0x264), distance);
    angle = angle_sub(*(f32 *)(pvars + 0x260), *(f32 *)(pvars + 0x264));
    angle = challenge_enemy_steer_around(*(s32 *)(pvars + 0x250), moby, pvars + 0x440, angle * 0.15f);
    walker_step_weaving(moby, pvars + 0x440, angle);
    enemy_group_spread_angle(moby);
}
/* localdecomp:end func_L03_003A02B0 */

/* localdecomp:start func_L03_003A0398 */
#include "vu0.h"
typedef struct { u8 pad0[0x44]; u8 b44; u8 pad45[0x415]; u8 b45A; } LungerHitVars;
typedef struct { u8 pad0[0x25C0]; s32 w25C0; } LungeHeroRef;
extern s32 ball_damage_hit_mobys[];
extern LungeHeroRef hero;
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 challenge_enemy_damage_flags(void *);
extern s32 challenge_enemy_damage_type(void *, s32);
extern s32 ball_damage_pushed(void *, void *, s32, s32, f32, f32, f32, s32, s32);
/* Damages whatever is in a sphere just ahead of the moby and returns how many mobys were hit;
   sets pvars+0x45A if the hero's body was one of them. */
s32 lunger_enemy_lunge_damage(void *moby) {
    LungerHitVars *pvars = *(LungerHitVars **)((u8 *)moby + 0x68);
    vu0_v4 center;
    vu0_v4 forward;
    s32 damage_flags;
    s32 hit_count;
    s32 i;
    f32 damage;
    moby_point_position(moby, 0, &center);
    vec_set_length(&forward, (u8 *)moby + 0xC0, 0.25f);
    vec_add_ab(&center, &center, &forward);
    damage_flags = challenge_enemy_damage_flags(moby);
    damage = pvars->b44;
    hit_count = ball_damage_pushed(moby, &center, damage_flags, challenge_enemy_damage_type(moby, 7), 0.25f, damage, 1.0f, 1, 0);
    for (i = 0; i < hit_count; i++) {
        if (ball_damage_hit_mobys[i] == hero.w25C0) {
            pvars->b45A = 1;
            break;
        }
    }
    return hit_count;
}
/* localdecomp:end func_L03_003A0398 */

/* localdecomp:start func_L03_003A04D0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A04D0;
typedef struct { f32 pad[10]; f32 f28; f32 f2c; V4_003A04D0 v30; } LungerGroundRing;

/* Draw callback: draws a ring on the ground under the lunger, scrolling its texture; opacity
   follows the 0-15 counter at pvars+0x45B. */
void lunger_enemy_draw_ring(void *moby) {
    LungerGroundRing ring;
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    f32 scroll;
    mat4_scale_uniform(&ring, 0.75f);
    ring.v30 = *(V4_003A04D0 *)((u8 *)moby + 0x10);
    ring.f28 = -0.85f;
    ring.v30.z += 0.85f;
    scroll = *(f32 *)(pvars + 0x454) + 0.096f;
    *(f32 *)(pvars + 0x454) = scroll;
    if (1.0f < scroll) {
        *(f32 *)(pvars + 0x454) = scroll - 1.0f;
    }
    fx_ring_fan(&ring, 0x28,
                  ((s32)((pvars[0x45B] / 15.0f) * 255.0f) << 24) | 0xFF4040, 5, 1, *(f32 *)(pvars + 0x454));
}
/* localdecomp:end func_L03_003A04D0 */

/* localdecomp:start func_L03_003A05D0 */
extern void lobber_enemy_init(void *);
extern void lobber_enemy_tick();
extern void lobber_enemy_set_state(void *, s32);
extern void lobber_enemy_approach(void *, f32);
extern void lobber_enemy_aim_landing(void *, void *, void *, s32);
extern void lobber_enemy_draw_marker(void *);
extern void lobbed_bomb_spawn(void *, void *, f32, f32, void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void walker_step_in_place(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 walker_step_in_place_yaw(void *, f32);
extern s32 enemy_l03_group_token_take(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 challenge_enemy_may_attack(void *);
extern s16 enemy_group_attack_order_next(void *);
extern void enemy_group_attack_order_release(void *);
extern s32 challenge_enemy_damage_flags(void *);
extern s32 challenge_enemy_damage_type(void *, s32);
extern void draw_callback2_add(void *, void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_atan2(f32, f32);

/* Update for an enemy that lobs bombs. Fades in, closes on the target, waits for its turn, marks
   the landing spot, throws and waits for the outcome before moving again. */
void lobber_enemy_update(LobberMoby *moby) {
    LobberVars *pvars;
    char launch_pos[16];
    f32 damage;
    f32 target_angle;
    u8 *v;
    s32 r;
    s32 t;

    lobber_enemy_init(moby);
    lobber_enemy_tick(moby);
    pvars = moby->p;
    switch (moby->state) {
    case 2:
        if (moby_state_entered(moby)) {
            pvars->fade_step = 1.0f / (f32)pvars->fade_frames;
        }
        moby->alpha = (s32)((1.0f - pvars->fade_step * (f32)pvars->fade_frames) * 128.0f);
        if (timer_tick_short(&pvars->fade_frames)) {
            moby->alpha = 0x80;
            lobber_enemy_set_state(moby, 3);
        }
        if (pvars->weapon != 0) {
            pvars->weapon[0x23] = moby->alpha;
        }
        break;
    case 3:
        walker_step_in_place(moby);
        lobber_enemy_set_state(moby, 5);
    case 4:
        if (enemy_knockback_update(moby, pvars->a70) & 2) {
            lobber_enemy_set_state(moby, 5);
        }
        break;
    case 5:
        walker_step_in_place(moby);
        if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
            if (dist2_xy(&moby->x, &pvars->target_x) < 64.0f) {
                lobber_enemy_set_state(moby, 9);
            } else {
                lobber_enemy_set_state(moby, 6);
            }
        } else {
            lobber_enemy_set_state(moby, 0xE);
        }
        break;
    case 6:
        pvars->move_flags &= ~0x10;
        target_angle = fast_atan2(pvars->target_x - moby->x, pvars->target_y - moby->y);
        walker_step_in_place_yaw(moby, target_angle);
        if (moby->anim_flags & 2) {
            lobber_enemy_set_state(moby, 7);
        }
        break;
    case 7:
        lobber_enemy_approach(moby, 3.0f);
        if (pvars->target_status != 1 || !enemy_l03_group_token_take(pvars->squad_moby, moby) || dist2_xy(&moby->x, &pvars->target_x) < 16.0f) {
            lobber_enemy_set_state(moby, 8);
        }
        break;
    case 8:
        if (moby->anim_flags & 2) {
            if (pvars->target_status != 1) {
                lobber_enemy_set_state(moby, 5);
            } else if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
                if (dist2_xy(&moby->x, &pvars->target_x) < 64.0f) {
                    lobber_enemy_set_state(moby, 9);
                } else {
                    lobber_enemy_set_state(moby, 6);
                }
            } else {
                lobber_enemy_set_state(moby, 0xE);
            }
        }
        break;
    case 9:
        lobber_enemy_approach(moby, 5.0f);
        if (pvars->target_status != 1) {
            pvars->move_flags &= ~0x10;
            enemy_group_attack_order_release(moby);
            lobber_enemy_set_state(moby, 5);
        } else if (!enemy_l03_group_token_take(pvars->squad_moby, moby)) {
            enemy_group_attack_order_release(moby);
            lobber_enemy_set_state(moby, 0xE);
        } else if (dist2_xy(&moby->x, &pvars->target_x) < 64.0f) {
            if (pvars->queue_place == -1) {
                pvars->queue_place = enemy_group_attack_order_next(moby);
            }
            if (challenge_enemy_may_attack(moby)) {
                lobber_enemy_set_state(moby, 0xA);
            }
        } else {
            pvars->move_flags &= ~0x10;
            enemy_group_attack_order_release(moby);
            lobber_enemy_set_state(moby, 5);
        }
        break;
    case 10: {
        u8 *landing_spot = pvars->a2F0;
        lobber_enemy_approach(moby, 5.0f);
        r = moby_state_entered(moby);
        lobber_enemy_aim_landing(moby, landing_spot, 0, r & 0xFF);
        draw_callback2_add(lobber_enemy_draw_marker, moby);
        if (timer_tick_short(pvars->a310)) {
            lobber_enemy_set_state(moby, 0xB);
        }
        break;
    }
    case 11:
        lobber_enemy_approach(moby, 5.0f);
        if (anim_frame_reached(moby, 15.0f) && pvars->weapon != 0) {
            u8 *landing_point = pvars->a2F0;
            s32 damage_flags;
            lobber_enemy_aim_landing(moby, landing_point, launch_pos, 0);
            damage = pvars->b44;
            damage_flags = challenge_enemy_damage_flags(moby);
            r = challenge_enemy_damage_type(moby, 2);
            lobbed_bomb_spawn(launch_pos, landing_point, 0.120000005f, damage, moby, damage_flags, r);
        } else {
            if (moby_anim_frame_number(moby) < 15.0f) {
                lobber_enemy_aim_landing(moby, pvars->a2F0, 0, 0);
                draw_callback2_add(lobber_enemy_draw_marker, moby);
            }
        }
        if (moby->anim_flags & 2) {
            enemy_group_attack_order_release(moby);
            lobber_enemy_set_state(moby, 0xC);
        }
        break;
    case 12:
        lobber_enemy_approach(moby, 5.0f);
        switch (moby->bBC) {
        case 0:
            break;
        case 1:
            lobber_enemy_set_state(moby, 0xD);
            break;
        case 2:
        case -1:
            lobber_enemy_set_state(moby, 5);
            break;
        }
        break;
    case 13:
        if (moby->anim_flags & 2) {
            lobber_enemy_set_state(moby, 5);
        }
        break;
    case 14:
        lobber_enemy_approach(moby, 8.0f);
        if (pvars->target_status != 1) {
            pvars->move_flags &= ~0x10;
            lobber_enemy_set_state(moby, 5);
        } else if (enemy_l03_group_token_take(pvars->squad_moby, moby)) {
            pvars->move_flags &= ~0x10;
            lobber_enemy_set_state(moby, 6);
        }
        break;
    case 1:
        break;
    }
    joint_layer_target_scale_by_flag(moby, pvars->a270, 1, 1, 1.5f);
}
/* localdecomp:end func_L03_003A05D0 */

/* localdecomp:start func_L03_003A0BF8 */
void lobber_enemy_reset(void *);
void lobber_enemy_activate(void *);
extern void walker_set_params(u8*a0, f32 a, f32 b, f32 c, f32 d);
/* On the moby's first frame (state 0), fills in the lobber's pvars: walker settings, activate
   and reset callbacks and movement limits. */
void lobber_enemy_init(void *moby) {
    LobberInitVars *pvars;
    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        pvars = *(LobberInitVars **)((u8 *)moby + 0x68);
        pvars->bB8 = 0xFF;
        pvars->b39 = 0;
        pvars->w23C = 0;
        pvars->b80 = 4;
        pvars->b81 = 7;
        pvars->b82 = 7;
        pvars->bE8 = 5;
        pvars->bE9 = 5;
        pvars->fAC = 0.150000006f;
        pvars->bEB = 0xFF;
        pvars->b86 = 0xFF;
        pvars->f8C = 0.300000012f;
        pvars->f90 = 0.0200000014f;
        pvars->f94 = 0.0100000007f;
        pvars->f98 = 0.0140000004f;
        pvars->f9C = 0.000800000038f;
        pvars->b58 = 0x14;
        pvars->b5A = 0xE;
        pvars->f40 = 1.0f;
        pvars->f160 = 1.57079637f;
        pvars->f180 = 0.244346097f;
        pvars->f17C = 0.196000025f;
        pvars->fA0 = 0.5f;
        pvars->fA4 = 0.5f;
        pvars->f150 = 0.5f;
        pvars->f154 = 0.5f;
        pvars->f158 = 0.5f;
        pvars->f15C = 0.5f;
        pvars->f184 = 0.5f;
        pvars->p254 = lobber_enemy_activate;
        pvars->p258 = lobber_enemy_reset;
        pvars->b26D = 2;
        walker_set_params(moby, 0.00120000006f, 0.0600000024f, 0.00125663716f, 0.0628318563f);
        pvars->h26A = -1;
        lobber_enemy_reset(moby);
        pvars->w300 = 0;
    }
}
/* localdecomp:end func_L03_003A0BF8 */

/* localdecomp:start func_L03_003A0DA0 */
typedef struct {
    u8 pad0[0x30]; f32 f30;
    u8 pad34[0x3E - 0x34]; u8 b3E; u8 pad3F[0x5E - 0x3F]; u8 b5E; u8 pad5F; u8 b60;
    u8 pad61[0x70 - 0x61]; u8 a70[0xC0];
    f32 f130; f32 f134;
    u8 pad138[0x228 - 0x138]; s32 i228;
    u8 pad22C[0x270 - 0x22C]; u8 a270[0x68];
    f32 f2D8; u8 pad2DC[0x300 - 0x2DC]; u8 *p300; u8 pad304[0x312 - 0x304]; u8 b312;
} LobberTickVars;
typedef struct {
    u8 pad0[0x10]; f32 x; f32 y; u8 pad18[0x8]; u8 st; u8 pad21[0x10]; u8 f31;
    u8 pad32[0x68 - 0x32]; LobberTickVars *p; u8 pad6C[3]; u8 b6F; u8 pad70[0x88]; f32 fF8;
} LobberTickMoby;
void draw_callback2_add(void *, void *);
s32 func_L01_00452FB0_003A0DA0(void *, void *, s32, s32, s32);
void enemy_group_attack_order_release(void *);
void challenge_enemy_death_burst(void *, s32, s32);
void challenge_enemy_kill(void *);
void moby_play_sound(s32, s32, void *);
void challenge_enemy_think(void *);
void moby_point_position(void *, s32, void *);
void moby_joint_matrix(void *, s32, void *);
void copy_matrix_rows3(void *, void *);
void vec_set_length(void *, void *, f32);
void moby_update_bounds(void *);
f32 fast_atan2(f32, f32);
f32 angle_sub(f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
void lobber_enemy_draw_ring(void *);
extern u8 game_camera_position[];
/* Per-frame housekeeping for the lobber: ground ring, hit reactions, death, the held weapon,
   upper-body aim and ground probe. */
void lobber_enemy_tick(LobberTickMoby *moby) {
    LobberTickVars *pvars;
    char joint_matrix[0x40];
    f32 scale;
    f32 aim_angle;
    pvars = moby->p;
    if (moby->st == 1) return;
    if (pvars->i228 == 1) {
        draw_callback2_add(lobber_enemy_draw_ring, moby);
        if (pvars->b312 < 15) pvars->b312++;
    } else if (pvars->b312 != 0) {
        draw_callback2_add(lobber_enemy_draw_ring, moby);
        pvars->b312--;
    }
    if (func_L01_00452FB0_003A0DA0(moby, pvars->a70, 0, 0, 0)) enemy_group_attack_order_release(moby);
    if (pvars->f30 <= 0.0f) {
        challenge_enemy_death_burst(moby, 15, 2);
        challenge_enemy_kill(moby);
        moby_play_sound(6, 0, moby);
        return;
    }
    if (pvars->b5E != 0 || pvars->b60 != 0 || pvars->b3E == 2) {
        challenge_enemy_kill(moby);
        return;
    }
    challenge_enemy_think(moby);
    if (pvars->p300 != 0) {
        scale = 1.0f;
        moby_point_position(moby, 0, pvars->p300 + 0x10);
        moby_joint_matrix(moby, 0, joint_matrix);
        copy_matrix_rows3(pvars->p300 + 0xC0, joint_matrix);
        vec_set_length(pvars->p300 + 0xC0, pvars->p300 + 0xC0, scale);
        vec_set_length(pvars->p300 + 0xD0, pvars->p300 + 0xD0, scale);
        vec_set_length(pvars->p300 + 0xE0, pvars->p300 + 0xE0, scale);
        moby_update_bounds(pvars->p300);
    }
    if (moby->st >= 6) {
        aim_angle = angle_sub(fast_atan2(pvars->f130 - moby->x, pvars->f134 - moby->y), moby->fF8);
        pvars->f2D8 = aim_angle;
        if (aim_angle > 1.04719758f) pvars->f2D8 = 1.04719758f; else if (aim_angle < -1.04719758f) pvars->f2D8 = -1.04719758f;
    }
    joint_layer_drive(moby, pvars->a270, 1, 0.0432000011f, 0.432000041f);
    if (moby->f31 != 0) {
        if (vec_distance_squared(game_camera_position, &moby->x) < 576.0f) {
            moby_ground_probe(moby);
            moby->b6F = 22;
        }
    }
}
/* localdecomp:end func_L03_003A0DA0 */

/* localdecomp:start func_L03_003A1050 */
void moby_remove(s32);
void challenge_enemy_retire(void *);
void lobber_enemy_set_state(void *, s32);

/* Reset callback for the lobber: removes its weapon moby, resets the shared enemy state and goes
   to state 1. */
void lobber_enemy_reset(void *moby) {
    s32 weapon;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    weapon = *(s32 *)((u8 *)pvars + 0x300);
    if (weapon != 0) {
        moby_remove(weapon);
        *(s32 *)((u8 *)pvars + 0x300) = 0;
    }
    challenge_enemy_retire(moby);
    lobber_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L03_003A1050 */

/* localdecomp:start func_L03_003A10A8 */
void *moby_spawn(s32, s32);
void moby_update_bounds(void *);
void moby_lights_from_hero(u8 *);
s32 class_sound_play(s32, s32, s32, s32);
void challenge_enemy_revive(void *);
void lobber_enemy_set_state(void *, s32);

/* Activate callback for the lobber: spawns its weapon (class 0x18FB) as an attached moby, plays
   a spawn sound and goes to state 2 (fade in). */
void lobber_enemy_activate(void *moby) {
    void *pvars;
    void *weapon;
    void *weapon_moby;

    pvars = *(void **)((u8 *)moby + 0x68);
    weapon = moby_spawn(0x18FB, 0x80);
    *(void **)((u8 *)pvars + 0x300) = weapon;
    if (weapon != 0) {
        *(u16 *)((u8 *)weapon + 0x34) = (u16) ((*(u16 *)((u8 *)weapon + 0x34)) | 0x100);
        *(u16 *)((u8 *)((*(void **)((u8 *)pvars + 0x300))) + 0x32) = (u16) (*(u16 *)((u8 *)moby + 0x32));
        *(u8 *)((u8 *)((*(void **)((u8 *)pvars + 0x300))) + 0x31) = (u8) (*(u8 *)((u8 *)moby + 0x31));
        *(s8 *)((u8 *)((*(void **)((u8 *)pvars + 0x300))) + 0x30) = 0;
        weapon_moby = *(void **)((u8 *)pvars + 0x300);
        *(void **)((u8 *)pvars + 0x240) = weapon_moby;
        moby_lights_from_hero(weapon_moby);
        moby_update_bounds((*(void **)((u8 *)pvars + 0x300)));
    }
    class_sound_play(4, 4, moby, 0x197C);
    challenge_enemy_revive(moby);
    lobber_enemy_set_state(moby, 2);
}
/* localdecomp:end func_L03_003A10A8 */

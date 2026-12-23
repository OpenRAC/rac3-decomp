#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L21_003B0F18 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_003AF360.c */
#include "vu0.h"
extern void moby_remove(void *);
extern void vec_scale(void *,void *,float);
extern void damage_info_fill_unpushed(void *,void *,int,float);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern int coll_line(void *,void *,int,void *,void *);
extern u8 *coll_hit_moby[];
extern void obani_shot_emit_trail(u8 *arg0);
extern void explosion_spawn(void *,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,float,float,float,float);
/* Update of a straight-flying shot: moves it along its forward axis, ends it after 250 frames,
   and on hitting something bursts in an explosion (a Holo Shield hit also makes the shield
   react). Otherwise leaves a sprite trail. */
void obani_bullet_update(u8 *moby) {
    vu0_v4 start_pos; u8 loc[0x30];
    vu0_v4 *op;
    u8 *pvars=*(u8 **)(moby+0x68);
    int hit;
    u8 *shooter;
    if (++*(int *)(pvars+0x2c)>250) {moby_remove(moby);return;}
    op=&start_pos; start_pos=*(vu0_v4 *)(moby+0x10);
    *(vu0_v4 *)(pvars+0x10)=*(vu0_v4 *)(moby+0xc0);
    vec_scale(pvars+0x10,pvars+0x10,*(float *)(pvars+0x28));
    vec_add_ba(moby+0x10,pvars+0x10,moby+0x10);
    damage_info_fill_unpushed(&loc,moby,0x10001,*(float *)(pvars+0x24));
    shooter=*(u8 **)(moby+0xb8);
    moby_list_coll_on();
    hit=coll_line(op,moby+0x10,16,shooter,&loc);
    /* Class 0x186D is the Holo Shield; state 4 is its hit reaction, 2 and 5 are unfolding and
       folding. */
    if(hit && coll_hit_moby[0] && *(short *)(coll_hit_moby[0]+0xaa)==0x186d &&
       coll_hit_moby[0][0x20]!=2 && coll_hit_moby[0][0x20]!=5)
        coll_hit_moby[0][0x20]=4;
    moby_list_coll_off();
    if(hit) {
        explosion_spawn(moby+0x10,0,0,5,0,5,5,0,0,0,0,0,0,0,0,0,0xffde5ced,0xffe01fc8,0x407fff,0x20ff,0x8fff,0x3064ff,0x7f60a0ff,0x280000ff,0x3064ff,0,0.75f,0.0f,0.0f,0.0f);
        moby_remove(moby);
    } else obani_shot_emit_trail(moby);
}
/* localdecomp:end func_L21_003B0F18 */

/* localdecomp:start func_L21_003B1118 */
extern u8 *moby_spawn(s32, s32);
extern f32 vec_length(void *);
void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern vu0_v4 obani_shot_up_vector __attribute__((section(".sdata")));

typedef unsigned long u_long_003B1118;

typedef struct {
    vu0_v4 pos;
    vu0_v4 dir;
    s32 target;
    f32 damage;
    f32 speed;
    s32 age;
} ObaniStraightShot;

/* Spawns a straight shot (class 0x1C6B) for owner at pos flying along dir, with the given target
   and damage, and returns it (0 if no slot is free). */
u8 *obani_bullet_spawn(u8 *owner, s32 target, vu0_v4 pos, vu0_v4 dir, f32 unused, f32 damage) {
    u8 *moby;
    ObaniStraightShot *pvars;

    moby = moby_spawn(0x1C6B, 0x30);
    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(u8 **)(moby + 0xB8) = owner;
        pvars = *(ObaniStraightShot **)(moby + 0x68);
        *(u_long_003B1118 *)(moby + 0x38) = *(u_long_003B1118 *)(owner + 0x38);
        *(vu0_v4 *)(moby + 0x10) = pos;
        pvars->pos = pos;
        pvars->dir = dir;
        pvars->dir.z = 0.0f;
        pvars->speed = vec_length(&pvars->dir);
        pvars->target = target;
        pvars->damage = damage;
        pvars->age = 0;
        {
            vu0_v4 t;
            vec_set_length(&t, &dir, 1.0f);
            *(vu0_v4 *)(moby + 0xC0) = t;
        }
        vec3_cross(moby + 0xD0, moby + 0xC0, &obani_shot_up_vector);
        vec_set_length(moby + 0xD0, moby + 0xD0, 1.0f);
        vec3_cross(moby + 0xE0, moby + 0xD0, moby + 0xC0);
        *(f32 *)(moby + 0xCC) = *(f32 *)(moby + 0xDC) = *(f32 *)(moby + 0xEC) = 0.0f;
        matrix_to_angles(moby + 0xC0, moby + 0xF0);
    }
    return moby;
}
/* localdecomp:end func_L21_003B1118 */

/* localdecomp:start func_L21_003B1280 */
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern u8 zero_vector_phoenix_attack;
extern u8 *D_0021E644[];

/* Emits one trail sprite at the shot's position, living 20 to 30 frames with a random spin. */
void obani_shot_emit_trail(u8 *moby) {
    u8 *pos;
    s32 lifetime;
    u8 *particle;

    pos = moby + 0x10;
    lifetime = rand_int(0x14, 0x1E);
    particle = particle_spawn_sprite(pos, &zero_vector_phoenix_attack, lifetime, 0x7FFFFFFF, rand_int(-5, 5), 0x4F, 0, 210000.0f, 0.0f, -0.00040000002f, 0);
    if (particle != 0) {
        particle[2] = D_0021E644[0][3];
    }
}
/* localdecomp:end func_L21_003B1280 */

/* localdecomp:start func_L21_003B1328 */
extern s32 moby_state_entered(void *);
extern void moby_play_sound(s32, s32, void *);
extern void class_sounds_stop(s32, void *);
extern void moby_remove(void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *,void *,float);
extern void damage_info_fill_unpushed(void *,void *,int,float);
extern int coll_line(void *,void *,int,void *,void *);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void draw_callback_add(void *, void *);
void obani_homing_shot_draw(u8 *arg0);
extern f32 obani_homing_shot_probe_drop; __asm__(".extern D_L21_001DE270, 4");

typedef struct {
    u8 pad0[0x10];
    vu0_v4 velocity;
    u8 *target;
    u8 pad24[4];
    f32 damage;
    f32 speed;
    s32 timer;
} S_003B1328;

/* Update of a homing shot: turns its heading slightly toward the target while the target is
   ahead, moves it, sweeps for hits and queues its draw. Removes it after 250 frames. */
void obani_homing_shot_update(u8 *moby) {
    S_003B1328 *pvars;
    vu0_v4 start_pos;
    vu0_v4 ground_probe_pos;
    vu0_v4 to_target;
    u8 damage_info[0x30];
    f32 turn;

    pvars = *(S_003B1328 **)(moby + 0x68);
    if (moby_state_entered(moby)) {
        moby_play_sound(0, 4, moby);
    }
    pvars->timer++;
    if (pvars->timer > 0xFA) {
        class_sounds_stop(0, moby);
        moby_remove(moby);
        return;
    }
    start_pos = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&to_target, pvars->target + 0x10, moby + 0x10);
    if (vec3_dot(moby + 0xC0, &to_target) > 0.0f) {
        turn = angle_sub(fast_atan2(*(f32 *)(pvars->target + 0x10) - *(f32 *)(moby + 0x10),
                                        *(f32 *)(pvars->target + 0x14) - *(f32 *)(moby + 0x14)),
                          *(f32 *)(moby + 0xF8));
        if (turn > 0.0052359881f) {
            turn = 0.0052359881f;
        } else if (turn < -0.0052359881f) {
            turn = -0.0052359881f;
        }
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), turn);
    }
    pvars->velocity = *(vu0_v4 *)(moby + 0xC0);
    vec_scale(&pvars->velocity, &pvars->velocity, pvars->speed);
    vec_add_ba(moby + 0x10, &pvars->velocity, moby + 0x10);
    damage_info_fill_unpushed(damage_info, moby, 0x10001, pvars->damage);
    coll_line(&start_pos, moby + 0x10, 0x10, *(void **)(moby + 0xB8), damage_info);
    ground_probe_pos = *(vu0_v4 *)(moby + 0x10);
    ground_probe_pos.z -= obani_homing_shot_probe_drop;
    ball_damage(&ground_probe_pos, 0, *(void **)(moby + 0xB8), damage_info, 0.5f);
    draw_callback_add(obani_homing_shot_draw, moby);
}
/* localdecomp:end func_L21_003B1328 */

/* localdecomp:start func_L21_003B1518 */
extern u8 *moby_spawn(s32, s32);
extern f32 vec_length(void *);
void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern vu0_v4 obani_shot_up_vector __attribute__((section(".sdata")));

typedef unsigned long u_long_003B1518;

typedef struct {
    vu0_v4 pos;
    vu0_v4 dir;
    s32 target;
    f32 spin_angle;
    f32 damage;
    f32 speed;
    s32 age;
} ObaniHomingShot;

/* Spawns a homing shot (class 0x1C6C) for owner at pos flying along dir toward target, and
   returns it (0 if no slot is free). a is the initial spin angle and b the damage. */
u8 *obani_homing_shot_spawn(u8 *owner, s32 target, vu0_v4 pos, vu0_v4 dir, f32 spin_angle, f32 damage) {
    u8 *moby;
    ObaniHomingShot *pvars;

    moby = moby_spawn(0x1C6C, 0x90);
    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(u8 **)(moby + 0xB8) = owner;
        pvars = *(ObaniHomingShot **)(moby + 0x68);
        *(u_long_003B1518 *)(moby + 0x38) = *(u_long_003B1518 *)(owner + 0x38);
        *(vu0_v4 *)(moby + 0x10) = pos;
        pvars->pos = pos;
        pvars->dir = dir;
        pvars->dir.z = 0.0f;
        pvars->speed = vec_length(&pvars->dir);
        pvars->target = target;
        pvars->spin_angle = spin_angle;
        pvars->damage = damage;
        pvars->age = 0;
        {
            vu0_v4 t;
            vec_set_length(&t, &dir, 1.0f);
            *(vu0_v4 *)(moby + 0xC0) = t;
        }
        vec3_cross(moby + 0xD0, moby + 0xC0, &obani_shot_up_vector);
        vec_set_length(moby + 0xD0, moby + 0xD0, 1.0f);
        vec3_cross(moby + 0xE0, moby + 0xD0, moby + 0xC0);
        *(f32 *)(moby + 0xCC) = *(f32 *)(moby + 0xDC) = *(f32 *)(moby + 0xEC) = 0.0f;
        matrix_to_angles(moby + 0xC0, moby + 0xF0);
    }
    return moby;
}
/* localdecomp:end func_L21_003B1518 */

/* localdecomp:start func_L21_003B1690 */
typedef struct {
    u8 pad0[0x24];
    f32 angle;
    u8 pad28[0xC];
    s32 trail_count;
    u8 pad38[0x8];
    vu0_q trail_pos[4];
    f32 trail_angle[4];
} ObaniHomingShotTrail;

static __inline__ void copy_003B1690(vu0_q *d, vu0_q *src) {
    *d = *src;
}

extern f32 angle_add(f32, f32);
void obani_homing_shot_square_draw(void *pos, s32 alpha, f32 ang);

/* Draw callback of the homing shot: spins it, draws it with up to three fading copies at its
   earlier positions, then shifts the position history. */
void obani_homing_shot_draw(u8 *moby) {
    ObaniHomingShotTrail *pvars;
    s32 i;
    s32 j;

    pvars = *(ObaniHomingShotTrail **)(moby + 0x68);
    pvars->angle = angle_add(pvars->angle, -0.62831855f);
    obani_homing_shot_square_draw(moby + 0x10, 0xFF, pvars->angle);
    for (i = 0; i < pvars->trail_count; i++) {
        obani_homing_shot_square_draw(&pvars->trail_pos[i], 0xFF - i * 0x10, pvars->trail_angle[i]);
    }
    pvars->trail_count++;
    if (pvars->trail_count >= 4) {
        pvars->trail_count = 3;
    }
    for (j = pvars->trail_count; j >= 0; j--) {
        if (j == 0) {
            copy_003B1690(&pvars->trail_pos[0], (vu0_q *)(moby + 0x10));
            pvars->trail_angle[0] = pvars->angle;
        } else {
            copy_003B1690(&pvars->trail_pos[j], &pvars->trail_pos[j - 1]);
            pvars->trail_angle[j] = pvars->trail_angle[j - 1];
        }
    }
}
/* localdecomp:end func_L21_003B1690 */

/* localdecomp:start func_L21_003B17D8 */
typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} ObaniHomingShotQuad;
extern long fx_tex0(s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void fx_quad_draw(void *, void *, s32);

/* Draws one horizontal square (texture 0x65, pink, half-diagonal 2) at pos, turned by ang, with
   the given alpha. */
void obani_homing_shot_square_draw(void *pos, s32 alpha, f32 angle) {
    ObaniHomingShotQuad quad;
    vu0_v4 corners[4];
    vu0_v4 offset;
    f32 a;
    s32 color;
    s32 i;

    quad.x78 = fx_tex0(0x65);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = ((long)alpha << 32) | 0x48;
    color = (alpha << 24) + 0xFF20AF;
    quad.x70 = 0;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    quad.x50 = 0.0f;
    quad.x54 = 0.0f;
    quad.x58 = 1.0f;
    quad.x5C = 0.0f;
    quad.x60 = 0.0f;
    quad.x64 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    for (i = 0; i < 4; i++) {
        a = (f32)(i * 90) * 0.017453292f;
        offset.x = fast_cos(angle_add(angle, a)) * 2.0f;
        offset.y = fast_sin(angle_add(angle, a)) * 2.0f;
        offset.z = 0.0f;
        vec_add_ab(&corners[i], pos, &offset);
    }
    quad.m[0] = corners[0];
    quad.m[2] = corners[1];
    quad.m[3] = corners[2];
    quad.m[1] = corners[3];
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L21_003B17D8 */

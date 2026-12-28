#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/obani_draco_records.h"
#include "structs/particle.h"

/* localdecomp:start func_L21_003B0F18 */
#include "vu0.h"
extern void moby_remove(void *);
extern void vec_scale(void *,void *,float);
extern void damage_info_fill_unpushed(void *,void *,int,float);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern int coll_line(void *,void *,int,void *,void *);
extern u8 *coll_hit_moby[];
extern void obani_shot_emit_trail(struct Moby *arg0);
extern void explosion_spawn(void *,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,float,float,float,float);
/* Update of a straight-flying shot: moves it along its forward axis, ends it after 250 frames,
   and on hitting something bursts in an explosion (a Holo Shield hit also makes the shield
   react). Otherwise leaves a sprite trail. */
void obani_bullet_update(struct Moby *moby) {
    vu0_v4 start_pos; u8 loc[0x30];
    vu0_v4 *op;
    struct ObaniBulletVars *pvars=moby->pvar;
    int hit;
    struct LaserRecord *shooter;
    if (++pvars->age>250) {moby_remove(moby);return;}
    op=&start_pos; start_pos=moby->position;
    pvars->dir=moby->matrix[0];
    vec_scale(&pvars->dir,&pvars->dir,pvars->unk_28);
    vec_add_ba(&moby->position,&pvars->dir,&moby->position);
    damage_info_fill_unpushed(&loc,moby,0x10001,pvars->damage);
    shooter=(struct LaserRecord *)moby->parent;
    moby_list_coll_on();
    hit=coll_line(op,&moby->position,16,shooter,&loc);
    /* Class 0x186D is the Holo Shield; state 4 is its hit reaction, 2 and 5 are unfolding and
       folding. */
    if(hit && coll_hit_moby[0] && ((struct Moby *)coll_hit_moby[0])->oclass==0x186d &&
       coll_hit_moby[0][0x20]!=2 && coll_hit_moby[0][0x20]!=5)
        coll_hit_moby[0][0x20]=4;
    moby_list_coll_off();
    if(hit) {
        explosion_spawn(&moby->position,0,0,5,0,5,5,0,0,0,0,0,0,0,0,0,0xffde5ced,0xffe01fc8,0x407fff,0x20ff,0x8fff,0x3064ff,0x7f60a0ff,0x280000ff,0x3064ff,0,0.75f,0.0f,0.0f,0.0f);
        moby_remove(moby);
    } else obani_shot_emit_trail(moby);
}
/* localdecomp:end func_L21_003B0F18 */

/* localdecomp:start func_L21_003B1118 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 vec_length(void *);
void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern vu0_v4 obani_shot_up_vector __attribute__((section(".sdata")));

typedef unsigned long u_long_003B1118;


/* Spawns a straight shot (class 0x1C6B) for owner at pos flying along dir, with the given target
   and damage, and returns it (0 if no slot is free). */
struct Moby *obani_bullet_spawn(u8 *owner, s32 target, vu0_v4 pos, vu0_v4 dir, f32 unused, f32 damage) {
    struct Moby *moby;
    struct ObaniBulletVars *pvars;

    moby = moby_spawn(0x1C6B, 0x30);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->parent = owner;
        pvars = moby->pvar;
        moby->light = ((struct Moby *)owner)->light;
        moby->position = pos;
        pvars->pos = pos;
        pvars->dir = dir;
        pvars->dir.z = 0.0f;
        pvars->unk_28 = vec_length(&pvars->dir);
        pvars->target = target;
        pvars->damage = damage;
        pvars->age = 0;
        {
            vu0_v4 t;
            vec_set_length(&t, &dir, 1.0f);
            moby->matrix[0] = t;
        }
        vec3_cross(&moby->matrix[1], moby->matrix, &obani_shot_up_vector);
        vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
        vec3_cross(&moby->matrix[2], &moby->matrix[1], moby->matrix);
        moby->matrix[0].w = moby->matrix[1].w = moby->matrix[2].w = 0.0f;
        matrix_to_angles(moby->matrix, &moby->rotation);
    }
    return moby;
}
/* localdecomp:end func_L21_003B1118 */

/* localdecomp:start func_L21_003B1280 */
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern u8 zero_vector_phoenix_attack;
extern u8 *D_0021E644[];

/* Emits one trail sprite at the shot's position, living 20 to 30 frames with a random spin. */
void obani_shot_emit_trail(struct Moby *moby) {
    u8 *pos;
    s32 lifetime;
    struct Particle *particle;

    pos = &moby->position;
    lifetime = rand_int(0x14, 0x1E);
    particle = particle_spawn_sprite(pos, &zero_vector_phoenix_attack, lifetime, 0x7FFFFFFF, rand_int(-5, 5), 0x4F, 0, 210000.0f, 0.0f, -0.00040000002f, 0);
    if (particle != 0) {
        particle->texture = D_0021E644[0][3];
    }
}
/* localdecomp:end func_L21_003B1280 */

/* localdecomp:start func_L21_003B1328 */
extern s32 moby_state_entered(void *);
extern void moby_play_sound(s32, s32, void *);
extern void class_sounds_stop(s32, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void draw_callback_add(void *, void *);
void obani_homing_shot_draw(struct Moby *arg0);
extern f32 obani_homing_shot_probe_drop; __asm__(".extern D_L21_001DE270, 4");


/* Update of a homing shot: turns its heading slightly toward the target while the target is
   ahead, moves it, sweeps for hits and queues its draw. Removes it after 250 frames. */
void obani_homing_shot_update(struct Moby *moby) {
    struct ObaniHomingShotVars *pvars;
    vu0_v4 start_pos;
    vu0_v4 ground_probe_pos;
    vu0_v4 to_target;
    u8 damage_info[0x30];
    f32 turn;

    pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        moby_play_sound(0, 4, moby);
    }
    pvars->timer++;
    if (pvars->timer > 0xFA) {
        class_sounds_stop(0, moby);
        moby_remove(moby);
        return;
    }
    start_pos = moby->position;
    vec_sub_ba(&to_target, (u8 *)pvars->target + 0x10, &moby->position);
    if (vec3_dot(moby->matrix, &to_target) > 0.0f) {
        turn = angle_sub(fast_atan2(((struct Moby *)pvars->target)->position.x - moby->position.x,
                                        ((struct Moby *)pvars->target)->position.y - moby->position.y),
                          moby->rotation.z);
        if (turn > 0.0052359881f) {
            turn = 0.0052359881f;
        } else if (turn < -0.0052359881f) {
            turn = -0.0052359881f;
        }
        moby->rotation.z = angle_add(moby->rotation.z, turn);
    }
    pvars->velocity = moby->matrix[0];
    vec_scale(&pvars->velocity, &pvars->velocity, pvars->unk_2C);
    vec_add_ba(&moby->position, &pvars->velocity, &moby->position);
    damage_info_fill_unpushed(damage_info, moby, 0x10001, pvars->damage);
    coll_line(&start_pos, &moby->position, 0x10, moby->parent, damage_info);
    ground_probe_pos = moby->position;
    ground_probe_pos.z -= obani_homing_shot_probe_drop;
    ball_damage(&ground_probe_pos, 0, moby->parent, damage_info, 0.5f);
    draw_callback_add(obani_homing_shot_draw, moby);
}
/* localdecomp:end func_L21_003B1328 */

/* localdecomp:start func_L21_003B1518 */
void vec_set_length(void *, void *, f32);

typedef unsigned long u_long_003B1518;


/* Spawns a homing shot (class 0x1C6C) for owner at pos flying along dir toward target, and
   returns it (0 if no slot is free). a is the initial spin angle and b the damage. */
struct Moby *obani_homing_shot_spawn(u8 *owner, s32 target, vu0_v4 pos, vu0_v4 dir, f32 spin_angle, f32 damage) {
    struct Moby *moby;
    struct ObaniHomingShotVars *pvars;

    moby = moby_spawn(0x1C6C, 0x90);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->parent = owner;
        pvars = moby->pvar;
        moby->light = ((struct Moby *)owner)->light;
        moby->position = pos;
        pvars->pos = pos;
        pvars->velocity = dir;
        pvars->velocity.z = 0.0f;
        pvars->unk_2C = vec_length(&pvars->velocity);
        pvars->target = target;
        pvars->spin_angle = spin_angle;
        pvars->damage = damage;
        pvars->timer = 0;
        {
            vu0_v4 t;
            vec_set_length(&t, &dir, 1.0f);
            moby->matrix[0] = t;
        }
        vec3_cross(&moby->matrix[1], moby->matrix, &obani_shot_up_vector);
        vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
        vec3_cross(&moby->matrix[2], &moby->matrix[1], moby->matrix);
        moby->matrix[0].w = moby->matrix[1].w = moby->matrix[2].w = 0.0f;
        matrix_to_angles(moby->matrix, &moby->rotation);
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

void obani_homing_shot_square_draw(void *pos, s32 alpha, f32 ang);

/* Draw callback of the homing shot: spins it, draws it with up to three fading copies at its
   earlier positions, then shifts the position history. */
void obani_homing_shot_draw(struct Moby *moby) {
    ObaniHomingShotTrail *pvars;
    s32 i;
    s32 j;

    pvars = moby->pvar;
    pvars->angle = angle_add(pvars->angle, -0.62831855f);
    obani_homing_shot_square_draw(&moby->position, 0xFF, pvars->angle);
    for (i = 0; i < pvars->trail_count; i++) {
        obani_homing_shot_square_draw(&pvars->trail_pos[i], 0xFF - i * 0x10, pvars->trail_angle[i]);
    }
    pvars->trail_count++;
    if (pvars->trail_count >= 4) {
        pvars->trail_count = 3;
    }
    for (j = pvars->trail_count; j >= 0; j--) {
        if (j == 0) {
            copy_003B1690(&pvars->trail_pos[0], &moby->position);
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
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
} ObaniHomingShotQuad;
extern long fx_tex0(s32);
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

    quad.tex0 = fx_tex0(0x65);
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_88 = ((long)alpha << 32) | 0x48;
    color = (alpha << 24) + 0xFF20AF;
    quad.unk_70 = 0;
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.unk_40 = color;
    quad.unk_50 = 0.0f;
    quad.unk_54 = 0.0f;
    quad.unk_58 = 1.0f;
    quad.unk_5C = 0.0f;
    quad.unk_60 = 0.0f;
    quad.unk_64 = 1.0f;
    quad.unk_68 = 1.0f;
    quad.unk_6C = 1.0f;
    for (i = 0; i < 4; i++) {
        a = (f32)(i * 90) * DEG_TO_RAD(1.0f);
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

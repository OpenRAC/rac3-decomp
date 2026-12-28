#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/render/n60_bullet_draw.h"
#include "pvars/shared_gameplay.h"
#include "pvars/shared_render.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/render_types.h"


/* declared by functions of L01_0035BF48.c, which this file was cut from */
extern struct Moby *moby_spawn(s32 class, s32 vars_size);
extern f32 rand_angle(void);
extern f32 vec_length(void *);
extern s32 projectile_curve_acquire(struct Moby *moby, s32 a1, f32 x, f32 y, f32 z);
extern struct Hero hero;

/* localdecomp:start func_L01_0035C8D0 */
typedef struct {
    vu0_q velocity;  /* 0x00: u a frame */
    f32 roll;       /* 0x10: grows by 1 degree a frame */
    u8 pad14[0x10];
    s32 tracer;     /* 0x24: draws the tracer */
    f32 flown;      /* 0x28: u */
} N60BulletDrawVars;

extern f32 angle_add(f32 a, f32 b);
extern void fx_billboard(u8 *pos, s32 texture, u32 colour, s32 blend, f32 half, f32 push, f32 roll);
extern void n60_bullet_tracer(u8 *bullet);

/*
 * An N60 Storm bullet in flight, additive: three stars (57) rolling at -1.5, 0.5 and 2.5 times its
 * roll, two yellow flames (49) at +-0.5 times it, a glow (47) at a new roll each frame; with the
 * tracer, it starts once the bullet has flown 2 u.
 */
void n60_bullet_draw(struct Moby *bullet)
{
    N60BulletDrawVars *vars = bullet->pvar;
    u8 *pos;

    if (vars == 0) {
        return;
    }
    pos = &bullet->position;
    /* 1 degree a frame */
    vars->roll = angle_add(vars->roll, DEG_TO_RAD(1.0f));
    /* grey 0x7F at alpha 0x20 */
    fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(-vars->roll * 1.5f, 0.0f));
    fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, vars->roll * 0.5f);
    fx_billboard(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(vars->roll * 2.5f, 0.0f));
    /* yellow (0xFF, 0xFF, 0) at alpha 0x10 */
    fx_billboard(pos, 0x31, 0x1000FFFF, 1, 0.5f, 0.08f, vars->roll * 0.5f);
    fx_billboard(pos, 0x31, 0x1000FFFF, 1, 0.5f, 0.08f, vars->roll * -0.5f);
    /* grey at alpha 0x50 */
    fx_billboard(pos, 0x2F, 0x507F7F7F, 1, 0.2f, 0.08f, rand_angle());
    if (vars->tracer != 0) {
        vars->flown += vec_length(vars);
        if (vars->flown > 2.0f) {
            n60_bullet_tracer((u8 *)bullet);
        }
    }
}
/* localdecomp:end func_L01_0035C8D0 */

/* localdecomp:start func_L01_0035CAD0 */
extern vu0_v4 camera_position;
extern struct ItemWeaponRows item_weapon_rows;
extern struct WeaponRow weapon_table_l01_0035CAD0[];
extern u8 zero_vector[8];
/* Effects where an N60 Storm bullet strikes at pos: eight embers thrown towards the camera's
   side; from V3 also eight glares, and from V4 five particle bursts. */
void n60_bullet_glance(vu0_v4 *pos) {
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_glare(void *, void *, s32, f32);
    extern void particle_spawn_burst(void *, s32, u32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 to_camera, velocity, position;
    s32 i, j, kind;
    f32 heading, speed, pitch, yaw, size;
    f32 size_scale;
    vec_sub_ab(&to_camera, &camera_position, pos);
    heading=fast_atan2(to_camera.x,to_camera.y);
    for (i=0;i<8;i++) {
        speed=rand_range(0.5f,1.0f);
        kind=(s32)rand_range_signed(1.0f,2.0f);
        rand_range(0.05f,0.2f);
        size_scale=210000.0f;
        pitch=rand_range(0.0f,1.39626336f);
        yaw=angle_add(heading,rand_range_signed(0.0f,1.39626336f));
        dir_from_angles(&velocity,speed*0.0200000014f,yaw,pitch);
        position.x=pos->x+rand_range_signed(0.0f,0.1f);
        position.y=pos->y+rand_range_signed(0.0f,0.1f);
        position.z=pos->z+rand_range_signed(0.0f,0.1f);
        size=rand_range(0.05f,0.2f);
        particle_spawn_ember(&position,&velocity,25,127,0x7F7F7F,kind,size*size_scale,500.0f,1.0f,0.0f,1.0f);
    }
    if (((struct WeaponRow *)((u8 *)weapon_table_l01_0035CAD0+item_weapon_rows.player*0xF0))->level>=2) {
        vec_sub_ab(&velocity, &camera_position, pos);
        vec_set_length(&velocity,&velocity,rand_range(0.05f,0.1f));
        for (j=0;j<8;j++) {
            velocity.x+=rand_range(-0.03f,0.03f);
            velocity.y+=rand_range(-0.03f,0.03f);
            velocity.z+=rand_range(0.0f,0.03f);
            particle_spawn_glare(pos,&velocity,(rand_int(25,40)*5+2)/6,0.00584000023f);
        }
    }
    if (((struct WeaponRow *)((u8 *)weapon_table_l01_0035CAD0+item_weapon_rows.player*0xF0))->level>=3) {
        particle_spawn_burst(pos,33,0x64FFFFFF,2,4,zero_vector,0,1,6,1,0.1f,1.04999995f);
        particle_spawn_burst(pos,25,0x3C3882F7,2,0,zero_vector,0,0,6,1,0.4f,2.04999995f);
        particle_spawn_burst(pos,33,0x323882F7,0,2,zero_vector,0,4,6,1,0.15f,1.64999998f);
        particle_spawn_burst(pos,22,0x3C0045F7,2,0,zero_vector,3,0,6,1,0.5f,2.34999990f);
        particle_spawn_burst(pos,22,0x1E0045F7,1,-2,zero_vector,3,4,6,1,0.3f,1.75f);
    }
}
/* localdecomp:end func_L01_0035CAD0 */

/* localdecomp:start func_L01_0035CFC8 */
#include "vu0.h"
extern f32 n60_trail_size;
__asm__(".extern D_L01_001DD6D4, 4");
extern f32 hero_gravity_down[];
extern struct WeaponRow weapon_table_l01_0035CFC8[];
extern N60TrailTextureTable particle_type_textures;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ f32 unk_2C;
} N60BulletDrawPuff;

/* Draws an N60 Storm bullet's ordinary trail for one frame: ten sprite particles stepping from
   its previous position to the current one, and a fire puff at the bullet. The colors depend on
   the gun's level. */
void n60_bullet_sprite_trail(struct Moby *bullet, vu0_q *current, vu0_q *previous) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *,void *,f32);
    extern f32 rand_range_signed(f32,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern s32 rand_int(s32,s32);
    extern s32 random_next(void);
    extern u8 *particle_spawn_sprite(void *,void *,s32,u32,s32,s32,s32,f32,f32,f32,s32);
    extern s32 rand_below(s32);
    extern void vec_jitter(void *,f32);
    extern u8 *particle_spawn_fire_puff(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);
    vu0_v4 head,tail,velocity,position,step,flame_velocity;
    struct N60BulletVars *vars;
    f32 size,speed;
    s32 pieces;
    s32 i,tex,life,mode;
    u32 colour;
    u8 *particle;
    u8 *puff;
    u8 *origin;
    *(vu0_q *)&head=*current;
    vars=bullet->pvar;
    *(vu0_q *)&tail=*previous;
    if (!vars) return;
    size=n60_trail_size*210000.0f;
    speed=vec_length(vars);
    origin=&bullet->position;
    pieces=(s32)(speed/0.1f);
    position=tail;
    vec_sub_ab(&step, &head, &tail);
    vec_set_length(&step,&step,speed/(f32)pieces);
    for (i=9;i>=0;i--) {
        u32 c;
        tex=(s32)rand_range_signed(1.0f,3.0f);
        vec_scale(&velocity,hero_gravity_down,-(rand_range(0.1f,0.3f)*0.020000001415610313f));
        life=rand_int(6,12);
        if (random_next()&2) {
            c=0x306fff;
            if (!((struct WeaponRow *)(item_weapon_rows.player*sizeof(struct WeaponRow)+(s32)weapon_table_l01_0035CFC8))->level) c=0xffff;
            mode=64;
        } else {
            c=0x2020ff;
            if (!((struct WeaponRow *)(item_weapon_rows.player*sizeof(struct WeaponRow)+(s32)weapon_table_l01_0035CFC8))->level) c=0x207f7f;
            mode=96;
        }
        particle=particle_spawn_sprite(&position,&velocity,(life*5+2)/6,c,tex,mode,0,size,size*0.05f,0.0f,0);
        vec_add_ab(&position, &position, &step);
        if (particle) {
            if (rand_below(2)) particle[2]=particle_type_textures.textures[4]; else particle[2]=particle_type_textures.textures[5];
            if (mode==64) particle[3]=72; else particle[3]=68;
        }
    }
    vec_scale(&flame_velocity,vars,-0.040000002831220627f);
    vec_jitter(&flame_velocity,0.12000000476837158f);
    flame_velocity.z+=0.06000000238418579f;
    colour=rand_below(2) ? 0x7f407fff : 0x7f80dfff;
    life=rand_int(8,17);
    puff=particle_spawn_fire_puff(origin,&flame_velocity,colour,255,life,0,-1,-1,0,94500.0f);
    if (puff) {
        ((N60BulletDrawPuff *)puff)->unk_2C=0.002400000113993883f;
        puff[2]=particle_type_textures.id[0];
    }
}
/* localdecomp:end func_L01_0035CFC8 */

/* localdecomp:start func_L01_0035D358 */
/* The trail of an N60 Storm tracer bullet for one frame: ember particles every 0.1 u between its
   previous and current positions, and from the gun's V2 a fire puff at the bullet. */
void n60_bullet_ember_trail(struct Moby *bullet, vu0_q *current, vu0_q *previous) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *,void *,f32);
    extern f32 rand_range_signed(f32,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern s32 rand_int(s32,s32);
    extern s32 random_next(void);
    extern void vec_copy_unless_flag(void *,void *);
    extern u8 *particle_spawn_ember(void *,void *,s32,s32,u32,s32,f32,f32,f32,f32,f32);
    extern s32 rand_below(s32);
    extern void vec_jitter(void *,f32);
    extern u8 *particle_spawn_fire_puff(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);
    vu0_v4 head,tail,velocity,position,step,flame_velocity;
    struct N60BulletVars *vars;
    f32 speed;
    f32 scale;
    s32 pieces;
    s32 i,tex,life,mode;
    u32 c,colour;
    s32 gun_level;
    s32 off;
    u8 *particle;
    u8 *puff;
    vu0_v4 *v;
    *(vu0_q *)&head=*current;
    vars=bullet->pvar;
    *(vu0_q *)&tail=*previous;
    if (!vars) return;
    speed=vec_length(vars);
    pieces=(s32)(speed/0.1f);
    position=tail;
    vec_sub_ab(&step, &head, &tail);
    vec_set_length(&step,&step,speed/(f32)pieces);
    for (i=0;i<pieces;i++) {
        tex=(s32)rand_range_signed(1.0f,3.0f);
        scale=rand_range(0.1f,0.3f);
        vec_scale(&velocity,hero_gravity_down,-(scale*0.020000001415610313f));
        life=rand_int(3,6);
        if (random_next()&2) {
            mode=64;
            c=0x407fff;
        } else {
            c=0x4040ff;
            mode=96;
        }
        off=item_weapon_rows.player*sizeof(struct WeaponRow);
        gun_level=((struct WeaponRow *)(off+(s32)weapon_table_l01_0035CFC8))->level;
        if (!gun_level) c=0x107f7f;
        switch (gun_level) {
        case 2: c=0x1010af; break;
        case 3: c=0x1010af; break;
        }
        v=&velocity;
        vec_copy_unless_flag(v,v);
        particle=particle_spawn_ember(&position,v,(life*5+2)/6,mode,c,tex,42000.0f,1000.0f,1.0f,0.0f,0.0f);
        vec_add_ab(&position, &position, &step);
        if (particle) {
            if (rand_below(2)) particle[2]=particle_type_textures.textures[4]; else particle[2]=particle_type_textures.textures[5];
            if (mode==64) particle[3]=72; else particle[3]=68;
        }
    }
    if (((struct WeaponRow *)(item_weapon_rows.player*sizeof(struct WeaponRow)+(s32)weapon_table_l01_0035CFC8))->level) {
        vec_scale(&flame_velocity,vars,-0.040000002831220627f);
        colour=0x7f80dfff;
        vec_jitter(&flame_velocity,0.12000000476837158f);
        flame_velocity.z+=0.06000000238418579f;
        if (rand_below(2)) colour=0x7f407fff;
        switch (((struct WeaponRow *)(item_weapon_rows.player*sizeof(struct WeaponRow)+(s32)weapon_table_l01_0035CFC8))->level) {
        case 2: colour=0x7f1010af; break;
        case 3: colour=0x7f1010af; break;
        }
        vec_copy_unless_flag(&flame_velocity,&flame_velocity);
        life=rand_int(8,17);
        puff=particle_spawn_fire_puff(&bullet->position,&flame_velocity,colour,255,life,0,-1,-1,0,94500.0f);
        if (puff) {
            ((N60BulletDrawPuff *)puff)->unk_2C=0.002400000113993883f;
            puff[2]=particle_type_textures.id[0];
        }
    }
}
/* localdecomp:end func_L01_0035D358 */

/* localdecomp:start func_L01_0035D738 */


extern struct Pad *hero_pad;
extern u8 agents_weapon_row[];
extern struct WeaponRow weapon_table_l01[];
extern f32 D_L01_002F4D7C[];
extern s32 agents_out_count;

extern void moby_point_position(void *, s32, void *);
extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 timer_tick(void *);
extern s32 ammo_get(s32 item);
extern void hero_fire_anim(s32);
extern void moby_play_sound(s32, s32, void *);
extern s32 ammo_use(s32, s32);
extern s32 agent_slot_free(void);
extern u8 *agent_spawn(void *, void *);
extern u8 hero_position[];
extern void vec_set_length(void *, void *, f32);
extern struct Moby *agent_pod_spawn(vu0_q *pos, vu0_q *velocity);
extern void hero_fire_stop(void);
extern void agents_marker_draw(struct Moby *glove);
extern void draw_callback_add(void *, void *);

/* The Agents of Doom glove's update. */
void agents_glove_update(struct Moby *glove)
{
    struct AgentsGloveVars *vars = glove->pvar;
    f32 muzzle_and_velocity[8];
    f32 *velocity;
    f32 speed;
    s32 can_throw;
    s32 level;
    s32 i;
    struct Moby *pod;

    moby_point_position(glove, 0, &muzzle_and_velocity[0]);
    velocity = &muzzle_and_velocity[4];
    speed = 4.5f;
    if (hero.look_cam_mode == 2) {
        speed = 11.0f;
    }
    lob_velocity(velocity, &muzzle_and_velocity[0], 0, 0, 1.5f, speed, 0.3f, 0.0044f);
    can_throw = 1;
    vars->unk_24 = throw_landing_find(0.0044f, &muzzle_and_velocity[0], velocity, vars, vars->unk_10, glove, 0, (s32)(vars->unk_2C));
    if (hero.state == 0x1D) {
        if (timer_tick(&hero.aim_fire_delay) == 0) {
            can_throw = 0;
        }
    } else {
        hero.aim_fire_delay = 0x21;
    }
    level = (weapon_table_l01 + agents_weapon_row[0])->level;
    if (glove->in_view != 0) {
        D_L01_002F4D7C[0] = 0.1f;
    }
    timer_tick(&vars->delay);
    switch (glove->state) {
    case 0:
        glove->state = 1;
        vars->armed = 1;
        vars->unk_24 = 0;
    case 1:
        if (((hero_pad->pressed & hero.item_slots[0].fire_button) ||
             ((hero_pad->pressed & 8) && hero.state == 0x1D)) &&
            hero.no_firing == 0 && can_throw && vars->armed != 0 && agents_out_count < 8 && vars->delay == 0) {
            if (ammo_get(-1)) {
                hero_fire_anim(-1);
                glove->state = 2;
                vars->timer = 0x11;
                vars->delay = 0x25;
            } else {
                moby_play_sound(0, 0, glove);
            }
        } else if (!ammo_get(-1) || agents_out_count >= 8) {
            if (hero_pad->pressed & hero.item_slots[0].fire_button) {
                moby_play_sound(0, 0, glove);
            }
        }
        break;
    case 2:
        if (timer_tick(&vars->timer)) {
            ammo_use(-1, 1);
            if (level >= 3 && agent_slot_free()) {
                for (i = 3; i >= 0; i--) {
                    if (agent_slot_free()) {
                        agent_spawn(glove, hero_position);
                        agents_out_count++;
                    }
                }
                hero_fire_stop();
                glove->state = 3;
                vars->timer = 8;
            } else {
                if (vec_length(velocity) > 0.40000003576278687f) {
                    vec_set_length(velocity, velocity, 0.40000003576278687f);
                }
                pod = agent_pod_spawn((vu0_q *)&muzzle_and_velocity[0], (vu0_q *)velocity);
                pod->parent = glove;
                hero_fire_stop();
                glove->state = 3;
                vars->timer = 8;
            }
        }
        break;
    case 3:
        if (timer_tick(&vars->timer)) {
            glove->state = 1;
        }
        break;
    }
    draw_callback_add(agents_marker_draw, glove);
}
/* localdecomp:end func_L01_0035D738 */

/* localdecomp:start func_L01_0035DAF0 */
typedef struct {
    u8 pad0[0x10];
    f32 normal[4];  /* 0x10: the surface where the throw lands */
    s32 aiming;     /* 0x20 */
    s32 active;     /* 0x24: the glove is in his hand */
    s32 can_go;     /* 0x28: flat ground agents can walk */
    s32 material;   /* 0x2C: what the throw lands on */
} AgentsGloveVars;

typedef struct {
    u8 rgba[2][4];
} AgentsMarkerColours;

extern AgentsMarkerColours agents_marker_red_colours[];
extern void gravity_up(u8 *point, f32 *up);
extern s32 material_class(s32 material);
extern f32 vec3_dot(void *a, void *b);
extern void landing_marker_draw(void *vars, f32 *pos, AgentsMarkerColours *colours, s32 a3, f32 scale);

/*
 * The Agents of Doom glove's landing marker while it aims (textures 17 and 18), red (0x7F, 0x10,
 * 0x10 / 0xAF, 0, 0) where agents can't go.
 */
void agents_marker_draw(struct Moby *glove)
{
    AgentsGloveVars *vars;
    f32 up[4];
    AgentsMarkerColours red;

    RETURN_IF_REMOVED(glove);
    vars = glove->pvar;

    gravity_up(&glove->position, up);
    /* under 8 agents out */
    if (agents_out_count < 8) {
        if (vars->material != 0) {
            /* not on a liquid or class-1 material */
            if ((u32)(material_class(vars->material) - 1) < 2) {
                vars->can_go = 0;
            } else if (vars->active == 0 || vec3_dot(vars->normal, up) <= 0.9f) {
                /* a normal's height of 0.9 or less is a slope too steep */
                vars->can_go = 0;
            } else {
                vars->can_go = 1;
            }
        }
        red = agents_marker_red_colours[0];
        if (vars->active != 0 && ammo_get(-1) != 0) {
            if (vars->can_go != 0) {
                landing_marker_draw(vars, vars->normal, 0, 0, 1.0f);
            } else {
                landing_marker_draw(vars, vars->normal, &red, 0, 1.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_0035DAF0 */

/* localdecomp:start func_L01_0035DC18 */

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ s32 parent;
} N60BulletDrawAgent;

__asm__(".extern D_L01_001DD6E8, 4");
/* Updates an Agents of Doom pod: tumbles and flies it (state 0), lets out up to four agents
   beside it, along the hero's forward and side axes, while fewer than eight are out (state 2),
   then removes it (state 1). */
void agent_pod_update(struct Moby *pod) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern f32 angle_add(f32, f32);
    extern void agent_pod_flight(struct Moby *);
    extern void agent_pod_open(struct Moby *);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern u8 *agent_spawn(void *, void *);
    extern void moby_set_state(void *, s32, s32);
    vu0_q position;
    N60BulletDrawAgent *agent;
    struct Hero *ratchet;
    if (hero_ground_carry_check()) vec_copy_unless_flag(&pod->position,&pod->position);
    switch (pod->state) {
    case 0:
        pod->rotation.x = angle_add(pod->rotation.x,0.08377581089735031f);
        pod->rotation.y = angle_add(pod->rotation.y,0.22689281404018402f);
        agent_pod_flight(pod);
        break;
    case 2:
        if (agents_out_count >= 8) goto finished;
        ratchet = &hero;
        position = *(vu0_q *)&ratchet->body_moby->matrix[0];
        vec_set_length(&position,&position,rand_range(0.25f,0.75f));
        vec_add_ba(&position, &pod->position, &position);
        agent = agent_spawn(pod,&position);
        if (agent) agent->parent = (s32)pod->parent;
        agents_out_count++;
        if (agents_out_count >= 8) goto finished;
        position = *(vu0_q *)&ratchet->body_moby->matrix[0];
        vec_set_length(&position,&position,-rand_range(0.25f,0.75f));
        vec_add_ba(&position, &pod->position, &position);
        agent = agent_spawn(pod,&position);
        if (agent) agent->parent = (s32)pod->parent;
        agents_out_count++;
        if (agents_out_count >= 8) goto finished;
        position = *(vu0_q *)&ratchet->body_moby->matrix[1];
        vec_set_length(&position,&position,rand_range(0.25f,0.75f));
        vec_add_ba(&position, &pod->position, &position);
        agent = agent_spawn(pod,&position);
        if (agent) agent->parent = (s32)pod->parent;
        agents_out_count++;
        if (agents_out_count >= 8) goto finished;
        position = *(vu0_q *)&ratchet->body_moby->matrix[1];
        vec_set_length(&position,&position,-rand_range(0.25f,0.75f));
        vec_add_ba(&position, &pod->position, &position);
        agent = agent_spawn(pod,&position);
        if (agent) agent->parent = (s32)pod->parent;
        agents_out_count++;
finished:
        moby_set_state(pod,1,-1);
        break;
    case 1:
        agent_pod_open(pod);
        break;
    }
}
/* localdecomp:end func_L01_0035DC18 */

/* localdecomp:start func_L01_0035DEC8 */

extern f32 rand_range(f32 low, f32 high);
extern void moby_update_bounds(struct Moby *moby);
extern void agent_pod_list_add(struct Moby *pod);

/*
 * The Agents of Doom's pod (class 0x1853) at pos with velocity, turned at random, letting its
 * agents out after 250 frames (the US's 300).
 */
struct Moby *agent_pod_spawn(vu0_q *pos, vu0_q *velocity)
{
    struct Moby *pod = moby_spawn(0x1853, 0x80);
    struct AgentPodVars *vars;

    if (pod != 0) {
        pod->update_dist = 0xFF;
        pod->draw_dist = 0x1FF;
        pod->in_view = 1;
        pod->state = 0;
        vars = pod->pvar;
        *(vu0_q *)&pod->position = *pos;
        *(vu0_q *)&vars->velocity = *velocity;
        vars->landed = 0;
        vars->bounces = 25;
        vars->countdown = 250;
        /* any turn, -pi to pi, about each axis */
        pod->rotation.x = rand_range(-3.1415927f, 3.1415927f);
        pod->rotation.y = rand_range(-3.1415927f, 3.1415927f);
        pod->rotation.z = rand_range(-3.1415927f, 3.1415927f);
        *(s32 *)&pod->rotation.w = 0;
        /* 1.2 x its class's scale */
        pod->scale = pod->pclass->scale * 1.2f;
        moby_update_bounds(pod);
        vars->shadow = projectile_curve_acquire(pod, 0, 1.0f, 1.0f, 1.0f);
        vars->sound = 0x3A;
        agent_pod_list_add(pod);
    }
    return pod;
}
/* localdecomp:end func_L01_0035DEC8 */

/* localdecomp:start func_L01_0035E010 */
extern struct CollResult coll_result;

/* Flies an Agents of Doom pod for one frame. Landing in a liquid splashes and ends it; hitting
   something, running out of time or nearly stopping makes it let its agents out. */
void agent_pod_flight(struct Moby *pod)
{
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern u32 collision_hit_material(void);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern void particle_spawn_falling(void *, void *, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern s32 timer_tick(void *);
    extern f32 vec_length(void *);
    vu0_v4 previous_position, splash_position, velocity;
    vu0_v4 *velocity_ptr;
    struct AgentPodVars *vars;
    u8 *particle;
    u32 material;
    s32 i, life, kind;
    f32 angle, speed;
    previous_position = pod->position;
    vars = pod->pvar;
    projectile_curve_update(vars->shadow, vars, 0);
    projectile_gravity(&pod->position, vars, 0.0044f);
    vec_add_ab(&pod->position, vars, &pod->position);
    if (coll_sphere_push(&pod->position, 16, pod, 0.1f)) {
        material = collision_hit_material();
        if (material < 2 || material == 11) {
            qzero(vars);
            vars->landed = 1;
            vars->velocity.z = -0.030000001192092896f;
            splash_position.x = pod->position.x;
            splash_position.y = pod->position.y;
            splash_position.z = coll_result.pos.z;
            particle = fx_ring_spawn_level(&splash_position, 3, 2.0f, 1.025f);
            if (particle) particle[0x23] = 0x70;
            velocity_ptr = &velocity;
            for (i = 0; i < 16; i++) {
                angle = rand_angle();
                speed = rand_range(0.0f, 0.06000000238418579f);
                velocity.x = fast_cos(angle) * speed;
                velocity.y = fast_sin(angle) * speed;
                velocity.z = rand_range(0.06000000238418579f, 0.1300000101327896f);
                life = rand_int(90, 120);
                kind = rand_below(2);
                particle_spawn_falling(&splash_position, velocity_ptr, kind, life);
            }
            moby_set_state(pod, 1, -1);
        } else if (coll_result.surface > 0) {
            moby_set_state(pod, 2, -1);
        }
    } else if (coll_line(&previous_position, &pod->position, 16, pod, 0)) {
        if (collision_hit_material() == 0 && vars->velocity.z < 0.0f) {
            qzero(vars);
            vars->landed = 1;
            vars->velocity.z = -0.030000001192092896f;
            splash_position.x = pod->position.x;
            splash_position.y = pod->position.y;
            splash_position.z = coll_result.pos.z;
            particle = fx_ring_spawn_level(&splash_position, 3, 2.0f, 1.025f);
            if (particle) particle[0x23] = 0x70;
            velocity_ptr = &velocity;
            for (i = 0; i < 16; i++) {
                angle = rand_angle();
                speed = rand_range(0.0f, 0.06000000238418579f);
                velocity.x = fast_cos(angle) * speed;
                velocity.y = fast_sin(angle) * speed;
                velocity.z = rand_range(0.06000000238418579f, 0.1300000101327896f);
                life = rand_int(90, 120);
                kind = rand_below(2);
                particle_spawn_falling(&splash_position, velocity_ptr, kind, life);
            }
            moby_set_state(pod, 1, -1);
        }
        if (coll_result.surface > 0) moby_set_state(pod, 2, -1);
    }
    if (timer_tick(&vars->countdown) || vec_length(vars) < 0.010000000707805157f) {
        moby_set_state(pod, 2, -1);
    }
}
/* localdecomp:end func_L01_0035E010 */

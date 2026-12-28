#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "common.h"
#include "version.h"
#include "vu0.h"
#include "structs/weapons_types.h"
extern u8 zero_vector_us_l01[8];
extern s32 timer_tick_us(void *);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern u8 *particle_type_textures_us[];

/* localdecomp:start func_L01_00388920 */
#include "vu0.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u8 *sparkle_textures_us[];
/* Updates a Shock Cannon ray moby: moves its tail, draws the glow and random flame particles
   along the ray, and removes it when its life runs out or it leaves the world bounds (2 to 1021
   on each axis). */
void shock_cannon_ray_update_us(struct Moby *obj) {
    extern void gravity_direction_us(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(struct Moby *);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_below_us(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void shock_cannon_ray_draw(void *);
    extern void draw_callback_add(void (*)(void *), void *);
    extern f32 rand_range_us(f32, f32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    ShockRayWork w;
    struct ShockCannonRayVars *vars=obj->pvar;
    u8 *p;
    s32 spin, life, i;
    f32 t, angle, size;
    w.old=obj->position;
    gravity_direction_us(&obj->position,&w.normal,1);
    w.copy=obj->position;
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&obj->position,&obj->position);
        vec_copy_unless_flag(&vars->pos,&vars->pos);
        vec_copy_unless_flag(vars,vars);
    }
    if (obj->state==0) {
        vec_add_ab(&vars->pos, &vars->pos, &vars->velocity);
        if (timer_tick_us(vars->unk_38)) {
            moby_remove_us(obj);
            return;
        }
        vec_set_length_us(&w.center,&vars->velocity,-0.5f);
        vec_add_ab(&w.center, &obj->position, &w.center);
        spin=rand_below_us(255);
        hero_ground_carry_check();
        p=particle_spawn_flame(&w.center,zero_vector_us_l01,2,0x802020,spin,32,16,420000.0f,420000.0f,0.0f,2);
        if (p) p[2]=*sparkle_textures_us[0];
        spin=(spin+128)%255;
        p=particle_spawn_flame(&w.center,zero_vector_us_l01,2,0x802020,spin,32,16,420000.0f,420000.0f,0.0f,2);
        if (p) p[2]=*sparkle_textures_us[0];
        draw_callback_add(shock_cannon_ray_draw,obj);
        for (i = 0; i < 2; ++i) {
            u8 *first;
            u8 *second;
            t=rand_range_us(0.0f,1.0f);
            vec3_lerp_us(&w.spawn,vars,&w.center,t);
            spin=rand_below_us(255);
            angle=-BY_VERSION(vars->unk_60 * 180.0f / DEG_TO_RAD(180.0f), vars->unk_60 * 180.0f / DEG_TO_RAD(180.0f), vars->unk_60 * 57.295776f);
            t*=20.0f;
            t-=angle;
#ifndef VERSION_KR
            angle*=0.01f;
#endif
            life=t;
            size=1.8f-BY_VERSION(angle*5.0f, angle*5.0f, angle*0.01f*5.0f);
            if (life>=10) life=9;
            else if (life<2) life=2;
            w.spawn.x+=rand_range_signed_us(0.0f,0.04f);
            w.spawn.y+=rand_range_signed_us(0.0f,0.04f);
            w.spawn.z+=rand_range_signed_us(0.0f,0.04f);
            first=particle_spawn_flame(&w.spawn,&vars->velocity,life,0x808080,spin,48,0,size*210000.0f,size*0.2f*210000.0f,0.0f,2);
            if (first) first[2]=particle_type_textures_us[91][1];
            size*=0.5f;
            second=particle_spawn_flame(&w.spawn,&vars->velocity,life,0x808080,spin,48,0,size*210000.0f,size*0.2f*210000.0f,0.0f,2);
            if (second) second[2]=particle_type_textures_us[91][1];
        }
    }
    if (obj->position.x<2.0f || obj->position.x>1021.0f ||
        obj->position.y<2.0f || obj->position.y>1021.0f ||
        obj->position.z<2.0f || obj->position.z>1021.0f) moby_remove_us(obj);
}
/* localdecomp:end func_L01_00388920 */

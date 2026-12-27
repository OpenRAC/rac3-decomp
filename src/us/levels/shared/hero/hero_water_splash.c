#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/*
 * NTSC-U version of `hero_water_splash` in src/levels/shared/hero/hero_damage_flash.c. Constants
 * changed from PAL to NTSC-U: 0.06 -> 0.05; 0.16 -> 0.133333.
 */
extern struct Hero hero_us;
extern f32 fast_sin_us(f32);
extern s32 rand_int_us(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"
extern f32 fast_cos_us(f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern void particle_spawn_falling_us(f32 *, f32 *, s32, s32);

/* localdecomp:start func_L01_004E20F0 */
/* Water splash around the hero: optionally a ring at the water height, then ripples within 0.3 u
   of him and drops thrown upward at random angles. */
void hero_water_splash_us(s32 first, s32 second, s32 flash) {
    extern void fx_ring_spawn_level(void *, s32, f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 rand_below_us(s32);
    extern s32 rand_int_us(s32, s32);
    extern void particle_spawn_ripple(f32 *, f32 *, s32, f32, f32);
    extern void particle_spawn_falling_us(f32 *, f32 *, s32, s32);
    f32 v[4] __attribute__((aligned(16)));
    vu0_v4 position;
    f32 angle, radius, random;
    s32 kind, life;
    s32 n;
    if(flash) {
        f32 *p=&hero_us.pos.x;
        *(vu0_q *)v=*(vu0_q *)p;
        v[2]=p[0x2D0/4];
        fx_ring_spawn_level(v,3,2.25f,1.025f);
    }
    if(first>0) {
        struct Hero *h=(struct Hero *)&hero_us;
        do {
            v[0]=h->pos.x+rand_range_us(-0.3f,0.3f);
            v[1]=h->pos.y+rand_range_us(-0.3f,0.3f);
            v[2]=h->water_height;
            random=rand_range_us(0.3f,0.6f);
            particle_spawn_ripple(v,&h->water_height,-1,random,5250.0f);
            first--;
        } while(first);
    }
    {
        for(n=0;n<second;n++) {
            struct Hero *h=(struct Hero *)&hero_us;
            angle=rand_angle_us();
            radius=rand_range_us(0.0f,0.0500000045f);
            v[0]=fast_cos_us(angle)*radius;
            v[1]=fast_sin_us(angle)*radius;
            v[2]=rand_range_us(0.0500000045f,0.13333334f);
            position.x=h->pos.x+v[0]*8.0f;
            position.y=h->pos.y+v[0]*8.0f;
            position.z=h->water_height-rand_range_us(0.0f,0.2f);
            kind=rand_below_us(2);
            life=rand_int_us(90,120);
            particle_spawn_falling_us((f32 *)&position,v,kind,life);
        }
    }
}
/* localdecomp:end func_L01_004E20F0 */

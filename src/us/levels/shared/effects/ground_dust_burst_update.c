#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003D6138 */
__asm__(".extern D_L01_001DF4E4, 4");
extern s32 explosion_first_phase_frames_60hz_us;
extern s32 explosion_second_phase_frames_60hz_us;
extern s32 explosion_debris_chance_us;
extern s32 D_L01_001DF4BC_003D6138;
extern s32 explosion_ring_tint_red_us;
extern s32 explosion_ring_tint_green_us;
extern s32 explosion_ring_tint_blue_us;
extern f32 explosion_point_smoke_speed_us;
extern f32 explosion_point_smoke_start_size_us;
extern f32 explosion_point_smoke_end_size_us;
extern f32 D_L01_001DF4B4_003D6138;
extern f32 D_L01_001DF4B8_003D6138;
extern f32 D_L01_001DF4C0_003D6138;
extern f32 explosion_center_smoke_start_size_us;
extern f32 explosion_center_smoke_end_size_us;
extern f32 explosion_center_smoke_speed_spread_us;
extern f32 explosion_ring_scale_min_us;
extern f32 explosion_ring_scale_max_us;
extern f32 explosion_ring_grow_us;
extern u8 explosion_ring_fade_us;
__asm__(".extern D_L01_001DF49C, 4");
__asm__(".extern D_L01_001DF4A0, 4");
__asm__(".extern D_L01_001DF4A4, 4");
__asm__(".extern D_L01_001DF4A8, 4");
__asm__(".extern D_L01_001DF4AC, 4");
__asm__(".extern D_L01_001DF4B0, 4");
__asm__(".extern D_L01_001DF4B4_003D6138, 4");
__asm__(".extern D_L01_001DF4B8_003D6138, 4");
__asm__(".extern D_L01_001DF4BC_003D6138, 4");
__asm__(".extern D_L01_001DF4C0_003D6138, 4");
__asm__(".extern D_L01_001DF4C4, 4");
__asm__(".extern D_L01_001DF4C8, 4");
__asm__(".extern D_L01_001DF4CC, 4");
__asm__(".extern D_L01_001DF4D0, 4");
__asm__(".extern D_L01_001DF4D4, 4");
__asm__(".extern D_L01_001DF4D8, 4");
__asm__(".extern D_L01_001DF4DC, 1");
/* Updates the explosion: places its points and the flash, then for a while throws sparks, debris
   and fire from the points, then bursts fire from the center (with a ring at the start), and
   finally removes itself. */
void debris_explosion_update_us(struct Moby *m) {
    extern void explosion_place_points(struct Moby *);
    extern void explosion_spawn_us(void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32);
    extern void moby_set_state(struct Moby *,int,int);
    extern s32 func_L01_00440848_003D6138(s32);
    extern void explosion_spark_sprites_spawn_us(struct Moby *,void *);
    extern void explosion_smoke_sprites_scatter(struct Moby *,vu0_v4 *,s32,s32,s32,vu0_v4 *,f32,f32,f32,f32,f32,f32,f32);
    extern s32 timer_tick_us(void *);
    extern void vec3_cross_us(void *,void *,void *);
    extern void matrix_to_angles_us(void *,void *);
    extern f32 func_L01_004408C0_003D6138(f32,f32);
    extern u8 *fx_ring_spawn(void *,void *,f32,f32,s32);
    extern void moby_set_colour(void *,s32,s32,s32);
    extern void moby_remove_us(struct Moby *);
    struct ExplosionVars *p = m->pvar;

    vu0_q a[4],e;
    u8 *timer;

    u8 *obj;
    switch (m->state) {
    case 0:
        explosion_place_points(m);
        if (!(p->unk_B4&0x40))
            explosion_spawn_us(&m->position,0,2,0,5,0,0,2,0,1,0,0,0,0,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0,0.45f,0.0f,0.0f,2.0f);
        moby_set_state(m,1,-1);
        p->timer=(explosion_first_phase_frames_60hz_us);
        break;
    case 1: {
        s32 j;
        u8 *q;
        f32 rate,scale;
        j=0;
        timer=&p->timer;
        q=p->point;
        for(;j<8;j++,q+=0x10) {
            if(j<3 && !func_L01_00440848_003D6138(explosion_debris_chance_us)) {
                if(!(p->unk_B4&0x40) || !func_L01_00440848_003D6138(2)) {
                    explosion_spark_sprites_spawn_us(m,q);
                    explosion_debris_chunk_throw_us(m,q);
                }
            }
            rate=explosion_point_smoke_end_size_us;
            scale=2.0f;
            if(p->own_gravity) { rate*=0.7f;scale=0.5f; }
            if(!(p->unk_B4&8) && !func_L01_00440848_003D6138(2)) {
                explosion_smoke_sprites_scatter(m,(vu0_v4 *)q,p->life_AC,2,3,(vu0_v4 *)p,explosion_point_smoke_speed_us,explosion_point_smoke_start_size_us,rate,scale,0.8f,p->unk_A8*D_L01_001DF4B8_003D6138,D_L01_001DF4B4_003D6138);
            }
        }
        if(timer_tick_us(timer)) {
            moby_set_state(m,2,-1);
            p->timer=(explosion_second_phase_frames_60hz_us);
        }
        break;
    }
    case 2: {
        s32 i;
        u8 *q;
        u8 *other;
        f32 rate;
        u8 *pos;
        if(p->timer>(explosion_second_phase_frames_60hz_us)-4) {
            q=(u8 *)&a[0];
            pos=&m->position;

            a[2]=*(vu0_q *)&p->direction;
            a[0]=*(vu0_q *)&p->unk_10;
            vec3_cross_us(&a[1],q,&a[2]);
            other=(u8 *)&e;
            qzero(&a[3]);
            matrix_to_angles_us(q,other);
            rate=func_L01_004408C0_003D6138(explosion_ring_scale_min_us,explosion_ring_scale_max_us);
            obj=fx_ring_spawn(pos,other,rate*p->unk_B8,explosion_ring_grow_us,explosion_ring_fade_us);
            if(obj)moby_set_colour(obj,explosion_ring_tint_red_us,explosion_ring_tint_green_us,explosion_ring_tint_blue_us);
        }
        rate=explosion_center_smoke_end_size_us;
        if(p->own_gravity)rate*=1.35f;
        timer=&p->timer;
        for(i=7;i>=0;i--) {
            if(!func_L01_00440848_003D6138(D_L01_001DF4BC_003D6138)) {
                if(func_L01_00440848_003D6138(2))
                    explosion_smoke_sprites_scatter(m,&m->position,p->life_AE,2,3,(vu0_v4 *)p,D_L01_001DF4C0_003D6138,explosion_center_smoke_start_size_us,rate,0.25f,p->height,p->unk_A8,explosion_center_smoke_speed_spread_us);
                else
                    explosion_smoke_sprites_scatter(m,&m->position,p->life_AE,2,3,(vu0_v4 *)p,D_L01_001DF4C0_003D6138,explosion_center_smoke_start_size_us,rate,0.5f,p->height*0.75f,p->unk_A8,explosion_center_smoke_speed_spread_us);
            }
        }
        if(timer_tick_us(timer))moby_set_state(m,4,-1);
        break;
    }
    case 3: break;
    case 4: moby_remove_us(m);break;
    }
}
/* localdecomp:end func_L01_003D6138 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_camera.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern s32 rand_below_us(s32);
#include "vu0.h"
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L01_003D5778 */
#include "vu0.h"
extern u8 *D_L01_00221118_003D5778[];
/* Spawns `count` spinning sprites of color kind `mode` at a position, moving along a direction
   with random extra speed. About one in three is a smaller, faint dark one (kind 4). */
void explosion_smoke_sprites_spawn_us(struct Moby *m,void *parent,s32 kind,s32 count,s32 mode,vu0_v4 *direction,f32 speed,f32 lo,f32 hi,f32 rotation,f32 spread) {
    extern s32 rand_below_us(s32);
    extern s32 rand_int_us(s32,s32);
    extern f32 rand_range_us(f32,f32);
    extern void vec_set_length_us(vu0_v4 *,vu0_v4 *,f32);
    extern void vec_scale_us(void *,void *,f32);
    extern void explosion_smoke_colors_get(s32 *,u32 *,u32 *,s32 *);
    extern u8 *particle_spawn_spinning_sprite(void *,void *,s32,s32,s32,s32,f32,f32,f32,s32);
    vu0_v4 velocity,axis,temp;
    s32 color1,color2,unused;
    s32 alpha=127;
    s32 cheap;
    s32 color;
    struct ExplosionVars *p=m->pvar;
    s32 mask=p->mask;
    cheap=rand_below_us(3)==0;
    if(cheap) {mode=4;lo*=0.7f;hi*=0.7f;alpha=48;}
    explosion_smoke_colors_get(&mode,&color1,&color2,&unused);
    if(p->own_gravity==0) vec_set_length_us(&velocity,direction,speed*0.0166666675f);
    else {rotation=0.0f;qzero(&velocity);}
    *(vu0_q *)&axis=0;
    axis.x=1.0f;
    if(count>0) do {
        u8 *particle;
        if(p->own_gravity==0) {
            vec_scale_us(&temp,&axis,rand_range_us(0.2f,spread)*0.0166666675f);
            vec_add_ab(&velocity,&temp,&velocity);
        }
        color=rand_below_us(2)?color2:color1;
        if(cheap) color|=alpha<<24;
        else color|=p->unk_BC<<24;
        if(m->state==2) mask=0;
        particle=particle_spawn_spinning_sprite(parent,&velocity,kind,rand_int_us(-2,2),color,color&((mask<<24)|0xFFFFFF),lo*p->unk_B8*210000.0f,hi*p->unk_B8*210000.0f,rotation,0);
        if(particle) {
            particle[2]=cheap?D_L01_00221118_003D5778[0x61][4]:D_L01_00221118_003D5778[4][0];
            particle[3]=68;
        }
        --count;
    } while(count);
}
/* localdecomp:end func_L01_003D5778 */

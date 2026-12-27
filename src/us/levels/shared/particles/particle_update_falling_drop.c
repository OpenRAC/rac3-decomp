#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_update_falling_drop` in
 * src/levels/shared/particles/particle_update_fire_puff.c. Constants changed from PAL to NTSC-U: 5
 * -> 6; 75 -> 90; 125 -> 150.
 */
#include "vu0.h"
#include "structs/particles_types.h"
extern f32 frame_load_ratio_l01_us;

/* localdecomp:start func_L01_00462718 */
extern DropGravityTable D_L01_001D7F00_00462718;
extern vu0_v4 D_L01_001E2A40_00462718;
__asm__(".extern D_L01_001DFBCC,4");
/* Updates a type-0x10 falling drop: lerps its color, fades it out near the camera and lets it
   fall. It is freed when its life ends or it drops below its floor height; a kind-1 drop then
   throws a kind-3 drop as a splash. */
void particle_update_falling_drop_us(Particle *particle)
{
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern s32 func_L01_00444338_00462718(s32,s32,f32);
    extern f32 vec_distance_us(void *,void *);
    extern f32 rand_range_us(f32,f32);
    extern s32 rand_int_us(s32,s32);
    extern u8 *particle_spawn_falling_drop(vu0_q *,vu0_q *,s32,s32,f32,s32,s32);
    struct { vu0_q pos; DropGravityTable gravity; } temp;
    FallingDropData *data=&particle->data.falling_drop;
    s32 alpha,color,end;
    f32 distance,size;
    temp.gravity=D_L01_001D7F00_00462718;
    if(data->kind==3 && frame_load_ratio_l01_us>0.95f) timer_tick_short_us(&particle->timer);
    if(timer_tick_short_us(&particle->timer)) goto destroy;
    particle->color=func_L01_00444338_00462718(data->end_color,data->start_color,(f32)particle->timer/(f32)data->total_life);
    alpha=particle->color>>24;
    distance=vec_distance_us(&particle->position,&D_L01_001E2A40_00462718);
    if(particle->timer<6) alpha=alpha*particle->timer/6;
    if(distance<4.0f) goto destroy;
    if(distance<8.0f) alpha=(s32)((f32)alpha*(distance-4.0f)*0.25f);
    particle->color=(alpha<<24)|(particle->color&0xffffff);
    vec_add_ab(&particle->position,&particle->position,&data->velocity);
    data->velocity.z-=temp.gravity.f[data->kind];
    temp.pos=*(vu0_q *)&particle->position;
    if(particle->position.z<data->velocity.w) {
        if(data->kind==1) {
            color=func_L01_00444338_00462718(0x7f000000,0x7f182030,rand_range_us(0.25f,1.0f));
            end=func_L01_00444338_00462718(0,0x5f5f5f,rand_range_us(0.5f,1.0f));
            data->velocity.z=0.0f;
            size=rand_range_us(200000.0f,300000.0f);
            { s32 life=rand_int_us(90,150);
            particle_spawn_falling_drop(&particle->position,&data->velocity,color,end,size,life,3); }
        }
        goto destroy;
    }
    goto moved;
destroy:
    particle_free_us(particle);
    goto done;
moved:
    particle->spin++;
done:;
}
/* localdecomp:end func_L01_00462718 */

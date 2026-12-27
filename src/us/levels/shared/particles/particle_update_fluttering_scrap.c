#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_00471390 */
#include "vu0.h"
extern u8 hero_position_us[];
extern s32 D_L01_001DFBC0_00471390;
extern f32 game_camera_us[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x170];
    /* 0x170 */ f32 unk_170;
} ParticleUpdateFlutteringScrapData;


/* Update of particle type 0x79: drifts with drag and gravity, is pushed aside when the moving
   hero is within 1.05 units, and every tenth frame gets a small push along a wandering direction.
   Fades out in the second half of its life. */
void particle_update_fluttering_scrap_us(Particle *particle)
{
    extern void vec_copy_unless_flag(void *,void *);
    extern void vec_scale_us(void *,void *,f32);
    extern f32 vec_distance_us(void *,void *);
    extern f32 rand_range_us(f32,f32);
    extern void vec_set_length_us(void *,void *,f32);
    extern f32 angle_add_us(f32,f32);
    extern f32 fast_sin_us(f32);
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(Particle *);
    vu0_v4 delta,hero;
    SwayingData *data=&particle->data.swaying;
    vu0_v4 *pos=&particle->position;
    ParticleUpdateFlutteringScrapData *h;
    vec_copy_unless_flag(pos,pos);
    vec_scale_us(&data->velocity,&data->velocity,0.9f);
    data->velocity.z-=data->velocity.w;
    vec_add_ba(pos, pos, &data->velocity);
    vec_copy_unless_flag(pos,pos);
    if(vec_distance_us(pos,hero_position_us)<1.05f) {
        h=hero_position_us-0x80;
        if(h->unk_170!=0.0f) {
            *(vu0_q *)&hero=*(vu0_q *)hero_position_us;
            vec_sub_ab((&delta), pos, (&hero));
            vec_set_length_us(&delta,&delta,h->unk_170*0.2f+rand_range_us(0.1f,2.0f)*0.0166666675f*0.15f);
            particle->spin+=(s32)((f32)data->spin*h->unk_170*0.5f);
            vec_add_ba(pos, pos, (&delta));
        }
    }
    if(D_L01_001DFBC0_00471390%10==0) {
        data->sway_phase=angle_add_us(data->sway_phase,1.0f);
        { f32 k=fast_sin_us(data->sway_phase)*0.0075f;
        vec_set_length_us(&delta,game_camera_us,k); }
        vec_add_ab(&data->velocity, &data->velocity, (&delta));
    }
    if(particle->timer<data->fade_frames)
        particle->color=((s32)((f32)particle->timer/(f32)data->fade_frames*128.0f)<<24)|0x204040;
    else {
        particle->color=0x4f204040;
    }
    particle->spin+=data->spin;
    if(timer_tick_short_us(&particle->timer)) particle_free_us(particle);
}
/* localdecomp:end func_L01_00471390 */

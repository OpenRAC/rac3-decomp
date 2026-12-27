#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_004725A0 */
#include "vu0.h"
extern s32 level_custom_gravity_us;
/* Update of particle type 0x7F, the spinning sprite: blends its color, moves under gravity
   (straight down, or away from the level's up where it varies), spins and grows. Freed when the
   timer ends. */
void particle_update_spinning_sprite_us(Particle *particle)
{
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(Particle *);
    extern s32 colour_lerp_us(s32,s32,f32);
    extern void vec_copy_unless_flag(void *,void *);
    extern void gravity_up(void *,void *);
    extern void vec_set_length_us(void *,void *,f32);
    SpinningSpriteData *data;
    vu0_v4 *pos;
    vu0_v4 v;
    if (timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
        return;
    }
    data=&particle->data.spinning_sprite;
    pos=&particle->position;
    particle->color=colour_lerp_us(data->end_color,data->start_color,(f32)particle->timer*data->velocity.w);
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    vec_copy_unless_flag(pos,pos);
    if (!level_custom_gravity_us) {
        data->velocity.z-=(f32)data->gravity*0.0078125f*0.000277777785f;
    } else {
        gravity_up(pos,&v);
        vec_set_length_us(&v,&v,-((f32)data->gravity*0.0078125f*0.000277777785f));
        vec_add_ab(&particle->position, &particle->position, &v);
    }
    particle->spin+=data->spin;
    particle->size+=data->size_step;
}
/* localdecomp:end func_L01_004725A0 */

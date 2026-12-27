#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
extern s32 timer_tick_short_us(s16 *);

/* localdecomp:start func_L01_00464C98 */
__asm__(".extern D_L01_001D7F14_00464C98, 4");
__asm__(".extern D_L01_001D7F18_00464C98, 4");
extern f32 D_L01_001D7F14_00464C98 __attribute__((section(".sdata")));
extern f32 D_L01_001D7F18_00464C98 __attribute__((section(".sdata")));
/* Updates a streak being drawn into a moby: pulls both of its ends toward the moby's position and
   frees it when the ends meet, the head arrives, its life ends or the moby is gone. */
void particle_update_absorbed_streak_us(Particle *particle) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec_distance_us(void *, void *);
    vu0_v4 v[2], temp;
    u8 *pos, *old;
    if (!particle->data.absorbed_streak.moby || particle->data.absorbed_streak.moby->state == 254 || particle->data.absorbed_streak.moby->state == 253 || timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
        return;
    }
    vec_sub_ba(&temp, &particle->data.absorbed_streak.moby->position, &particle->position);
    pos=&particle->position;
    old=&particle->data.absorbed_streak.tail;
    v[0]=v[1]=temp;
    vec_scale_us(v,v,D_L01_001D7F14_00464C98);
    vec_add_ab(&temp,v,&particle->data.absorbed_streak.moby->position);
    particle->position=v[1]=temp;
    vec_sub_ba(&temp,&particle->data.absorbed_streak.moby->position,&particle->data.absorbed_streak.tail);
    v[0]=v[1]=temp;
    vec_scale_us(v,v,D_L01_001D7F18_00464C98);
    vec_add_ab(&temp,v,&particle->data.absorbed_streak.moby->position);
    particle->data.absorbed_streak.tail=v[1]=temp;
    if (vec_distance_us(pos,old)<0.1f || vec_distance_us(pos,&particle->data.absorbed_streak.moby->position)<1.0f) particle_free_us(particle);
}
/* localdecomp:end func_L01_00464C98 */

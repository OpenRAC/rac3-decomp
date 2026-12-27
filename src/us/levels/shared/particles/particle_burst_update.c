#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_0046D9F0 */
extern int timer_tick_short_us(s16 *);
extern void particle_free_us(void *);

/* Updates a particle: grows its scale, adds a drift vector to its position with VU0, rebuilds its
 * colour from the fade value, and frees it with particle_free when the short timer runs out. */
void particle_growing_drop_update_us(Particle *particle) {
    vu0_q v;
    GrowingDropData *data=&particle->data.growing_drop;
    data->growth_time+=0.001f;
    data->velocity.z-=0.003f;
    particle->size=data->growth_rate* data->growth_time*210000.0f;
    v=*(vu0_q *)&data->velocity;
    __asm__("lqc2 $vf2, %1; lqc2 $vf1, %2; vadd.xyz $vf1, $vf1, $vf2; sqc2 $vf1, %0" : "=m"(particle->position) : "m"(v), "m"(particle->position) : "vf1","vf2");
    particle->color=(particle->timer<<24)|0xFFD2D2;
    particle->spin+=data->spin;
    if(timer_tick_short_us(&particle->timer)) particle_free_us(particle);
}
/* localdecomp:end func_L01_0046D9F0 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern s32 timer_tick_short_us(s16 *);

/* localdecomp:start func_L01_00460FF0 */
void particle_blue_shift_update_us(Particle *particle)
{
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern void vec_scale_us(void *, void *, f32);
    BlueShiftData *data=&particle->data.blue_shift;
    data->alpha += -0.04f;
    if (data->alpha<=0.0f || timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
    } else {
        particle->size += 12000.0f;
        if (data->blue<0.225f) {
            data->blue += 0.0484f;
        }
        particle->color = (particle->color & 0xFFFF) |
            (((s32)(data->blue*255.0f) & 255)<<16) |
            ((s32)(data->alpha*255.0f)<<24);
        vec_add_ab(&particle->position,&particle->position,&particle->data.blue_shift.velocity);
        vec_scale_us(&data->velocity,&data->velocity,0.9f);
        particle->spin--;
    }
}
/* localdecomp:end func_L01_00460FF0 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L04_003544D0 */
extern s32 energy_bolt_head_color_us, energy_bolt_tail_color_us;
__asm__(".extern D_L04_001DD348, 4");
__asm__(".extern D_L04_001DD34C, 4");
extern u8 zero_vector_marcadia_us[] __attribute__((section(".sdata")));
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 vec_length_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void moby_play_sound_us(s32, s32, void *);


/* Fires an energy bolt (class 0xEA7) from a position with a velocity, turned to face along it;
   returns the moby, or 0. Spawns two sparkles and plays the class's sound 0 at the launch. */
struct Moby *energy_l04_bolt_spawn_us(EnergyL04BoltSpawnSource *source, vu0_v4 *velocity, vu0_v4 *position, s32 damage_flags, s32 skip_source, s32 arg5, s32 arg6, f32 size) {
    struct Moby *m = moby_spawn_us(0xEA7, 0x80);
    struct EnergyBoltVars *d;
    f32 radius, speed;
    s32 w0, w1;
    if (m) {
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        m->state = 0;
        d = m->pvar;
        m->light = source->light;
        m->position = *position;
        d->push = *velocity;
        d->damage = size;
        *(u8 * *)&d->source = source;
        d->unk_20 = 0.15f;
        m->mode_flags |= 0x208;
        d->damage_flags = damage_flags;
        d->skip_source = skip_source;
        d->unk_34 = arg5;
        speed = vec_length_us(velocity) * 0.8f;
        d->phase_step = speed;
        d->unk_38 = -speed;
        m->rotation.z = angle_add_us(fast_atan2_us(velocity->x, velocity->y), 1.5707963705062866f);
        m->rotation.x = -fast_atan2_us(vec_length_xy_us(velocity), velocity->z);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        m->mode_flags |= 0x100;
        m->opacity = 0x80;
        m->scale = 0.0725f;
        d->counter = 0;
        radius = rand_range_us(1.5f, 3.0f);
        w0 = energy_bolt_head_color_us;
        w1 = energy_bolt_tail_color_us;
        d->extra = arg6;
        d->unk_40 = w0;
        d->spin = 0x80803010;
        d->unk_44 = w1;
        particle_spawn_sparkle(&m->position, 15, radius * 0.3f, radius, 0x80803010, 0, 10, zero_vector_marcadia_us, 0.0f, 0);
        particle_spawn_sparkle(&m->position, 15, radius * 0.04f, radius * 0.4f, -1, 1, -10, zero_vector_marcadia_us, 0.0f, 0);
        moby_play_sound_us(0, 0, m);
    }
    return m;
}
/* localdecomp:end func_L04_003544D0 */

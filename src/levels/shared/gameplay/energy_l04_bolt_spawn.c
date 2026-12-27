#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L04_003553F0 */
extern s32 energy_bolt_head_color, energy_bolt_tail_color;
__asm__(".extern D_L04_001DD308, 4");
__asm__(".extern D_L04_001DD30C, 4");
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern struct Moby *moby_spawn(s32, s32);
extern f32 vec_length(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void moby_play_sound(s32, s32, void *);


/* Fires an energy bolt (class 0xEA7) from a position with a velocity, turned to face along it;
   returns the moby, or 0. Spawns two sparkles and plays the class's sound 0 at the launch. */
struct Moby *energy_l04_bolt_spawn(EnergyL04BoltSpawnSource *source, vu0_v4 *velocity, vu0_v4 *position, s32 damage_flags, s32 skip_source, s32 arg5, s32 extra, f32 damage) {
    struct Moby *moby = moby_spawn(0xEA7, 0x80);
    struct EnergyBoltVars *pvars;
    f32 flash_size, phase_step;
    s32 w0, w1;
    if (moby) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        pvars = moby->pvar;
        moby->light = source->light;
        moby->position = *position;
        pvars->push = *velocity;
        pvars->damage = damage;
        *(u8 * *)&pvars->source = source;
        pvars->unk_20 = 0.15f;
        moby->mode_flags |= 0x208;
        pvars->damage_flags = damage_flags;
        pvars->skip_source = skip_source;
        pvars->unk_34 = arg5;
        phase_step = vec_length(velocity) * 0.8f;
        pvars->phase_step = phase_step;
        pvars->unk_38 = -phase_step;
        moby->rotation.z = angle_add(fast_atan2(velocity->x, velocity->y), 1.5707963705062866f);
        moby->rotation.x = -fast_atan2(vec_length_xy(velocity), velocity->z);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        moby->mode_flags |= 0x100;
        moby->opacity = 0x80;
        moby->scale = 0.0725f;
        pvars->counter = 0;
        flash_size = rand_range(1.5f, 3.0f);
        w0 = energy_bolt_head_color;
        w1 = energy_bolt_tail_color;
        pvars->extra = extra;
        pvars->unk_40 = w0;
        pvars->spin = 0x80803010;
        pvars->unk_44 = w1;
        particle_spawn_sparkle(&moby->position, 12, flash_size * 0.3f, flash_size, 0x80803010, 0, 10, zero_vector, 0.0f, 0);
        particle_spawn_sparkle(&moby->position, 12, flash_size * 0.04f, flash_size * 0.4f, -1, 1, -10, zero_vector, 0.0f, 0);
        moby_play_sound(0, 0, moby);
    }
    return moby;
}
/* localdecomp:end func_L04_003553F0 */

/* localdecomp:start func_L04_00355678 */
extern void energy_bolt_draw_trail(void *, s32, s32, void *, f32);

/* Draw callback of an energy bolt: draws its trail at the moby's position in the two colors held
   in its pvars. */
void energy_bolt_draw(struct Moby *moby) {
    struct EnergyBolt2Vars *pvars = moby->pvar;
    energy_bolt_draw_trail(&moby->position, pvars->color_head, pvars->color_tail, moby, moby->scale * 90.0f);
}
/* localdecomp:end func_L04_00355678 */

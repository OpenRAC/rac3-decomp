#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L07_003B3340 */
extern u8 *flame_jet_texture_list_us __attribute__((section(".data")));
/* Emits one flame jet from arm side along its joint axis, sized by amount (0 to 1); at full
   strength it adds a second, short-lived one. */
void wheeled_boss_arm_flame_us(struct Moby *self, u8 side, f32 amount, u8 kind)
{
    extern void moby_joint_matrix_us(void *, s32, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_jitter_us(void *, f32);
    extern struct Particle *particle_spawn_damaging_flame(void *, void *, void *, f32, f32, f32, u32, s32, s32, s32, s32);
    vu0_v4 matrix[4];
    vu0_v4 position;
    vu0_v4 velocity;
    struct Particle *effect;
    moby_joint_matrix_us(self, side * 3 + 8, matrix);
    if (side == 1) vec_neg(matrix, matrix);
    vec_set_length_us(&position, matrix, 1.0f);
    vec_add_ab(&position, &matrix[3], &position);
    vec_set_length_us(&velocity, matrix, 0.3333333432674408f);
    vec_jitter_us(&velocity, 0.03333333507180214f);
    effect = particle_spawn_damaging_flame(self, &position, &velocity, self->position.z, 84000.0f, amount * 420000.0f,
        0x7F808080, (s32)(amount * 50.0f), 5, kind, 0);
    if (effect) effect->texture = flame_jet_texture_list_us[0];
    if (amount >= 1.0f) {
        vec_jitter_us(&position, 0.2f);
        effect = particle_spawn_damaging_flame(self, &position, &velocity, self->position.z, 84000.0f, 84000.0f,
            0x7F808080, 10, 0, 0, 0);
        if (effect) effect->texture = flame_jet_texture_list_us[0];
    }
}
/* localdecomp:end func_L07_003B3340 */

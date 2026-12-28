#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
extern u8 *particle_type_textures_us[];
#include "vu0.h"
extern vu0_v4 hero_gravity_down_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L01_003DC5B0 */
#include "vu0.h"
extern s32 D_L01_001DF580;
extern u8 *D_L01_001DF584;

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ f32 length;
} RynoMissileV2PuffsState;

__asm__(".extern D_L01_001DF580, 4");
__asm__(".extern D_L01_001DF584, 4");
/* Draws the missile's exhaust sparks: a string of them from previous_position to its current one,
   more the faster it flies. */
void ryno_missile_v2_puffs_us(struct Moby *self, vu0_q *source) {
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 random_next_us(void);
    extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 input;
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 step;
    f32 length;
    RynoMissileV2PuffsState *state;
    s32 count, i;
    *(vu0_q *)&input = *source;
    state = self->pvar;
    length = state->length;
    position = input;
    vec_sub_ab(&step, &self->position, &input);
    count = (s32)(length / 0.1f) / 4;
    vec_set_length_us(&step, &step, length / count);
    for (i = 0; i < count; i++) {
        s32 kind = (s32)rand_range_signed_us(1.0f, 3.0f);
        s32 life;
        s32 texture;
        f32 size;
        u32 color;
        struct Particle *particle;
        f32 r = rand_range_us(0.2f, 1.0f);
        vec_scale_us(&velocity, &hero_gravity_down_us, -(r * NTSC_FRAME_TIME));
        life = rand_int_us(20, 40);
        size = rand_range_us(200.0f, 1000.0f);
        if (random_next_us() & 2) { texture = 80; color = 0x204080; }
        else { texture = 80; color = 0x4080FF; }
        particle = particle_spawn_ember_us(&position, &velocity, (life), texture, color, kind, 21000.0f, size, 1.0f, 0.0f, 1.0f);
        vec_add_ab(&position, &position, &step);
        if (particle) {
            particle->texture = *(u8 *)(particle_type_textures_us[D_L01_001DF580] + (s32)D_L01_001DF584);
            particle->blend = texture == 64 ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_003DC5B0 */

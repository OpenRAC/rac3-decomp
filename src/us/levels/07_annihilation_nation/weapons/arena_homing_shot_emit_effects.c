#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/particle.h"

/* NTSC-U counterpart of PAL func_L07_003BF480. */
/* localdecomp:start func_L07_003BDB38 */
extern f32 D_U_001DE560[] __attribute__((section(".sdata")));
__asm__(".extern D_U_001DE560, 4");
extern s32 D_U_001DE550[] __attribute__((section(".sdata")));
__asm__(".extern D_U_001DE550, 4");
extern u8 particle_texture_lists_l07_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} ArenaHomingShotEmitEffectsBase;

/* Emits the shot's flight effects behind it: a flash effect moby, two sparks and, one frame in
   six, an extra sprite particle. */
void arena_homing_shot_emit_effects_us(struct Moby *m) {
    extern s32 rand_below_us(s32);
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern void fx_flash_spawn(void *, s32, s32, s32, s32, f32, f32, f32, f32);
    extern void quat_from_axis_rotation_us(void *, s32, f32);
    extern void front_mat3_from_quat_us(void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void vec_jitter_us(void *, f32);
    extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    f32 q[4];
    f32 matrix[3][4];
    vu0_v4 pos, at, velocity, scratch;
    s32 index;
    s32 tint;
    s32 i;
    f32 scale;
    ArenaHomingShotEmitEffectsBase *base;

    index = (u8)rand_below_us(3);
    scale = D_U_001DE560[index];
    tint = D_U_001DE550[index];
    fx_flash_spawn(&m->position, 10, 3, tint, tint, scale * 3.0f, scale * 15.0f, scale * 3.0f, scale * 8.0f);
    quat_from_axis_rotation_us(q, 2, m->rotation.z);
    front_mat3_from_quat_us(q, matrix);
    vec_scale_us(&pos, matrix, 1.25f);
    vec_add_ab(&pos, &m->position, &pos);
    base = particle_texture_lists_l07_us;
    for (i = 1; i >= 0; i--) {
        s32 life;
        s32 rotation;
        f32 size;
        struct Particle *particle;

        at = pos;
        vec_jitter_us(&at, 1.5f);
        *(vu0_q *)&scratch = 0;
        scratch.y = rand_below_us(2) ? -0.050000004f : 0.050000004f;
        scratch.z = 0.050000004f;
        velocity = scratch;
        vec_rotate_by_matrix_us(&velocity, &velocity, matrix);
        vec_jitter_us(&velocity, 0.016666668f);
        life = rand_int_us(20, 40);
        rotation = 254;
        if (rand_below_us(2) != 0) {
            rotation = 2;
        }
        size = rand_range_us(126000.0078125f, 189000.0f);
        particle = particle_spawn_spinning_sprite(&at, &velocity, life, rotation, 0x7F5786AE, 0x2E475C, size, size * 1.5f, 0.013888889f, 0);
        if (particle != 0) {
            particle->texture = *base->unk_10;
            particle->blend = 0x44;
        }
    }
    if (rand_below_us(6) == 0) {
        s32 life;
        s32 color;
        s32 rotation;
        f32 size;
        struct Particle *particle;

        at = pos;
        vec_jitter_us(&at, 0.15f);
        *(vu0_q *)&scratch = 0;
        scratch.y = rand_below_us(2) ? -0.25f : 0.25f;
        scratch.z = 0.16666667f;
        velocity = scratch;
        vec_rotate_by_matrix_us(&velocity, &velocity, matrix);
        vec_jitter_us(&velocity, 0.083333336f);
        life = rand_int_us(60, 80);
        color = 0x2E475C;
        if (rand_below_us(2) != 0) {
            color = 0x5786AE;
        }
        rotation = 254;
        if (rand_below_us(2) != 0) {
            rotation = 2;
        }
        size = rand_range_us(42000.0f, 63000.00390625f);
        particle = particle_spawn_sprite_us(&at, &velocity, life, color, rotation, 127, 127, size, size, 0.0069444445f, rand_below_us(3) + 10);
        if (particle != 0) {
            particle->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L07_003BDB38 */

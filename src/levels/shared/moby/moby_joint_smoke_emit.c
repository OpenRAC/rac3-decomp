#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L03_00411E60 */
extern s32 phoenix_scene_frame[];
extern void vec_set_length(void *, void *, f32);

/* During the sequence frames from a to b (60 Hz), shrinks the first two axes of the moby's
   matrix from full to nothing while stretching the third from 1 to 2. */
void cutscene_moby_squash(struct Moby *moby, s32 start, s32 end) {
    s32 first_frame = (start * 5 + 2) / 6;
    s32 frame = phoenix_scene_frame[0];
    s32 last_frame;
    f32 remaining;
    s32 i;
    u8 *p;
    u8 *q;
    if (frame < first_frame) {
        return;
    }
    last_frame = (end * 5 + 2) / 6;
    if (last_frame < frame) {
        return;
    }
    remaining = (f32)(last_frame - frame) / (f32)(last_frame - first_frame);
    if (moby == 0) {
        return;
    }
    q = &moby->matrix[2];
    p = moby->matrix;
    for (i = 0; i < 2; i++) {
        vec_set_length(p, p, remaining);
        p += 0x10;
    }
    vec_set_length(q, q, 1.0f - remaining + 1.0f);
}
/* localdecomp:end func_L03_00411E60 */

/* localdecomp:start func_L03_00411F50 */
typedef struct {
    /* 0x00 */ f32 a;
    /* 0x04 */ f32 b;
} F2_00411F50;
extern s16 joint_sprite_life_max;
__asm__(".extern D_L03_001D6C90, 2");
extern s16 joint_sprite_life_min;
__asm__(".extern D_L03_001D6C92, 16");
extern f32 D_L03_001D6C94;
__asm__(".extern D_L03_001D6C94, 16");
extern f32 D_L03_001D6C98;
__asm__(".extern D_L03_001D6C98, 16");
extern F2_00411F50 D_L03_001D6C98_00411F50;
__asm__(".extern D_L03_001D6C98_00411F50, 16");
extern F2_00411F50 D_L03_001D6C9C_00411F50;
__asm__(".extern D_L03_001D6C9C_00411F50, 16");
extern s32 joint_sprite_color;
__asm__(".extern D_L03_001D6CA4, 16");
extern s32 joint_sprite_color_second;
__asm__(".extern D_L03_001D6CA8, 16");
extern s16 D_L03_001D6CB0;
__asm__(".extern D_L03_001D6CB0, 2");
extern s16 D_L03_001D6CB2;
__asm__(".extern D_L03_001D6CB2, 16");
extern f32 D_L03_001D6CB4;
__asm__(".extern D_L03_001D6CB4, 16");
extern f32 D_L03_001D6CB8;
__asm__(".extern D_L03_001D6CB8, 16");
extern F2_00411F50 D_L03_001D6CB8_00411F50;
__asm__(".extern D_L03_001D6CB8_00411F50, 16");
extern F2_00411F50 D_L03_001D6CBC_00411F50;
__asm__(".extern D_L03_001D6CBC_00411F50, 16");
extern s32 joint_smoke_color;
__asm__(".extern D_L03_001D6CC4, 16");
extern s32 joint_smoke_color_second;
__asm__(".extern D_L03_001D6CC8, 16");
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* For a moby of class 0x1C86 only, emits a smoke puff and a spinning sprite moving down from one
   of its joints. */
void moby_joint_smoke_emit(struct Moby *moby, s32 joint) {
    f32 matrix[4][4];
    f32 pos[4];
    f32 velocity[4];
    struct Particle *particle;
    if (moby->oclass != 0x1C86) {
        return;
    }
    *(vu0_q *)velocity = 0;
    velocity[2] = -1.0f;
    moby_joint_matrix(moby, joint, matrix);
    *(vu0_q *)pos = *(vu0_q *)matrix[3];
    vec4_transform(velocity, velocity, matrix);
    vec_set_length(velocity, velocity, rand_range(D_L03_001D6CBC_00411F50.b, D_L03_001D6CB8_00411F50.b));
    particle = particle_spawn_smoke_puff(pos, velocity, joint_smoke_color, joint_smoke_color_second, D_L03_001D6CB0 + rand_below(D_L03_001D6CB2),
                          (s32)D_L03_001D6CB8, (s32)D_L03_001D6CB4 + rand_below(2), 0);
    if (particle != 0) {
        particle->draw_range = 0x40;
    }
    vec_set_length(velocity, velocity, rand_range(D_L03_001D6C9C_00411F50.b, D_L03_001D6C98_00411F50.b));
    particle = particle_spawn_spinning_sprite(pos, velocity, rand_int(joint_sprite_life_min, joint_sprite_life_max), 0, joint_sprite_color, joint_sprite_color_second,
                          (f32)(s32)(D_L03_001D6C94 * 210000.0f), (f32)(s32)(D_L03_001D6C98 * 210000.0f), 0.0f, 1);
    if (particle != 0) {
        particle->draw_range = 0x40;
    }
}
/* localdecomp:end func_L03_00411F50 */

#include "common.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/scene_moby_exhaust_emit.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* localdecomp:start func_L10_00407268 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00407268;

extern V4_00407268 D_L10_001E1B60[];
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void vec_jitter(void *, f32);

/* Draws two billboards of different size and color at joint 0 of the moby, shifted 2 units
   against the vector at D_L10_001E1B60; probably the glow of an engine nozzle. */
void scene_moby_exhaust_glow_draw(void *moby) {
    V4_00407268 joint[4];
    V4_00407268 pos;

    moby_joint_matrix(moby, 0, joint);
    vec_set_length(&pos, D_L10_001E1B60, -2.0f);
    vec_add_ab(&pos, &pos, &joint[3]);
    fx_billboard(&pos, 0xB, 0x80404080, 1, rand_range(1.7f, 1.9f), 0.08f, 0.0f);
    vec_jitter(&pos, 0.3f);
    fx_billboard(&pos, 0xB, 0x80001080, 1, rand_range(0.9f, 1.0f), 0.08f, 0.0f);
}
/* localdecomp:end func_L10_00407268 */

/* localdecomp:start func_L10_00407378 */
#include "vu0.h"

typedef struct {
    s16 h30;
    s16 h32;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    s32 i44;
    s32 i48;
    s32 n4C;
} ExhaustPuffParams;

extern vu0_q exhaust_trail_prev_position __attribute__((section(".sdata")));
__asm__(".extern D_L10_001D6C20, 8");
extern f32 exhaust_trail_restart_marker;
extern ExhaustPuffParams exhaust_puff_params;
typedef struct { u8 pad[0x188]; u8 *p188; } ExhaustTextureLists;
extern ExhaustTextureLists particle_texture_lists_zeldrin;
typedef struct { u8 pad[0x1A0]; u8 *a[1]; } ExhaustSceneMobys;
extern ExhaustSceneMobys cutscene_scene;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback2_add(void *, void *);
extern void scene_moby_exhaust_glow_draw_00407378(void);

/* from `jet_trail_emit` */
/* Emits a trail of exhaust particles behind the scene moby at moby_index, spread between the
   nozzle position of the last frame and the current one (`exhaust_trail_restart_marker` = 9999 restarts the
   trail). scale sizes the particles; a non-zero draw_glow also queues the nozzle glow draw. */
void scene_moby_exhaust_emit(s32 moby_index, f32 scale, s32 draw_glow) {
    vu0_v4 offset;
    vu0_v4 zero_offset;
    vu0_v4 backward;
    ExhaustPuffParams config;
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 nozzle;
    vu0_v4 world_offset;
    vu0_v4 joint[4];
    u8 *moby;
    u8 *particle;
    s32 i;

    moby = cutscene_scene.a[moby_index];
    if (moby == 0) {
        return;
    }
    if (exhaust_trail_restart_marker == 9999.0f) {
        exhaust_trail_prev_position = *(vu0_q *)(moby + 0x10);
        exhaust_trail_restart_marker = 0.0f;
    }
    *(vu0_q *)&offset = 0;
    offset.y = -2.0f;
    *(vu0_q *)&backward = 0;
    backward.y = 1.0f;
    *(vu0_q *)&zero_offset = 0;
    config = exhaust_puff_params;
    moby_joint_matrix(moby, 0, joint);
    vec4_transform(&world_offset, &offset, joint);
    vec_add_ab(&nozzle, &world_offset, &joint[3]);
    vec4_transform(&world_offset, &zero_offset, joint);
    qzero(&velocity);
    vec4_transform(&velocity, &backward, joint);
    vec_set_length(&velocity, &velocity, rand_range(config.f40, config.f3C));
    for (i = 0; i < config.n4C; i++) {
        math_lerp_vec4(&pos, &exhaust_trail_prev_position, &nozzle, (f32)i / (f32)config.n4C);
        particle = particle_spawn_spinning_sprite(&pos, &velocity, rand_int(config.h32, config.h30), 0, config.i44, config.i48,
                              (s32)(scale * (config.f34 + rand_range(0.0f, 0.1f)) * 210000.0f),
                              (s32)(scale * config.f38 * 210000.0f), 0.0f, 1);
        if (particle != 0) {
            particle[9] = 0xF2;
            particle[2] = particle_texture_lists_zeldrin.p188[4];
        }
    }
    exhaust_trail_prev_position = *(vu0_q *)&nozzle;
    if (draw_glow != 0) {
        draw_callback2_add(scene_moby_exhaust_glow_draw_00407378, moby);
    }
}
/* localdecomp:end func_L10_00407378 */

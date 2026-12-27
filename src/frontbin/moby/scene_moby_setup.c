#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/scene_moby_setup.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void scene_moby_setup();
extern void exhaust_particle_update();
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


/* localdecomp:start func_003BE528 */
extern s32 scene_moby_update_idle();
extern void scene_ship_update();
/*
 * Gives a scene moby its update function according to its class (0x19E9 or 0x1D98). Those two
 * classes have flag 2 cleared; every other class has it set, which probably hides or disables the
 * moby.
 */
void scene_moby_setup(struct Moby *moby) {
    s32 has_update = 0;
    switch (moby->oclass) {
    case 0x19E9:
        has_update = 1;
        moby->update = scene_moby_update_idle;
        break;
    case 0x1D98:
        has_update = 1;
        moby->update = scene_ship_update;
        break;
    }
    if (has_update) moby->mode_flags &= ~2;
    else moby->mode_flags |= 2;
}
/* localdecomp:end func_003BE528 */

/* localdecomp:start func_003BE588 */
/* Update function that does nothing, for scene mobys of class 0x19E9. */
s32 scene_moby_update_idle(void) {
}
/* localdecomp:end func_003BE588 */

/* localdecomp:start func_003BE590 */
typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
} Sub;
typedef struct {
    u8 pad0[4];
    s32 unk_04;
    u8 unk_08;
    u8 pad9;
    u8 unk_0A[2];
    f32 unk_0C;
    vu0_v4 unk_10;
    Sub motion;
} ExhaustParticle;
extern s32 timer_tick_short(void *);
extern void particle_free(s32);
/* Updates an exhaust particle: deletes it when its life runs out, otherwise advances alpha,
   position, vertical speed (by gravity), rotation and size by their per-frame steps. */
void exhaust_particle_update(ExhaustParticle *particle) {
    Sub *motion;
    vu0_v4 velocity;
    vu0_q position, step;
    if (timer_tick_short(particle->unk_0A)) {
        particle_free((s32)particle);
        return;
    }
    motion = &particle->motion;
    particle->unk_04 = (particle->unk_04 & 0xFFFFFF) | (((particle->unk_04 >> 24) + motion->unk_14) << 24);
    velocity.w = 0;
    velocity.x = motion->unk_00;
    velocity.y = motion->unk_04;
    velocity.z = motion->unk_08;
    __asm__("lqc2 %0, %1" : "=j"(position) : "m"(particle->unk_10));
    __asm__("lqc2 %0, %1" : "=j"(step) : "m"(velocity));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(position) : "j"(position), "j"(step));
    __asm__("sqc2 %1, %0" : "=m"(particle->unk_10) : "j"(position));
    motion->unk_08 -= motion->unk_0C;
    particle->unk_08 += motion->unk_15;
    particle->unk_0C += motion->unk_10;
}
/* localdecomp:end func_003BE590 */

typedef struct {
    u8 unk_00, unk_01, unk_02, unk_03;
    s32 unk_04;
    u8 unk_08, unk_09;
    s16 lifetime;
    f32 scale;
    vu0_q position;
    SceneMobySetupView motion;
} P_3B9160;
extern void *part_alloc(s32);
extern s32 rand_below(s32);
extern u8 *D_002FCF20[];
/* localdecomp:start func_003BE658 */
/* Spawns an exhaust particle (type 0x61) with a random starting rotation. Over its lifetime in
   frames, alpha goes from alpha0 to alpha1 and size from scale0 to scale1; gravity is subtracted
   from the vertical speed each frame. Returns the particle, or null. */
SceneMobySetupModeBitsView *exhaust_particle_spawn(SceneMobySetupView *pos, f32 *velocity, s32 lifetime,
    s32 color, s32 spin, s32 alpha0, s32 alpha1, f32 scale0, f32 scale1, f32 gravity) {
    extern void exhaust_particle_update(ExhaustParticle *);
    P_3B9160 *particle;
    SceneMobySetupView *motion;
    particle = part_alloc(0x61);
    if (particle) {
        vu0_q position = *(vu0_q *)pos;
        particle->unk_01 = 0;
        particle->scale = scale0;
        particle->position = position;
        particle->unk_04 = (alpha0 << 24) | color;
        particle->unk_09 = 0x44;
        particle->unk_03 = 0x48;
        particle->unk_08 = rand_below(255);
        particle->unk_02 = D_002FCF20[0][0];
        particle->lifetime = lifetime;
        motion = &particle->motion;
        motion->x = velocity[0];
        motion->y = velocity[1];
        motion->z = velocity[2];
        motion->gravity = gravity;
        motion->spin = spin;
        motion->unk_10 = (scale1 - scale0) / lifetime;
        motion->unk_14 = (alpha1 - alpha0) / lifetime;
        motion->unk_1C = exhaust_particle_update;
    }
    return (SceneMobySetupModeBitsView *)particle;
}
/* localdecomp:end func_003BE658 */

extern void vec_set_length(s32, s32, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec3_scale_in_place(void *, void *, f32);
extern f32 fast_cos(f32);
extern s32 rand_below();
extern f32 rand_range(f32, f32);
extern SceneMobySetupModeBitsView *exhaust_particle_spawn(SceneMobySetupView *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32);
/* localdecomp:start func_003BE7B0 */
/* Emits three exhaust particles around a nozzle, a third of a turn apart in phase, moving along
   the moby's second axis at a tenth of the distance the nozzle moved since the last call. The
   shared phase at phase_ptr then steps back by a random amount. */
void exhaust_emit(struct Moby *moby, vu0_v4 *nozzle_pos, vu0_v4 *previous_pos, f32 *phase_ptr) {
    vu0_v4 axis_x, axis_y, axis_z, velocity, movement, m50, m60, spawn_pos;
    vu0_q x, y;
    f32 phase0, phase1, phase2;
    f32 distance_moved;
    axis_x = *(vu0_v4 *)&moby->matrix[0];
    axis_y = *(vu0_v4 *)&moby->matrix[1];
    vec_set_length((s32)&axis_x, (s32)&axis_x, 1.0f);
    vec_set_length((s32)&axis_y, (s32)&axis_y, 1.0f);
    vec3_cross(&axis_z, &axis_x, &axis_y);
    velocity = axis_y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*previous_pos));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*nozzle_pos));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(m50) : "j"(x));
    movement = m50;
    distance_moved = vec_length(&movement);
    vec3_scale_in_place(&m50, &velocity, distance_moved * 0.1f);
    phase0 = *phase_ptr;
    phase1 = phase0 + 2.09439611f;
    phase2 = phase0 + 4.18878937f;
    if (3.14159274f < phase1) phase1 -= 6.28318548f;
    if (3.14159274f < phase2) phase2 -= 6.28318548f;

    vec_set_length((s32)&m50, (s32)&axis_x, fast_cos(phase0) * 0.25f);
    vec_set_length((s32)&m60, (s32)&axis_z, fast_cos(phase0) * 0.25f);
    {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*nozzle_pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m50));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(spawn_pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(x));
    }
    exhaust_particle_spawn((SceneMobySetupView *)&spawn_pos, (f32 *)&velocity, 0x43, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, 0.1f) * 0.020000001f));

    vec_set_length((s32)&m50, (s32)&axis_x, fast_cos(phase1) * 0.25f);
    vec_set_length((s32)&m60, (s32)&axis_z, fast_cos(phase1) * 0.25f);
    {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*nozzle_pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m50));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(spawn_pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(y) : "j"(y), "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(y));
    }
    exhaust_particle_spawn((SceneMobySetupView *)&spawn_pos, (f32 *)&velocity, 0x43, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, 0.1f) * 0.020000001f));

    vec_set_length((s32)&m50, (s32)&axis_x, fast_cos(phase2) * 0.25f);
    vec_set_length((s32)&m60, (s32)&axis_z, fast_cos(phase2) * 0.25f);
    {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(m50));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*nozzle_pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(y) : "j"(y), "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(y));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(spawn_pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(x));
    }
    exhaust_particle_spawn((SceneMobySetupView *)&spawn_pos, (f32 *)&velocity, 0x43, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, 0.1f) * 0.020000001f));

    *phase_ptr -= rand_range(0.02f, 0.2f);
    if (*phase_ptr < -3.14159274f) *phase_ptr += 6.28318548f;
}
/* localdecomp:end func_003BE7B0 */

/* localdecomp:start func_003BEC28 */
#include "vu0.h"
extern ExhaustNozzleOffsets scene_exhaust_nozzle_offsets;
extern s32 D_001DA2D8_003BEC28[] __attribute__((section(".sdata")));
extern s32 D_001DA2DC_003BEC28[] __attribute__((section(".sdata")));
extern vu0_q D_001DA2E0_003BEC28 __attribute__((section(".sdata")));
extern vu0_q D_001DA2F0_003BEC28 __attribute__((section(".sdata")));
extern s32 scene_get_frame(void);
extern void vec_scale(f32 *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void exhaust_emit();
/* Emits exhaust from a scene moby's two nozzles, given as offsets in the moby's own frame. On
   the scene's first frame the previous positions are reset so no false movement is measured. */
void scene_ship_emit_exhaust(void *moby)
{
    ExhaustNozzleOffsets offsets;
    vu0_v4 nozzle;
    s32 first_frame;
    struct Moby *p = moby;
    offsets = scene_exhaust_nozzle_offsets;
    first_frame = scene_get_frame() == 0;
    vec_scale(&nozzle.x, &offsets.v[0], p->scale);
    *(vu0_q *)&nozzle = offsets.v[0];
    vec_rotate_by_matrix(&nozzle, &nozzle, &p->matrix[0]);
    vec_add_ab(&nozzle, &nozzle, &p->position);
    if (first_frame) D_001DA2E0_003BEC28 = *(vu0_q *)&nozzle;
    exhaust_emit(p, &nozzle, &D_001DA2E0_003BEC28, D_001DA2D8_003BEC28);
    D_001DA2E0_003BEC28 = *(vu0_q *)&nozzle;
    vec_scale(&nozzle.x, &offsets.v[1], p->scale);
    *(vu0_q *)&nozzle = offsets.v[1];
    vec_rotate_by_matrix(&nozzle, &nozzle, &p->matrix[0]);
    vec_add_ab(&nozzle, &nozzle, &p->position);
    if (first_frame) D_001DA2F0_003BEC28 = *(vu0_q *)&nozzle;
    exhaust_emit(p, &nozzle, &D_001DA2F0_003BEC28, D_001DA2DC_003BEC28);
    D_001DA2F0_003BEC28 = *(vu0_q *)&nozzle;
}
/* localdecomp:end func_003BEC28 */

/* localdecomp:start func_003BED78 */
extern void scene_ship_draw_flares();
extern void front_draw_callback2_add();
extern void scene_ship_emit_exhaust(void *);
/* Update function for scene mobys of class 0x1D98: queues the draw of their joint effects and
   emits exhaust. */
void scene_ship_update(struct Moby *moby) {
    front_draw_callback2_add(scene_ship_draw_flares, moby);
    scene_ship_emit_exhaust(moby);
}
/* localdecomp:end func_003BED78 */

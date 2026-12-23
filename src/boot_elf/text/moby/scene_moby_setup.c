#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/scene_moby_setup.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void vec_scale(f32 *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void scene_moby_setup();
extern void exhaust_particle_update();
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern s32 travel_screen_exit_choice;
extern u8 front_end_scene_finished;
extern s32 D_001DA2D8_003BE800;
extern s32 D_001DA2DC_003BE800;
extern s32 travel_screen_exit_scene_first;
extern s32 travel_screen_exit_scene_second;
extern u8 D_001D8D2C_003BE800[8];
extern u8 D_001D8D44_003BE800[8];
extern s32 exhaust_particle_update_slot[];
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random();
extern void scene_start();
extern void scene_for_each_moby();

/* localdecomp:start func_003BE8E0 */
extern s32 scene_moby_update_idle();
extern void scene_ship_update();
/* Gives a scene moby its update function according to its class (0x19E9 or 0x1D98). Those two
   classes have flag 2 at +0x34 cleared; every other class has it set, which probably hides or
   disables the moby. */
void scene_moby_setup(u8 *moby) {
    s32 has_update = 0;
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x19E9:
        has_update = 1;
        *(void **)(moby + 0x64) = scene_moby_update_idle;
        break;
    case 0x1D98:
        has_update = 1;
        *(void **)(moby + 0x64) = scene_ship_update;
        break;
    }
    if (has_update) *(u16 *)(moby + 0x34) &= ~2;
    else *(u16 *)(moby + 0x34) |= 2;
}
/* localdecomp:end func_003BE8E0 */

/* localdecomp:start func_003BE940 */
/* Update function that does nothing, for scene mobys of class 0x19E9. */
s32 scene_moby_update_idle(void) {
}
/* localdecomp:end func_003BE940 */

/* localdecomp:start func_003BE948 */
typedef int Q_3B9098 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9098;
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; } Sub_3B9098;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    u8 hA[2];
    f32 fC;
    V4_3B9098 v10;
    Sub_3B9098 s20;
} ExhaustParticle;
extern s32 timer_tick_short(void *);
extern void particle_free(s32);
/* Updates an exhaust particle: deletes it when its life runs out, otherwise advances alpha,
   position, vertical speed (by gravity), rotation and size by their per-frame steps. */
void exhaust_particle_update(ExhaustParticle *particle) {
    Sub_3B9098 *motion;
    V4_3B9098 velocity;
    Q_3B9098 position, step;
    if (timer_tick_short(particle->hA)) {
        particle_free((s32)particle);
        return;
    }
    motion = &particle->s20;
    particle->w4 = (particle->w4 & 0xFFFFFF) | (((particle->w4 >> 24) + motion->b14) << 24);
    velocity.w = 0;
    velocity.x = motion->f0;
    velocity.y = motion->f4;
    velocity.z = motion->f8;
    __asm__("lqc2 %0, %1" : "=j"(position) : "m"(particle->v10));
    __asm__("lqc2 %0, %1" : "=j"(step) : "m"(velocity));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(position) : "j"(position), "j"(step));
    __asm__("sqc2 %1, %0" : "=m"(particle->v10) : "j"(position));
    motion->f8 -= motion->fC;
    particle->b8 += motion->b15;
    particle->fC += motion->f10;
}
/* localdecomp:end func_003BE948 */

typedef int u128_3B9160 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, fC, f10;
    u8 b14, b15;
    u8 pad16[6];
    void *f1C;
} Q_3B9160;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_3B9160 v10;
    Q_3B9160 q;
} P_3B9160;
extern void *part_alloc(s32);
extern s32 rand_below(s32);
extern u8 *exhaust_particle_texture_list[];
/* localdecomp:start func_003BEA10 */
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; u8 pad16[6]; void *f1C; } ExhaustParticleMotion;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u16 hA;
    f32 fC;
    Q_3B9160 q10;
    ExhaustParticleMotion s20;
} S_3B9160;
/* Spawns an exhaust particle (type 0x61) with a random starting rotation. Over its lifetime in
   frames, alpha goes from alpha0 to alpha1 and size from scale0 to scale1; gravity is subtracted
   from the vertical speed each frame. Returns the particle, or null. */
S_3B9160 *exhaust_particle_spawn(Q_3B9160 *pos, f32 *velocity, s32 lifetime,
    s32 color, s32 spin, s32 alpha0, s32 alpha1, f32 scale0, f32 scale1, f32 gravity) {
    extern void exhaust_particle_update(ExhaustParticle *);
    P_3B9160 *particle;
    Q_3B9160 *motion;
    particle = part_alloc(0x61);
    if (particle) {
        u128_3B9160 position = *(u128_3B9160 *)pos;
        particle->b1 = 0;
        particle->fC = scale0;
        particle->v10 = position;
        particle->x4 = (alpha0 << 24) | color;
        particle->b9 = 0x44;
        particle->b3 = 0x48;
        particle->b8 = rand_below(255);
        particle->b2 = exhaust_particle_texture_list[0][0];
        particle->hA = lifetime;
        motion = &particle->q;
        motion->x = velocity[0];
        motion->y = velocity[1];
        motion->z = velocity[2];
        motion->fC = gravity;
        motion->b15 = spin;
        motion->f10 = (scale1 - scale0) / lifetime;
        motion->b14 = (alpha1 - alpha0) / lifetime;
        motion->f1C = exhaust_particle_update;
    }
    return (S_3B9160 *)particle;
}
/* localdecomp:end func_003BEA10 */

typedef int Q_3B92B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B92B8;
extern void vec_set_length(s32, s32, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec3_scale_in_place(void *, void *, f32);
extern f32 fast_cos(f32);
extern s32 rand_below();
extern f32 rand_range(f32, f32);
extern S_3B9160 *exhaust_particle_spawn(Q_3B9160 *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32);
/* localdecomp:start func_003BEB68 */
/* from the NTSC decomp's func_003BEA78 (US boot_elf); PAL constants differ */
void exhaust_emit(void *moby, void *nozzle_pos, void *previous_pos, s32 *phase_ptr) {
    u8 *obj = moby;
    V4_3B92B8 *pos = nozzle_pos;
    V4_3B92B8 *tgt = previous_pos;
    f32 *ang = (f32 *)phase_ptr;
    V4_3B92B8 axis_x, axis_y, axis_z, velocity, movement, m50, m60, spawn_pos;
    Q_3B92B8 x, y;
    f32 one, phase0, phase1, phase2, q;
    f32 distance_moved;
    /* Emits three exhaust particles around a nozzle, a third of a turn apart in phase, moving
       along the moby's second axis at a tenth of the distance the nozzle moved since the last
       call. The shared phase then steps back by a random amount. */
    one = 1.0f;
    axis_x = *(V4_3B92B8 *)(obj + 0xC0);
    axis_y = *(V4_3B92B8 *)(obj + 0xD0);
    vec_set_length((s32)&axis_x, (s32)&axis_x, one);
    q = 0.1f;
    vec_set_length((s32)&axis_y, (s32)&axis_y, one);
    vec3_cross(&axis_z, &axis_x, &axis_y);
    velocity = axis_y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*tgt));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*pos));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(m50) : "j"(x));
    movement = m50;
    distance_moved = vec_length(&movement);
    vec3_scale_in_place(&m50, &velocity, distance_moved * q);
    phase0 = *ang;
    phase1 = phase0 + 2.09439611f;
    phase2 = phase0 + 4.18878937f;
    if (3.14159274f < phase1) phase1 -= 6.28318548f;
    if (3.14159274f < phase2) phase2 -= 6.28318548f;

    vec_set_length((s32)&m50, (s32)&axis_x, fast_cos(phase0) * 0.25f);
    vec_set_length((s32)&m60, (s32)&axis_z, fast_cos(phase0) * 0.25f);
    {
        Q_3B92B8 x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m50));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(spawn_pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(x));
    }
    exhaust_particle_spawn((Q_3B9160 *)&spawn_pos, (f32 *)&velocity, 0x43, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, q) * 0.0200000014f));

    vec_set_length((s32)&m50, (s32)&axis_x, fast_cos(phase1) * 0.25f);
    vec_set_length((s32)&m60, (s32)&axis_z, fast_cos(phase1) * 0.25f);
    {
        Q_3B92B8 x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m50));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(x));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(spawn_pos));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(y) : "j"(y), "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(y));
    }
    exhaust_particle_spawn((Q_3B9160 *)&spawn_pos, (f32 *)&velocity, 0x43, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, q) * 0.0200000014f));

    vec_set_length((s32)&m50, (s32)&axis_x, fast_cos(phase2) * 0.25f);
    vec_set_length((s32)&m60, (s32)&axis_z, fast_cos(phase2) * 0.25f);
    {
        Q_3B92B8 x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(m50));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(y) : "j"(y), "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(y));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(spawn_pos));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(spawn_pos) : "j"(x));
    }
    exhaust_particle_spawn((Q_3B9160 *)&spawn_pos, (f32 *)&velocity, 0x43, 0x808080, rand_below(0xC), 0x40, 0x20,
                  rand_range(0.2f, 0.8f) * 210000.0f, 0.0f, -(rand_range(0.04f, q) * 0.0200000014f));

    *ang -= rand_range(0.02f, 0.2f);
    if (*ang < -3.14159274f) *ang += 6.28318548f;
}
/* localdecomp:end func_003BEB68 */

/* localdecomp:start func_003BEFE0 */
#include "vu0.h"
typedef struct { Q_3B92B8 v[2]; } ExhaustNozzleOffsets;
extern ExhaustNozzleOffsets scene_ship_nozzle_offsets;
extern s32 D_001DA2D8_003BEFE0[] __attribute__((section(".sdata")));
extern s32 D_001DA2DC_003BEFE0[] __attribute__((section(".sdata")));
extern Q_3B92B8 D_001DA2E0_003BEFE0 __attribute__((section(".sdata")));
extern Q_3B92B8 D_001DA2F0_003BEFE0 __attribute__((section(".sdata")));
/* Emits exhaust from a scene moby's two nozzles, given as offsets in the moby's own frame. On
   the scene's first frame the previous positions are reset so no false movement is measured. */
void scene_ship_emit_exhaust(void *object)
{
    extern s32 scene_get_frame(void);
    extern void vec_scale(f32 *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void exhaust_emit(void *, void *, void *, s32 *);
    ExhaustNozzleOffsets offsets;
    vu0_v4 nozzle;
    s32 first_frame;
    u8 *moby = object;
    offsets = scene_ship_nozzle_offsets;
    first_frame = scene_get_frame() == 0;
    vec_scale(&nozzle.x, &offsets.v[0], *(f32 *)(moby + 0x2C));
    *(Q_3B92B8 *)&nozzle = offsets.v[0];
    vec_rotate_by_matrix(&nozzle, &nozzle, moby + 0xC0);
    vec_add_ab(&nozzle, &nozzle, moby + 0x10);
    if (first_frame) D_001DA2E0_003BEFE0 = *(Q_3B92B8 *)&nozzle;
    exhaust_emit(moby, &nozzle, &D_001DA2E0_003BEFE0, D_001DA2D8_003BEFE0);
    D_001DA2E0_003BEFE0 = *(Q_3B92B8 *)&nozzle;
    vec_scale(&nozzle.x, &offsets.v[1], *(f32 *)(moby + 0x2C));
    *(Q_3B92B8 *)&nozzle = offsets.v[1];
    vec_rotate_by_matrix(&nozzle, &nozzle, moby + 0xC0);
    vec_add_ab(&nozzle, &nozzle, moby + 0x10);
    if (first_frame) D_001DA2F0_003BEFE0 = *(Q_3B92B8 *)&nozzle;
    exhaust_emit(moby, &nozzle, &D_001DA2F0_003BEFE0, D_001DA2DC_003BEFE0);
    D_001DA2F0_003BEFE0 = *(Q_3B92B8 *)&nozzle;
}
/* localdecomp:end func_003BEFE0 */

/* localdecomp:start func_003BF130 */
extern void scene_ship_draw_flares();
extern void front_draw_callback2_add();
extern void scene_ship_emit_exhaust(void *);
/* Update function for scene mobys of class 0x1D98: queues the draw of their joint effects and
   emits exhaust. */
void scene_ship_update(void *moby) {
    front_draw_callback2_add(scene_ship_draw_flares, moby);
    scene_ship_emit_exhaust(moby);
}
/* localdecomp:end func_003BF130 */

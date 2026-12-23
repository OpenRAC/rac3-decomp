#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/effects/update_attached_glow_particle.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void update_attached_glow_particle();
typedef struct { u8 pad[0x34]; u16 h34; u8 pad2[0x2E]; void *x64; u8 pad3[0x42]; s16 hAA; } ShipSceneMoby;
extern void spawn_ship_engine_glows(ShipSceneMoby *p);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BA748;
typedef int Q_3BA748 __attribute__((mode(TI)));
typedef struct { s8 p0[0x20]; s8 b20; } GlowAnchorMoby;
typedef struct { GlowAnchorMoby *moby; s32 joint; u8 p8[5]; u8 spin_speed; u8 pE[2]; V_3BA748 v10; } GlowParticleAttachment;
typedef struct { u8 p0[4]; s32 color; u8 b8; u8 p9; s16 lifetime; f32 size; V_3BA748 v10; GlowParticleAttachment b; } GlowParticle;
extern s32 timer_tick_short();
extern void particle_free(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
/* localdecomp:start func_003BFC58 */
typedef struct { u8 on; f32 scale; } ShipDistanceFade;
extern ShipDistanceFade ship_distance_fade_on;
extern void moby_joint_matrix(u8 *, s32, u8 *);
/* Updates a glow particle: keeps it on its moby's joint (or at its stored position), scales its
   size and turns it each frame. Frees it when its lifetime runs out or the moby is gone, and
   applies the distance fade to its alpha when that is on. */
void update_attached_glow_particle(GlowParticle *particle) {
    GlowParticleAttachment *attach;
    V_3BA748 m[4];
    Q_3BA748 x, y;
    GlowAnchorMoby *o;
    attach = &particle->b;
    if (particle->lifetime >= 0) {
        if (timer_tick_short(&particle->lifetime) != 0) {
            particle_free((s32)particle);
            return;
        }
    }
    o = attach->moby;
    if (o != 0) {
        if (o->b20 < 0) {
            particle_free((s32)particle);
            return;
        }
        moby_joint_matrix((u8 *)o, attach->joint, (u8 *)m);
        vec_rotate_by_matrix(&particle->v10, &attach->v10, m);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(particle->v10));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m[3]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(particle->v10) : "j"(x));
        particle->v10.w = 0;
    } else {
        particle->v10 = attach->v10;
    }
    if (ship_distance_fade_on.on != 0) {
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(ship_distance_fade_on.scale * 128.0f) << 24);
    }
    particle->size = particle->size * attach->v10.w;
    particle->b8 = particle->b8 + attach->spin_speed;
}
/* localdecomp:end func_003BFC58 */

extern u8 *engine_glow_particles_003BFD60[2];
extern u8 engine_nozzle_offsets[];
typedef struct { u8 p[0x1C]; f32 f1C; } ShipEngineState;
extern u8 ship_engine_state[8];
extern f32 engine_flame_strength_base;
extern s32 engine_glow_color;
extern f32 engine_glow_size;
extern f32 D_001D8E70;
extern u8 *spawn_attached_glow_particle(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* localdecomp:start func_003BFD60 */
/* US draft of `spawn_ship_engine_glows` (rac3-uya-decomp func_003C0010, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


__asm__(".extern D_001D8E64_003BFD60, 4");
__asm__(".extern D_001D8E68_003BFD60, 4");
__asm__(".extern D_001D8E6C_003BFD60, 4");
__asm__(".extern D_001D8E70_003BFD60, 4");
extern u8 *engine_glow_particles_003BFD60_003BFD60[2];
extern u8 engine_nozzle_offsets_003BFD60[];
typedef struct { u8 p[0x1C]; f32 f1C; } S_3BA850_003BFD60;
extern u8 ship_engine_state_003BFD60[8];
extern f32 engine_flame_strength_base_003BFD60;
extern s32 engine_glow_color_003BFD60;
extern f32 engine_glow_size_003BFD60;
extern f32 D_001D8E70_003BFD60;
extern u8 *spawn_attached_glow_particle_003BFD60(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Creates any missing engine glow particles of a moby, one at each of the six nozzle offsets at
   `engine_nozzle_offsets`, and sets the flame strength used by the flame drawing. */
void spawn_ship_engine_glows(ShipSceneMoby *moby) {
    s32 i;
    u8 **glow = engine_glow_particles_003BFD60_003BFD60;
    u8 *nozzle = engine_nozzle_offsets_003BFD60;
    u8 *particle;
    for (i = 5; i >= 0; i--) {
        if (*glow == 0) {
            particle = spawn_attached_glow_particle_003BFD60(nozzle, (s32)moby, engine_glow_color_003BFD60, 0, 0, -1, 0, -1, 0, 0, engine_glow_size_003BFD60 * 210000.0f, D_001D8E70_003BFD60, 1.0f);
            *glow = particle;
            if (particle != 0) particle[3] = 0x44;
        }
        nozzle += 0x10;
        glow++;
    }
    { S_3BA850_003BFD60 *q = (S_3BA850_003BFD60 *)ship_engine_state_003BFD60; q->f1C = engine_flame_strength_base_003BFD60 * 0.020000002f; }
}
/* localdecomp:end func_003BFD60 */

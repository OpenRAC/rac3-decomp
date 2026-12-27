#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/effects/update_attached_glow_particle.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_effects.h"
#include "structs/effects_types.h"
#include "structs/globals_vehicles.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void update_attached_glow_particle();
extern void spawn_ship_engine_glows(struct Moby *p);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */

typedef struct {
    /* 0x00 */ s8 unk_00[0x20];
    /* 0x20 */ s8 unk_20;
} GlowAnchorMoby;
typedef struct {
    /* 0x00 */ GlowAnchorMoby *moby;
    /* 0x04 */ s32 joint;
    /* 0x08 */ u8 unk_08[5];
    /* 0x0D */ u8 spin_speed;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ vu0_v4 unk_10;
} GlowParticleAttachment;
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 lifetime;
    /* 0x0C */ f32 size;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ GlowParticleAttachment b;
} GlowParticle;
extern s32 timer_tick_short();
extern void particle_free(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
/* localdecomp:start func_003BFC58 */
extern struct ShipDistanceFadeOn ship_distance_fade_on;
extern void moby_joint_matrix(u8 *, s32, u8 *);
/* Updates a glow particle: keeps it on its moby's joint (or at its stored position), scales its
   size and turns it each frame. Frees it when its lifetime runs out or the moby is gone, and
   applies the distance fade to its alpha when that is on. */
void update_attached_glow_particle(GlowParticle *particle) {
    GlowParticleAttachment *attach;
    vu0_v4 m[4];
    vu0_q x, y;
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
        if (o->unk_20 < 0) {
            particle_free((s32)particle);
            return;
        }
        moby_joint_matrix((u8 *)o, attach->joint, (u8 *)m);
        vec_rotate_by_matrix(&particle->unk_10, &attach->unk_10, m);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(particle->unk_10));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(m[3]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(particle->unk_10) : "j"(x));
        particle->unk_10.w = 0;
    } else {
        particle->unk_10 = attach->unk_10;
    }
    if (ship_distance_fade_on.unk_00 != 0) {
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(ship_distance_fade_on.scale * 128.0f) << 24);
    }
    particle->size = particle->size * attach->unk_10.w;
    particle->unk_08 = particle->unk_08 + attach->spin_speed;
}
/* localdecomp:end func_003BFC58 */

/* localdecomp:start func_003BFD60 */
/* Not carried: differs: did not build, or built to other bytes, in PAL. */


__asm__(".extern D_001D8E64_003BFD60, 4");
__asm__(".extern D_001D8E68_003BFD60, 4");
__asm__(".extern D_001D8E6C_003BFD60, 4");
__asm__(".extern D_001D8E70_003BFD60, 4");
extern u8 *engine_glow_particles[2];
extern u8 engine_nozzle_offsets[];
extern u8 ship_engine_state[8];
extern f32 engine_flame_strength_base;
extern s32 engine_glow_color;
extern f32 engine_glow_size;
extern f32 D_001D8E70_003BFD60;
extern u8 *spawn_attached_glow_particle(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Creates any missing engine glow particles of a moby, one at each of the six nozzle offsets at
   `engine_nozzle_offsets`, and sets the flame strength used by the flame drawing. */
void spawn_ship_engine_glows(struct Moby *moby) {
    s32 i;
    u8 **glow = engine_glow_particles;
    u8 *nozzle = engine_nozzle_offsets;
    u8 *particle;
    for (i = 5; i >= 0; i--) {
        if (*glow == 0) {
            particle = spawn_attached_glow_particle(nozzle, (s32)moby, engine_glow_color, 0, 0, -1, 0, -1, 0, 0, engine_glow_size * 210000.0f, D_001D8E70_003BFD60, 1.0f);
            *glow = particle;
            if (particle != 0) particle[3] = 0x44;
        }
        nozzle += 0x10;
        glow++;
    }
    { struct ShipEngineState *q = (struct ShipEngineState *)ship_engine_state; q->unk_1C = engine_flame_strength_base * 0.020000002f; }
}
/* localdecomp:end func_003BFD60 */

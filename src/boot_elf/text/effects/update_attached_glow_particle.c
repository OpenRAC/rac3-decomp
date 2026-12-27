#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/effects/update_attached_glow_particle.h"
#include "structs/moby.h"
#include "structs/globals_effects.h"
#include "structs/hero.h"
#include "structs/particles_types.h"
#include "structs/effects_types.h"
#include "structs/moby_types.h"
#include "structs/globals_vehicles.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern s32 timer_tick_short(void *);
extern void particle_free(s32);
u8 scene_update(void);
extern void update_attached_glow_particle();
extern void spawn_ship_engine_glows(struct Moby *p);
extern void vec_rotate_by_matrix(void *, void *, void *);

typedef struct {
    /* 0x00 */ s8 unk_00[0x20];
    /* 0x20 */ s8 unk_20;
} O_3BA748;
typedef struct {
    /* 0x00 */ O_3BA748 *moby;
    /* 0x04 */ s32 joint;
    /* 0x08 */ u8 unk_08[5];
    /* 0x0D */ u8 spin_speed;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ vu0_v4 unk_10;
} B_3BA748;
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 lifetime;
    /* 0x0C */ f32 size;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ B_3BA748 b;
} P_3BA748;
extern s32 timer_tick_short();
extern void moby_joint_matrix(u8 *, s32, u8 *);
/* localdecomp:start func_003C0010 */
#include "vu0.h"
extern struct ShipDistanceFadeOn ship_distance_fade_on;
/* Updates a glow particle: keeps it on its moby's joint (or at its stored position), scales its
   size and turns it each frame. Frees it when its lifetime runs out or the moby is gone, and
   applies the distance fade to its alpha when that is on. */
void update_attached_glow_particle(P_3BA748 *particle) {
    vu0_q matrix[4];
    B_3BA748 *attach = (B_3BA748 *)((u8 *)particle + 0x20);
    if (particle->lifetime >= 0 && timer_tick_short(&particle->lifetime)) {
        particle_free((s32)particle);
        return;
    }
    if (attach->moby && attach->moby->unk_20 < 0) {
        particle_free((s32)particle);
        return;
    }
    if (attach->moby) {
        moby_joint_matrix((u8 *)attach->moby, attach->joint, (u8 *)matrix);
        vec_rotate_by_matrix(&particle->unk_10, &attach->unk_10, matrix);
        vec_add_ab(&particle->unk_10, &particle->unk_10, &matrix[3]);
        particle->unk_10.w = 0.0f;
    } else {
        particle->unk_10 = attach->unk_10;
    }
    if (ship_distance_fade_on.unk_00) {
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(ship_distance_fade_on.scale * 128.0f) << 24);
    }
    particle->size *= attach->unk_10.w;
    particle->unk_08 += attach->spin_speed;
}
/* localdecomp:end func_003C0010 */


/* localdecomp:start func_003C0118 */
__asm__(".extern D_001D8E64, 4");
__asm__(".extern D_001D8E68, 4");
__asm__(".extern D_001D8E6C, 4");
__asm__(".extern D_001D8E70, 4");
extern u8 *ship_engine_glows[2];
extern u8 ship_glow_offsets[];
extern u8 ship_engine_state[8];
extern f32 ship_flame_set_strength;
extern s32 ship_glow_color;
extern f32 ship_glow_size;
extern f32 D_001D8E70;
extern u8 *spawn_attached_glow_particle(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Creates any missing engine glow particles of a moby, one at each of the six nozzle offsets at
   `ship_glow_offsets`, and sets the flame strength used by the flame drawing. */
void spawn_ship_engine_glows(struct Moby *moby) {
    s32 i;
    u8 **glow = ship_engine_glows;
    u8 *nozzle = ship_glow_offsets;
    u8 *particle;
    for (i = 5; i >= 0; i--) {
        if (*glow == 0) {
            particle = spawn_attached_glow_particle(nozzle, (s32)moby, ship_glow_color, 0, 0, -1, 0, -1, 0, 0, ship_glow_size * 210000.0f, D_001D8E70, 1.0f);
            *glow = particle;
            if (particle != 0) particle[3] = 0x44;
        }
        nozzle += 0x10;
        glow++;
    }
    { struct ShipEngineState *q = (struct ShipEngineState *)ship_engine_state; q->unk_1C = ship_flame_set_strength * 0.020000002f; }
}
/* localdecomp:end func_003C0118 */

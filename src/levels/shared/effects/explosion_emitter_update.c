#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/explosion_emitter_update.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"


/* localdecomp:start func_L01_00312C88 */
extern u8 *explosion_effect_data_00312C88;
extern s32 timer_tick(void *);
extern s32 random_next(void);
extern void allocate_owned_effect_particle(void *, s32, f32, f32, s32);
extern void explosion_particles_update(void *);

/* Per-frame update of the particle emitter owned by moby `owner`: while its timer runs it spawns
   two streaming particles on about half the frames, afterwards it is freed once no particles are
   left. Then it updates the emitter's particles. */
void explosion_emitter_update(s32 owner) {
    s32 i;
    for (i = 0; i < 1; i++) {
        struct ExplosionEmitterRecord *emitter = (i * 80 + (s32)explosion_effect_data_00312C88);
        if (emitter->owner == owner) {
            if (timer_tick(&emitter->frames) != 0) {
                if (emitter->unk_38 == 0) {
                    emitter->owner = 0;
                }
            } else if (!(random_next() & 1)) {
                allocate_owned_effect_particle(emitter, 0, 0.0f, 0.0f, 0);
                allocate_owned_effect_particle(emitter, 0, 0.0f, 0.0f, 0);
            }
            explosion_particles_update(emitter);
        }
    }
}
/* localdecomp:end func_L01_00312C88 */

/* localdecomp:start func_L01_00312D70 */
typedef struct {
    /* 0x00 */ u8 pad0[48];
    /* 0x30 */ s32 owner;
    /* 0x34 */ u8 pad1[28];
} ExplosionEmitterEntry;
extern void explosion_emitter_particles_draw(s32 id);
extern u8 *explosion_effect_data_00312D70;
void explosion_emitter_draw_00312D70(s32 id) __asm__("func_L01_00312D70");
/* Draws the particles of the emitter owned by moby `owner`. */
void explosion_emitter_draw_00312D70(s32 owner) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if ((*(ExplosionEmitterEntry * *)&explosion_effect_data_00312D70)[i].owner == owner) ((void (*)(ExplosionEmitterEntry *))explosion_emitter_particles_draw)(&(*(ExplosionEmitterEntry * *)&explosion_effect_data_00312D70)[i]);
    }
}
/* localdecomp:end func_L01_00312D70 */

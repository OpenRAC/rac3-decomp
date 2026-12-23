#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/explosion_emitter_update.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x28];
    s32 w28;
} S_311A18m;
typedef struct {
    u8 pad0[0x10];
    s128 q10;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    S_311A18m *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} ExplosionDrawMoby;


/* localdecomp:start func_L01_00312C88 */
extern u8 *explosion_effect_data_00312C88;
extern s32 timer_tick(void *);
extern s32 func_0013D3E0(void);
extern void func_L01_00312DD8(void *, s32, f32, f32, s32);
extern void explosion_particles_update(void *);

/* Per-frame update of the particle emitter owned by moby `owner`: while its timer runs it spawns
   two streaming particles on about half the frames, afterwards it is freed once no particles are
   left. Then it updates the emitter's particles. */
void explosion_emitter_update(s32 owner) {
    s32 i;
    for (i = 0; i < 1; i++) {
        u8 *emitter = (u8 *)(i * 80 + (s32)explosion_effect_data_00312C88);
        if (*(s32 *)(emitter + 48) == owner) {
            if (timer_tick(emitter + 52) != 0) {
                if (*(s32 *)(emitter + 56) == 0) {
                    *(s32 *)(emitter + 48) = 0;
                }
            } else if (!(func_0013D3E0() & 1)) {
                func_L01_00312DD8(emitter, 0, 0.0f, 0.0f, 0);
                func_L01_00312DD8(emitter, 0, 0.0f, 0.0f, 0);
            }
            explosion_particles_update(emitter);
        }
    }
}
/* localdecomp:end func_L01_00312C88 */

/* localdecomp:start func_L01_00312D70 */
typedef struct { u8 pad0[48]; s32 owner; u8 pad1[28]; } ExplosionEmitterEntry;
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

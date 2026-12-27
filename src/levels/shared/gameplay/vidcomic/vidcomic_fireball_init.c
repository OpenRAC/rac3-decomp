#include "common.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_fireball_init.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_00346ED8 */
__asm__(".extern D_L30_001DCFC4, 4");
__asm__(".extern D_L30_001DCFC8, 4");
__asm__(".extern D_L30_001DCFD4, 4");
__asm__(".extern D_L30_001DCF3C, 4");
__asm__(".extern D_L30_001DCF58, 4");
__asm__(".extern D_L30_001DCF5C, 4");
__asm__(".extern D_L30_001DCF6C, 4");
__asm__(".extern D_L30_001DCF70, 4");
__asm__(".extern D_L30_001DCF88, 4");
__asm__(".extern D_L30_001DCF8C, 4");
__asm__(".extern D_L30_001DCFA4, 4");
__asm__(".extern D_L30_001DCFA8, 4");
extern s32 vidcomic_fireball_trail_rand_color_a;
extern s32 vidcomic_fireball_trail_rand_color_b;
extern s32 vidcomic_fireball_trail_life;
extern s32 vidcomic_fireball_emitters_ready;
extern s32 vidcomic_fireball_flight_max_life;
extern s32 vidcomic_fireball_flight_min_life;
extern f32 vidcomic_fireball_flight_rate;
extern s32 vidcomic_fireball_flight_texture;
extern s32 vidcomic_fireball_burst_max_life;
extern s32 vidcomic_fireball_burst_min_life;
extern f32 vidcomic_fireball_burst_rate;
extern s32 vidcomic_fireball_burst_texture;
__asm__(".extern D_L30_001E1188, 16");
extern u8 vidcomic_fireball_flight_emitter;
__asm__(".extern D_L30_001E11A8_00346ED8, 16");
extern u8 vidcomic_fireball_burst_emitter;
extern s32 rand_color_between(s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic_fireball_particle_update(u8 *);
extern void vidcomic_fireball_blast_particle_update(u8 *);

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 c;
} VidcomicFireballTrailSlot;

/* Initialises a fireball: staggers the timers of its 16 trail parts across the trail life, gives
   them random colors, and sets up its two particle emitters once. */
void vidcomic_fireball_init(struct Moby *moby) {
    VidcomicFireballTrailSlot *trail = moby->pvar;
    s32 i;
    for (i = 0; i < 16; i++) {
        trail->a = (f32)vidcomic_fireball_trail_life * (f32)i * 0.0625f;
        trail->c = rand_color_between(vidcomic_fireball_trail_rand_color_a, vidcomic_fireball_trail_rand_color_b);
        trail++;
    }
    if (vidcomic_fireball_emitters_ready == 0) {
        vidcomic_fireball_emitters_ready = 1;
        particle_emitter_init(&vidcomic_fireball_flight_emitter, vidcomic_fireball_flight_max_life, vidcomic_fireball_flight_min_life, vidcomic_fireball_flight_rate, vidcomic_fireball_flight_texture, vidcomic_fireball_particle_update);
        particle_emitter_init(&vidcomic_fireball_burst_emitter, vidcomic_fireball_burst_max_life, vidcomic_fireball_burst_min_life, vidcomic_fireball_burst_rate, vidcomic_fireball_burst_texture, vidcomic_fireball_blast_particle_update);
    }
}
/* localdecomp:end func_L30_00346ED8 */

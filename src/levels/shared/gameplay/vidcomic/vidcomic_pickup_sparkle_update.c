#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0034E548 */
typedef struct {
    u8 pad0[3];
    u8 alpha;
    u32 colour;
    u8 frame;
    u8 pad9;
    s16 frames_left;
    f32 scale;
    f32 pos[4];
} S_0034E548_A;
typedef struct {
    u8 *moby;
    void *system;
    s16 life;
    u16 flags;
    u8 padC[4];
    f32 phase;
    f32 speed;
} S_0034E548_B;
extern u8 vidcomic_pickup_sparkle_blend; __asm__(".extern D_L30_001DD52C, 1");
extern f32 vidcomic_pickup_sparkle_alpha_max; __asm__(".extern D_L30_001DD538, 4");
extern f32 vidcomic_pickup_sparkle_anim_speed_max; __asm__(".extern D_L30_001DD540, 4");
extern f32 vidcomic_pickup_sparkle_anim_speed_min; __asm__(".extern D_L30_001DD544, 4");
extern f32 vidcomic_pickup_sparkle_size; __asm__(".extern D_L30_001DD548, 4");
extern f32 vidcomic_pickup_sparkle_height; __asm__(".extern D_L30_001DD554, 4");
extern void vidcomic_pickup_glow_point(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
/* Update for a pickup's sinking sparkle particles: starts just above the glow point, then drifts
   down, cycles its frame and fades out. */
void vidcomic_pickup_sparkle_update(void *particle_arg, void *params_arg) {
    S_0034E548_A *particle = particle_arg;
    S_0034E548_B *params = params_arg;
    struct Moby *moby;
    void *system;
    struct VidcomicPickupVars *pvars;
    f32 age_fraction;
    if (params != 0) {
        moby = params->moby;
        system = params->system;
        pvars = moby->pvar;
        if (moby != 0) {
            if (moby->state < 0xFD && pvars != 0 && system != 0) {
                if (params->flags & 1) {
                    vidcomic_pickup_glow_point(moby, particle->pos);
                    particle->pos[1] += vidcomic_pickup_sparkle_height;
                    params->phase = rand_range(0.0f, 255.0f);
                    params->speed = rand_range(vidcomic_pickup_sparkle_anim_speed_min, vidcomic_pickup_sparkle_anim_speed_max);
                    particle->frame = params->phase;
                    particle->scale = vidcomic_pickup_sparkle_size;
                    particle->alpha = vidcomic_pickup_sparkle_blend;
                }
                particle->pos[1] -= vidcomic_pickup_sparkle_height / (f32)(params->life + 2);
                age_fraction = cycle_phase_curve(1, 0, 0, (f32)particle->frames_left, (f32)params->life, 1.0f);
                params->phase = params->phase + params->speed;
                if (params->phase > 255.0f) {
                    params->phase = params->phase - 255.0f;
                }
                particle->frame = params->phase;
                particle->colour = (vidcomic_pickup_color(moby, 0) & 0xFFFFFF) | ((s32)(vidcomic_pickup_sparkle_alpha_max * (1.0f - age_fraction)) << 24);
            }
        }
    }
}
/* localdecomp:end func_L30_0034E548 */

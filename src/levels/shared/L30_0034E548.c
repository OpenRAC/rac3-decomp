#include "common.h"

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
    void *p4;
    s16 life;
    u16 flags;
    u8 padC[4];
    f32 phase;
    f32 speed;
} S_0034E548_B;
extern u8 D_L30_001DD52C; __asm__(".extern D_L30_001DD52C, 1");
extern f32 D_L30_001DD538; __asm__(".extern D_L30_001DD538, 4");
extern f32 D_L30_001DD540; __asm__(".extern D_L30_001DD540, 4");
extern f32 D_L30_001DD544; __asm__(".extern D_L30_001DD544, 4");
extern f32 D_L30_001DD548; __asm__(".extern D_L30_001DD548, 4");
extern f32 D_L30_001DD554; __asm__(".extern D_L30_001DD554, 4");
extern void func_L30_0034E420(void *, void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
/* Update for a pickup's sinking sparkle particles: starts just above the glow point, then drifts
   down, cycles its frame and fades out. */
void func_L30_0034E548(void *particle_arg, void *params_arg) {
    S_0034E548_A *particle = particle_arg;
    S_0034E548_B *params = params_arg;
    u8 *moby;
    void *system;
    void *pvars;
    f32 age_fraction;
    if (params != 0) {
        moby = params->moby;
        system = params->p4;
        pvars = *(void **)(moby + 0x68);
        if (moby != 0) {
            if (moby[0x20] < 0xFD && pvars != 0 && system != 0) {
                if (params->flags & 1) {
                    func_L30_0034E420(moby, particle->pos);
                    particle->pos[1] += D_L30_001DD554;
                    params->phase = func_003824E0(0.0f, 255.0f);
                    params->speed = func_003824E0(D_L30_001DD544, D_L30_001DD540);
                    particle->frame = params->phase;
                    particle->scale = D_L30_001DD548;
                    particle->alpha = D_L30_001DD52C;
                }
                particle->pos[1] -= D_L30_001DD554 / (f32)(params->life + 2);
                age_fraction = func_L03_0034B440(1, 0, 0, (f32)particle->frames_left, (f32)params->life, 1.0f);
                params->phase = params->phase + params->speed;
                if (params->phase > 255.0f) {
                    params->phase = params->phase - 255.0f;
                }
                particle->frame = params->phase;
                particle->colour = (func_L30_0034E4D0(moby, 0) & 0xFFFFFF) | ((s32)(D_L30_001DD538 * (1.0f - age_fraction)) << 24);
            }
        }
    }
}
/* localdecomp:end func_L30_0034E548 */

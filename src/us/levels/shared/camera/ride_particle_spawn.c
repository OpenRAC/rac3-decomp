#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/moby.h"



/* localdecomp:start func_L01_003CFFB0 */
__asm__(".extern D_L01_001DF320, 4");
__asm__(".extern D_L01_001DF324, 4");
__asm__(".extern D_L01_001DF328_003CFFB0, 4");
__asm__(".extern D_L01_001DF32C, 4");
__asm__(".extern D_L01_001DF330, 4");
__asm__(".extern D_L01_001DF334, 4");
typedef struct RideParticle {
    f32 pos[4];
    f32 size, age, angle, spin, scale;
    s32 color;
    struct RideParticle *next;
} RideParticle;
extern f32 ride_particle_spin_min_us;
extern f32 ride_particle_spin_max_us;
extern f32 D_L01_001DF328_003CFFB0;
extern f32 ride_particle_radius_max_us;
extern f32 ride_particle_opacity_min_us;
extern f32 ride_particle_opacity_max_us;
/* Returns 0 when none is free. */
u8 *ride_particle_spawn_us(u8 *obj, struct RideParticlesRecord *state, f32 *pos, f32 scale) {
    extern f32 func_L01_00440978(void);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 func_L01_004408C0(f32, f32);
    extern s32 func_L01_0040D020(s32, s32, f32);
    RideParticle *p = state->node_138;
    if (p == 0) return 0;
    state->node_138 = p->next;
    *(vu0_q *)p = *(vu0_q *)pos;
    p->angle = func_L01_00440978();
    p->spin = rand_range_signed_us(ride_particle_spin_min_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, ride_particle_spin_max_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    p->size = func_L01_004408C0(D_L01_001DF328_003CFFB0, ride_particle_radius_max_us);
    p->scale = func_L01_004408C0(ride_particle_opacity_min_us, ride_particle_opacity_max_us) * scale;
    p->age = 0.0f;
    p->color = func_L01_0040D020(state->unk_14, state->unk_18, func_L01_004408C0(p->age, 1.0f));
    if (state->node_13C) {
        RideParticle *q = state->node_13C;
        if (p->pos[2] < q->pos[2]) {
            p->next = q;
            state->node_13C = p;
        } else {
            while (q->next && q->next->pos[2] < p->pos[2]) q = q->next;
            p->next = q->next;
            q->next = p;
        }
    } else {
        state->node_13C = p;
        p->next = 0;
    }
    return (u8 *)p;
}
/* localdecomp:end func_L01_003CFFB0 */

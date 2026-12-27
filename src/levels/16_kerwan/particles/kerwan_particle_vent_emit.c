#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L16_003E8330 */

extern f32 kerwan_vent_point_y;
extern f32 kerwan_vent_point_z;
extern f32 kerwan_vent_point_divisor;
__asm__(".extern D_L16_001DF60C, 4");
__asm__(".extern D_L16_001DF610, 4");
__asm__(".extern D_L16_001DF614, 4");

extern f32 rand_range(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

/* Sends two sprays of particles from the moby in opposite z directions with some random sideways
   velocity, then stores a random delay of 90 to 180 sixtieths, converted to frames, in its
   private data. */
void kerwan_particle_vent_emit(struct Moby *moby) {
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 velocity_local;
    vu0_q zero;
    f32 scale;
    struct KerwanParticleVentEmitVars *delay;
    s32 count;
    u8 *matrix;

    scale = 1.0f / kerwan_vent_point_divisor;
    zero = 0;
    *(vu0_q *)&velocity_local = zero;
    *(vu0_q *)&velocity = zero;
    matrix = moby->matrix;
    delay = moby->pvar;
    velocity_local.x = 0.040000003f;
    velocity.y = kerwan_vent_point_y * scale;
    velocity.z = kerwan_vent_point_z * scale;
    point = velocity;
    velocity_local.y = rand_range(-1.0f, 1.0f) * 0.020000001f;
    velocity_local.z = -0.040000003f;
    velocity = velocity_local;
    vec_rotate_by_matrix(&velocity, &velocity, matrix);
    count = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, count, 0, 0, 0.040000003f, 2.5f, 15.0f, 1.0f);
    velocity.x = 0.040000003f;
    velocity.y = rand_range(-1.0f, 1.0f) * 0.020000001f;
    velocity.z = -0.048000004f;
    vec_rotate_by_matrix(&velocity, &velocity, matrix);
    count = rand_int(3, 6);
    moby_particle_spray(moby, &point, 0.0f, &velocity, count, 3, 0, 0.040000003f, 2.5f, 15.0f, 1.0f);
    count = rand_int(0x5A, 0xB4);
    delay->unk_00 = (count * 5 + 2) / 6;
}
/* localdecomp:end func_L16_003E8330 */

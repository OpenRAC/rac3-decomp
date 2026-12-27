#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L16_003E56F0 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_int(s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern f32 twin_side_spray_height;
__asm__(".extern D_L16_001DF484, 4");
extern f32 twin_side_spray_reference_scale;
__asm__(".extern D_L16_001DF488, 4");

/* Fires two particle sprays, one to each side of the moby, then sets the timer in its pvars to a
   random delay (75 to 150 frames) before the next. */
void twin_side_spray_emit(struct Moby *moby) {
    vu0_v4 spray_dir;
    vu0_v4 spray_offset;
    s32 count;
    struct TwinSideSprayEmitVars *timer;

    timer = moby->pvar;
    spray_offset = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    spray_offset.z = twin_side_spray_height * (1.0f / twin_side_spray_reference_scale);
    spray_dir = spray_offset;
    spray_offset = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
    spray_offset.x = 0.040000003f;
    spray_offset.z = 0.040000003f;
    vec_rotate_by_matrix(&spray_offset, &spray_offset, moby->matrix);
    count = rand_int(3, 6);
    moby_particle_spray(moby, &spray_dir, 0.0f, &spray_offset, count, 0, 0, 0.040000003f, 0.7f, 15.0f, 1.0f);
    spray_offset.x = -0.040000003f;
    spray_offset.z = 0.048000004f;
    vec_rotate_by_matrix(&spray_offset, &spray_offset, moby->matrix);
    count = rand_int(3, 6);
    moby_particle_spray(moby, &spray_dir, 0.0f, &spray_offset, count, 1, 0, 0.040000003f, 0.7f, 15.0f, 1.0f);
    timer->unk_00 = (rand_int(90, 180) * 5 + 2) / 6;
}
/* localdecomp:end func_L16_003E56F0 */

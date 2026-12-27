#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/collision/cuboid_field_init.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

typedef struct CuboidFieldInitVars {
    s32 cuboid_index;
    f32 alpha;
    s32 charge_frames;
    s32 triggered;
    s32 unk_10;
    s32 sound_slot;
    s32 charge_time;
} CuboidFieldInitVars;

/* localdecomp:start func_L11_003B4FB0 */
extern struct Cuboids *cuboids_003B30A8;
__asm__(".extern D_L11_001DEF00_003B30A8, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags[];
extern void copy_memory_aligned(void *, void *, s32);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void moby_update_bounds(void *);
extern void moby_remove(void *);
extern void camera_pointer_list_add(void *);
extern void moby_set_state(void *, s32, s32);

/* Initializes the effect volume: converts its charge time to 50 Hz frames (values under 10 are
   seconds), takes its position, orientation and size from its cuboid, removes it if its progress
   flag is already set, and starts it in state 1 or 2. */
void cuboid_field_init(struct Moby *moby_ptr) {
    struct Moby *moby = moby_ptr;
    CuboidFieldInitVars *pvars = moby->pvar;
    f32 inv_size;
    f32 len_x;
    f32 len_y;
    f32 size;
    u8 *basis;
    struct Cuboids *cuboids;

    pvars->alpha = 1.0f;
    pvars->sound_slot = -1;
    pvars->charge_frames = 0;
    pvars->unk_10 = 0;
    if (pvars->charge_time < 10) {
        pvars->charge_time = (s32)((f32)pvars->charge_time * 50.0f);
    } else {
        pvars->charge_time = (pvars->charge_time * 5 + 2) / 6;
    }
    basis = moby->matrix;
    cuboids = cuboids_003B30A8;
    moby->mode_flags = moby->mode_flags | 0x145;
    *(vu0_q *)&moby->position = *(vu0_q *)&cuboids[pvars->cuboid_index].pos;
    copy_memory_aligned(basis, &cuboids_003B30A8[pvars->cuboid_index], 0x30);
    len_x = vec_length((&cuboids_003B30A8[pvars->cuboid_index].unk_00[16]));
    len_y = vec_length((&cuboids_003B30A8[pvars->cuboid_index].unk_00[32]));
    size = len_y < len_x ? len_x : len_y;
    inv_size = 1.0f / size;
    moby->scale = moby->pclass->scale * size;
    vec_scale(basis, basis, inv_size);
    vec_scale(&moby->matrix[1], &moby->matrix[1], inv_size);
    vec_scale(&moby->matrix[2], &moby->matrix[2], inv_size);
    moby_update_bounds(moby);
    if (progress_flags[moby->mission + (level_current << 4)] & 0x80) {
        moby_remove(moby);
        return;
    }
    camera_pointer_list_add(moby);
    if (pvars->triggered != 0) {
        pvars->alpha = 0.0f;
        moby_set_state(moby, 1, 1);
    } else {
        pvars->alpha = 1.0f;
        moby_set_state(moby, 2, 1);
    }
}
/* localdecomp:end func_L11_003B4FB0 */

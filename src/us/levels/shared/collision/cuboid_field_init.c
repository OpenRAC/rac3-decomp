#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/collision_types.h"

/* localdecomp:start func_L11_003B30A8 */
typedef struct CuboidFieldCuboid {
    u8 pad0[0x10];
    f32 unk_10[4];
    f32 unk_20[4];
    vu0_q pos;
    u8 pad40[0x40];
} CuboidFieldCuboid;
extern CuboidFieldCuboid *D_L11_001DEF00_003B30A8;
__asm__(".extern D_L11_001DEF00_003B30A8, 16");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags_us[];
extern void copy_memory_aligned_us(void *, void *, s32);
extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_update_bounds_us(void *);
extern void moby_remove_us(void *);
extern void camera_pointer_list_add(void *);
extern void moby_set_state(void *, s32, s32);

/* Sets up a moby from a placement table entry: copies its position and matrix, scales the matrix
 * and the moby scale by the larger axis length, removes it if its level bit says so, else sets
 * state 1 or 2 by a flag. */
void cuboid_field_init_us(struct Moby *moby) {
    struct Moby *obj = moby;
    CuboidFieldInitVars *vars = obj->pvar;
    f32 one = 1.0f;
    f32 inv;
    f32 a;
    f32 b;
    f32 m;
    u8 *dir;
    CuboidFieldCuboid *tbl;

    vars->sound_slot = -1;
    vars->alpha = one;
    vars->charge_frames = 0;
    vars->unk_10 = 0;
    if (vars->charge_time < 10) {
        vars->charge_time = (s32)((f32)vars->charge_time * 60.0f);
    }
    dir = obj->matrix;
    tbl = D_L11_001DEF00_003B30A8;
    obj->mode_flags = obj->mode_flags | 0x145;
    *(vu0_q *)&obj->position = tbl[vars->cuboid_index].pos;
    copy_memory_aligned_us(dir, &D_L11_001DEF00_003B30A8[vars->cuboid_index], 0x30);
    a = vec_length_us(D_L11_001DEF00_003B30A8[vars->cuboid_index].unk_10);
    b = vec_length_us(D_L11_001DEF00_003B30A8[vars->cuboid_index].unk_20);
    m = b < a ? a : b;
    inv = one / m;
    obj->scale = obj->pclass->scale * m;
    vec_scale_us(dir, dir, inv);
    vec_scale_us(&obj->matrix[1], &obj->matrix[1], inv);
    vec_scale_us(&obj->matrix[2], &obj->matrix[2], inv);
    moby_update_bounds_us(obj);
    if (progress_flags_us[obj->mission + (level_current_us << 4)] & 0x80) {
        moby_remove_us(obj);
        return;
    }
    camera_pointer_list_add(obj);
    if (vars->triggered != 0) {
        vars->alpha = 0.0f;
        moby_set_state(obj, 1, 1);
    } else {
        vars->alpha = one;
        moby_set_state(obj, 2, 1);
    }
}
/* localdecomp:end func_L11_003B30A8 */

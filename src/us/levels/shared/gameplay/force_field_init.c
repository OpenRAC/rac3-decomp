#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/collision_types.h"

/* localdecomp:start func_L03_003A36E0 */
extern ForceFieldCuboid *cuboids_starship_phoenix_us;
__asm__(".extern D_L03_001DFB00, 16");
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

/* Initialises a moby from a table record: copies its position and transform, scales it by the
 * record's vector lengths, updates its bounds, removes it if its flag is set, else sets state 1 or
 * 2. */
void force_field_init_us(struct Moby *moby) {
    struct Moby *obj = moby;
    CuboidFieldInitVars *vars = obj->pvar;
    f32 a;
    f32 b;
    u8 *dir;
    ForceFieldCuboid *tbl;

    vars->alpha = 1.0f;
    vars->sound_slot = -1;
    vars->charge_frames = 0;
    vars->unk_10 = 0;
    if (vars->charge_time < 10) {
        vars->charge_time = (s32)((f32)vars->charge_time * 60.0f);
    }
    dir = obj->matrix;
    tbl = cuboids_starship_phoenix_us;
    obj->mode_flags = obj->mode_flags | 0x145;
    *(vu0_q *)&obj->position = tbl[vars->cuboid_index].pos;
    copy_memory_aligned_us(dir, &cuboids_starship_phoenix_us[vars->cuboid_index], 0x30);
    a = vec_length_us(cuboids_starship_phoenix_us[vars->cuboid_index].unk_10);
    b = vec_length_us(cuboids_starship_phoenix_us[vars->cuboid_index].unk_20);
    if (b < a) {
        obj->scale = obj->pclass->scale * a;
        vec_scale_us(&obj->matrix[1], &obj->matrix[1], b / a);
    } else {
        obj->scale = obj->pclass->scale * b;
        vec_scale_us(&obj->matrix[1], &obj->matrix[1], a / b);
    }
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
        vars->alpha = 1.0f;
        moby_set_state(obj, 2, 1);
    }
}
/* localdecomp:end func_L03_003A36E0 */

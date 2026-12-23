#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"

/* localdecomp:start func_L03_003D02A0 */
#include "vu0.h"
typedef int Q_003D02A0 __attribute__((mode(TI)));
extern f32 zero_vector;
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void glint_pieces_spawn(void *, void *, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern void vec_set_length(void *, void *, f32);
extern u8 *moby_spawn_replacement(u8 *, s32, s32);
/* Destroys a breakable moby: plays its sound 0, throws its debris, optionally spawns a
   replacement moby, and adds any of glint pieces, a particle spray and an explosion at a point
   offset along one axis of its matrix (both offsets scale with the moby). It then drops bolts
   and deletes the moby. */
void moby_break_with_effects(u8 *moby, s32 debris_mask, s32 axis_row, s32 spawn_class, s32 with_glints, s32 with_spray, s32 with_explosion, s32 flip, s32 color, f32 forward_offset, f32 height_offset) {
    f32 pos[4];
    f32 offset[4];
    s16 r = axis_row;
    f32 *origin_ptr;
    moby_play_sound(0, 0, moby);
    func_L01_00451FE0(moby, debris_mask, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (spawn_class) {
        moby_spawn_replacement(moby, spawn_class, flip);
    }
    origin_ptr = pos;
    *(Q_003D02A0 *)origin_ptr = *(Q_003D02A0 *)(moby + 0x10);
    *(Q_003D02A0 *)offset = ((Q_003D02A0 *)moby)[r + 12];
    vec_set_length(offset, offset, *(f32 *)(moby + 0x2C) / (*(f32 **)(moby + 0x24))[0x24 / 4] * forward_offset);
    pos[2] += *(f32 *)(moby + 0x2C) / (*(f32 **)(moby + 0x24))[0x24 / 4] * height_offset;
    vec_add_ab(origin_ptr, origin_ptr, offset);
    if (with_glints) {
        glint_pieces_spawn(moby, origin_ptr, 0x14, 0, &zero_vector, color, 0, 0x4B, 4.0f, 0.2000000179f, 0.7f, 1.3f);
    }
    if (with_spray) {
        moby_particle_spray(moby, origin_ptr, 1.0f, &zero_vector, 0xF, 0, 0.0500000045f, 2.5f, 5.0f, 1.0f, 1);
    }
    if (with_explosion) {
        explosion_spawn(origin_ptr, 0, 0, 0, 0, 2, 5, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    }
    func_L01_00451E78(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L03_003D02A0 */

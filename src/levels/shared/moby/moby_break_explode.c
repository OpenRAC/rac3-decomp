#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L20_004015B0 */
#include "vu0.h"


extern u8 final_boss_zero_vector[8];
__asm__(".extern D_L20_001D66B0, 16");
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern u8 *moby_spawn_copy(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void glint_pieces_spawn(void *, void *, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Breaks a moby: plays sound 0 and throws the pieces chosen by piece_mask, then at a point
   offset along one of its axes and above it spawns glints, sprays particles and sets off an
   explosion, drops bolts and removes it. Offsets and blast size scale with the moby's scale. */
void moby_break_explode(struct Moby *moby_ptr, s32 piece_mask, s32 axis, s32 b, s32 glint_colour, f32 axis_offset, f32 height_offset, f32 blast_size) {
    struct Moby *moby = moby_ptr;
    s16 axis_index = axis;
    vu0_v4 point;
    vu0_v4 offset;
    vu0_v4 *origin;

    moby_play_sound(0, 0, moby);
    crate_debris_spawn(moby, piece_mask, final_boss_zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (b != 0) {
        moby_spawn_copy(moby, b);
    }
    origin = &point;
    point = moby->position;
    offset = ((vu0_v4 *)moby_ptr)[axis_index + 12];
    vec_set_length(&offset, &offset, moby->scale / ((ExplodingBreakableClass *)moby->pclass)->unk_24 * axis_offset);
    point.z += moby->scale / ((ExplodingBreakableClass *)moby->pclass)->unk_24 * height_offset;
    vec_add_ab(&point, &point, &offset);
    glint_pieces_spawn(moby, origin, 20, 0, final_boss_zero_vector, glint_colour, 0, 75, 0.5f, 20.0f, 0.3f, 0.6f);
    moby_particle_spray(moby, origin, 1.0f, final_boss_zero_vector, 15, 0, 0.050000004f, 2.5f, 5.0f, 1.0f, 1);
    explosion_spawn((u8 *)origin, 0, 0, 0, 0, 2, 5, 0, moby->scale / ((ExplodingBreakableClass *)moby->pclass)->unk_24 * blast_size, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    bolts_drop_level(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L20_004015B0 */

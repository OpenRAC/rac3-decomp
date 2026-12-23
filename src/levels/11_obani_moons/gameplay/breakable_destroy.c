#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L11_003BDA60 */
extern u8 zero_vector[8];
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_spawn_copy(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Destroys a breakable object: plays its first sound, throws the pieces in piece_mask, drops the
   level's bolts and deletes the moby. It can also leave a moby of wreck_class in its place and
   add glints, a particle spray and an explosion, offset along direction by a distance scaled
   with the moby. */
void breakable_destroy(void *moby, s32 piece_mask, void *direction, s32 unused, s32 wreck_class, s32 glints, s32 spray, s32 explosion, u32 glint_color, f32 offset_distance, f32 radius) {
    vu0_v4 dir, origin, offset, velocity;
    u8 *moby_bytes = moby;
    vu0_v4 *dir_ptr = &dir;
    *(vu0_q *)dir_ptr = *(vu0_q *)direction;
    moby_play_sound(0, 0, moby);
    func_L01_00451FE0(moby, piece_mask, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (wreck_class) moby_spawn_copy(moby, wreck_class);
    *(vu0_q *)&origin = *(vu0_q *)(moby_bytes + 0x10);
    *(vu0_q *)&offset = *(vu0_q *)dir_ptr;
    vec_set_length(&offset, &offset, (*(f32 *)(moby_bytes + 0x2C) / *(f32 *)(*(u8 **)(moby_bytes + 0x24) + 0x24)) * offset_distance);
    vec_add_ab(&origin, &origin, &offset);
    vec_set_length(&velocity, dir_ptr, 0.030000001192092896f);
    if (glints) glint_pieces_spawn(moby, &origin, 1.0f, 15, 0, &velocity, 0.1600000113248825f, 0.5f, 1.0f, glint_color, 0, 58);
    if (spray) moby_particle_spray(moby, &origin, &velocity, 15, 0, 1, 1.5f, 0.020000001415610313f, 2.0f, 6.0f, 1.0f);
    if (explosion) explosion_spawn(&origin, 0, 0, 0, 0, 2, 5, 0, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x7FD68F, 0xFF8400, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0, radius, 0.0f, 0.0f, 0.0f);
    func_L01_00451E78(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L11_003BDA60 */

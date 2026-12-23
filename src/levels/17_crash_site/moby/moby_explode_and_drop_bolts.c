#include "common.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef struct CountdownSparkMoby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x75];
    u16 f96;
} CountdownSparkMoby;

/* localdecomp:start func_L17_003BE8C8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BE8C8;
extern s32 zero_vector[2];
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern void moby_spawn_copy(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Destroys a moby with effects: plays its sound 0, throws the pieces in piece_mask, spawns a
   wreck moby of wreck_class (if nonzero) and, as the three switches ask, glint debris, a
   particle spray and an explosion at a point offset along its up axis. Then drops its bolts and
   deletes it. */
void moby_explode_and_drop_bolts(u8 *moby, s32 piece_mask, s32 wreck_class, f32 offset, f32 blast_size, s32 with_glints, s32 with_spray, s32 with_explosion, s32 glint_color, s32 color_a, s32 color_b, s32 color_c, s32 color_d, u8 flag) {
    V4_3BE8C8 center, up;
    V4_3BE8C8 *center_ptr;

    moby_play_sound(0, 0, moby);
    func_L01_00451FE0(moby, piece_mask, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (wreck_class != 0) moby_spawn_copy(moby, wreck_class);
    center_ptr = &center;
    center = *(V4_3BE8C8 *)(moby + 0x10);
    up = *(V4_3BE8C8 *)(moby + 0xE0);
    vec_set_length(&up, &up, *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * offset);
    vec_add_ab(&center, &center, &up);
    if (with_glints != 0) {
        glint_pieces_spawn(moby, center_ptr, *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 4.0f, 0x14, 0,
                          zero_vector, 0.20000002f, 1.0f, 1.5f, glint_color, 0, 0x4B);
    }
    if (with_spray != 0) {
        moby_particle_spray(moby, center_ptr, 1.0f, zero_vector, 0xF, 0, 0.050000004f, 2.5f, 5.0f, 1.0f, 1);
    }
    if (with_explosion != 0) {
        explosion_spawn((u8 *)center_ptr, 0, 0, 0, 0, 4, 5, 0,
                          *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * blast_size, 0.0f, 0.0f, 0.0f,
                          flag, 1, 0, 0, 0, 0, 0x1000000, 0, color_a, color_b, 0, 0, 0, 0, color_c, color_d, 0, 0);
    }
    func_L01_00451E78(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L17_003BE8C8 */

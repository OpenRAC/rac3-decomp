#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L22_003E9FF0 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);

/* Spawns a moby of class oclass copying the parent's relative scale, position, rotation and the
   eight bytes at +0x38, and returns it (0 if no slot is free). */
u8 *moby_l22_spawn_copy(u8 *parent, s32 moby_class)
{
    u8 *moby = moby_spawn(moby_class, 128);

    if (moby != 0) {
        *(u16 *)(moby + 50) = 255;
        moby[49] = 1;
        *(f32 *)(moby + 44) *= *(f32 *)(parent + 44) / *(f32 *)(*(u8 **)(parent + 36) + 36);
        *(u128_t *)(moby + 16) = *(u128_t *)(parent + 16);
        *(u128_t *)(moby + 240) = *(u128_t *)(parent + 240);
        *(long *)(moby + 56) = *(long *)(parent + 56);
        *(u16 *)(moby + 52) = 0;
        moby_update_bounds(moby);
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L22_003E9FF0 */

/* localdecomp:start func_L22_003EA088 */
#include "vu0.h"
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_l22_spawn_copy(u8 *, s32);
extern void vec_set_length(void *, void *, f32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
extern u8 zero_vector[8];
__asm__(".extern D_L22_001D66B0, 16");

/* Breaks an object apart: plays its sound, throws debris, glints, particles and an explosion,
   drops its bolts, optionally spawns a replacement moby and removes it. */
void moby_l22_break_apart(u8 *moby, s32 debris_kind, s16 row, s32 replacement_class, s32 glint_color, f32 offset_scale, f32 height_offset, f32 explosion_scale) {
    vu0_v4 center;
    vu0_v4 offset;
    vu0_v4 *burst_pos;
    moby_play_sound(0, 0, moby);
    func_L01_00451FE0(moby, debris_kind, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (replacement_class != 0) {
        moby_l22_spawn_copy(moby, replacement_class);
    }
    *(u128_t *)&center = *(u128_t *)(moby + 16);
    *(u128_t *)&offset = *(u128_t *)(moby + 192 + row * 16);
    burst_pos = &center;
    vec_set_length(&offset, &offset, *(f32 *)(moby + 44) / *(f32 *)(*(u8 **)(moby + 36) + 36) * offset_scale);
    center.z += *(f32 *)(moby + 44) / *(f32 *)(*(u8 **)(moby + 36) + 36) * height_offset;
    vec_add_ab(burst_pos, burst_pos, &offset);
    glint_pieces_spawn(moby, burst_pos, 0.5f, 20, 0, zero_vector, 20.0f, 0.3f, 0.6f, glint_color, 0, 75);
    moby_particle_spray(moby, burst_pos, 1.0f, zero_vector, 15, 0, 1, 0.050000004f, 2.5f, 5.0f, 1.0f);
    explosion_spawn(burst_pos, *(f32 *)(moby + 44) / *(f32 *)(*(u8 **)(moby + 36) + 36) * explosion_scale, 1, 15, 0, 0, 3, 5, 0, 0.0f, 0.0f, 0.0f,
        1, 1, 1, 0, 0, 1, 0x1000000, 0, 0x20408F, 0x5080, 0x3060, 0x202060, 0, 0, 0x7F2080FF, 0x280000FF, 0x5070, 0);
    func_L01_00451E78(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L22_003EA088 */

/* localdecomp:start func_L22_003EA388 */
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_l22_break_apart(u8 *, s32, s16, s32, s32, f32, f32, f32);

/* If damage is queued on the moby, breaks it apart with a fixed set of effects, leaving a class
   0x1EC0 moby. */
void moby_l22_breakable_update(void *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_l22_break_apart(moby, 0x7FF, 0, 0x1EC0, 0x80000020, 1.0f, 0.0f, 1.8f);
    }
}
/* localdecomp:end func_L22_003EA388 */

/* localdecomp:start func_L22_003EA3F0 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 flame_jet_nozzle_offset_mylon[8];
__asm__(".extern D_L22_001DF390, 8");

/* Update of a flame jet: in state 0 emits one flame particle per frame for 292 frames, then
   moves to state 1. */
void moby_l22_flame_jet_update(u8 *moby) {
    vu0_v4 spawn_pos;
    vu0_v4 velocity;
    vu0_v4 nozzle_offset;
    u8 *matrix;
    f32 f20, f21, f22, f23;
    if (moby[0x20] == 0) {
        s32 frames = *(u16 *)(moby + 0x96) + 1;
        *(u16 *)(moby + 0x96) = frames;
        if ((u16)frames >= 0x125) {
            moby_set_state(moby, 1, -1);
            return;
        }
        matrix = moby + 0xC0;
        mat3_from_euler_vu0(matrix, moby + 0xF0);
        f20 = -0.051f;
        vec_rotate_by_matrix(&nozzle_offset, flame_jet_nozzle_offset_mylon, matrix);
        vec_add_ba(&spawn_pos, moby + 0x10, &nozzle_offset);
        vec_set_length(&velocity, matrix, f20);
        velocity.z += f20;
        vec_jitter(&spawn_pos, 0.01f);
        vec_jitter(&velocity, 0.02f);
        vec_rotate_by_matrix(&velocity, &velocity, matrix);
        f22 = 210000.0f;
        f21 = rand_range(0.25f, 0.35f) * f22;
        f23 = rand_range(0.7f, 0.9f) * f22;
        particle_spawn_flame(&spawn_pos, &velocity, 17, 0x808080, 30, 96, 32, f21, f23, rand_range(-0.007f, -0.01f), 0);
    }
}
/* localdecomp:end func_L22_003EA3F0 */

#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_003E8068 */
#include "vu0.h"
/* from `koros_breakable_cone_queue_update` (same effect-spawn shape) */
typedef int u128_t_3E8068 __attribute__((mode(TI)));
__asm__(".extern D_L16_001DF600, 4");
__asm__(".extern D_L16_001DF604, 4");
__asm__(".extern D_L16_001DF608, 4");
extern f32 kerwan_exploding_object_blast_offset_y;
extern f32 kerwan_exploding_object_blast_offset_z;
extern f32 kerwan_exploding_object_blast_scale;
extern s32 damage_queue_get(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
/* When hit, the object bursts: debris, sound, a spawned moby, particles, an explosion above it
   and a bolt drop, and it removes itself. */
void kerwan_exploding_object_update(u8 *moby) {
    vu0_v4 debris_velocity;
    vu0_v4 offset;
    vu0_v4 b;
    f32 height;
    if (damage_queue_get(moby, -1, 0) != 0) {
        *(u128_t_3E8068 *)&debris_velocity = 0;
        debris_velocity.y = -1.0f;
        debris_velocity.z = -0.5f;
        vec_set_length(&debris_velocity, &debris_velocity, 0.0800000057f);
        vec_rotate_by_matrix(&debris_velocity, &debris_velocity, moby + 0xC0);
        func_L01_00451FE0(moby, 0x7F, &debris_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound(0, 0, moby);
        moby_spawn_at_moby(moby, 0x1D25, 0);
        height = 7.61092901f;
        *(u128_t_3E8068 *)&b = 0;
        b.y = kerwan_exploding_object_blast_offset_y;
        b.z = kerwan_exploding_object_blast_offset_z;
        offset = b;
        vec_scale(&offset, &offset, height);
        *(u128_t_3E8068 *)&b = 0;
        b.z = -0.14000002f;
        moby_particle_spray(moby, &offset, 0.1f, &b, 0x14, 0, 0.18f, 1.5f, 20.0f, 1.0f, 0);
        vec_scale(&offset, &offset, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        explosion_spawn(&offset, 0, 0, 0, 0, 2, 5, 0, kerwan_exploding_object_blast_scale * *(f32 *)(moby + 0x2C) * height, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L16_003E8068 */

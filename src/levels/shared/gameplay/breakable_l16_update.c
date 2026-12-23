#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_003E5488 */
/* from `breakable_wreck_1e85_update` (src/levels/05_daxx/L05_003DBE18.c), the same code with level 16's values */
#include "vu0.h"
typedef int u128_t_3E5488 __attribute__((mode(TI)));
extern f32 breakable_l16_spray_height;
__asm__(".extern D_L16_001DF47C, 4");
extern f32 breakable_l16_explosion_scale;
__asm__(".extern D_L16_001DF480, 4");
extern u8 zero_vector[8];
__asm__(".extern D_L16_001D66B0, 16");
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update of a breakable object: any damage plays its break sound, throws debris, particles and
   an explosion, drops bolts and removes it. */
void breakable_l16_update(u8 *moby) {
    vu0_v4 spray_dir;
    vu0_v4 spray_gravity;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x7F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1CB1, 0);
        *(u128_t_3E5488 *)&spray_gravity = 0;
        spray_gravity.z = breakable_l16_spray_height;
        spray_dir = spray_gravity;
        vec_scale(&spray_dir, &spray_dir, 5.6500368f);
        *(u128_t_3E5488 *)&spray_gravity = 0;
        spray_gravity.z = -0.14000001f;
        moby_particle_spray(moby, &spray_dir, 0.1f, &spray_gravity, 0x14, 0, 0, 0.18f, 1.5f, 20.0f, 1.0f);
        vec_scale(&spray_dir, &spray_dir, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&spray_dir, &spray_dir, moby + 0xC0);
        vec_add_ab(&spray_dir, &spray_dir, moby + 0x10);
        explosion_spawn(&spray_dir, 0, 0, 0, 0, 2, 5, 0, breakable_l16_explosion_scale * 5.6500368f * 0.17439000f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L16_003E5488 */

#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

typedef int u128_t_3F07C0 __attribute__((mode(TI)));

typedef int u128_t_3F0A18 __attribute__((mode(TI)));

/* localdecomp:start func_L09_003F07C0 */
#include "vu0.h"

extern u8 zero_vector[8];
__asm__(".extern D_L09_001D66B0, 16");
extern f32 breakable_large_centre_height_tyhrranosis;
__asm__(".extern D_L09_001DF528, 4");
extern f32 breakable_large_blast_scale_tyhrranosis;
__asm__(".extern D_L09_001DF52C, 4");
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

/* When anything hits the prop it plays a sound, throws debris, spawns a moby of class 0x1EE0,
   sprays particles with an explosion above it, drops bolts and removes itself. */
void breakable_prop_large_update(u8 *moby) {
    vu0_v4 centre_offset;
    vu0_v4 fall;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1EE0, 0);
        *(u128_t_3F07C0 *)&fall = 0;
        fall.z = breakable_large_centre_height_tyhrranosis;
        centre_offset = fall;
        vec_scale(&centre_offset, &centre_offset, 8.4480865f);
        *(u128_t_3F07C0 *)&fall = 0;
        fall.z = -0.14000001f;
        moby_particle_spray(moby, &centre_offset, 0.1f, &fall, 0x14, 0, 0, 0.18f, *(f32 *)(moby + 0x2C) * 12.672131f, 20.0f, 1.0f);
        vec_scale(&centre_offset, &centre_offset, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&centre_offset, &centre_offset, moby + 0xC0);
        vec_add_ab(&centre_offset, &centre_offset, moby + 0x10);
        explosion_spawn(&centre_offset, 0, 0, 0, 0, 2, 5, 0, breakable_large_blast_scale_tyhrranosis * 8.4480865f * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFF8A, 0xBD66, 0, 0, 0, 0, 0xFF8A, 0xBD66, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L09_003F07C0 */

/* localdecomp:start func_L09_003F0A18 */
#include "vu0.h"

extern u8 zero_vector[8];
__asm__(".extern D_L09_001D66B0, 16");
extern f32 breakable_small_centre_height_tyhrranosis;
__asm__(".extern D_L09_001DF530, 4");
extern f32 breakable_small_blast_scale_tyhrranosis;
__asm__(".extern D_L09_001DF534, 4");
extern s32 frame_counter;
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
extern f32 rand_range(f32, f32);
extern void moby_colour_pulse(void *, f32 *, s32, s32, f32);

/* When anything hits the prop it plays a sound, throws debris, spawns a moby of class 0x1EAF,
   sprays particles with an explosion above it, drops bolts and removes itself. Until then it
   pulses its color while drawn. */
void breakable_prop_small_update(u8 *moby) {
    vu0_v4 centre_offset;
    vu0_v4 fall;
    f32 *pulse = *(f32 **)(moby + 0x68);

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0xFF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1EAF, 0);
        *(u128_t_3F0A18 *)&fall = 0;
        fall.z = breakable_small_centre_height_tyhrranosis;
        centre_offset = fall;
        vec_scale(&centre_offset, &centre_offset, 2.7311214f);
        *(u128_t_3F0A18 *)&fall = 0;
        fall.z = -0.14000001f;
        moby_particle_spray(moby, &centre_offset, 0.1f, &fall, 0x14, 0, 0, 0.18f, *(f32 *)(moby + 0x2C) * 4.096682f, 20.0f, 1.0f);
        vec_scale(&centre_offset, &centre_offset, *(f32 *)(moby + 0x2C));
        vec_rotate_by_matrix(&centre_offset, &centre_offset, moby + 0xC0);
        vec_add_ab(&centre_offset, &centre_offset, moby + 0x10);
        explosion_spawn(&centre_offset, 0, 0, 0, 0, 2, 5, 0, breakable_small_blast_scale_tyhrranosis * 2.7311214f * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x8EFFFE, 0x40FFFD, 0, 0, 0, 0, 0x8EFFFE, 0x40FFFD, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    } else {
        if (!frame_counter) {
            pulse[1] = rand_range(0.041887905f, 0.12566371f);
        } else if (moby[0x31]) {
            moby_colour_pulse(moby, pulse, 0xB0B0B0B0, 0x60606060, pulse[1]);
        }
    }
}
/* localdecomp:end func_L09_003F0A18 */

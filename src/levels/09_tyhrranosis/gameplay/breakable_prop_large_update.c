#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"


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
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* When anything hits the prop it plays a sound, throws debris, spawns a moby of class 0x1EE0,
   sprays particles with an explosion above it, drops bolts and removes itself. */
void breakable_prop_large_update(struct Moby *moby) {
    vu0_v4 centre_offset;
    vu0_v4 fall;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1EE0, 0);
        *(vu0_q *)&fall = 0;
        fall.z = breakable_large_centre_height_tyhrranosis;
        centre_offset = fall;
        vec_scale(&centre_offset, &centre_offset, 8.4480865f);
        *(vu0_q *)&fall = 0;
        fall.z = -0.14000001f;
        moby_particle_spray(moby, &centre_offset, 0.1f, &fall, 0x14, 0, 0, 0.18f, moby->scale * 12.672131f, 20.0f, 1.0f);
        vec_scale(&centre_offset, &centre_offset, moby->scale);
        vec_rotate_by_matrix(&centre_offset, &centre_offset, moby->matrix);
        vec_add_ab(&centre_offset, &centre_offset, &moby->position);
        explosion_spawn(&centre_offset, 0, 0, 0, 0, 2, 5, 0, breakable_large_blast_scale_tyhrranosis * 8.4480865f * moby->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFF8A, 0xBD66, 0, 0, 0, 0, 0xFF8A, 0xBD66, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L09_003F07C0 */

/* localdecomp:start func_L09_003F0A18 */
#include "vu0.h"

__asm__(".extern D_L09_001D66B0, 16");
extern f32 breakable_small_centre_height_tyhrranosis;
__asm__(".extern D_L09_001DF530, 4");
extern f32 breakable_small_blast_scale_tyhrranosis;
__asm__(".extern D_L09_001DF534, 4");
extern s32 frame_counter;
extern f32 rand_range(f32, f32);
extern void moby_colour_pulse(void *, struct BreakablePropSmallVars *, s32, s32, f32);

/* When anything hits the prop it plays a sound, throws debris, spawns a moby of class 0x1EAF,
   sprays particles with an explosion above it, drops bolts and removes itself. Until then it
   pulses its color while drawn. */
void breakable_prop_small_update(struct Moby *moby) {
    vu0_v4 centre_offset;
    vu0_v4 fall;
    struct BreakablePropSmallVars *pulse = moby->pvar;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0xFF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(moby, 0x1EAF, 0);
        *(vu0_q *)&fall = 0;
        fall.z = breakable_small_centre_height_tyhrranosis;
        centre_offset = fall;
        vec_scale(&centre_offset, &centre_offset, 2.7311214f);
        *(vu0_q *)&fall = 0;
        fall.z = -0.14000001f;
        moby_particle_spray(moby, &centre_offset, 0.1f, &fall, 0x14, 0, 0, 0.18f, moby->scale * 4.096682f, 20.0f, 1.0f);
        vec_scale(&centre_offset, &centre_offset, moby->scale);
        vec_rotate_by_matrix(&centre_offset, &centre_offset, moby->matrix);
        vec_add_ab(&centre_offset, &centre_offset, &moby->position);
        explosion_spawn(&centre_offset, 0, 0, 0, 0, 2, 5, 0, breakable_small_blast_scale_tyhrranosis * 2.7311214f * moby->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x8EFFFE, 0x40FFFD, 0, 0, 0, 0, 0x8EFFFE, 0x40FFFD, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    } else {
        if (!frame_counter) {
            pulse->unk_04 = rand_range(0.041887905f, 0.12566371f);
        } else if (moby->in_view) {
            moby_colour_pulse(moby, pulse, 0xB0B0B0B0, 0x60606060, pulse->unk_04);
        }
    }
}
/* localdecomp:end func_L09_003F0A18 */

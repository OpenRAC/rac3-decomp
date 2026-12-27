#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `breakable_prop_green_burst_update` in
 * src/levels/10_zeldrin_starport/gameplay/breakable_prop_green_burst_update.c. Constants changed
 * from PAL to NTSC-U: 0.02 -> 0.0166667; 37 -> 45.
 */
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L10_003C5200 */
#include "vu0.h"
__asm__(".extern D_L10_001DE930_003C5200, 4");
__asm__(".extern D_L10_001DE934_003C5200, 4");
__asm__(".extern D_L10_001DE938_003C5200, 4");
__asm__(".extern D_L10_001DE93C_003C5200, 4");
__asm__(".extern D_L10_001DE940_003C5200, 4");
__asm__(".extern D_L10_001DE944_003C5200, 4");
extern f32 D_L10_001DE930_003C5200;
extern f32 D_L10_001DE934_003C5200;
extern f32 D_L10_001DE938_003C5200;
extern f32 D_L10_001DE93C_003C5200;
extern f32 D_L10_001DE940_003C5200;
extern f32 D_L10_001DE944_003C5200;
extern struct ParticleTextureLists particle_texture_lists_zeldrin_us;
extern u8 D_L10_001D66B0_003C5200[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);

/* When the moby is hit (`damage_queue_get`), plays a sound, spawns crate-style debris and ten pairs
 * of coloured particles around it with random speeds, some of a second colour. */
void breakable_prop_green_burst_update_starport_us(u8 *m) {
    vu0_v4 p;
    vu0_v4 z;
    vu0_v4 up;
    s32 i;
    s32 col;
    struct Particle *e;

    if (damage_queue_get(m, -1, 0) != 0) {
        moby_play_sound_us(0, 0, m);
        crate_debris_spawn_us(m, 0xF, D_L10_001D66B0_003C5200, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0, 0, 0x23, 0, 3, 1.0f, 1.0f);
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        for (i = 0; i < 10; i++) {
            col = 0x7F00CF88;
            rand_direction_us(&p, D_L10_001DE930_003C5200 * 0.2f, D_L10_001DE930_003C5200);
            vec_add_ab(&p, &p, m + 0x10);
            vec_scale_us(&z, &up, rand_range_us(D_L10_001DE934_003C5200 * 0.5f, D_L10_001DE934_003C5200) * 0.0166666675f);
            if (rand_below_us(2) != 0) {
                col = 0x7F097A46;
            }
            e = particle_spawn_spinning_sprite(&p, &z, 0x2D, rand_int_us(-2, 2), col, 0xCF88, 0,
                                  D_L10_001DE938_003C5200 * 0.5f * 210000.0f, D_L10_001DE938_003C5200 * 210000.0f, D_L10_001DE940_003C5200);
            if (e != 0) {
                e->texture = *particle_texture_lists_zeldrin_us.unk_10;
                e->blend = rand_below_us(2) ? 0x48 : 0x44;
            }
            if (rand_below_us(3) == 0) {
                e = particle_spawn_spinning_sprite(&p, &z, 0x2D, rand_int_us(-2, 2), 0x7F4DBE8A, 0x4DBE8A, 0,
                                      D_L10_001DE93C_003C5200 * 0.7f * 210000.0f, D_L10_001DE93C_003C5200 * 210000.0f, D_L10_001DE944_003C5200);
                if (e != 0) {
                    e->texture = *particle_texture_lists_zeldrin_us.unk_D4;
                    e->blend = rand_below_us(2) ? 0x48 : 0x44;
                }
            }
        }
        bolts_drop_level(m, 1, 0.0f);
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L10_003C5200 */

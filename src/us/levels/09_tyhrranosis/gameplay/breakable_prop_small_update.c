#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003EEBC0 */

typedef struct {
    u8 unk_00[4];
    f32 unk_04;
} P_003EEBC0;


extern u8 D_L09_001D66B0_003EEBC0[8];
__asm__(".extern D_L09_001D66B0_003EEBC0, 16");
extern f32 D_001DF570_sda;
__asm__(".extern D_001DF570_sda, 4");
extern f32 D_001DF574_sda;
__asm__(".extern D_001DF574_sda, 4");
extern s32 frame_counter_tyhrranosis_us;
__asm__(".extern D_L09_001DFC40, 16");

extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);
extern f32 rand_range_us(f32, f32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Breakable moby update: when hit, plays a sound, spawns debris, a burst effect and bolts, then
 * removes itself; otherwise sets a random spin on its vars or calls `moby_colour_pulse` with its tint
 * colors. */
void breakable_prop_small_update_us(struct Moby *m) {
    P_003EEBC0 *p;
    vu0_v4 a;
    vu0_v4 b;

    p = m->pvar;
    if (damage_queue_get(m, -1, 0) != 0) {
        moby_play_sound_us(0, 0, m);
        crate_debris_spawn_us(m, 0xFF, D_L09_001D66B0_003EEBC0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_spawn_at_moby(m, 0x1EAF, 0);
        *(vu0_q *)&b = 0;
        b.z = D_001DF570_sda;
        a = b;
        vec_scale_us(&a, &a, 2.7311213f);
        *(vu0_q *)&b = 0;
        b.z = -0.116666675f;
#ifdef VERSION_KR
        {
            f32 size = m->scale * 1.5f;
            moby_particle_spray_us(m, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, size * 2.7311213f, 20.0f, 1.0f);
        }
#else
        moby_particle_spray_us(m, &a, 0.1f, &b, 0x14, 0, 0, 0.15f, m->scale * 4.096682f, 20.0f, 1.0f);
#endif
        vec_scale_us(&a, &a, m->scale);
        vec_rotate_by_matrix_us(&a, &a, &m->matrix[0]);
        vec_add_ab(&a, &a, &m->position);
#ifdef VERSION_KR
        {
            f32 size = D_001DF574_sda * 2.7311213f;
            explosion_spawn_us(&a, 0, 0, 0, 0, 2, 5, 0, size * m->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x8EFFFE, 0x40FFFD, 0, 0, 0, 0, 0x8EFFFE, 0x40FFFD, 0, 0);
        }
#else
        explosion_spawn_us(&a, 0, 0, 0, 0, 2, 5, 0, D_001DF574_sda * 2.7311213f * m->scale, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x8EFFFE, 0x40FFFD, 0, 0, 0, 0, 0x8EFFFE, 0x40FFFD, 0, 0);
#endif
        bolts_drop_level(m, 1, 0.0f);
        moby_remove_us(m);
    } else if (frame_counter_tyhrranosis_us == 0) {
        p->unk_04 = rand_range_us(DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    } else if (m->in_view != 0) {
        moby_colour_pulse(m, p, 0xB0B0B0B0, 0x60606060, p->unk_04);
    }
}
/* localdecomp:end func_L09_003EEBC0 */

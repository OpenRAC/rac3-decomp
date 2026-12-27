#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

void func_L01_004AA7E8_003B99F8(s32, s32);
s32 func_00382380(void *, s32, s32);
void func_L01_0045F1E8_003B99F8(s32, s32);
void func_L01_004450F0_003B99F8(void *, s32, s32);

/* localdecomp:start func_L02_003B99F8 */
extern s32 D_L02_001D66B0_003B99F8[2];
extern f32 florana_breakable_blast_size_us;
extern f32 florana_breakable_debris_size_us;
__asm__(".extern D_L02_001DDFF0, 4");
__asm__(".extern D_L02_001DDFF4, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);

/* Breaks the moby when `damage_queue_get` allows: plays a sound, spawns crate debris (probably
 * crate_debris_spawn) and effects at its position, drops bolts (probably bolts_drop_level) and
 * removes it. */
void florana_breakable_break_us(struct Moby *self) {
    vu0_v4 a, b;
    f32 inv;

    if (damage_queue_get(self, -1, 0) == 0) return;
    moby_play_sound_us(0, 0, self);
    crate_debris_spawn_us(self, 0x1F, D_L02_001D66B0_003B99F8, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    moby_spawn_at_moby(self, 0x1EA2, 0);
    inv = 1.0f / self->pclass->scale;
    *(vu0_q *)&a = 0;
    vec_scale_us(&a, &a, inv);
    *(vu0_q *)&b = 0;
    b.z = 0.116666675f;
    moby_particle_spray_us(self, &a, &b, 0x14, 0, 0, 0.1f, 0.15f, florana_breakable_debris_size_us * inv * self->scale, 20.0f, 1.0f);
    vec_scale_us(&a, &a, self->scale);
    vec_rotate_by_matrix_us(&a, &a, self->matrix);
    vec_add_ab(&a, &a, &self->position);
    explosion_spawn_us((u8 *)&a, 0, 0, 0, 0, 2, 5, 0, florana_breakable_blast_size_us * inv * self->scale, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
    bolts_drop_level(self, 1, 0.0f);
    moby_remove_us(self);
}
/* localdecomp:end func_L02_003B99F8 */

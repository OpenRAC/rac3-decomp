#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L13_003C39D8 */
typedef struct {
    char _p0[0x24];
    f32 unk_24;
} C_3C5BA0;

extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 func_L01_0032FE90_003C39D8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);
extern u8 D_L13_001D66B0_003C39D8[8];
__asm__(".extern D_L13_001DEBD4, 4");
__asm__(".extern D_L13_001DEBD0_003C39D8, 4");
extern f32 holostar_breakable_b_spray_size_us;
extern f32 D_L13_001DEBD0_003C39D8;

/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 0xF),
   sprays particles and sets off an explosion at a point in its own frame, drops the level's bolts
   and deletes itself. */
void holostar_breakable_update_b_us(HolostarBreakableUpdateBView *m) {
    vu0_v4 v;
    vu0_v4 w;
    f32 inv;

    if (damage_queue_get(m, -1, 0) == 0) {
        return;
    }
    moby_play_sound_us(0, 0, m);
    crate_debris_spawn_us(m, 0xF, D_L13_001D66B0_003C39D8, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    inv = 1.0f / m->unk_24->unk_24;
    *(vu0_q *)&v = 0;
    v.x = -2.2f;
    v.y = -0.64f;
    v.z = 15.1f;
    vec_scale_us(&v, &v, inv);
    *(vu0_q *)&w = 0;
    w.z = -0.116666675f;
    moby_particle_spray_us(m, &v, 0.1f, &w, 0x14, 0, 0, 0.15f, holostar_breakable_b_spray_size_us * inv * m->scale, 20.0f, 1.0f);
    vec_scale_us(&v, &v, m->scale);
    vec_rotate_by_matrix_us(&v, &v, &m->unk_C0);
    vec_add_ab(&v, &v, &m->unk_10);
    func_L01_0032FE90_003C39D8((u8 *)&v, 0, 0, 0, 0, 2, 5, 0, D_L13_001DEBD0_003C39D8 * inv * m->scale, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
    bolts_drop_level(m, 1, 0.0f);
    moby_remove_us(m);
}
/* localdecomp:end func_L13_003C39D8 */

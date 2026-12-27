#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L13_003C5BA0 */
typedef struct {
    char _p0[0x24];
    f32 unk_24;
} C_3C5BA0;

extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);
extern u8 zero_vector[8];
__asm__(".extern D_L13_001DEBA4, 4");
__asm__(".extern D_L13_001DEBA0, 4");
extern f32 holostar_breakable_b_spray_size;
extern f32 holostar_breakable_b_explosion_size;

/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 0xF),
   sprays particles and sets off an explosion at a point in its own frame, drops the level's
   bolts and deletes itself. */
void holostar_breakable_update_b(HolostarBreakableUpdateBView *moby) {
    vu0_v4 point;
    vu0_v4 velocity;
    f32 inverse_scale;

    if (damage_queue_get(moby, -1, 0) == 0) {
        return;
    }
    moby_play_sound(0, 0, moby);
    crate_debris_spawn(moby, 0xF, zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    inverse_scale = 1.0f / moby->unk_24->unk_24;
    *(vu0_q *)&point = 0;
    point.x = -2.2f;
    point.y = -0.64f;
    point.z = 15.1f;
    vec_scale(&point, &point, inverse_scale);
    *(vu0_q *)&velocity = 0;
    velocity.z = -0.14000002f;
    moby_particle_spray(moby, &point, 0.1f, &velocity, 0x14, 0, 0, 0.18f, holostar_breakable_b_spray_size * inverse_scale * moby->scale, 20.0f, 1.0f);
    vec_scale(&point, &point, moby->scale);
    vec_rotate_by_matrix(&point, &point, &moby->unk_C0);
    vec_add_ab(&point, &point, &moby->unk_10);
    explosion_spawn((u8 *)&point, 0, 0, 0, 0, 2, 5, 0, holostar_breakable_b_explosion_size * inverse_scale * moby->scale, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
    bolts_drop_level(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L13_003C5BA0 */

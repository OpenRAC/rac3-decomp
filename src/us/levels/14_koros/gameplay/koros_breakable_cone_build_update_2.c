#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

typedef struct {
    u8 pad_00[0xAA];
    s16 unk_AA;
} KorosConePointTable;

extern u8 D_L14_001D66B0_00353518;
extern s32 D_L14_001D67B8_00353518;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_remove_us(void *);

/* localdecomp:start func_L14_00353518 */
__asm__(".extern D_L14_001DD65C, 4");
__asm__(".extern D_L14_001DD660, 4");
__asm__(".extern D_L14_001DD664, 4");
__asm__(".extern D_L14_001DD668, 4");
__asm__(".extern D_L14_001DD66C, 4");
extern s32 D_L14_001DF240_00353518;
extern f32 koros_cone_burst_offset_x_us;
extern f32 koros_cone_burst_offset_y_us;
extern f32 koros_cone_burst_offset_z_us;
extern f32 koros_cone_explosion_scale_us;
extern f32 koros_cone_reference_scale_us;
extern void draw_callback_add(void *, void *);
extern void koros_breakable_cone_draw(KorosConePointTable *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* Per-frame update of a breakable moby: adds a draw callback and, when `damage_queue_get` says it is
 * hit, plays a sound, spawns crate debris and a particle burst, drops bolts with `bolts_drop_level`
 * (probably bolts_drop_level) and removes the moby. */
void koros_breakable_cone_queue_update_us(struct Moby *a0) {
    vu0_v4 b;
    vu0_v4 a;
    f32 t;
    if (a0->in_view != 0 && D_L14_001DF240_00353518 != 0) {
        draw_callback_add(koros_breakable_cone_draw, a0);
    }
    if (a0->state == 0) {
        D_L14_001D67B8_00353518 = 0;
        a0->state = 1;
    }
    if (damage_queue_get(a0, -1, 0) != 0) {
        moby_play_sound_us(0, 0, a0);
        crate_debris_spawn_us(a0, 0x7F, &D_L14_001D66B0_00353518, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        t = 1.0f / koros_cone_reference_scale_us;
        *(vu0_q *)&a = 0;
        a.x = koros_cone_burst_offset_x_us;
        a.y = koros_cone_burst_offset_y_us;
        a.z = koros_cone_burst_offset_z_us;
        b = a;
        vec_scale_us(&b, &b, t);
        *(vu0_q *)&a = 0;
        a.z = -0.116666675f;
        moby_particle_spray_us(a0, &b, 0.1f, &a, 0x14, 0, 0.15f, 1.5f, 20.0f, 1.0f, 0);
        vec_scale_us(&b, &b, a0->scale);
        vec_rotate_by_matrix_us(&b, &b, a0->matrix);
        vec_add_ab(&b, &b, &a0->position);
        explosion_spawn_us(&b, 0, 0, 0, 0, 2, 5, 0, koros_cone_explosion_scale_us * t * koros_cone_reference_scale_us, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x27B2F3, 0xBDFFF, 0, 0, 0, 0, 0x7F27B2F3, 0x280BDFFF, 0, 0);
        D_L14_001D67B8_00353518 = D_L14_001D67B8_00353518 + 1;
        if (D_L14_001D67B8_00353518 >= 100) {
            skill_point_award(0x11);
        }
        bolts_drop_level(a0, 1, 0.0f);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L14_00353518 */

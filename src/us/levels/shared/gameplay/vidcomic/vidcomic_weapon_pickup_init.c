#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* localdecomp:start func_L30_0034D828 */
#include "vu0.h"
extern s32 D_L30_001DD5CC_0034D828; __asm__(".extern D_L30_001DD5CC_0034D828, 4");
extern s32 D_L30_001DD570_0034D828; __asm__(".extern D_L30_001DD570_0034D828, 4");
extern s32 D_L30_001DD574_0034D828; __asm__(".extern D_L30_001DD574_0034D828, 4");
extern f32 D_L30_001DD58C_0034D828; __asm__(".extern D_L30_001DD58C_0034D828, 4");
extern s32 D_L30_001DD590_0034D828; __asm__(".extern D_L30_001DD590_0034D828, 4");
extern s32 vidcomic_pickup_streak_max_life_us; __asm__(".extern D_L30_001DD5A8, 4");
extern s32 vidcomic_pickup_streak_min_life_us; __asm__(".extern D_L30_001DD5AC, 4");
extern f32 D_L30_001DD5B4_0034D828; __asm__(".extern D_L30_001DD5B4_0034D828, 4");
extern s32 D_L30_001DD5B8_0034D828; __asm__(".extern D_L30_001DD5B8_0034D828, 4");
extern f32 D_L30_001DD608_0034D828; __asm__(".extern D_L30_001DD608_0034D828, 4");
extern f32 D_L30_001DD60C_0034D828; __asm__(".extern D_L30_001DD60C_0034D828, 4");
extern f32 D_L30_001DD610_0034D828; __asm__(".extern D_L30_001DD610_0034D828, 4");
extern f32 D_L30_001DD614_0034D828; __asm__(".extern D_L30_001DD614_0034D828, 4");
extern f32 D_L30_001DD618_0034D828; __asm__(".extern D_L30_001DD618_0034D828, 4");
extern f32 D_L30_001DD61C_0034D828; __asm__(".extern D_L30_001DD61C_0034D828, 4");
extern f32 vidcomic_pickup_scale_type_4_us; __asm__(".extern D_L30_001DD620, 4");
extern struct Hero D_L30_001E1240_0034D828 __attribute__((section(".sdata")));
extern struct Hero D_L30_001E1260_0034D828 __attribute__((section(".sdata")));
extern void vidcomic_pickup_sparkle_update(void *, void *);
extern void vidcomic_pickup_streak_update(void *, void *);
extern void particle_emitter_init(void *, s32, s32, f32, s32, void *);
extern void moby_remove_us(void *);
extern s32 moby_set_class(struct Moby *, s32);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);

/* Initialises a moby: on first use registers two callbacks, clears its vars, removes it unless type
 * (vars+0x14) is 1-5 with a positive count, and for types 1-4 sets the moby class (0x15D5,
 * 0x1C7C-0x1C7E), scale and rotation. */
void vidcomic_weapon_pickup_init_us(struct Moby *a0) {
    struct VidcomicWeaponPickupVars *s = a0->pvar;
    s32 t;
    f32 x, y, z;
    if (D_L30_001DD5CC_0034D828 == 0) {
        D_L30_001DD5CC_0034D828 = 1;
        particle_emitter_init(&D_L30_001E1240_0034D828, D_L30_001DD570_0034D828, D_L30_001DD574_0034D828, D_L30_001DD58C_0034D828, D_L30_001DD590_0034D828, vidcomic_pickup_sparkle_update);
        particle_emitter_init(&D_L30_001E1260_0034D828, vidcomic_pickup_streak_max_life_us, vidcomic_pickup_streak_min_life_us, D_L30_001DD5B4_0034D828, D_L30_001DD5B8_0034D828, vidcomic_pickup_streak_update);
    }
    qzero(s);
    t = s->type;
    if (t < 1 || t > 5 || s->vidcomic_ammo <= 0) {
        moby_remove_us(a0);
        return;
    }
    if (t == 1) {
        moby_set_class(a0, 0x15D5);
        a0->scale = D_L30_001DD614_0034D828 * a0->pclass->scale;
    } else if (t == 2) {
        moby_set_class(a0, 0x1C7C);
        a0->scale = D_L30_001DD618_0034D828 * a0->pclass->scale;
    } else if (t == 3) {
        moby_set_class(a0, 0x1C7D);
        a0->scale = D_L30_001DD61C_0034D828 * a0->pclass->scale;
    } else if (t == 4) {
        moby_set_class(a0, 0x1C7E);
        a0->scale = vidcomic_pickup_scale_type_4_us * a0->pclass->scale;
    }
    refresh_moby_spatial_bounds_from_basis_us(a0);
    a0->prev_key = 0;
    a0->cur_key = 0;
    x = D_L30_001DD608_0034D828;
    y = D_L30_001DD60C_0034D828;
    z = D_L30_001DD610_0034D828;
    a0->mode_flags &= 0xFFFA;
    a0->rotation.x = x;
    a0->rotation.y = y;
    a0->rotation.z = z;
}
/* localdecomp:end func_L30_0034D828 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

typedef struct LayeredWaterScrollVars {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0xC];
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 pad34[0x20];
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    f32 f60[1];
} LayeredWaterScrollVars;

/* localdecomp:start func_L02_003A28A8 */
/* log: first wording, after L04_00356318's `energy_tube_update` */
#include "vu0.h"
typedef int u128_003A28A8 __attribute__((mode(TI)));
extern u8 hero[];
extern u8 *collision_hit_moby __attribute__((section(".data")));
extern s32 level_chunk_is_current_at(void *);
extern void layered_water_init_l02(u8 *, void *);
extern void layered_water_scroll_layers(s32, LayeredWaterScrollVars *);
extern s32 layered_water_uses_third_draw_list(u8 *);
extern void layered_water_draw_l02(void);
extern void draw_callback3_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void hero_change_state_florana(s32, s32);

/* Update function of what is probably a water surface shaped by a path: initializes it, scrolls
   its layers and queues the draw callback. If a moby is linked, it also tests whether the hero
   is touching a moby of class 0x1C7A and then switches the hero to state 0x7D. */
void layered_water_update_l02(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 probe;
    vu0_v4 offset;
    u8 *ratchet;

    if (level_chunk_is_current_at(moby + 0x10) == 0) {
        return;
    }
    if (moby[0x20] == 0) {
        layered_water_init_l02(moby, pvars);
    }
    layered_water_scroll_layers((s32)moby, (LayeredWaterScrollVars *)pvars);
    if (layered_water_uses_third_draw_list(pvars) != 0) {
        draw_callback3_add(layered_water_draw_l02, moby);
    } else {
        draw_callback2_add(layered_water_draw_l02, moby);
    }
    if (*(s32 *)(pvars + 0x98) != -1) {
        *(u128_003A28A8 *)&probe = *(u128_003A28A8 *)(hero + 0x80);
        ratchet = hero;
        vec_set_length(&offset, *(u8 **)(ratchet + 0x25C0) + 0xE0, 0.75f);
        vec_add_ab(&probe, &offset, &probe);
        if (coll_sphere_push(&probe, 0, *(u8 **)(ratchet + 0x25C0), 0.5f) != 0 && collision_hit_moby != 0 &&
            *(s16 *)(collision_hit_moby + 0xAA) == 0x1C7A && *(s32 *)(ratchet + 0x25C4) != 0x7D) {
            hero_change_state_florana(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L02_003A28A8 */

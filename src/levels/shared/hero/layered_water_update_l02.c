#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"

typedef struct LayeredWaterScrollVars {
    u8 pad00[0x10];
    s32 unk_10;
    s32 unk_14;
    u8 pad18[0xC];
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    u8 pad34[0x20];
    f32 unk_54;
    f32 unk_58;
    u8 pad5C[4];
    f32 unk_60[1];
} LayeredWaterScrollVars;

/* localdecomp:start func_L02_003A28A8 */
#include "vu0.h"
extern struct Hero hero;
extern struct Moby *collision_hit_moby __attribute__((section(".data")));
extern s32 level_chunk_is_current_at(void *);
extern void layered_water_init_l02(struct Moby *, void *);
extern void layered_water_scroll_layers(s32, LayeredWaterScrollVars *);
extern s32 layered_water_uses_third_draw_list(struct LayeredWaterVars *);
extern void layered_water_draw_l02(void);
extern void draw_callback3_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void hero_change_state_florana(s32, s32);

/* Update function of what is probably a water surface shaped by a path: initializes it, scrolls
   its layers and queues the draw callback. If a moby is linked, it also tests whether the hero
   is touching a moby of class 0x1C7A and then switches the hero to state 0x7D. */
void layered_water_update_l02(struct Moby *moby) {
    struct LayeredWaterVars *pvars = moby->pvar;
    vu0_v4 probe;
    vu0_v4 offset;
    struct Hero *ratchet;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    if (moby->state == 0) {
        layered_water_init_l02(moby, pvars);
    }
    layered_water_scroll_layers((s32)moby, (LayeredWaterScrollVars *)pvars);
    if (layered_water_uses_third_draw_list(pvars) != 0) {
        draw_callback3_add(layered_water_draw_l02, moby);
    } else {
        draw_callback2_add(layered_water_draw_l02, moby);
    }
    if (pvars->unk_98 != -1) {
        *(vu0_q *)&probe = *(vu0_q *)&hero.pos;
        ratchet = &hero;
        vec_set_length(&offset, &ratchet->body_moby->matrix[2], 0.75f);
        vec_add_ab(&probe, &offset, &probe);
        if (coll_sphere_push(&probe, 0, ratchet->body_moby, 0.5f) != 0 && collision_hit_moby != 0 &&
            collision_hit_moby->oclass == 0x1C7A && ratchet->state != 0x7D) {
            hero_change_state_florana(0x7D, 1);
        }
    }
}
/* localdecomp:end func_L02_003A28A8 */

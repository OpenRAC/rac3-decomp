#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} FireHazardActivateSprite;

/* localdecomp:start func_L07_003A6C90 */
/* Arms an idle fire hazard at a position with its delay, burn and period times in frames, its
   controller and trigger key, lays out its 3x3 grid of points and creates their sprites. Returns
   0 if it is already in use. */
s32 fire_hazard_activate(struct Moby *moby, void *position, s16 arg_80, s16 delay, s16 burn, s16 period, s32 controller, s32 key) {
    extern void particle_free(void *);
    extern u8 *particle_spawn_on_moby(void *, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
    f32 centre[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    struct FireHazardVars *vars = moby->pvar;
    void **sprites;
    u8 *grid;
    s32 i;
    s32 j;
    s32 three;
    s32 one;
    FireHazardActivateSprite *sprite;
    if (vars->key != -1) return 0;
    moby->update_dist = 0x40;
    moby->draw_dist = 0x40;
    moby->in_view = 1;
    moby->scale = moby->pclass->scale;
    vars->position = moby->position;
    *(vu0_q *)&moby->position = *(vu0_q *)position;
    vars->unk_80 = arg_80;
    vars->unk_7C = period - (delay + burn);
    vars->controller = controller;
    vars->unk_6C |= 1;
    vars->key = key;
    vars->delay = delay;
    vars->burn = burn;
    *(vu0_q *)centre = *(vu0_q *)&moby->position;
    centre[2] += 0.5f;
    j = 0;
    sprites = (void **)&vars->grid[144];
    three = 3;
    one = 1;
    grid = vars->grid;
    for (; j < 9; j++) {
        *(vu0_q *)point = *(vu0_q *)centre;
        point[0] += (one - j / three) * 1.1f;
        point[1] += (one - j % three) * 1.1f;
        *(vu0_q *)grid = *(vu0_q *)point;
        grid += 16;
    }
    for (i = 0; i < 9; i++) {
        if (sprites[i]) particle_free(sprites[i]);
        sprite = particle_spawn_on_moby((u8 *)vars->grid + i * 16, 0, 0x18204080, -1, 1, -1, 0, -1, 0.0f, 0.5f, 1.0f, 0, 0);
        sprites[i] = sprite;
        if (sprite) sprite->unk_18 -= 0.75f;
    }
    return 1;
}
/* localdecomp:end func_L07_003A6C90 */

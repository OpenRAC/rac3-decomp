#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L23_00309798 */
extern struct Moby *moby_spawn(s32, s32);
extern s32 light_add(void *, s32, f32, f32);
extern u8 *charge_shot_hero_moby_slot;
extern u8 D_L23_001D6160;
extern s32 D_L23_001D6164;
extern long D_L23_001D6168;
extern u8 charge_shot_screen_tint;
extern s32 D_L23_001D6174;
extern long D_L23_001D6178;
__asm__(".extern D_L23_001DC5F4, 4");
__asm__(".extern D_L23_001D6160, 16");
__asm__(".extern D_L23_001D6164, 16");
__asm__(".extern D_L23_001D6168, 16");
__asm__(".extern D_L23_001D6170, 16");
__asm__(".extern D_L23_001D6174, 16");
__asm__(".extern D_L23_001D6178, 16");
/* Spawns the single moby of class 0x5F3 (probably a chargeable shot) for owner at pos, with a
   light, and records it in `charge_shot_hero_moby_slot`. Returns the new moby, or 0 if none could be spawned;
   a moby spawned while the slot was already taken is returned uninitialized. */
struct Moby *charge_shot_spawn(u8 *owner, vu0_q *pos) {
    struct Moby *moby = moby_spawn(0x5F3, 0x80);
    struct ChargeShotVars *vars;
    if (moby != 0 && charge_shot_hero_moby_slot == 0) {
        moby->parent = owner;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        vars = moby->pvar;
        *(vu0_q *)&moby->position = *pos;
        D_L23_001D6164 = 0xFF;
        D_L23_001D6174 = 0xFFFFFF;
        D_L23_001D6178 = 0x1F00000042L;
        charge_shot_hero_moby_slot = moby;
        D_L23_001D6168 = 0;
        D_L23_001D6160 = 0;
        charge_shot_screen_tint = 0;
        vars->charge_frames = 0;
        vars->light = light_add(pos, 0, 0.0f, 0.0f);
    }
    return moby;
}
/* localdecomp:end func_L23_00309798 */

/* localdecomp:start func_L23_00309888 */
__asm__(".extern D_L23_001DC5F4, 4");

/* Spawns the shot if there is none, storing variant in its pvars, then moves it to pos and marks
   it as still being charged this frame. */
void charge_shot_hold(u8 *owner, vu0_v4 pos, s32 variant) {
    struct Moby *moby;
    struct ChargeShotVars *vars;
    if (charge_shot_hero_moby_slot == 0) {
        charge_shot_spawn(owner, (vu0_q *)&pos);
        if (charge_shot_hero_moby_slot == 0) {
            return;
        }
        moby = charge_shot_hero_moby_slot;
        vars = moby->pvar;
        if (moby->oclass != 0x5F3) {
            return;
        }
        vars->variant = variant;
    }
    moby = charge_shot_hero_moby_slot;
    vars = moby->pvar;
    *(vu0_v4 *)&moby->position = pos;
    vars->charge_requested = 1;
}
/* localdecomp:end func_L23_00309888 */

#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0064E8F8 */

extern HeroFloatEffectMoby *moby_spawn(s32, s32);
extern void moby_update_bounds(HeroFloatEffectMoby *);
extern s32 moby_play_sound_mp(s32, s32, u8 *);
extern f32 vec_length_xy(void *);
extern s32 func_L01_0040E728(void *, void *, f32);
extern void hero_float_height_update_mp(HeroFloatStateView *);

/* State handler for hero states 0x7E and 0x90: spawns a class 0x52A moby once, fades it in while
   keeping it on the hero's moby, damps the hero's horizontal speed and runs `hero_float_height_update_mp`,
   which bobs him at water height. */
void hero_state_float_mp(HeroFloatStateView *ratchet)
{
    u8 *velocity;

    if (ratchet->obj == 0) {
        ratchet->obj = moby_spawn(0x52A, 0x80);
        if (ratchet->obj != 0) {
            ratchet->obj->unk_10 = ratchet->unk_A0;
            ratchet->obj->unk_F0 = ratchet->unk_B0;
            ratchet->obj->unk_32 = 0x40;
            ratchet->obj->unk_31 = 1;
            ratchet->obj->unk_30 = 0;
            ratchet->obj->unk_23 = 0;
            ratchet->obj->unk_34 |= 0x800;
            moby_update_bounds(ratchet->obj);
            moby_play_sound_mp(0, 0, (u8 *)ratchet->obj);
        }
    }
    if (ratchet->obj != 0) {
        ratchet->obj->unk_23 += 6;
        if (ratchet->obj->unk_23 > 0x80) {
            ratchet->obj->unk_23 = 0x80;
        }
        ratchet->obj->unk_10 = ratchet->src->unk_10;
        ratchet->obj->unk_F0 = ratchet->src->unk_F0;
        moby_update_bounds(ratchet->obj);
    }
    velocity = ratchet->velocity;
    ratchet->unk_128 = 0;
    func_L01_0040E728(velocity, velocity, vec_length_xy(velocity) * 0.90400004f);
    hero_float_height_update_mp(ratchet);
}
/* localdecomp:end func_L39_0064E8F8 */

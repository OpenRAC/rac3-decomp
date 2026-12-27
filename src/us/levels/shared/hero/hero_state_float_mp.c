#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0064C050 */

extern HeroFloatEffectMoby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(HeroFloatEffectMoby *);
extern s32 moby_play_sound_mp(s32, s32, u8 *);
extern f32 vec_length_xy_us(void *);
extern s32 func_L01_0040C1F8(void *, void *, f32);
extern void hero_float_height_update_mp_us(HeroFloatStateView *);

/* State handler for hero states 0x7E and 0x90: spawns a class 0x52A moby once, fades it in while
   keeping it on the hero's moby, damps the hero's horizontal speed and runs
   `hero_float_height_update_mp`, which bobs him at water height. */
void hero_state_float_mp_us(HeroFloatStateView *p)
{
    u8 *s;

    if (p->obj == 0) {
        p->obj = moby_spawn_us(0x52A, 0x80);
        if (p->obj != 0) {
            p->obj->unk_10 = p->unk_A0;
            p->obj->unk_F0 = p->unk_B0;
            p->obj->unk_32 = 0x40;
            p->obj->unk_31 = 1;
            p->obj->unk_30 = 0;
            p->obj->unk_23 = 0;
            p->obj->unk_34 |= 0x800;
            moby_update_bounds_us(p->obj);
            moby_play_sound_mp(0, 0, (u8 *)p->obj);
        }
    }
    if (p->obj != 0) {
        p->obj->unk_23 += 5;
        if (p->obj->unk_23 > 0x80) {
            p->obj->unk_23 = 0x80;
        }
        p->obj->unk_10 = p->src->unk_10;
        p->obj->unk_F0 = p->src->unk_F0;
        moby_update_bounds_us(p->obj);
    }
    s = p->velocity;
    p->unk_128 = 0;
    func_L01_0040C1F8(s, s, vec_length_xy_us(s) * 0.92f);
    hero_float_height_update_mp_us(p);
}
/* localdecomp:end func_L39_0064C050 */

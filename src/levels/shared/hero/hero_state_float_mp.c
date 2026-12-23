#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0064E8F8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x10];
    u128_t q10;
    u8 p20[3];
    u8 b23;
    u8 p24[0xC];
    u8 b30;
    u8 b31;
    u16 h32;
    u16 h34;
    u8 p36[0xBA];
    u128_t qF0;
} HeroFloatEffectMoby;
typedef struct {
    u8 p0[0xA0];
    u128_t qA0;
    u128_t qB0;
    u8 pC0[0x60];
    u8 b120[8];
    s32 w128;
    u8 p12C[0x12C8];
    HeroFloatEffectMoby *obj;
    u8 p13F8[0x112C];
    HeroFloatEffectMoby *src;
} HeroFloatStateView;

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
            ratchet->obj->q10 = ratchet->qA0;
            ratchet->obj->qF0 = ratchet->qB0;
            ratchet->obj->h32 = 0x40;
            ratchet->obj->b31 = 1;
            ratchet->obj->b30 = 0;
            ratchet->obj->b23 = 0;
            ratchet->obj->h34 |= 0x800;
            moby_update_bounds(ratchet->obj);
            moby_play_sound_mp(0, 0, (u8 *)ratchet->obj);
        }
    }
    if (ratchet->obj != 0) {
        ratchet->obj->b23 += 6;
        if (ratchet->obj->b23 > 0x80) {
            ratchet->obj->b23 = 0x80;
        }
        ratchet->obj->q10 = ratchet->src->q10;
        ratchet->obj->qF0 = ratchet->src->qF0;
        moby_update_bounds(ratchet->obj);
    }
    velocity = ratchet->b120;
    ratchet->w128 = 0;
    func_L01_0040E728(velocity, velocity, vec_length_xy(velocity) * 0.90400004f);
    hero_float_height_update_mp(ratchet);
}
/* localdecomp:end func_L39_0064E8F8 */

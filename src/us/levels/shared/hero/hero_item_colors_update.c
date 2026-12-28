#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/effects_types.h"


typedef struct {
    u8 pad0[0x1340];
    struct Moby *unk_1340;
    struct Moby *unk_1344;
    struct Moby *unk_1348;
    u8 pad134C[0x1390 - 0x134C];
    struct Moby *unk_1390;
    u8 pad1394[0x2890 - 0x1394];
    f32 unk_2890;
    f32 unk_2894;
    f32 unk_2898;
    f32 unk_289C;
} HeroItemPulseState;


extern struct Hero hero_us;
extern s32 game_mode_current_us;
/* localdecomp:start func_L01_0050E500 */
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void moby_colour_pulse(struct Moby *, f32 *, s32, s32, f32);

/* Per-frame update of the level's coloured light nodes: advances their phase angles and blends
 * their colours with colour_lerp along a sine, at different speeds depending on `game_mode_current_us`. */
void hero_item_colors_update_us(void)
{
    struct Moby *node;

    node = ((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_1340;
    if (node != 0) {
        if (game_mode_current_us == 2)
            ((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2890 = angle_add_us(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2890, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME);
        else
            ((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2890 = angle_add_us(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2890, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        node->glow_color = colour_lerp_us(0xd2d2d2, 0x285050,
                                      fast_sin_us(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2890) * 0.5f + 0.5f);
    }
    node = ((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_1344;
    if (node != 0) {
        if (game_mode_current_us != 2) {
            f32 limit;
            s32 which;

            limit = angle_add_us(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2894, DEG_TO_RAD(170.0f) * NTSC_FRAME_TIME);
            ((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2894 = limit;
            which = 0x1ee628;
            if (limit > 0.0f && limit < DEG_TO_RAD(110.0f)) {
                which = 0x1e1ed2;
            }
            node->glow_color = colour_lerp_us(node->glow_color, which, 0.07f);
        } else {
            ((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2894 = angle_add_us(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2894, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
            node->glow_color = colour_lerp_us(0x1e1ed2, 0x1e1e50,
                                          fast_sin_us(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_2894) * 0.5f + 0.5f);
        }
    }
    if (((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_1348 != 0) {
        if (game_mode_current_us == 2)
            moby_colour_pulse(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_1348, &hero_us.unk_288E[10], 0xdcdcdc, 0x323232, DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME);
        else
            moby_colour_pulse(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_1348, &hero_us.unk_288E[10], 0xdcdcdc, 0x323232, DEG_TO_RAD(140.0f) * NTSC_FRAME_TIME);
    }
    node = ((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_1390;
    if (node != 0) {
        f32 a;
        s32 which;

        a = angle_add_us(((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_289C, DEG_TO_RAD(170.0f) * NTSC_FRAME_TIME);
        ((HeroItemPulseState *)&(*(struct Hero *)&hero_us))->unk_289C = a;
        which = 0x5a5a5a;
        if (a > 0.0f && a < DEG_TO_RAD(70.0f)) {
            which = 0xaac8aa;
        }
        node->glow_color = colour_lerp_us(node->glow_color, which, 0.15f);
    }
}
/* localdecomp:end func_L01_0050E500 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"


extern s32 hero_back_pick(s32, s32 *, s32 *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 hero_item_in_slot(s32);
/* localdecomp:start func_L01_0050B518 */
extern struct Hero D_1A4BE0;
extern s32 hero_back_owner(s32, s32 *);

/*
 * Keeps the hero's two back-carried mobys playing the right animation: blends both to the one
 * picked by hero_back_pick, or to animation 1 with a speed that depends on the hero state, only
 * when the mode is 2.
 */
void hero_back_follow_anim_us(s32 a0, s32 a1, f32 f12)
{
    u8 *p1;
    u8 *p2;
    s32 out0;
    s32 out1;
    s32 flag;
    s32 s0;
    f32 f20 = f12;

    if (D_1A4BE0.item_slots[3].state != 2)
        return;
    p1 = (u8 *)D_1A4BE0.item_slots[3].moby;
    p2 = (u8 *)D_1A4BE0.item_slots[3].moby2;
    if (p1 == 0)
        return;
    if (p2 == 0)
        return;

    if (hero_back_pick(a0, &out0, &out1) != 0 && a0 != 0) {
        if (p1[0x43] != out0) {
            s0 = (s32)f20;
            moby_anim_blend_us(p1, out0, a1, s0);
            moby_anim_blend_us(p2, out1, a1, s0);
        }
        return;
    }

    flag = 1;
    if (D_1A4BE0.state_type == 0) {
        if (hero_back_owner(p1[0x43], &a0) != 0 && a0 == 0)
            flag = 0;
    }
    if (flag == 0)
        return;

    s0 = 7;
    if (D_1A4BE0.prev_state == 8) {
        if (hero_item_in_slot(3) == 2)
            s0 = 0x13;
    }
    if (p1[0x43] != 1)
        moby_anim_blend_us(p1, 1, 0, s0);
    if (p2[0x43] != 1)
        moby_anim_blend_us(p2, 1, 0, s0);
}
/* localdecomp:end func_L01_0050B518 */

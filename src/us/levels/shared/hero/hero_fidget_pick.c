#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;

/* localdecomp:start func_L01_00502930 */



extern s32 hero_low_health_fidget_cooldown_us[];
extern HeroWalkAnimHeroFidget hero_fidget_table_us[];
extern s32 level_current_us;        /* the level number; no size hint: Ps2EeAs reads it with `lui` */
extern s32 hero_low_health(void);
extern s32 hero_item_in_slot(s32 slot);
extern f32 rand_range_us(f32 lo, f32 hi);
extern s32 coll_line_us(void *from, void *to, s32 mask, void *skip, s32 unk);

/* Each idle frame picks a fidget (into *out) to play, or none. */
s32 hero_fidget_pick_us(s32 *out) {
    struct Hero *hero = (struct Hero *)(&hero_us);
    s32 ready[20];
    s32 count = 0;
    s32 i;
    f32 total;
    f32 roll;

    if (hero->fidget_cooldown != 0) {
        return 0;
    }
    if (hero_low_health()) {
        *out = 3;
        if (hero_low_health_fidget_cooldown_us[0] != 0) {
            return 0;
        }
        if ((*(u32 *)&hero->anim_flags & 2) == 0) {
            return 0;
        }
        if (rand_range_us(0.0f, 1.0f) < 0.33f) {
            return 1;
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        HeroWalkAnimHeroFidget *f = &hero_fidget_table_us[i];
        s32 item;
        if (f->cooldown_frames != 0) {
            continue;
        }
        {
            /* a mean of 0 turns the fidget off (the 0 is a local so that the loop pass hoists it
               on its first run, ahead of the probe's 8.0, as retail has them) */
            f32 off = 0.0f;
            if (f->mean == off) {
                continue;
            }
        }
        item = hero_item_in_slot(0);
        if (f->hand_item != -1 && f->hand_item != item) {
            continue;
        }
        if (i == 2) {
            vu0_v4 top;
            vu0_v4 origin;
            if (level_current_us != -1) {
                continue;
            }
            if (hero_us.hold_type == 2) {
                continue;
            }
            origin = hero_us.pickup_point;
            top = hero_us.pickup_point;
            top.z = top.z + 8.0f;
            if (coll_line_us(&origin, &top, 2, hero_us.body_moby, 0)) {
                continue;
            }
        }
        if (i == 3) {
            if (hero_us.prev_state_type != 1) {
                continue;
            }
            if (!(hero_us.state_timer < 0x33)) {
                continue;
            }
            if (!(hero_us.health < 2)) {
                continue;
            }
        }
        ready[count] = i;
        count++;
    }
    if (count == 0) {
        return 0;
    }
    total = 0.0f;
    for (i = 0; i < count; i++) {
        total = total + 1.0f / (f32)(s32)(((HeroWalkAnimHeroFidget *)hero_fidget_table_us)[ready[i]].mean * 60.0f);
    }
    roll = rand_range_us(0.0f, 1.0f);
    if (roll < total) {
        for (i = 0; i < count; i++) {
            *out = ready[i];
            total = total - 1.0f / (f32)(s32)(((HeroWalkAnimHeroFidget *)hero_fidget_table_us)[ready[i]].mean * 60.0f);
            if (total < roll) {
                break;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00502930 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "structs/pad.h"


/* localdecomp:start func_L24_003A8898 */
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);

/* Handles hits on the exhibit: runs the shared enemy hit reaction, except in states 10 and 11
   where the pending damage is discarded. Always returns 0. */
s32 exhibit_fighter_take_hit(struct Moby *moby) {
    if (moby->state != 10 && moby->state != 11) {
        enemy_take_hit(moby, (u8 *)moby->pvar + 0x160, 0, 0, 0);
    } else {
        moby->hit = 0xFF;
    }
    return 0;
}
/* localdecomp:end func_L24_003A8898 */

/* localdecomp:start func_L24_003A88E8 */
extern void moby_point_position(void *, s32, void *);
extern void draw_callback2_add(void (*)(void), void *);
extern void exhibit_fighter_glow_draw(void);

/* Per-frame housekeeping: the power level expires after 500 frames, the beam charge drops one
   step every 10 frames down to 1, point 2 is stored in pvars+0x960 and the glow is queued for
   drawing. */
void exhibit_fighter_tick_timers(struct Moby *moby) {
    struct ExhibitFighterVars *pvars;
    s32 charge;

    pvars = moby->pvar;
    if (pvars->power_level != 0) {
        pvars->power_frames++;
        if (pvars->power_frames >= 0x1F5) {
            pvars->power_frames = 0;
            pvars->power_level = 0;
        }
    }
    if (pvars->charge_timer > 0) {
        pvars->charge_timer--;
        charge = pvars->charge;
        if (charge >= 2) {
            if (pvars->charge_timer == 0) {
                charge--;
                pvars->charge = charge;
                pvars->charge_timer = 10;
            }
        }
    }
    moby_point_position(moby, 2, (u8 *)moby->pvar + 0x960);
    draw_callback2_add(exhibit_fighter_glow_draw, moby);
}
/* localdecomp:end func_L24_003A88E8 */

/* localdecomp:start func_L24_003A8998 */
extern u8 hero_position[];
extern struct Pad *hero_pad;
extern f32 vec_distance_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Static display mode: when the hero is within pvars+0x958 of it, shows a prompt, and pressing
   triangle steps to the next of its class's animations. */
void exhibit_animation_viewer_update(struct Moby *moby) {
    struct ExhibitFighterVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        pvars->anim = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vec_distance_xy(hero_position, &moby->position) <= pvars->use_radius) {
            message_slot_show(0, 1, 0x16BE, 1, 0, 0, 0);
            if (hero_pad->pressed & 0x10) {
                pvars->anim++;
                if (pvars->anim >= moby->pclass->seq_count) {
                    pvars->anim = 0;
                }
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (moby->cur_seq != pvars->anim) {
            moby_anim_blend(moby, pvars->anim, 0, 10);
        }
        moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L24_003A8998 */

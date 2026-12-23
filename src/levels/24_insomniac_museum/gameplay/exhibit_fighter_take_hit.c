#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

typedef struct ExhibitFighterTimerVars {
    u8 pad0[0x94C];
    s16 charge_timer;
    u8 pad94E[0x0E];
    s32 charge;
    u8 pad960[0x20];
    s32 power_level;
    s32 power_frames;
} ExhibitFighterTimerVars;


typedef struct {
    u8 pad0[0x954];
    s32 anim;
    f32 use_radius;
} ExhibitViewerVars;

/* localdecomp:start func_L24_003A8898 */
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);

/* Handles hits on the exhibit: runs the shared enemy hit reaction, except in states 10 and 11
   where the pending damage is discarded. Always returns 0. */
s32 exhibit_fighter_take_hit(u8 *moby) {
    if (moby[0x20] != 10 && moby[0x20] != 11) {
        func_L01_00452FB0(moby, *(u8 **)(moby + 0x68) + 0x160, 0, 0, 0);
    } else {
        moby[0xA8] = 0xFF;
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
void exhibit_fighter_tick_timers(u8 *moby) {
    ExhibitFighterTimerVars *pvars;
    s32 charge;

    pvars = *(ExhibitFighterTimerVars **)(moby + 0x68);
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
    moby_point_position(moby, 2, *(u8 **)(moby + 0x68) + 0x960);
    draw_callback2_add(exhibit_fighter_glow_draw, moby);
}
/* localdecomp:end func_L24_003A88E8 */

/* localdecomp:start func_L24_003A8998 */
extern u8 hero_position[];
extern u8 *hero_pad;
extern f32 vec_distance_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Static display mode: when the hero is within pvars+0x958 of it, shows a prompt, and pressing
   triangle steps to the next of its class's animations. */
void exhibit_animation_viewer_update(u8 *moby) {
    ExhibitViewerVars *pvars = *(ExhibitViewerVars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        pvars->anim = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vec_distance_xy(hero_position, moby + 0x10) <= pvars->use_radius) {
            message_slot_show(0, 1, 0x16BE, 1, 0, 0, 0);
            if (*(u32 *)(hero_pad + 0x1A4) & 0x10) {
                pvars->anim++;
                if (pvars->anim >= *(u8 *)(*(u8 **)(moby + 0x24) + 0xC)) {
                    pvars->anim = 0;
                }
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (moby[0x43] != pvars->anim) {
            moby_anim_blend(moby, pvars->anim, 0, 10);
        }
        moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L24_003A8998 */

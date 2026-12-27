#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"


extern struct Hero hero_us;
extern void moby_point_position_us(s32 a, s32 b, void *c);
/* localdecomp:start func_L01_00343088 */
extern struct Pad *hero_pad_us;
extern s32 megaturret_list_count_us[];
extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find_us(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 timer_tick_us(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);
extern void hero_fire_anim_us(s32);
extern void hero_fire_stop(void);
extern void megaturret_turret_spawn_us(void *, void *, void *);
extern void megaturret_marker_draw(u8 *);
extern void func_L01_004026A0_00343928(void (*)(u8 *), struct Moby *);

/*
 * Steps the megaturret moby: computes a lob trajectory and landing point, fires when the hero
 * presses its button with enough ammo (ammo_use, megaturret_turret_spawn), cycling through reload
 * states, and queues its marker draw.
 */
void megaturret_update_us(struct Moby *owner) {
    f32 origin[4];
    f32 target[4];
    struct Megaturret2Vars *context = owner->pvar;
    s32 allowed;
    struct Hero *base;
    struct Hero *base2;

    moby_point_position_us((s32)owner, 0, origin);
    lob_velocity(target,origin, 0, 0, 1.5f, 11.0f, 0.25f, 0.0030555557f);
    allowed = 1;
    context->unk_24 = throw_landing_find_us(0.0030555557f, origin, target, context, context->unk_10, owner, 0, 0);

    base = &hero_us;
    if (base->state == 29) {
        if (!timer_tick_us(&base->aim_fire_delay))
            allowed = 0;
    } else {
        base->aim_fire_delay = 40;
    }

    switch (owner->state) {
    case 0:
        owner->state = 1;
        context->unk_24 = 0;
        /* Fall through. */
    case 1:
        base2 = &hero_us;
        if ((hero_pad_us->pressed & base2->item_slots[0].fire_button) && !base2->no_firing && allowed && megaturret_list_count_us[0] < 6) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim_us(-1);
                owner->state = 2;
                context->timer = 20;
            } else {
                moby_play_sound_us(2, 0, owner);
            }
        } else if (!(ammo_get(-1) && megaturret_list_count_us[0] < 7)) {
            struct Hero *base3 = &hero_us;
            if (hero_pad_us->pressed & base3->item_slots[0].fire_button) {
                moby_play_sound_us(2, 0, owner);
            }
        }
        break;
    case 2:
        if (timer_tick_us(&context->timer)) {
            moby_play_sound_us(0, 0, owner);
            megaturret_turret_spawn_us(owner, origin, target);
            hero_fire_stop();
            owner->state = 3;
            context->timer = 10;
        }
        break;
    case 3:
        if (timer_tick_us(&context->timer))
            owner->state = 1;
        break;
    }
    func_L01_004026A0_00343928(megaturret_marker_draw, owner);
}
/* localdecomp:end func_L01_00343088 */

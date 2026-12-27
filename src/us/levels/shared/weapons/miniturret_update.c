#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"


extern struct Hero hero_us;
extern void moby_point_position_us(s32 a, s32 b, void *c);
extern struct Pad *hero_pad_us;
extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find_us(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 timer_tick_us(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);
extern void hero_fire_anim_us(s32);
extern void hero_fire_stop(void);
/* localdecomp:start func_L01_00346078 */
extern void lob_velocity(void *a, void *b, s32 i, s32 j, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 timer_tick_us(void *p);
extern s32 ammo_use(s32 i, s32 n);
extern s32 ammo_get(s32 i);
extern void hero_fire_anim_us(s32 i);
extern u8 *miniturret_turret_spawn_us(void *a, void *b);
extern void miniturret_marker_draw(u8 *self);
extern void func_L01_004026A0_00346998(void *, struct Moby *);

/*
 * Steps the miniturret: finds its muzzle point, runs the aiming and target check, and in state 1
 * waits for the player's fire button, spending ammo; in state 2 it fires a shot and plays a sound,
 * in state 3 it cools down for 10 frames.
 */
void miniturret_update_us(struct Moby *self) {
    u8 a[16];
    u8 b[16];
    struct Miniturret2Vars *st = self->pvar;
    s32 ready;
    struct Moby *shot;

    moby_point_position_us((s32)self, 0, a);
    lob_velocity(b, a, 0, 0, 1.5f, 11.0f, 0.25f, 0.0030555557f);
    st->unk_24 = throw_landing_find_us(0.0030555557f, a, b, st, st->unk_10, self, 0, (s32)((u8 *)st + 0x2C));
    ready = 1;
    if (hero_us.state == 29) {
        if (!timer_tick_us(&hero_us.aim_fire_delay)) ready = 0;
    } else {
        hero_us.aim_fire_delay = 40;
    }
    switch (self->state) {
    case 0:
        self->state = 1;
        st->unk_28 = 1;
        st->unk_24 = 0;
    case 1:
        if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) &&
            !hero_us.no_firing && ready && st->unk_28 != 0) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim_us(-1);
                self->state = 2;
                st->timer = 20;
            } else {
                moby_play_sound_us(2, 0, self);
            }
        } else if (!ammo_get(-1) &&
                   (hero_pad_us->pressed & hero_us.item_slots[0].fire_button)) {
            moby_play_sound_us(2, 0, self);
        }
        break;
    case 2:
        if (timer_tick_us(&st->timer) || hero_us.speed_own_a > 0.0f) {
            moby_play_sound_us(0, 0, self);
            shot = miniturret_turret_spawn_us(a, b);
            shot->parent = self;
            hero_fire_stop();
            self->state = 3;
            st->timer = 10;
        }
        break;
    case 3:
        if (timer_tick_us(&st->timer)) self->state = 1;
        break;
    }
    func_L01_004026A0_00346998(miniturret_marker_draw, self);
}
/* localdecomp:end func_L01_00346078 */

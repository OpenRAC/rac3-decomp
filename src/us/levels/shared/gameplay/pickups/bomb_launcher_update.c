#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"
extern struct Pad *hero_pad_us;

/* localdecomp:start func_L01_002FCD98 */
extern BombLauncherAimParams D_L01_001DC460_002FCD98;
extern struct Hero hero_us;
extern void moby_point_position_us(void *, s32, void *);
extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void lob_velocity(void *, void *, void *, f32, f32, f32, f32, s32);
extern s32 throw_landing_find_us(f32, void *, void *, void *, void *, void *, s32, s32);
extern s32 ammo_use(s32, s32);
extern void hero_fire_anim_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void hero_fire_stop(void);
extern void draw_callback_add(void (*)(u8 *), struct Moby *);
extern void bomb_launcher_marker_draw(u8 *);
extern u8 *bomb_spawn_us(vu0_q *, vu0_q *);
extern s32 timer_tick_us(s32 *);
/* Update of a held bomb-throwing gun: picks a target, solves the lob and predicts where the bomb
   lands. */
void bomb_launcher_update_us(struct Moby *self) {
    vu0_q position[1];
    BombLauncherAimParams params;
    vu0_q origin[1];
    vu0_q *origin_ptr;
    vu0_q hit[1];
    struct BombLauncherVars *vars = self->pvar;
    u8 *ref;
    struct Hero *hero;
    u8 *target;
    f32 distance;
    s32 allowed;

    moby_point_position_us(self, 0, position);
    ref = &hero_us.aim_matrix[3];
    params = D_L01_001DC460_002FCD98;
    target = gun_aim_target(&self->position, ref, 0.39269909262657166f, 0.7853981852531433f, 11.100000381469727f,
                               hit, 0, 0, 0, 0.0f, 0.0f, 0, &params, 1, -1, 0);
    hero = &hero_us;
    origin_ptr = origin;
    distance = 10.0f;
    if (hero->state == 29) distance = 11.0f;
    allowed = 1;
    lob_velocity(origin_ptr, position, target, 1.5f, distance, 0.166666672f, 0.00305555575f, 0);
    vars->unk_24 = throw_landing_find_us(0.00305555575f, position, origin_ptr, vars, vars->direction, self, 0, 0);
    if (hero->state == 29) {
        if (timer_tick_us(&hero->aim_fire_delay) == 0) allowed = 0;
    } else {
        hero->aim_fire_delay = 40;
    }
    switch (self->state) {
    case 0:
        self->state = 1;
        vars->unk_24 = 0;
    case 1:
        if ((hero_pad_us->held & hero_us.item_slots[0].fire_button) && hero_us.no_firing == 0
            && hero_us.item_slots[0].ticks >= 23 && allowed) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim_us(-1);
                self->state = 2;
                vars->timer = 20;
            } else if (hero_pad_us->pressed & hero_us.item_slots[0].fire_button) {
                moby_play_sound_us(2, 0, self);
            }
        }
        break;
    case 2:
        if (timer_tick_us(&vars->timer)) {
            struct Moby *m = bomb_spawn_us(position, origin_ptr);
            m->parent = self;
            hero_fire_stop();
            self->state = 3;
            vars->timer = 10;
        }
        break;
    case 3:
        if (timer_tick_us(&vars->timer) != 0) self->state = 1;
        break;
    }
    draw_callback_add(bomb_launcher_marker_draw, self);
}
/* localdecomp:end func_L01_002FCD98 */

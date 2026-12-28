#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_effects.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0034BA90 */
extern vu0_q hero_us;
extern struct ShockModSlots shock_mod_slots_us[];
extern u8 *ball_touched_mobys_us[];
typedef struct {
    s32 unk_00, color1, color2;
    f32 angle, power, period;
    u8 *moby;
    f32 timer;
    s32 unk_20, count, unk_28, unk_2C;
} Effect;
/* Update of the shock mod's controller moby, which it keeps at the hero's position. For each of
   the 30 shocked targets it counts down the effect, fires arcs to a nearby enemy every interval,
   adds short crackles on the target and pulses its tint; a finished or dead target gets its color
   back and frees the slot. Then it updates the arcs and queues their draw. */
void shock_mod_tick_us(struct Moby *self) {
    extern f32 angle_add_us(f32, f32);
    extern s32 timer_tick_us(void *);
    extern s32 timer_tick_seconds(void *);
    extern s32 ball_damage_us(void *, s32, f32, void *, void *);
    extern f32 *moby_damage_record_us(void *);
    extern s32 random_next_us(void);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern void shock_arc_add(void *, void *, void *, void *, void *, s32, s32, s32, void *, f32);
    extern void shock_slot_restore_color(u8 *s);
    extern f32 fast_cos_us(f32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern void shock_arcs_update_us(void *);
    extern void shock_mod_draw(s32);
    extern void draw_callback_add(void *, void *);
    vu0_v4 first, second;
    vu0_v4 *pf;
    vu0_v4 *ps;
    s32 i = 0;
    *(vu0_q *)&self->position = hero_us;
    do {
        s32 next = i + 1;
        if (shock_mod_slots_us[i].unk_18 != 0) {
            Effect *p = (Effect *)&shock_mod_slots_us[i];
            s32 dead;
            p->angle = angle_add_us(p->angle, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            dead = 0;
            if (*(s8 *)&((struct Moby *)p->moby)->state < 0) dead = 1;
            if (((struct Moby *)p->moby)->collision == 0) dead = 1;
            if (timer_tick_us(p)) dead = 1;
            if (timer_tick_seconds(&p->timer)) {
                s32 n, j;
                p->timer = p->period;
                n = ball_damage_us(p->moby + 0x10, 0, 8.0f, p->moby, 0);
                for (j = 0; j < n; j++) {
                    struct Moby *target = ball_touched_mobys_us[j];
                    struct DamageRecord *damage = moby_damage_record_us(target);
                    if ((target->mode_flags & 0x1000) && target != 0 && target->state != 0xFE && target->state != 0xFD && target->in_view != 0 && !(target->mode_flags & 2) && target->pclass->kind == 5 && target->oclass != 0x1AE6 && damage && damage->health > 0.0f) {
                        pf = &first;
                        qzero(&first);
                        shock_arc_add(self, p->moby, target, pf, pf, 1, 10, 30, p, p->power);
                        shock_arc_add(self, p->moby, target, pf, pf, 0, 10, 30, p, 0.0f);
                        break;
                    }
                }
            }
            if (random_next_us() % 11 == 0) {
                s32 life1, life2;
                ps = &second;
                dir_from_angles_us(&first, ((struct Moby *)p->moby)->bsphere.w * 0.0009765f * rand_range_us(0.3f, 0.65f), rand_angle_us(), rand_angle_us());
                dir_from_angles_us(ps, ((struct Moby *)p->moby)->bsphere.w * 0.0009765f * rand_range_us(0.3f, 0.65f), rand_angle_us(), rand_angle_us());
                life1 = rand_int_us(5, 15);
                life2 = rand_int_us(15, 30);
                shock_arc_add(self, p->moby, p->moby, &first, ps, 0, life1, life2, p, 0.0f);
            }
            if (dead) {
                shock_slot_restore_color((u8 *)p);
                p->moby = 0;
            } else if (p->count == 0) {
                s32 color = colour_lerp_us(p->color1, p->color2, (fast_cos_us(p->angle) + 1.0f) * 0.5f);
                moby_set_colour(p->moby, color & 255, (color >> 8) & 255, (color >> 16) & 255);
            } else p->count--;
        }
        i = next;
    } while (i < 30);
    shock_arcs_update_us(self);
    draw_callback_add(shock_mod_draw, self);
}
/* localdecomp:end func_L01_0034BA90 */

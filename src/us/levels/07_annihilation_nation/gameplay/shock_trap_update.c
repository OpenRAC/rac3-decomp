#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003D5488 */
extern struct Hero hero_us;
extern s32 D_001D545C_sda_003D5488;
__asm__(".extern D_001D545C_sda_003D5488, 4");
extern f32 D_001DA9B8_sda;
__asm__(".extern D_001DA9B8_sda, 4");
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_health_scales_l07_us[];
extern u8 shock_trap_draw_callback_us[];
extern u8 zero_vector_l07_us[8];

extern void shock_trap_init(struct Moby *);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void draw_callback2_add(void *, void *);
extern s32 rand_below_us(s32);
extern void shock_trap_spark_point(struct Moby *, void *, s32);
extern void flame_burst_spawn_us(void *);
extern f32 dist2_xy(void *, void *);
extern s32 challenge_mode_active(void);
extern void damage_queue_add(s32, struct Moby *, s32, void *, void *, f32);
extern void class_sounds_stop(s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 cosine_ease_us(f32, f32, f32);
extern void moby_update_bounds_us(void *);

/* Steps a hazard moby's state machine: runs its helper, and in state 2 plays a sound, draws
 * effects, and queues damage on the hero via damage_queue_add when the hero is close and at the
 * same height. Switches state from vars byte 8. */
void shock_trap_update_us(struct Moby *self) {
    struct ShockTrapVars *st;
    f32 buf[4];

    shock_trap_init(self);
    st = self->pvar;
    switch (self->state) {
    case 0:
        break;
    case 1:
        if (st->unk_08 == 2) {
            moby_set_state(self, 4, -1);
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            moby_play_sound_us(1, 4, self);
        }
        if (self->in_view != 0) {
            draw_callback2_add(shock_trap_draw_callback_us, self);
            if (rand_below_us(10) == 0) {
                shock_trap_spark_point(self, buf, rand_below_us(12));
                flame_burst_spawn_us(buf);
            }
        }
        if (dist2_xy(&self->position, &hero_us.pos) < 9.0f) {
            struct Hero *hero = &hero_us;
            if (fabs_asm(self->position.z - hero->pos.z) < 0.75f) {
                f32 t;
                if (challenge_mode_active() != 0) {
                    if (D_001D545C_sda_003D5488 == 7 && annihilation_alt_scale_flag_us[0] != 0) {
                        t = D_001DA9B8_sda;
                    } else {
                        t = challenge_health_scales_l07_us[D_001D545C_sda_003D5488];
                    }
                } else {
                    t = 1.0f;
                }
                damage_queue_add((s32)hero->body_moby, self, 1, zero_vector_l07_us, zero_vector_l07_us, t);
            }
        }
        if (st->unk_08 == 1) {
            class_sounds_stop(1, self);
            moby_set_state(self, 5, -1);
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            moby_play_sound_us(0, 4, self);
        }
        {
            f32 v;
            st->unk_14 += 0.01f;
            if (st->unk_14 >= 1.0f) {
                st->unk_14 = 1.0f;
                class_sounds_stop(0, self);
                moby_set_state(self, 2, -1);
            }
            v = cosine_ease_us(3.1415927f, 0.0f, st->unk_14);
            self->rotation.x = v;
            ((struct Moby *)st->child)->rotation.x = v;
            moby_update_bounds_us(st->child);
        }
        break;
    case 5:
        if (moby_state_entered(self) != 0) {
            moby_play_sound_us(0, 4, self);
        }
        {
            f32 v;
            st->unk_14 -= 0.01f;
            if (st->unk_14 <= 0.0f) {
                st->unk_14 = 0.0f;
                class_sounds_stop(0, self);
                moby_set_state(self, 1, -1);
            }
            v = cosine_ease_us(3.1415927f, 0.0f, st->unk_14);
            self->rotation.x = v;
            ((struct Moby *)st->child)->rotation.x = v;
            moby_update_bounds_us(st->child);
        }
        break;
    }
}
/* localdecomp:end func_L07_003D5488 */

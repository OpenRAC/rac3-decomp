#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `agent_of_doom_seek_enemy` in
 * src/levels/07_annihilation_nation/gameplay/agent_of_doom_update.c; retail uses animation
 * argument 10, not PAL's 8.
 */
/* localdecomp:start func_L07_0035BA90 */
typedef unsigned int Q_35BA90 __attribute__((mode(TI)));
typedef struct {
    /* 0x000 */ u8 pad[0x140];
    /* 0x140 */ void *moby;
    /* 0x144 */ u8 gap[0x8C];
    /* 0x1D0 */ void *goal_moby;
} V_35BA90;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ Q_35BA90 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 gap[0x21];
    /* 0x42 */ u8 anim;
    /* 0x43 */ u8 gap43[5];
    /* 0x48 */ f32 speed;
    /* 0x4C */ u8 gap4C[0x1C];
    /* 0x68 */ V_35BA90 *vars;
} M_35BA90;
extern void *target_search_level(void *, s32, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void agent_of_doom_draw_glows(u8 *);
extern s32 energy_shot_trail_offsets;
__asm__(".extern D_L07_001DD6F0, 4");
/* Looks for an enemy within 20 units and, unless the robot is jumping, switches it to chasing
   that enemy; also sets the animation speed and queues the glow draw callback. Returns 0. */
s32 agent_of_doom_seek_enemy_us(M_35BA90 *self) {
    Q_35BA90 pos;
    V_35BA90 *v = self->vars;
    if (self->state != 5) {
        void *p;
        pos = self->pos;
        p = target_search_level(&pos, 0, DEG_TO_RAD(90.0f), 20.0f, -1.0f, -1.0f);
        v->moby = p;
        if (p && self->state != 8 && self->state != 7) {
            v->goal_moby = p;
            moby_set_state(self, 5, -1);
            if (energy_shot_trail_offsets == 2) {
                moby_anim_blend_us(self, 0, 0, 0);
                self->speed = 2.0f;
            } else {
                moby_anim_blend_us(self, 3, 0, 10);
                self->speed = 2.0f;
            }
        }
    }
    if (self->anim == 2) self->speed = 0.5f;
    else self->speed = 1.0f;
    draw_callback2_add(agent_of_doom_draw_glows, self);
    return 0;
}
/* localdecomp:end func_L07_0035BA90 */

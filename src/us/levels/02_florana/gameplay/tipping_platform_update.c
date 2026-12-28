#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_0039B1E0 */
extern struct Hero D_001A4BE0_39CE20;
__asm__(".extern D_001A4BE0_39CE20, 16");
extern void tipping_platform_init();
extern int sound_slot_active_for_moby(void *, int);
extern int moby_play_sound_us(int, int, void *);
extern int timer_tick_short_us(void *);
extern void vec_random_direction_length(vu0_v4 *v, float a, float b);
extern float cosine_ease_us(float a, float b, float c);

/* Steps a state machine (states 1-6) for a moving object: waits for the hero's interaction, then
 * counts down timers in its data, jitters its position, plays sounds on state changes, and eases
 * its rotation field fF0 between 0 and 1.309 rad. */
void tipping_platform_update_us(struct Moby *self) {
    SwampMonsterSpitUpdateTippingPlatformVars *p = self->pvar;
    vu0_v4 tmp;
    tipping_platform_init(self);
    if (self->state != 0) {
        if (sound_slot_active_for_moby(self, p->unk_74) == 0) {
            p->unk_74 = moby_play_sound_us(0, 4, self);
        }
    }
    switch (self->state) {
    case 1:
        if ((TippingPlatform *)D_001A4BE0_39CE20.ground_moby == self && D_001A4BE0_39CE20.ground_frames >= 2) {
            self->state = 2;
            p->timer = p->unk_7C;
            p->unk_70 = 1.0f / p->timer;
            moby_play_sound_us(2, 0, self);
        }
        break;
    case 2:
        if (timer_tick_short_us(&p->timer)) {
            p->unk_6C &= -2;
            self->state = 3;
            p->timer = p->unk_7E;
            p->unk_70 = 1.0f / p->timer;
            self->position.x = p->unk_80;
            self->position.y = p->unk_84;
            self->position.z = p->unk_88;
            self->position.w = p->unk_8C;
            p->unk_7A = 1;
            moby_play_sound_us(3, 0, self);
        } else if (p->unk_7A != 0) {
            p->unk_80 = self->position.x;
            p->unk_84 = self->position.y;
            p->unk_88 = self->position.z;
            p->unk_8C = self->position.w;
            vec_random_direction_length(&tmp, 0.0f, 0.1f);
            vec_add_ab(&self->position.x, &self->position.x, &tmp);
            p->unk_7A = 0;
        } else {
            self->position.x = p->unk_80;
            self->position.y = p->unk_84;
            self->position.z = p->unk_88;
            self->position.w = p->unk_8C;
            p->unk_7A = 1;
        }
        break;
    case 3:
        if (timer_tick_short_us(&p->timer)) {
            p->timer = 300;
            self->state = 4;
        } else {
            self->rotation.x = cosine_ease_us(DEG_TO_RAD(75.0f), 0.0f, p->timer * p->unk_70);
        }
        break;
    case 4:
        if (timer_tick_short_us(&p->timer)) {
            moby_play_sound_us(3, 0, self);
            p->timer = p->unk_7E * 3;
            p->unk_70 = 1.0f / p->timer;
            self->state = 5;
        }
        break;
    case 5:
        if (timer_tick_short_us(&p->timer)) {
            self->state = 1;
        } else {
            self->rotation.x = cosine_ease_us(0.0f, DEG_TO_RAD(75.0f), p->timer * p->unk_70);
        }
        break;
    case 6:
        break;
    }
}
/* localdecomp:end func_L02_0039B1E0 */

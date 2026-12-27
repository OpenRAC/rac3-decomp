#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_00397BF8 */
extern f32 D_001DE390_sda_00397BF8; __asm__(".extern D_001DE390_sda_00397BF8, 4");
extern s32 moby_is_triggered(void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Steps a fade-out moby: state 0 sets a flag and starts state 1, state 2 fades its alpha byte down
 * from 1.0, and at zero it clears the flags, stops its sounds and moves to state 3. */
void fade_out_on_trigger_update_us(struct Moby *self)
{
    s32 s = self->state;
    struct FadeOutOnTriggerVars *p = self->pvar;
    f32 v;
    switch (s) {
    case 0:
        self->mode_flags |= 0x2000;
        p->next_opacity = 1.0f;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(self)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        self->opacity = (s32)(p->next_opacity * 128.0f);
        v = p->next_opacity - D_001DE390_sda_00397BF8;
        p->next_opacity = v;
        if (v <= 0.0f) {
            p->next_opacity = 0.0f;
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(self, 1);
            moby_set_state(self, 3, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00397BF8 */

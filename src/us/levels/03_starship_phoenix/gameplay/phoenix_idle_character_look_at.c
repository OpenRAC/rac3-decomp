#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003B6940 */
extern s32 D_00142C5C[];
extern s32 D_L03_001D6694_003B6940;
__asm__(".extern D_L03_001D6694_003B6940, 16");
__asm__(".extern D_00142C5C, 16");
extern s32 D_001D6694_sda_003B6940;
__asm__(".extern D_001D6694_sda_003B6940, 4");
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_remove_us(struct Moby *);
extern s32 game_mode_in_cutscene();
extern s32 timer_tick_us(s32 *);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void phoenix_idle_character_look_at_us(struct Moby *);
extern void moby_colour_pulse(f32, struct Moby *, char *, s32, s32);

/* Per-frame moby update: removes itself unless a global flag bit is set (mode 0), idles or picks a
 * random 2/3 animation on a timer, hides while a global value is 2, then calls `phoenix_idle_character_look_at_us`
 * and `moby_colour_pulse`. */
void phoenix_idle_character_update_us(struct Moby *s) {
    PhoenixIdleCharacterVars *t = s->pvar;
    s32 v;
    if (s->state == 0) {
        if (D_00142C5C[0] & 0x40000000) {
            if (s->cur_seq != 1) moby_anim_blend_us(s, 1, 0, 10);
            moby_set_state(s, 1, -1);
            v = D_001D6694_sda_003B6940;
        } else {
            moby_remove_us(s);
            return;
        }
    } else {
        v = D_L03_001D6694_003B6940;
    }
    if (v == 2) {
        s->in_view = 0;
        s->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        s->in_view = 1;
        s->mode_flags &= 0xFFFE;
    }
    switch (s->state) {
    case 1:
        if (timer_tick_us(&t->a)) {
            s32 k;
            t->a = (s32)rand_range_us(600.0f, 1200.0f);
            k = rand_below_us(3) ? 2 : 3;
            if (s->cur_seq != k) moby_anim_blend_us(s, k, 0, 10);
            moby_set_state(s, 2, -1);
        }
        break;
    case 2:
        if (s->anim_flags & 2) {
            if (s->cur_seq != 1) moby_anim_blend_us(s, 1, 0, 10);
            moby_set_state(s, 1, -1);
        }
        break;
    }
    phoenix_idle_character_look_at_us(s);
    moby_colour_pulse(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, s, t->b, 0x80A0A0A0, 0x80404040);
}
/* localdecomp:end func_L03_003B6940 */

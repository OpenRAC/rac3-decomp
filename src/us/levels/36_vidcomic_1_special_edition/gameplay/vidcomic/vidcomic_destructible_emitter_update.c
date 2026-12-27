#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vidcomic_destructible_emitter_update` in
 * src/levels/36_vidcomic_1_special_edition/gameplay/vidcomic/vidcomic_flying_charger_update.c.
 * Constants changed from PAL to NTSC-U: 17 -> 20; 8 -> 10; 67 -> 80; 50 -> 60.
 */
#include "vu0.h"
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 timer_tick_us(u8 *);

/* localdecomp:start func_L36_003A70B0 */
__asm__(".extern D_L36_001DEB1C, 4");
__asm__(".extern D_L36_001DEB20, 4");
__asm__(".extern D_L36_001DEB24, 4");
__asm__(".extern D_L36_001DEB28, 4");
__asm__(".extern D_L36_001DEB18, 4");
extern s32 D_L36_001DEB1C;
extern f32 D_L36_001DEB20;
extern f32 D_L36_001DEB24;
extern s32 D_L36_001DEB28;
extern f32 D_L36_001DEB18;
__asm__(".extern D_L36_001E1FB0_003A70B0, 16");
extern u8 D_L36_001E1FB0_003A70B0;
extern f32 D_L36_001E1FB4_003A70B0;
extern void particle_emitter_init(f32, u8 *, s32, s32, s32, void *);
extern void vidcomic_destructible_emitter_particle_update(u8 *, u8 *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern f32 lerp_us(f32, f32, f32);
extern void particle_emitter_update(u8 *, struct Moby *);
extern void moby_set_colour_packed(struct Moby *, s32);
extern f32 angle_add_us(f32, f32);
extern void vidcomic_destructible_emitter_take_damage(struct Moby *);

/* Per-frame update for a moby that drives a shared effect: in state 0 starts the effect once, in
 * state 0x42 plays sounds and fades it with a timer, and other states handle further steps with
 * moby_set_state. */
void vidcomic_destructible_emitter_update_us(struct Moby *a0) {
    struct VidcomicDestructibleEmitterVars *s = a0->pvar;
    s32 t;
    switch (a0->state) {
    case 0:
        t = D_L36_001DEB1C;
        s->unk_50 = 0;
        if (t == 0) {
            D_L36_001DEB1C = 1;
            particle_emitter_init(D_L36_001DEB20, &D_L36_001E1FB0_003A70B0, 0x14, 10, D_L36_001DEB28, vidcomic_destructible_emitter_particle_update);
        }
        moby_set_state(a0, 1, -1);
        break;
    case 0x42:
        if (moby_state_entered(a0) != 0) {
            moby_play_sound_us(1, 0, a0);
            s->timer = 0x50;
        }
        if (timer_tick_us(&s->timer) == 0) {
            if (s->timer == 0x3C) {
                moby_play_sound_us(0, 0, a0);
            }
            a0->opacity = (s32)((f32)s->timer * 128.0f / 80.0f);
            D_L36_001E1FB4_003A70B0 = lerp_us(D_L36_001DEB24, D_L36_001DEB20, (f32)s->timer / 80.0f);
            particle_emitter_update(&D_L36_001E1FB0_003A70B0, a0);
        }
        break;
    case 1:
        if (s->unk_58 != 0) {
            moby_set_colour_packed(a0, 0x80000080);
        }
        a0->rotation.z = angle_add_us(a0->rotation.z, D_L36_001DEB18);
        break;
    }
    vidcomic_destructible_emitter_take_damage(a0);
}
/* localdecomp:end func_L36_003A70B0 */

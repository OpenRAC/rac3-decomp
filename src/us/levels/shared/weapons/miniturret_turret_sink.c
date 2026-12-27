#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `miniturret_turret_sink` in
 * src/levels/shared/weapons/miniturret_turret_update.c. Constants changed from PAL to NTSC-U:
 * 0.0004 -> 0.000277778.
 */
#include "vu0.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L01_0032B848 */

extern f32 miniturret_gravity_us;
__asm__(".extern D_L01_001DCE70, 4");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern struct MiniturretList miniturret_list_us;
extern void projectile_gravity(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 moby_list_add(void *, void *);
extern void miniturret_list_pick_nearest(void);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);

/* Moves a Miniturret sinking in liquid with a tenth of the normal gravity and switches to state 8
   when it hits something. On level 0x1C it instead rejoins the turret list and deploys or waits
   there. */
void miniturret_turret_sink_us(struct Moby *self) {
    f32 old[4] __attribute__((aligned(16)));
    struct MiniturretVars *s;

    *(vu0_q *)old = *(vu0_q *)&self->position;
    s = self->pvar;
    vec_add_ab(&self->position, &self->position, s);
    projectile_gravity(&self->position, s, miniturret_gravity_us * 0.000277777785f * 0.1f);
    if (coll_line_us(old, &self->position, 0x10, self, 0) != 0) {
        self->state = 8;
        if (level_current_us == 0x1C) {
            s->unk_4E = moby_list_add(&miniturret_list_us, self);
            miniturret_list_pick_nearest();
            if (miniturret_list_us.unk_100[(s8)s->unk_4E] != 0) {
                self->state = 2;
                moby_play_sound_us(1, 0, self);
                moby_anim_blend_flags(self, 1, 0, 0, 0);
            } else {
                self->state = 6;
            }
        }
    }
}
/* localdecomp:end func_L01_0032B848 */

#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003C17D8 */
extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern s32 D_L08_001DEDC0_003C17D8;
extern u8 *cuboids_aquatos_us;
extern void moby_anim_cut_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_us(void *);
extern void moby_set_triggered(void *, s32);
extern void camera_flythrough_reset(s32);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_ending(s32);
extern s32 moby_substate_entered(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 PulseColor(s32, s32, f32);

/* Updates a switch with a pulsing color, brighter while the hero stands on it. State 2 waits
   pvars +0xC0 seconds; state 3 starts a camera fly-through and later teleports the hero to a
   cuboid. */
void aquatos_teleport_switch_update_us(struct Moby *self)
{
    struct AquatosTeleportSwitchVars *s = self->pvar;
    s32 a, b;
    u8 *p;
    f32 ang;

    switch (self->state) {
    case 0:
        moby_anim_cut_us(self, 1, 4);
        *(s32 *)&self->anim_speed = 0;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        break;
    case 2:
        if (moby_state_entered(self)) {
            s->timer = (s32)((f32)s->unk_C0 * 60.0f);
        }
        if (timer_tick_us(&s->timer)) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(self)) {
            moby_set_triggered(self, 1);
            if (s->camera_index != -1) {
                camera_flythrough_reset(s->camera_index);
                camera_flythrough_start(s->camera_index);
            }
        } else if (s->camera_index != -1 && camera_flythrough_ending(s->camera_index) && moby_substate_entered(self)) {
            p = cuboids_aquatos_us + (s->cuboid_index << 7);
            hero_teleport(p + 0x30, p + 0x70, 0x74, 0);
        }
        break;
    }
    if (self->in_view) {
        s32 n = 120;
        ang = (f32)(D_L08_001DEDC0_003C17D8 % n) * 6.2831855f / (f32)n - 3.1415927f;
        if (hero_us.ground_moby == self && hero_us.ground_frames) {
            a = 0x40;
            b = 0x20;
        } else {
            a = 0x404040;
            b = 0x202020;
        }
        self->glow_color = PulseColor(a, b, ang);
    }
}
/* localdecomp:end func_L08_003C17D8 */

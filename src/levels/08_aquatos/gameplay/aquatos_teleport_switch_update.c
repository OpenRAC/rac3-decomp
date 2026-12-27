#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003C39B0 */
extern struct Hero hero;
__asm__(".extern D_001A4BE0, 16");
extern s32 level_frame_count_aquatos;
extern u8 *cuboids_aquatos;
extern void moby_anim_cut(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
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
void aquatos_teleport_switch_update(struct Moby *moby)
{
    struct AquatosTeleportSwitchVars *pvars = moby->pvar;
    s32 color_a, color_b;
    u8 *cuboid;
    f32 phase;

    switch (moby->state) {
    case 0:
        moby_anim_cut(moby, 1, 4);
        *(s32 *)&moby->anim_speed = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer = (s32)((f32)pvars->unk_C0 * 50.0f);
        }
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            moby_set_triggered(moby, 1);
            if (pvars->camera_index != -1) {
                camera_flythrough_reset(pvars->camera_index);
                camera_flythrough_start(pvars->camera_index);
            }
        } else if (pvars->camera_index != -1 && camera_flythrough_ending(pvars->camera_index) && moby_substate_entered(moby)) {
            cuboid = cuboids_aquatos + (pvars->cuboid_index << 7);
            hero_teleport(cuboid + 0x30, cuboid + 0x70, 0x74, 0);
        }
        break;
    }
    if (moby->in_view) {
        s32 period = 100;
        phase = (f32)(level_frame_count_aquatos % period) * 6.2831855f / (f32)period - 3.1415927f;
        if (hero.ground_moby == moby && hero.ground_frames) {
            color_a = 0x40;
            color_b = 0x20;
        } else {
            color_a = 0x404040;
            color_b = 0x202020;
        }
        moby->glow_color = PulseColor(color_a, color_b, phase);
    }
}
/* localdecomp:end func_L08_003C39B0 */

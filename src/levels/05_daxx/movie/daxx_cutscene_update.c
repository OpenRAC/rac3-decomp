#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L05_0041DF08 */
extern CutscenePlayback daxx_playing_scene;
extern u8 *ship_part_mobys_daxx[];
extern s32 level_current;
__asm__(".extern D_L05_001D6A90, 4");
extern f32 daxx_pulse_phase_class_1dee;
extern f32 daxx_pulse_phase_class_1977;
extern f32 daxx_pulse_phase_class_1766;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void moby_group_share_lighting(void);

/* Per-frame hook for the level's cutscenes: applies class-specific effects to the scene's mobys
   (flags, color pulses, draw callbacks) and runs an extra lighting step in scene 4 of level 5. */
void daxx_cutscene_update(void)
{
    s32 i;
    struct Moby *moby;
    s16 class_id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < daxx_playing_scene.actor_count; i++) {
        moby = daxx_playing_scene.actors[i];
        if (moby != 0 && moby->oclass == 0xE29) {
            moby->mode_flags |= 0x800;
        }
        if (moby->oclass == 0xD54) {
            moby->metal_dist = 0;
            for (j = 0; ship_part_mobys_daxx[j] != 0; j++) {
                if (ship_part_mobys_daxx[j][0x63] != 0) {
                    ship_part_mobys_daxx[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby != 0) {
            class_id = moby->oclass;
            if (class_id == 0xFA0) {
                if (moby->pvar != 0) {
                    moby_colour_pulse(moby, (u8 *)moby->pvar + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
                }
            } else if (class_id == 0x1DEE || class_id == 0x19BC) {
                moby_colour_pulse(moby, &daxx_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (class_id == 0x1977) {
                moby_colour_pulse(moby, &daxx_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (class_id == 0x1766) {
                moby_colour_pulse(moby, &daxx_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
    if (level_current == 5 && daxx_playing_scene.slot == 4) {
        moby_group_share_lighting();
    }
}
/* localdecomp:end func_L05_0041DF08 */

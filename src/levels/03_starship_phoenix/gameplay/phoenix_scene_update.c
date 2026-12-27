#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L03_004121B8 */
extern CutscenePlayback phoenix_playing_scene;
extern struct Moby *D_L03_00238E70[];
__asm__(".extern D_L03_00238E70, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 phoenix_pulse_phase_class_1dee[4];
__asm__(".extern D_L03_001D6AB0, 4");
extern u8 phoenix_pulse_phase_class_1977;
__asm__(".extern D_L03_001D6AB4, 16");
extern u8 phoenix_pulse_phase_class_1766;
__asm__(".extern D_L03_001D6AB8, 16");

extern void cutscene_joint_scale_by_class();
extern void update_ship_moby();
extern void draw_callback3_add();
extern void draw_ship_glass();
extern void moby_colour_pulse(void *, void *, unsigned, unsigned, float);
extern void draw_callback2_add();
extern void moby_joint2_glow_draw();
extern void phoenix_scene_exhaust_pair_spawn();
extern void glow_emitter_flicker_update();
extern void cutscene_moby_squash();
extern void moby_joint_smoke_emit();
extern void sequence_span_set_at_frame();

/* Per-frame extras for the scenes on level 3: gives the scene's mobys their color pulses and
   draw callbacks by class, then, depending on the scene number and frame, clears a few bytes on
   some of them and runs the particle and squash effects. */
void phoenix_scene_update(void) {
    int i;
    struct Moby *scene_moby;
    int j;
    cutscene_joint_scale_by_class();
    for (i = 0; i < phoenix_playing_scene.actor_count; i++) {
        scene_moby = phoenix_playing_scene.actors[i];
        if (scene_moby != 0 && scene_moby->oclass == 0xE29) scene_moby->mode_flags |= 0x800;
        if (scene_moby->oclass == 0xD54) {
            scene_moby->metal_dist = 0;
            for (j = 0; D_L03_00238E70[j] != 0; j++) {
                if (D_L03_00238E70[j]->metal_dist != 0) D_L03_00238E70[j]->metal_dist = 1;
            }
            update_ship_moby(scene_moby, 0);
            draw_callback3_add(draw_ship_glass, scene_moby);
        }
        if (scene_moby != 0) {
            if (scene_moby->oclass == 0xFA0) {
                if (scene_moby->pvar != 0)
                    moby_colour_pulse(scene_moby, scene_moby->pvar + 12, 0x80AAAAD2, 0x80396464, 0.07330383f);
            } else if (scene_moby->oclass == 0x1DEE || scene_moby->oclass == 0x19BC) {
                moby_colour_pulse(scene_moby, phoenix_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (scene_moby->oclass == 0x1977) {
                moby_colour_pulse(scene_moby, &phoenix_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (scene_moby->oclass == 0x1766) {
                moby_colour_pulse(scene_moby, &phoenix_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (scene_moby->oclass == 0x195B || scene_moby->oclass == 0x1B58 || scene_moby->oclass == 0x195C || scene_moby->oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, scene_moby);
            }
        }
    }
    if (level_current == 3) {
        CutscenePlayback *scene = &phoenix_playing_scene;
        struct Moby *actor;
        if (scene->slot == 0) {
            scene->actors[2]->shadow_range = 0;
            scene->actors[4]->shadow_range = 0;
            scene->actors[5]->shadow_range = 0;
            scene->actors[3]->metal_dist = 0;
            if (scene->frame < 0xC0) phoenix_scene_exhaust_pair_spawn(3);
        } else if (scene->slot == 0xB) {
            glow_emitter_flicker_update(scene->actors[4], 0x96, 0x40400000, 0x40404040);
            glow_emitter_flicker_update(scene->actors[5], 0xC8, 0x40400000, 0x40404040);
            cutscene_moby_squash(scene->actors[4], 0xD56, 0xD5C);
            cutscene_moby_squash(scene->actors[5], 0xD56, 0xD5C);
        } else if (scene->slot == 0xC) {
            if (scene->frame >= 0) {
                actor = scene->actors[5];
                if (actor != 0) {
                    moby_joint_smoke_emit(actor, 0);
                    moby_joint_smoke_emit(actor, 1);
                }
            }
        } else if (scene->slot == 0xD) {
            if (scene->frame < 0x167) {
                actor = scene->actors[5];
                if (actor != 0) {
                    moby_joint_smoke_emit(actor, 0);
                    moby_joint_smoke_emit(actor, 1);
                }
            }
        } else if (scene->slot == 0x11) {
            sequence_span_set_at_frame(0xCAD, 0xD09);
            if (scene->frame >= 0x7D0) {
                actor = scene->actors[7];
                if (actor != 0) {
                    moby_joint_smoke_emit(actor, 0);
                    moby_joint_smoke_emit(actor, 1);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_004121B8 */

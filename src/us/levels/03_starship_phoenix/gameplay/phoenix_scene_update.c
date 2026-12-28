#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L03_0040F080 */
extern CutscenePlayback phoenix_playing_scene_us;
extern struct Moby *D_L03_00238EF0[];
__asm__(".extern D_L03_00238EF0, 16");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 phoenix_pulse_phase_class_1dee_us[4];
__asm__(".extern D_L03_001D6AB0, 4");
extern u8 phoenix_pulse_phase_class_1977_us;
__asm__(".extern D_L03_001D6AB4, 16");
extern u8 phoenix_pulse_phase_class_1766_us;
__asm__(".extern D_L03_001D6AB8, 16");

extern void cutscene_joint_scale_by_class();
extern void func_U_004955C8();
extern void draw_callback3_add();
extern void func_U_0049A110();
extern void moby_colour_pulse(void *, void *, unsigned, unsigned, float);
extern void draw_callback2_add();
extern void moby_joint2_glow_draw();
extern void phoenix_scene_exhaust_pair_spawn();
extern void glow_emitter_flicker_update_us();
extern void cutscene_moby_squash_us();
extern void moby_joint_smoke_emit();
extern void sequence_span_set_at_frame_us();

/*
 * Per-frame extras for the scenes on level 3: gives the scene's mobys their color pulses and draw
 * callbacks by class, then, depending on the scene number and frame, clears a few bytes on some of
 * them and runs the particle and squash effects.
 */
void phoenix_scene_update_us(void) {
    int i;
    struct Moby *o;
    int j;
    cutscene_joint_scale_by_class();
    for (i = 0; i < phoenix_playing_scene_us.actor_count; i++) {
        o = phoenix_playing_scene_us.actors[i];
        if (o != 0 && o->oclass == 0xE29) o->mode_flags |= 0x800;
        if (o->oclass == 0xD54) {
            o->metal_dist = 0;
            for (j = 0; D_L03_00238EF0[j] != 0; j++) {
                if (D_L03_00238EF0[j]->metal_dist != 0) D_L03_00238EF0[j]->metal_dist = 1;
            }
            func_U_004955C8(o, 0);
            draw_callback3_add(func_U_0049A110, o);
        }
        if (o != 0) {
            if (o->oclass == 0xFA0) {
                if (o->pvar != 0)
                    moby_colour_pulse(o, o->pvar + 12, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            } else if (o->oclass == 0x1DEE || o->oclass == 0x19BC) {
                moby_colour_pulse(o, phoenix_pulse_phase_class_1dee_us, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (o->oclass == 0x1977) {
                moby_colour_pulse(o, &phoenix_pulse_phase_class_1977_us, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (o->oclass == 0x1766) {
                moby_colour_pulse(o, &phoenix_pulse_phase_class_1766_us, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (o->oclass == 0x195B || o->oclass == 0x1B58 || o->oclass == 0x195C || o->oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, o);
            }
        }
    }
    if (level_current_us == 3) {
        CutscenePlayback *g = &phoenix_playing_scene_us;
        struct Moby *t;
        if (g->slot == 0) {
            g->actors[2]->shadow_range = 0;
            g->actors[4]->shadow_range = 0;
            g->actors[5]->shadow_range = 0;
            g->actors[3]->metal_dist = 0;
            if (g->frame < 0xE6) phoenix_scene_exhaust_pair_spawn(3);
        } else if (g->slot == 0xB) {
            glow_emitter_flicker_update_us(g->actors[4], 0x96, 0x40400000, 0x40404040);
            glow_emitter_flicker_update_us(g->actors[5], 0xC8, 0x40400000, 0x40404040);
            cutscene_moby_squash_us(g->actors[4], 0xD56, 0xD5C);
            cutscene_moby_squash_us(g->actors[5], 0xD56, 0xD5C);
        } else if (g->slot == 0xC) {
            if (g->frame >= 0) {
                t = g->actors[5];
                if (t != 0) {
                    moby_joint_smoke_emit(t, 0);
                    moby_joint_smoke_emit(t, 1);
                }
            }
        } else if (g->slot == 0xD) {
            if (g->frame < 0x1AF) {
                t = g->actors[5];
                if (t != 0) {
                    moby_joint_smoke_emit(t, 0);
                    moby_joint_smoke_emit(t, 1);
                }
            }
        } else if (g->slot == 0x11) {
            sequence_span_set_at_frame_us(0xCAD, 0xD09);
            if (g->frame >= 0x960) {
                t = g->actors[7];
                if (t != 0) {
                    moby_joint_smoke_emit(t, 0);
                    moby_joint_smoke_emit(t, 1);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_0040F080 */

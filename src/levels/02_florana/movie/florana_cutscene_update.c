#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L02_003FCAE8 */
extern CutscenePlayback florana_cutscene_state;
extern u8 *D_L02_00237CB0[];
__asm__(".extern D_L02_001D6A90, 4");
extern f32 florana_pulse_phase_class_1dee;
extern f32 florana_pulse_phase_class_1977;
extern f32 florana_pulse_phase_class_1766;
extern s32 level_current;
extern u8 fog_red;
extern u8 fog_green;
extern u8 fog_blue;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(struct Moby *, s32);
extern void draw_ship_glass(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(struct Moby *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void moby_frame_rotation_matrix(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Per-frame hook for Florana's cutscenes: applies class-specific effects to the scene's mobys
   (glow pulses, draw callbacks, hidden parts), and for particular scenes adds smoke puffs or
   sets a color (probably fog). */
void florana_cutscene_update(void) {
    s32 i;
    struct Moby *moby;
    s32 j;
    s16 oclass;

    cutscene_joint_scale_by_class();
    for (i = 0; i < florana_cutscene_state.actor_count; i++) {
        moby = florana_cutscene_state.actors[i];
        if (moby != 0 && moby->oclass == 0xE29) moby->mode_flags |= 0x800;
        if (moby->oclass == 0xD54) {
            moby->metal_dist = 0;
            for (j = 0; D_L02_00237CB0[j] != 0; j++) {
                if (D_L02_00237CB0[j][0x63] != 0) D_L02_00237CB0[j][0x63] = 1;
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) continue;
        oclass = moby->oclass;
        if (oclass == 0xFA0) {
            if (moby->pvar != 0) {
                moby_colour_pulse(moby, (f32 *)((u8 *)moby->pvar + 0xC), 0x80AAAAD2, 0x80396464, 0.07330383f);
            }
        } else if (oclass == 0x1DEE || oclass == 0x19BC) {
            moby_colour_pulse(moby, &florana_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
        } else if (oclass == 0x1977) {
            moby_colour_pulse(moby, &florana_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (oclass == 0x1766) {
            moby_colour_pulse(moby, &florana_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 2) {
        CutscenePlayback *scene = &florana_cutscene_state;
        if (scene->slot == 1) {
            if (scene->frame == 0x4AD) {
                vu0_v4 velocity, point, axes[3];
                u8 *actor = scene->actors[0];
                moby_frame_rotation_matrix(actor, axes);
                vec_scale(&point, axes, 0.2f);
                vec_add_ab(&point, actor + 0x10, &point);
                point.z += 1.1f;
                for (j = 0x18; j >= 0; j--) {
                    qzero(&velocity);
                    vec_jitter(&velocity, 0.010000001f);
                    particle_spawn_smoke_puff(&point, &velocity, 0xC0507080, 0x253040, 0x43, 0x1E, 0x32, 0);
                }
            }
            return;
        } else if (scene->slot == 2) {
            if (scene->frame != 0x2CD) return;
        } else if (scene->slot == 3) {
            if (scene->frame != 1) return;
        } else {
            return;
        }
        fog_red = 0x9F;
        scene->scene_fog_red = 0x9F;
        fog_green = 0xAA;
        scene->scene_fog_green = 0xAA;
        fog_blue = 0x77;
        scene->scene_fog_blue = 0x77;
    }
}
/* localdecomp:end func_L02_003FCAE8 */

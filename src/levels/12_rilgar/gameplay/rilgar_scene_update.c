#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L12_00425A50 */
extern CutscenePlayback rilgar_playing_scene;
extern u8 *D_L12_0023A9B0[];
extern u8 rilgar_pulse_phase_class_1dee[4];
extern u8 rilgar_pulse_phase_class_1977[4];
extern u8 rilgar_pulse_phase_class_1766[4];
extern s32 level_current;
extern u8 rilgar_camera_position[];
__asm__(".extern D_L12_001D6AE0, 4");
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void cutscene_seed_random_on_frame_1(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern void rilgar_scene_bolt_fire(u8 *, void *, void *, void *);

/* Per-frame hook of the playing cutscene: applies the class joint scales, updates and draws the
   player's ship, pulses the color of some classes and queues glow callbacks for others. On level
   12, scene mode 2 sets +0xB4 on every scene moby, and early in mode 3 it fills the view with
   crossing bolts and small explosions. */
void rilgar_scene_update(void) {
    s32 i;
    struct Moby *moby;
    s32 oclass;
    s32 j;
    u8 **p;
    CutscenePlayback *scene;
    vu0_v4 ahead;
    vu0_v4 near_side;
    vu0_v4 far_side;
    vu0_v4 camera_offset;

    cutscene_joint_scale_by_class();
    for (i = 0; i < rilgar_playing_scene.actor_count; i++) {
        moby = rilgar_playing_scene.actors[i];
        if (moby != 0 && moby->oclass == 0xE29) {
            moby->mode_flags |= 0x800;
        }
        if (moby->oclass == 0xD54) {
            moby->metal_dist = 0;
            for (j = 0; D_L12_0023A9B0[j] != 0; j++) {
                if (D_L12_0023A9B0[j][0x63] != 0) {
                    D_L12_0023A9B0[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) {
            continue;
        }
        oclass = moby->oclass;
        if (oclass == 0xFA0) {
            if (moby->pvar != 0) {
                moby_colour_pulse(moby, (u8 *)moby->pvar + 0xC, 0x80AAAAD2, 0x80396464, 0.073303834f);
            }
        } else if (oclass == 0x1DEE || oclass == 0x19BC) {
            moby_colour_pulse(moby, rilgar_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
        } else if (oclass == 0x1977) {
            moby_colour_pulse(moby, rilgar_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (oclass == 0x1766) {
            moby_colour_pulse(moby, rilgar_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 0xC) {
        scene = &rilgar_playing_scene;
        if (scene->slot == 2) {
            for (i = 0; i < rilgar_playing_scene.actor_count; i++) {
                ((struct Moby *)rilgar_playing_scene.actors[i])->bolts = 1;
            }
        } else if (scene->slot == 3 && scene->frame < 0x308) {
            cutscene_seed_random_on_frame_1();
            vec_set_length(&ahead, rilgar_camera_position, 10.0f);
            if (rand_below(2) == 0) {
                vec_set_length(&near_side, rilgar_camera_position + 0x10, -15.0f);
                vec_set_length(&far_side, rilgar_camera_position + 0x10, -25.0f);
            } else {
                vec_set_length(&near_side, rilgar_camera_position + 0x10, 15.0f);
                vec_set_length(&far_side, rilgar_camera_position + 0x10, 25.0f);
            }
            if (rand_below(5) == 0) {
                rilgar_scene_bolt_fire(rilgar_playing_scene.actors[0], &ahead, &near_side, &far_side);
            }
            if (rilgar_playing_scene.frame % 20 == 0 && rand_below(3) == 0) {
                *(vu0_q *)&camera_offset = 0;
                camera_offset.x = 18.0f;
                camera_offset.z = -2.0f;
                scene_explosion_spawn(&camera_offset, 8.0f, 0.5f, 2.0f);
            }
        }
    }
}
/* localdecomp:end func_L12_00425A50 */

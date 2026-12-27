#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/movie/annihilation_cutscene_update.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L07_00424EA0 */
#include "vu0.h"

extern CutscenePlayback annihilation_playing_scene;
extern u8 *D_L07_00238870[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern f32 tyhrranosis_pulse_phase_class_1dee[2];
__asm__(".extern D_001D6A90_sda, 8");
extern f32 tyhrranosis_pulse_phase_class_1977;
__asm__(".extern D_001D6A94, 16");
extern f32 tyhrranosis_pulse_phase_class_1766;
__asm__(".extern D_001D6A98, 16");

extern struct AnnihilationCamera annihilation_camera;

extern void cutscene_joint_scale_by_class();
extern void update_ship_moby(struct Moby *, s32);
extern void draw_ship_glass();
extern void moby_joint2_glow_draw();
extern void draw_callback_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void moby_colour_pulse(struct Moby *, void *, s32, s32, f32);
extern void cutscene_actor_spiral_burst(s32, s32, s32);
extern void moby_joint_smoke_emit(u8 *, s32);
extern f32 rand_range(f32, f32);
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *galactic_ranger_shot_spawn(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);


/* Per-frame work for Annihilation Nation: applies flags, glows and draw callbacks to mobys by
   class and, depending on the challenge mode, runs that mode's timed events such as a lightning
   strike and explosion. */
void annihilation_cutscene_update(void) {
    s32 i;
    struct Moby *moby;
    struct Moby *target;
    s32 j;
    vu0_v4 position;
    vu0_v4 direction;
    vu0_v4 *q1;
    vu0_v4 *q2;

    cutscene_joint_scale_by_class();
    for (i = 0; i < annihilation_playing_scene.actor_count; i++) {
        moby = annihilation_playing_scene.actors[i];
        if (moby != 0 && moby->oclass == 0xE29) {
            moby->mode_flags |= 0x800;
        }
        if (moby->oclass == 0xD54) {
            moby->metal_dist = 0;
            for (j = 0; D_L07_00238870[j] != 0; j++) {
                if (D_L07_00238870[j][0x63] != 0) {
                    D_L07_00238870[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby != 0) {
            if (moby->oclass == 0xFA0) {
                if (moby->pvar != 0) {
                    moby_colour_pulse(moby, (u8 *)moby->pvar + 0xC, 0x80AAAAD2, 0x80396464,
                                      0.073303834f);
                }
            } else if (moby->oclass == 0x1DEE || moby->oclass == 0x19BC) {
                moby_colour_pulse(moby, tyhrranosis_pulse_phase_class_1dee, 0x80505080, 0x80404038,
                                  0.038397245f);
            } else if (moby->oclass == 0x1977) {
                moby_colour_pulse(moby, &tyhrranosis_pulse_phase_class_1977, 0x8080AAAA, 0x80464646,
                                  0.045378566f);
            } else if (moby->oclass == 0x1766) {
                moby_colour_pulse(moby, &tyhrranosis_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496,
                                  0.13264504f);
            } else if (moby->oclass == 0x195B || moby->oclass == 0x1B58 ||
                       moby->oclass == 0x195C || moby->oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
    if (level_current != 7) {
        return;
    }
    switch (annihilation_playing_scene.slot) {
    case 1:
        cutscene_actor_spiral_burst(0x3E8, 0, 3);
        if (annihilation_playing_scene.frame >= 0) {
            target = annihilation_playing_scene.actors[6];
            if (target != 0) {
                moby_joint_smoke_emit(target, 0);
                moby_joint_smoke_emit(target, 1);
            }
        }
        break;
    case 2:
        if (annihilation_playing_scene.frame >= 0) {
            target = annihilation_playing_scene.actors[3];
            if (target != 0) {
                moby_joint_smoke_emit(target, 0);
                moby_joint_smoke_emit(target, 1);
            }
        }
        break;
    case 4:
        if ((u32)(annihilation_playing_scene.frame - 0x63D) < 0xF) {
            target = annihilation_playing_scene.actors[0];
            if (target != 0) {
                q1 = &position;
                position = target->position;
                position.x = position.x + rand_range(-3.5f, 3.5f);
                position.y = position.y + rand_range(-3.5f, 3.5f);
                position.z = position.z + 4.0f;
                vec_jitter(q1, 0.1f);
                vec_sub_ba(&direction, &target->position, &position);
                vec_set_length(&direction, &direction, 1.0f);
                galactic_ranger_shot_spawn(0, q1, &direction, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.65f);
            }
        }
        if ((u32)(annihilation_playing_scene.frame - 0x64B) < 4) {
            q2 = &position;
            position = ((AnnihilationPlayingSceneObjs *)annihilation_playing_scene.actors[0])->position;
            position.z = position.z + 0.3f;
            vec_jitter(q2, 0.1f);
            annihilation_camera.unk_40 = rand_range(0.1f, 0.2f);
            annihilation_camera.unk_48 = 0x21;
            annihilation_camera.state = 0;
            explosion_spawn(q2, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        break;
    }
}
/* localdecomp:end func_L07_00424EA0 */

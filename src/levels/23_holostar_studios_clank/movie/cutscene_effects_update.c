#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "vu0.h"


typedef struct {
    u8 pad0[0x30];
    s32 mode;
    s32 timer;
    u8 pad38[0xC];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[6];
} HolostarCutsceneScene;
typedef struct {
    s16 h0;
    s16 h2;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    s32 i14;
    s32 i18;
    s32 i1C;
} CutsceneSparkSettings;
extern HolostarCutsceneScene cutscene_scene;
extern u8 *D_L23_00238930[];
extern s32 level_current;
__asm__(".extern D_L23_001D6AB0, 4");
extern f32 cutscene_pulse_phase_class_1dee;
extern f32 cutscene_pulse_phase_class_1977;
extern f32 cutscene_pulse_phase_class_1766;
__asm__(".extern D_L23_001D6A90, 4");
extern CutsceneSparkSettings cutscene_spark_settings_holostar __attribute__((section(".sdata")));
__asm__(".extern D_L23_001D6B90, 4");
extern u8 *scene_arc_curve_params_holostar;
__asm__(".extern D_L23_001D6B98, 8");
extern u8 scene_arc_curve_settings_holostar[8];
__asm__(".extern D_L23_001D6BD8, 8");
extern u8 spark_timeline_holostar[8];
extern f32 cutscene_beam_point_second_holostar;
extern f32 cutscene_beam_point_first_holostar;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void *);
extern void draw_callback3_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void cutscene_joint_trails_update(void *);
extern void cutscene_joint_trails_draw(void *);
extern void cutscene_beam_draw(void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void *particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void moby_joint_smoke_emit(void *, s32);
extern void scene_spark_timeline(void *);

/* localdecomp:start func_L23_00407638 */
/* Per-frame effects for the level's cutscene: adjusts the cutscene mobys by class (color pulses,
   flags, draw callbacks) and, in level 23, drives the joint trails, sparks and beam by cutscene
   time. It is probably a cutscene script. */
void cutscene_effects_update(void) {
    s32 i;
    u8 *moby;
    s32 oclass;
    s32 j;
    s32 k;
    HolostarCutsceneScene *g;
    u8 *first_moby;
    u8 *second_moby;
    CutsceneSparkSettings spark_params;
    vu0_v4 velocity;
    f32 size;
    s32 lifetime;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene.count; i++) {
        moby = cutscene_scene.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L23_00238930[j] != 0; j++) {
                if (D_L23_00238930[j][0x63] != 0) {
                    D_L23_00238930[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback3_add(draw_ship_glass, moby);
        }
        if (moby == 0) {
            continue;
        }
        oclass = *(s16 *)(moby + 0xAA);
        if (oclass == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                moby_colour_pulse(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.073303834f);
            }
        } else if (oclass == 0x1DEE || oclass == 0x19BC) {
            moby_colour_pulse(moby, &cutscene_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
        } else if (oclass == 0x1977) {
            moby_colour_pulse(moby, &cutscene_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (oclass == 0x1766) {
            moby_colour_pulse(moby, &cutscene_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 0x17) {
        if (cutscene_scene.mode == 0) {
            moby = cutscene_scene.mobys[3];
            if (moby != 0) {
                cutscene_joint_trails_update(moby);
                draw_callback2_add(cutscene_joint_trails_draw, moby);
            }
            if (cutscene_scene.timer >= 0x683 && cutscene_scene.timer < 0x69A) {
                first_moby = cutscene_scene.mobys[0];
                spark_params = cutscene_spark_settings_holostar;
                spark_params.h0 = 0x14;
                spark_params.h2 = 0xF;
                spark_params.f4 = 0.4f;
                spark_params.f8 = 0.2f;
                spark_params.f10 = 0.2f;
                spark_params.i1C = 8;
                second_moby = cutscene_scene.mobys[1];
                moby_point_position(first_moby, 2, &cutscene_beam_point_first_holostar);
                moby_point_position(second_moby, 0, &cutscene_beam_point_second_holostar);
                for (k = 0; k < spark_params.i1C; k++) {
                    if (!(k & 1)) {
                        qzero(&velocity);
                        vec_sub_ba(&velocity, &cutscene_beam_point_second_holostar, &cutscene_beam_point_first_holostar);
                        vec_set_length(&velocity, &velocity, 0.00320000015f);
                        vec_jitter(&velocity, 0.00480000069f);
                        size = rand_range(spark_params.f8, spark_params.f4);
                        lifetime = rand_int(spark_params.h2, spark_params.h0);
                        particle_spawn_drift(&cutscene_beam_point_first_holostar, &velocity, 0x80403080, size, lifetime, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
                    }
                    qzero(&velocity);
                    vec_sub_ab(&velocity, &cutscene_beam_point_first_holostar, &cutscene_beam_point_second_holostar);
                    vec_set_length(&velocity, &velocity, 0.008f);
                    vec_jitter(&velocity, 0.012000001f);
                    size = rand_range(spark_params.f8, spark_params.f4);
                    lifetime = rand_int(spark_params.h2, spark_params.h0);
                    particle_spawn_drift(&cutscene_beam_point_second_holostar, &velocity, 0x80403080, size, lifetime, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
                }
                draw_callback2_add(cutscene_beam_draw, first_moby);
            }
            if (cutscene_scene.timer >= 0x6CE) {
                moby = cutscene_scene.mobys[5];
                if (moby != 0) {
                    moby_joint_smoke_emit(moby, 0);
                    moby_joint_smoke_emit(moby, 1);
                }
            }
        } else if (cutscene_scene.mode == 1) {
            scene_arc_curve_params_holostar = scene_arc_curve_settings_holostar;
            scene_spark_timeline(spark_timeline_holostar);
        }
    }
}
/* localdecomp:end func_L23_00407638 */

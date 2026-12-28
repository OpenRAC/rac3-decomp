#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"


extern CutscenePlayback cutscene_scene_holostar_us;
extern u8 *D_L23_002389B0[];
extern s32 level_current_us;
__asm__(".extern D_L23_001D6AB0, 4");
extern f32 cutscene_pulse_phase_class_1dee_holostar_us;
extern f32 cutscene_pulse_phase_class_1977_holostar_us;
extern f32 cutscene_pulse_phase_class_1766_holostar_us;
__asm__(".extern D_L23_001D6A90, 4");
extern CutsceneEffectsUpdateCutsceneSparkSettings cutscene_spark_settings_holostar_us __attribute__((section(".sdata")));
__asm__(".extern D_L23_001D6B90, 4");
extern u8 *scene_arc_curve_params_holostar_us;
__asm__(".extern D_L23_001D6B98, 8");
extern u8 scene_arc_curve_settings_holostar_us[8];
__asm__(".extern D_L23_001D6BD8, 8");
extern u8 spark_timeline_holostar_us[8];
extern f32 cutscene_beam_point_second_holostar_us;
extern f32 cutscene_beam_point_first_holostar_us;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback3_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void cutscene_joint_trails_update(void *);
extern void cutscene_joint_trails_draw_us(void *);
extern void cutscene_beam_draw(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void *particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void moby_joint_smoke_emit(void *, s32);
extern void scene_spark_timeline_us(void *);

/* localdecomp:start func_L23_004048B0 */
void cutscene_effects_update_us(void) {
    s32 i;
    struct Moby *o;
    s32 t;
    s32 i2;
    s32 k;
    u8 *a;
    u8 *b;
    CutsceneEffectsUpdateCutsceneSparkSettings p;
    vu0_v4 v;
    f32 f;
    s32 r;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene_holostar_us.actor_count; i++) {
        o = cutscene_scene_holostar_us.actors[i];
        if (o != 0 && o->oclass == 0xE29) {
            o->mode_flags |= 0x800;
        }
        if (o->oclass == 0xD54) {
            o->metal_dist = 0;
            for (i2 = 0; D_L23_002389B0[i2] != 0; i2++) {
                if (D_L23_002389B0[i2][0x63] != 0) {
                    D_L23_002389B0[i2][0x63] = 1;
                }
            }
            update_ship_moby_us(o, 0);
            draw_callback3_add(func_003A26D0, o);
        }
        if (o == 0) {
            continue;
        }
        t = o->oclass;
        if (t == 0xFA0) {
            if (o->pvar != 0) {
                moby_colour_pulse(o, (u8 *)o->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(o, &cutscene_pulse_phase_class_1dee_holostar_us, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1977) {
            moby_colour_pulse(o, &cutscene_pulse_phase_class_1977_holostar_us, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1766) {
            moby_colour_pulse(o, &cutscene_pulse_phase_class_1766_holostar_us, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, o);
        }
    }
    if (level_current_us == 0x17) {
        if (cutscene_scene_holostar_us.slot == 0) {
            o = cutscene_scene_holostar_us.actors[3];
            if (o != 0) {
                cutscene_joint_trails_update(o);
                draw_callback2_add(cutscene_joint_trails_draw_us, o);
            }
            if (cutscene_scene_holostar_us.frame >= 0x7D0 && cutscene_scene_holostar_us.frame < 0x7EC) {
                a = cutscene_scene_holostar_us.actors[0];
                p = cutscene_spark_settings_holostar_us;
                p.unk_00 = 0x14;
                p.unk_02 = 0xF;
                p.unk_04 = 0.4f;
                p.unk_08 = 0.2f;
                p.unk_10 = 0.2f;
                p.unk_1C = 8;
                b = cutscene_scene_holostar_us.actors[1];
                moby_point_position_us(a, 2, &cutscene_beam_point_first_holostar_us);
                moby_point_position_us(b, 0, &cutscene_beam_point_second_holostar_us);
                for (k = 0; k < p.unk_1C; k++) {
                    if (!(k & 1)) {
                        qzero(&v);
                        vec_sub_ba(&v, &cutscene_beam_point_second_holostar_us, &cutscene_beam_point_first_holostar_us);
                        vec_set_length_us(&v, &v, 0.0026666669f);
                        vec_jitter_us(&v, 0.004f);
                        f = rand_range_us(p.unk_08, p.unk_04);
                        r = rand_int_us(p.unk_02, p.unk_00);
                        particle_spawn_drift(&cutscene_beam_point_first_holostar_us, &v, 0x80403080, f, r, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
                    }
                    qzero(&v);
                    vec_sub_ab(&v, &cutscene_beam_point_first_holostar_us, &cutscene_beam_point_second_holostar_us);
                    vec_set_length_us(&v, &v, 0.0066666673f);
                    vec_jitter_us(&v, 0.010000001f);
                    f = rand_range_us(p.unk_08, p.unk_04);
                    r = rand_int_us(p.unk_02, p.unk_00);
                    particle_spawn_drift(&cutscene_beam_point_second_holostar_us, &v, 0x80403080, f, r, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
                }
                draw_callback2_add(cutscene_beam_draw, a);
            }
            if (cutscene_scene_holostar_us.frame >= 0x82A) {
                o = cutscene_scene_holostar_us.actors[5];
                if (o != 0) {
                    moby_joint_smoke_emit(o, 0);
                    moby_joint_smoke_emit(o, 1);
                }
            }
        } else if (cutscene_scene_holostar_us.slot == 1) {
            scene_arc_curve_params_holostar_us = scene_arc_curve_settings_holostar_us;
            scene_spark_timeline_us(spark_timeline_holostar_us);
        }
    }
}
/* localdecomp:end func_L23_004048B0 */

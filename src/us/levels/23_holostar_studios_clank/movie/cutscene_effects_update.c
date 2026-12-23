#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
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
extern HolostarCutsceneScene cutscene_scene_holostar_us;
extern u8 *D_L23_002389B0[];
extern s32 level_current_us;
__asm__(".extern D_L23_001D6AB0, 4");
extern f32 cutscene_pulse_phase_class_1dee_holostar_us;
extern f32 cutscene_pulse_phase_class_1977_holostar_us;
extern f32 cutscene_pulse_phase_class_1766_holostar_us;
__asm__(".extern D_L23_001D6A90, 4");
extern CutsceneSparkSettings cutscene_spark_settings_holostar_us __attribute__((section(".sdata")));
__asm__(".extern D_L23_001D6B90, 4");
extern u8 *scene_arc_curve_params_holostar_us;
__asm__(".extern D_L23_001D6B98, 8");
extern u8 scene_arc_curve_settings_holostar_us[8];
__asm__(".extern D_L23_001D6BD8, 8");
extern u8 spark_timeline_holostar_us[8];
extern f32 cutscene_beam_point_second_holostar_us;
extern f32 cutscene_beam_point_first_holostar_us;
extern void cutscene_joint_scale_by_class(void);
extern void func_003A04A0(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback3_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_joint2_glow_draw(void *);
extern void draw_callback2_add(void *, void *);
extern void cutscene_joint_trails_update(void *);
extern void cutscene_joint_trails_draw(void *);
extern void cutscene_beam_draw(void *);
extern void func_003BDA38(void *, s32, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003BF6A8(void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern void *particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void moby_joint_smoke_emit(void *, s32);
extern void scene_spark_timeline(void *);

/* localdecomp:start func_L23_004048B0 */
void cutscene_effects_update(void) {
    s32 i;
    u8 *o;
    s32 t;
    s32 i2;
    s32 k;
    u8 *a;
    u8 *b;
    CutsceneSparkSettings p;
    vu0_v4 v;
    f32 f;
    s32 r;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene_holostar_us.count; i++) {
        o = cutscene_scene_holostar_us.mobys[i];
        if (o != 0 && *(s16 *)(o + 0xAA) == 0xE29) {
            *(u16 *)(o + 0x34) |= 0x800;
        }
        if (*(s16 *)(o + 0xAA) == 0xD54) {
            o[0x63] = 0;
            for (i2 = 0; D_L23_002389B0[i2] != 0; i2++) {
                if (D_L23_002389B0[i2][0x63] != 0) {
                    D_L23_002389B0[i2][0x63] = 1;
                }
            }
            func_003A04A0(o, 0);
            draw_callback3_add(func_003A26D0, o);
        }
        if (o == 0) {
            continue;
        }
        t = *(s16 *)(o + 0xAA);
        if (t == 0xFA0) {
            if (*(u8 **)(o + 0x68) != 0) {
                moby_colour_pulse(o, *(u8 **)(o + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.061086528f);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(o, &cutscene_pulse_phase_class_1dee_holostar_us, 0x80505080, 0x80404038, 0.031997703f);
        } else if (t == 0x1977) {
            moby_colour_pulse(o, &cutscene_pulse_phase_class_1977_holostar_us, 0x8080AAAA, 0x80464646, 0.03781547f);
        } else if (t == 0x1766) {
            moby_colour_pulse(o, &cutscene_pulse_phase_class_1766_holostar_us, 0x80AAAAFF, 0x80646496, 0.11053753f);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, o);
        }
    }
    if (level_current_us == 0x17) {
        if (cutscene_scene_holostar_us.mode == 0) {
            o = cutscene_scene_holostar_us.mobys[3];
            if (o != 0) {
                cutscene_joint_trails_update(o);
                draw_callback2_add(cutscene_joint_trails_draw, o);
            }
            if (cutscene_scene_holostar_us.timer >= 0x7D0 && cutscene_scene_holostar_us.timer < 0x7EC) {
                a = cutscene_scene_holostar_us.mobys[0];
                p = cutscene_spark_settings_holostar_us;
                p.h0 = 0x14;
                p.h2 = 0xF;
                p.f4 = 0.4f;
                p.f8 = 0.2f;
                p.f10 = 0.2f;
                p.i1C = 8;
                b = cutscene_scene_holostar_us.mobys[1];
                func_003BDA38(a, 2, &cutscene_beam_point_first_holostar_us);
                func_003BDA38(b, 0, &cutscene_beam_point_second_holostar_us);
                for (k = 0; k < p.i1C; k++) {
                    if (!(k & 1)) {
                        qzero(&v);
                        vec_sub_ba(&v, &cutscene_beam_point_second_holostar_us, &cutscene_beam_point_first_holostar_us);
                        func_00388830(&v, &v, 0.0026666669f);
                        func_003BF6A8(&v, 0.004f);
                        f = func_0037E250(p.f8, p.f4);
                        r = func_0037E208(p.h2, p.h0);
                        particle_spawn_drift(&cutscene_beam_point_first_holostar_us, &v, 0x80403080, f, r, func_0037E1D8(0xFF) & 0xFF, 0, 0x40, 0);
                    }
                    qzero(&v);
                    vec_sub_ab(&v, &cutscene_beam_point_first_holostar_us, &cutscene_beam_point_second_holostar_us);
                    func_00388830(&v, &v, 0.0066666673f);
                    func_003BF6A8(&v, 0.010000001f);
                    f = func_0037E250(p.f8, p.f4);
                    r = func_0037E208(p.h2, p.h0);
                    particle_spawn_drift(&cutscene_beam_point_second_holostar_us, &v, 0x80403080, f, r, func_0037E1D8(0xFF) & 0xFF, 0, 0x40, 0);
                }
                draw_callback2_add(cutscene_beam_draw, a);
            }
            if (cutscene_scene_holostar_us.timer >= 0x82A) {
                o = cutscene_scene_holostar_us.mobys[5];
                if (o != 0) {
                    moby_joint_smoke_emit(o, 0);
                    moby_joint_smoke_emit(o, 1);
                }
            }
        } else if (cutscene_scene_holostar_us.mode == 1) {
            scene_arc_curve_params_holostar_us = scene_arc_curve_settings_holostar_us;
            scene_spark_timeline(spark_timeline_holostar_us);
        }
    }
}
/* localdecomp:end func_L23_004048B0 */

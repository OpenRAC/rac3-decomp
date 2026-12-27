#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L21_003FD638 */
extern CutscenePlayback obani_draco_playing_scene;
extern struct Moby *D_L21_002380B0[];
__asm__(".extern D_L21_002380B0, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 obani_draco_pulse_phase_class_1dee[4];
__asm__(".extern D_L21_001D6AE0, 4");
extern u8 obani_draco_pulse_phase_class_1977;
__asm__(".extern D_L21_001D6AE4, 16");
extern u8 obani_draco_pulse_phase_class_1766;
__asm__(".extern D_L21_001D6AE8, 16");
extern f32 D_L21_001DE6D8;
__asm__(".extern D_L21_001DE6D8, 4");

extern void cutscene_joint_scale_by_class();
extern void update_ship_moby();
extern void draw_callback_add();
extern void draw_ship_glass();
extern void moby_colour_pulse(void *, void *, unsigned, unsigned, float);
extern void draw_callback2_add();
extern void moby_joint2_glow_draw();
extern void obani_flicker_quad_layers_draw();
extern void sequence_span_set_at_frame();
extern void moby_joint_smoke_emit();
extern void scene_moby_burst_spawn(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void moby_shapes_spark_burst(void *, s32, s32, s32, f32, f32, f32);
extern struct Moby *scene_moby_by_class(s32);
extern void vec_jitter(void *, f32);
extern void moby_point_position(void *, s32, void *);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_scale(void *, void *, f32);
extern s32 particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);

/* Per-frame update of the level's cutscenes: adjusts flags and lighting pulses of particular
   moby classes in the scene's moby list, then runs level 21's timed particle and sparkle effects
   according to the scene number and frame. */
void obani_draco_scene_update(void) {
    int i;
    struct Moby *moby;
    int j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < obani_draco_playing_scene.actor_count; i++) {
        moby = obani_draco_playing_scene.actors[i];
        if (moby != 0 && moby->oclass == 0xE29) moby->mode_flags |= 0x800;
        if (moby->oclass == 0xD54) {
            moby->metal_dist = 0;
            for (j = 0; D_L21_002380B0[j] != 0; j++) {
                if (D_L21_002380B0[j]->metal_dist != 0) D_L21_002380B0[j]->metal_dist = 1;
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby != 0) {
            if (moby->oclass == 0xFA0) {
                if (*(s32 *)&moby->pvar != 0)
                    moby_colour_pulse(moby, (void *)(*(s32 *)&moby->pvar + 12), 0x80AAAAD2, 0x80396464, 0.0733038336f);
            } else if (moby->oclass == 0x1DEE || moby->oclass == 0x19BC) {
                moby_colour_pulse(moby, obani_draco_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.0383972451f);
            } else if (moby->oclass == 0x1977) {
                moby_colour_pulse(moby, &obani_draco_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.0453785658f);
            } else if (moby->oclass == 0x1766) {
                moby_colour_pulse(moby, &obani_draco_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.132645041f);
            } else if (moby->oclass == 0x195B || moby->oclass == 0x1B58 || moby->oclass == 0x195C || moby->oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
    if (level_current == 0x15) {
        CutscenePlayback *scene = &obani_draco_playing_scene;
        vu0_v4 q;
        if (scene->slot == 0) {
            vu0_v4 w;
            vu0_v4 c;
            vu0_v4 t;
            SparkParams p;
            struct Moby *s;
            vu0_v4 *qq;
            *(vu0_q *)&c = 0;
            c.x = 0.1f;
            c.z = 1.4f;
            p.color = 0xC0505080;
            p.unk_00 = 0x3C;
            p.unk_02 = 0x32;
            p.size_growth = 0.15f;
            p.base_size = 0.005f;
            p.ac = 0.008f;
            if (scene->frame == 0x7C7) {
                vu0_v4 u;
                *(vu0_q *)&u = 0;
                u.z = 1.0f;
                scene_moby_burst_spawn(0, &u, 0xF, 5, 0x3C, 0x1E, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
            }
            if ((u32)(scene->frame - 0x183) < 0x379) {
                draw_callback2_add(obani_flicker_quad_layers_draw, 0);
            }
            {
                s32 n = abs_asm(scene->frame - 0x43B);
                if (n < 5) {
                    f32 r = (f32)n * 0.25f;
                    if (1.0f < r) {
                        r = 1.0f;
                    } else if (r < 0.0f) {
                        r = 0.0f;
                    }
                    D_L21_001DE6D8 = 1.0f - r;
                    s = scene_moby_by_class(0x1F32);
                    if (s != 0) {
                        int k;
                        p.bc = 200;
                        for (k = 0; k < p.bc; k++) {
                            qzero(&w);
                            vec_jitter(&w, p.ac * 0.5f);
                            *(vu0_q *)&q = *(vu0_q *)&s->position;
                            qq = &q;
                            vec_jitter(qq, 2.0f);
                            particle_spawn_drift(qq, &w, p.color, rand_range(p.base_size, p.size_growth),
                                              (s32)rand_range((f32)p.unk_02, (f32)p.unk_00), rand_below(0xFF) & 0xFF, 0, 0x40, 0);
                        }
                    }
                }
            }
            {
            CutscenePlayback *h = &obani_draco_playing_scene;
            if (h->frame == 0x43E) {
                int a;
                int b;
                int nx;
                struct Moby *e = h->actors[4];
                moby_shapes_spark_burst(e, p.color, p.color, 10, 4.0f, 8.0f, 3.0f);
                for (a = 0; a < 5; a = nx) {
                    nx = a + 1;
                    for (b = 9; b >= 0; b--) {
                        moby_point_position(e, a, &q);
                        vec_jitter(&q, 0.05f);
                        qzero(&w);
                        vec_jitter(&w, p.ac * 0.1f);
                        w.z = w.z + p.ac * 0.2f;
                        particle_spawn_drift(&q, &w, p.color, rand_range(p.base_size, p.size_growth) * 3.0f,
                                          (s32)rand_range((f32)p.unk_02, (f32)p.unk_00) * 2, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
                    }
                }
            }
            }
            {
            CutscenePlayback *h = &obani_draco_playing_scene;
            if ((u32)(h->frame - 0x383) < 0x6D && rand_below(0x514) > 0x514 - h->frame) {
                s = scene_moby_by_class(0x1BD2);
                if (s != 0 && rand_below(2) == 0) {
                    int k;
                    p.bc = h->frame >> 7;
                    for (k = 0; k < p.bc; k++) {
                        qzero(&w);
                        vec_jitter(&w, p.ac);
                        *(vu0_q *)&q = *(vu0_q *)&s->position;
                        vec_add_ba(&q, &q, &c);
                        vec_scale(&t, &w, 60.0f);
                        vec_add_ab(&q, &q, &t);
                        vec_scale(&w, &w, -1.0f);
                        particle_spawn_drift(&q, &w, p.color, rand_range(p.base_size, p.size_growth),
                                          (s32)rand_range((f32)p.unk_02, (f32)p.unk_00), rand_below(0xFF) & 0xFF, 0, 0x40, 0);
                    }
                }
            }
            }
            sequence_span_set_at_frame(0x74C, 0x8CE);
        } else if (scene->slot == 1) {
            if (scene->frame == 0x3D) {
                *(vu0_q *)&q = 0;
                q.z = 1.0f;
                scene_moby_burst_spawn(0, &q, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
            }
        } else if (scene->slot == 2) {
            sequence_span_set_at_frame(0xF8, 0x184);
            if (scene->frame >= 0) {
                struct Moby *s = scene->actors[4];
                if (s != 0) {
                    moby_joint_smoke_emit(s, 0);
                    moby_joint_smoke_emit(s, 1);
                }
            }
        }
    }
}
/* localdecomp:end func_L21_003FD638 */

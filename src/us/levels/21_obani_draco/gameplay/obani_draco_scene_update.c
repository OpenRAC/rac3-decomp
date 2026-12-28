#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L21_003FA8F8 */
extern CutscenePlayback obani_draco_playing_scene_us;
extern struct Moby *D_L21_00238130[];
__asm__(".extern D_L21_00238130, 16");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 D_L21_001D6AE0_003FA8F8[4];
__asm__(".extern D_L21_001D6AE0_003FA8F8, 4");
extern u8 D_L21_001D6AE4_003FA8F8;
__asm__(".extern D_L21_001D6AE4_003FA8F8, 16");
extern u8 D_L21_001D6AE8_003FA8F8;
__asm__(".extern D_L21_001D6AE8_003FA8F8, 16");
extern f32 D_L21_001DE758;
__asm__(".extern D_L21_001DE758, 4");

extern void cutscene_joint_scale_by_class();
extern void update_ship_moby_us();
extern void draw_callback_add();
extern void func_003A26D0();
extern void moby_colour_pulse(void *, void *, unsigned, unsigned, float);
extern void draw_callback2_add();
extern void moby_joint2_glow_draw();
extern void obani_flicker_quad_layers_draw();
extern void sequence_span_set_at_frame_us();
extern void moby_joint_smoke_emit();
extern void scene_moby_burst_spawn_us(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void moby_shapes_spark_burst_us(void *, s32, s32, s32, f32, f32, f32);
extern struct Moby *scene_moby_by_class(s32);
extern void vec_jitter_us(void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_scale_us(void *, void *, f32);
extern s32 particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);

/* Per-frame update of the level's cutscenes: adjusts flags and lighting pulses of particular moby
   classes in the scene's moby list, then runs level 21's timed particle and sparkle effects
   according to the scene number and frame. */
void obani_draco_scene_update_us(void) {
    int i;
    struct Moby *o;
    int j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < obani_draco_playing_scene_us.actor_count; i++) {
        o = obani_draco_playing_scene_us.actors[i];
        if (o != 0 && o->oclass == 0xE29) o->mode_flags |= 0x800;
        if (o->oclass == 0xD54) {
            o->metal_dist = 0;
            for (j = 0; D_L21_00238130[j] != 0; j++) {
                if (D_L21_00238130[j]->metal_dist != 0) D_L21_00238130[j]->metal_dist = 1;
            }
            update_ship_moby_us(o, 0);
            draw_callback_add(func_003A26D0, o);
        }
        if (o != 0) {
            if (o->oclass == 0xFA0) {
                if (*(s32 *)&o->pvar != 0)
                    moby_colour_pulse(o, (void *)(*(s32 *)&o->pvar + 12), 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            } else if (o->oclass == 0x1DEE || o->oclass == 0x19BC) {
                moby_colour_pulse(o, D_L21_001D6AE0_003FA8F8, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (o->oclass == 0x1977) {
                moby_colour_pulse(o, &D_L21_001D6AE4_003FA8F8, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (o->oclass == 0x1766) {
                moby_colour_pulse(o, &D_L21_001D6AE8_003FA8F8, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (o->oclass == 0x195B || o->oclass == 0x1B58 || o->oclass == 0x195C || o->oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, o);
            }
        }
    }
    if (level_current_us == 0x15) {
        CutscenePlayback *g = &obani_draco_playing_scene_us;
        vu0_v4 q;
        if (g->slot == 0) {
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
            p.ac = 0.0066666672f;
            if (g->frame == 0x956) {
                vu0_v4 u;
                *(vu0_q *)&u = 0;
                u.z = 1.0f;
                scene_moby_burst_spawn_us(0, &u, 0xF, 5, 0x3C, 0x1E, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
            }
            if ((u32)(g->frame - 0x1D1) < 0x42A) {
                draw_callback2_add(obani_flicker_quad_layers_draw, 0);
            }
            {
                s32 n = abs_asm(g->frame - 0x514);
                if (n < 5) {
                    f32 r = (f32)n * 0.25f;
                    if (1.0f < r) {
                        r = 1.0f;
                    } else if (r < 0.0f) {
                        r = 0.0f;
                    }
                    D_L21_001DE758 = 1.0f - r;
                    s = scene_moby_by_class(0x1F32);
                    if (s != 0) {
                        int k;
                        p.bc = 200;
                        for (k = 0; k < p.bc; k++) {
                            qzero(&w);
                            vec_jitter_us(&w, p.ac * 0.5f);
                            *(vu0_q *)&q = *(vu0_q *)&s->position;
                            qq = &q;
                            vec_jitter_us(qq, 2.0f);
                            particle_spawn_drift(qq, &w, p.color, rand_range_us(p.base_size, p.size_growth),
                                              (s32)rand_range_us((f32)p.unk_02, (f32)p.unk_00), rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
                        }
                    }
                }
            }
            {
            CutscenePlayback *h = &obani_draco_playing_scene_us;
            if (h->frame == 0x517) {
                int a;
                int b;
                int nx;
                struct Moby *e = h->actors[4];
                moby_shapes_spark_burst_us(e, p.color, p.color, 10, 4.0f, 8.0f, 3.0f);
                for (a = 0; a < 5; a = nx) {
                    nx = a + 1;
                    for (b = 9; b >= 0; b--) {
                        moby_point_position_us(e, a, &q);
                        vec_jitter_us(&q, 0.05f);
                        qzero(&w);
                        vec_jitter_us(&w, p.ac * 0.1f);
                        w.z = w.z + p.ac * 0.2f;
                        particle_spawn_drift(&q, &w, p.color, rand_range_us(p.base_size, p.size_growth) * 3.0f,
                                          (s32)rand_range_us((f32)p.unk_02, (f32)p.unk_00) * 2, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
                    }
                }
            }
            }
            {
            CutscenePlayback *h = &obani_draco_playing_scene_us;
            if ((u32)(h->frame - 0x437) < 0x83 && rand_below_us(0x514) > 0x514 - h->frame) {
                s = scene_moby_by_class(0x1BD2);
                if (s != 0 && rand_below_us(2) == 0) {
                    int k;
                    p.bc = h->frame >> 7;
                    for (k = 0; k < p.bc; k++) {
                        qzero(&w);
                        vec_jitter_us(&w, p.ac);
                        *(vu0_q *)&q = *(vu0_q *)&s->position;
                        vec_add_ba(&q, &q, &c);
                        vec_scale_us(&t, &w, 60.0f);
                        vec_add_ab(&q, &q, &t);
                        vec_scale_us(&w, &w, -1.0f);
                        particle_spawn_drift(&q, &w, p.color, rand_range_us(p.base_size, p.size_growth),
                                          (s32)rand_range_us((f32)p.unk_02, (f32)p.unk_00), rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
                    }
                }
            }
            }
            sequence_span_set_at_frame_us(0x74C, 0x8CE);
        } else if (g->slot == 1) {
            if (g->frame == 0x4B) {
                *(vu0_q *)&q = 0;
                q.z = 1.0f;
                scene_moby_burst_spawn_us(0, &q, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
            }
        } else if (g->slot == 2) {
            sequence_span_set_at_frame_us(0xF8, 0x184);
            if (g->frame >= 0) {
                struct Moby *s = g->actors[4];
                if (s != 0) {
                    moby_joint_smoke_emit(s, 0);
                    moby_joint_smoke_emit(s, 1);
                }
            }
        }
    }
}
/* localdecomp:end func_L21_003FA8F8 */

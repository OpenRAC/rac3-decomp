#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L16_00434C98 */
#include "vu0.h"



extern CutscenePlayback playing_scene_record;
extern struct Moby *D_L16_0023A2B0[];
extern s32 level_current;
extern u8 kerwan_camera_position[];
extern f32 kerwan_pulse_phase_class_1dee;
__asm__(".extern D_L16_001D6AE0, 4");
extern f32 kerwan_pulse_phase_class_1977;
extern f32 kerwan_pulse_phase_class_1766;
extern f32 kerwan_pulse_phase_class_1efd;
extern s32 kerwan_cinematic_arc_params;
__asm__(".extern D_L16_001D6C48, 4");
extern s32 cutscene_ring_start_frame;
__asm__(".extern D_L16_001D6C88, 4");
extern u8 kerwan_cinematic_arc_points[];
extern u8 kerwan_cinematic_arcs[];

extern s32 cutscene_joint_scale_by_class(void);
extern void cutscene_seed_random_on_frame_1(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void draw_callback3_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern struct Moby *moby_find_class(s32);
extern void moby_shapes_spark_burst(void *, s32, s32, s32, f32, f32, f32);
extern void scene_moby_burst_spawn(s32, void *, s32, s32, s32, s32, s32, s32, f32, f32, s32);
extern u8 *scene_moby_by_class(s32);
extern void sequence_span_set_at_frame(s32, s32);
extern void glow_emitter_flicker_update(void *, s32, s32, s32);
extern void kerwan_cinematic_exhaust(void);
extern void kerwan_cinematic_fire(void *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32);
extern void kerwan_cinematic_arcs_init(void *);
extern void kerwan_cinematic_arcs_draw(void);
extern void kerwan_cinematic_arc_origin_set(void *, void *);
extern void kerwan_cinematic_arc_set(u8 *, vu0_v4 *, vu0_v4 *, u8 *, s32);
extern void cutscene_ring_draw(void);
extern void cutscene_ring_place(void *);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void moby_color_pulse_rgb(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Per-frame update of the Kerwan cutscenes: applies class-specific fix-ups to the playing
   scene's mobys (hidden parts, color pulses, draw callbacks) and then, on level 16, runs the
   frame-timed effects of scenes 0 to 3: projectiles, lightning arcs, the ring effect, debris and
   explosions. */
void kerwan_cinematic_update(void) {
    cutscene_joint_scale_by_class();
    {
        struct Moby *moby;
        s32 j;
        for (j = 0; j < playing_scene_record.actor_count; j++) {
            moby = playing_scene_record.actors[j];
            if (moby != 0 && moby->oclass == 0xE29) {
                moby->mode_flags |= 0x800;
            }
            if (moby->oclass == 0xD54) {
                moby->metal_dist = 0;
                {
                s32 idx;
                for (idx = 0; D_L16_0023A2B0[idx] != 0; idx++) {
                    if (D_L16_0023A2B0[idx]->metal_dist != 0) {
                        D_L16_0023A2B0[idx]->metal_dist = 1;
                    }
                }
                }
                update_ship_moby(moby, 0);
                draw_callback3_add(draw_ship_glass, moby);
            }
            if (moby == 0) {
                continue;
            }
            if (moby->oclass == 0xFA0) {
                if (moby->pvar != 0) {
                    moby_colour_pulse(moby, moby->pvar + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
                }
            } else if (moby->oclass == 0x1DEE || moby->oclass == 0x19BC) {
                moby_colour_pulse(moby, &kerwan_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (moby->oclass == 0x1977) {
                moby_colour_pulse(moby, &kerwan_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (moby->oclass == 0x1766) {
                moby_colour_pulse(moby, &kerwan_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (moby->oclass == 0x195B || moby->oclass == 0x1B58 || moby->oclass == 0x195C || moby->oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
    {
        struct Moby *o = moby_find_class(0x1EFD);
        if (o != 0) {
            moby_colour_pulse(o, &kerwan_pulse_phase_class_1efd, -0x191A, -0x7374, 0.040142577f);
        }
    }
    if (level_current != 0x10) {
        return;
    }
    {
    CutscenePlayback *scene = &playing_scene_record;
    vu0_v4 point, from_point, aim_point, velocity, burst_point, offset;
    if (scene->slot == 0) {
        cutscene_seed_random_on_frame_1();
        if (scene->slot == 0 && scene->frame < 0x1A2) {
            f32 height = 5.0f;
            u8 *camera = kerwan_camera_position;
            vec_set_length(&point, camera, height);
            point.z += height;
            if (rand_below(2) == 0) {
                vec_set_length(&from_point, camera + 0x10, -15.0f);
                vec_set_length(&aim_point, camera + 0x10, -25.0f);
            } else {
                vec_set_length(&from_point, camera + 0x10, 15.0f);
                vec_set_length(&aim_point, camera + 0x10, 25.0f);
            }
            if (rand_below(5) == 0) {
                kerwan_cinematic_fire(playing_scene_record.actors[0], &point, &from_point, &aim_point, rand_below(2) + 2);
            }
            if (playing_scene_record.frame % 20 == 0) {
                if (rand_below(4) == 0) {
                    *(vu0_q *)&velocity = 0;
                    velocity.x = 18.0f;
                    velocity.z = -2.0f;
                    scene_explosion_spawn(&velocity, 8.0f, 0.5f, 2.0f);
                }
            }
        }
        sequence_span_set_at_frame(0x66, 0x190);
        kerwan_cinematic_exhaust();
    } else if (scene->slot == 1) {
        *(vu0_q *)&point = 0;
        *(vu0_q *)&from_point = 0;
        point.z = 15.0f;
        from_point.z = 2.0f;
        kerwan_cinematic_exhaust();
        if (scene->frame == 1) {
            cutscene_ring_start_frame = 0x5FD;
        }
        if (scene->frame == 0xCF9) {
            kerwan_cinematic_arcs_init(scene->actors[6]);
        }
        glow_emitter_flicker_update(scene->actors[4], 0xC8, 0x40400000, 0x40404040);
        if (scene->frame == 0xD09 || scene->frame == 0xD16) {
            qzero(&burst_point);
            burst_point.z += 1.0f;
            vec_add_ab(&burst_point, (u8 *)scene->actors[7] + 0x10, &burst_point);
        }
        {
        CutscenePlayback *scene2 = &playing_scene_record;
        s32 frame2 = scene2->frame;
        if ((u32)(frame2 - 0xCF9) < 0x1E) {
            s32 i;
            kerwan_cinematic_arc_origin_set(scene2->actors[7], &from_point);
            for (i = 0; i < 10; i++) {
                *(vu0_q *)&offset = ((vu0_q *)kerwan_cinematic_arc_points)[i];
                kerwan_cinematic_arc_set((u8 *)playing_scene_record.actors[6], &point, &offset, kerwan_cinematic_arcs + i * 0xB0, (s32)&kerwan_cinematic_arc_params);
                draw_callback2_add(kerwan_cinematic_arcs_draw, 0);
            }
        }
        }
        {
        CutscenePlayback *scene3 = &playing_scene_record;
        s32 t = scene3->frame;
        if ((u32)(t - 0x5FD) < 0xE || (u32)(t - 0xBB8) < 0xD) {
            if (t == 0xBB8) {
                cutscene_ring_start_frame = t;
            }
            cutscene_ring_place(scene3->actors[5]);
            draw_callback2_add(cutscene_ring_draw, 0);
        }
        }
        {
        CutscenePlayback *scene4 = &playing_scene_record;
        s32 t = scene4->frame;
        if (t == 0xD09) {
            s32 k;
            for (k = 0; k < 100; k++) {
                f32 a, b, r, s;
                aim_point = burst_point;
                a = (f32)rand_below(0x168) * 0.017453292f;
                b = (f32)rand_below(0x168) * 0.017453292f;
                r = fast_sin(b);
                offset.x = r * 3.0f * fast_cos(a);
                offset.y = r * 3.0f * fast_sin(a);
                offset.z = fast_cos(b) * 3.0f;
                vec_set_length(&velocity, &offset, -0.1f);
                vec_add_ab(&aim_point, &offset, &aim_point);
                s = rand_range(0.5f, 0.7f);
                particle_spawn_drift(&aim_point, &velocity, 0x80802010, s, 0x1E, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
            }
        } else if (t == 0xD16) {
            burst_point.x += 0.0f;
            burst_point.y += -2.0f;
            moby_shapes_spark_burst(scene4->actors[7], 0x80802010, 0x80802010, 0xA, 4.0f, 8.0f, 3.0f);
        }
        }
    } else if (scene->slot == 2) {
        if (scene->frame == 0xC77) {
            vu0_v4 *point_ptr = &point;
            f32 one = 1.0f;
            qzero(&point);
            point.z += 2.0f;
            scene_moby_burst_spawn(3, point_ptr, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, one, one, 0x80204080);
            qzero(&point);
            point.z += one;
            scene_moby_burst_spawn(4, point_ptr, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, one, one, 0x80204080);
        }
        sequence_span_set_at_frame(0x4A6, 0xF36);
        {
            u8 *o = scene_moby_by_class(0x1F85);
            if (o != 0) {
                moby_color_pulse_rgb(o, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
            }
        }
    } else if (scene->slot == 3) {
        if (scene->frame == 0x34) {
            struct Moby *o = scene->actors[2];
            if (o != 0) {
                    point = o->position;
                explosion_spawn(&point, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.5f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
    }
    }
}
/* localdecomp:end func_L16_00434C98 */

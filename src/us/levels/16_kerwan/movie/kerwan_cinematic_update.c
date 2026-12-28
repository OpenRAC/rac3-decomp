#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_00431C70 */
#include "vu0.h"


typedef struct PlayingScene {
    u8 pad0[0x30];
    s32 st;
    s32 t;
    u8 pad38[0xC];
    s16 n;
    u8 pad46[0x15A];
    struct Moby *mobys[8];
} PlayingScene;


extern PlayingScene D_L16_001E6EC0_00431C70;
extern struct Moby *D_L16_0023A2B0_00431C70[];
extern s32 level_current_us;
extern u8 kerwan_camera_position_us[];
extern f32 D_L16_001D6AE0_00431C70;
__asm__(".extern D_L16_001D6AE0_00431C70, 4");
extern f32 D_L16_001D6AE4_00431C70;
extern f32 D_L16_001D6AE8_00431C70;
extern f32 D_L16_001D6AEC_00431C70;
extern s32 D_L16_001D6C48_00431C70;
__asm__(".extern D_L16_001D6C48_00431C70, 4");
extern s32 D_L16_001D6C88_00431C70;
__asm__(".extern D_L16_001D6C88_00431C70, 4");
extern u8 D_L16_001EFAB0_00431C70[];
extern u8 D_L16_001EF3D0_00431C70[];

extern s32 cutscene_joint_scale_by_class(void);
extern void cutscene_seed_random_on_frame_1(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void update_ship_moby_us(void *, s32);
extern void func_003A26D0(void);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void draw_callback3_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern struct Moby *moby_find_class(s32);
extern void moby_shapes_spark_burst_us(void *, s32, s32, s32, f32, f32, f32);
extern void scene_moby_burst_spawn_us(s32, void *, s32, s32, s32, s32, s32, s32, f32, f32, s32);
extern u8 *scene_moby_by_class(s32);
extern void sequence_span_set_at_frame_us(s32, s32);
extern void glow_emitter_flicker_update_us(void *, s32, s32, s32);
extern void kerwan_cinematic_exhaust_us(void);
extern void kerwan_cinematic_fire(void *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32);
extern void kerwan_cinematic_arcs_init(void *);
extern void kerwan_cinematic_arcs_draw(void);
extern void kerwan_cinematic_arc_origin_set(void *, void *);
extern void kerwan_cinematic_arc_set(u8 *, vu0_v4 *, vu0_v4 *, u8 *, s32);
extern void cutscene_ring_draw(void);
extern void cutscene_ring_place(void *);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void moby_color_pulse_rgb_us(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0032FE90_00431C70(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Per-frame update of the Kerwan cutscenes: applies class-specific fix-ups to the playing scene's
   mobys (hidden parts, color pulses, draw callbacks) and then, on level 16, runs the frame-timed
   effects of scenes 0 to 3: projectiles, lightning arcs, the ring effect, debris and explosions.
   */
void kerwan_cinematic_update_us(void) {
    cutscene_joint_scale_by_class();
    {
        struct Moby *m;
        s32 j;
        for (j = 0; j < D_L16_001E6EC0_00431C70.n; j++) {
            m = D_L16_001E6EC0_00431C70.mobys[j];
            if (m != 0 && m->oclass == 0xE29) {
                m->mode_flags |= 0x800;
            }
            if (m->oclass == 0xD54) {
                m->metal_dist = 0;
                {
                s32 q;
                for (q = 0; D_L16_0023A2B0_00431C70[q] != 0; q++) {
                    if (D_L16_0023A2B0_00431C70[q]->metal_dist != 0) {
                        D_L16_0023A2B0_00431C70[q]->metal_dist = 1;
                    }
                }
                }
                update_ship_moby_us(m, 0);
                draw_callback3_add(func_003A26D0, m);
            }
            if (m == 0) {
                continue;
            }
            if (m->oclass == 0xFA0) {
                if (m->pvar != 0) {
                    moby_colour_pulse(m, m->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
                }
            } else if (m->oclass == 0x1DEE || m->oclass == 0x19BC) {
                moby_colour_pulse(m, &D_L16_001D6AE0_00431C70, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (m->oclass == 0x1977) {
                moby_colour_pulse(m, &D_L16_001D6AE4_00431C70, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (m->oclass == 0x1766) {
                moby_colour_pulse(m, &D_L16_001D6AE8_00431C70, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (m->oclass == 0x195B || m->oclass == 0x1B58 || m->oclass == 0x195C || m->oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
    }
    {
        struct Moby *o = moby_find_class(0x1EFD);
        if (o != 0) {
            moby_colour_pulse(o, &D_L16_001D6AEC_00431C70, -0x191A, -0x7374, (DEG_TO_RAD(115.0f) * NTSC_FRAME_TIME));
        }
    }
    if (level_current_us != 0x10) {
        return;
    }
    {
    PlayingScene *c = &D_L16_001E6EC0_00431C70;
    vu0_v4 v90, va0, vb0, vc0, vd0, ve0;
    if (c->st == 0) {
        cutscene_seed_random_on_frame_1();
        if (c->st == 0 && c->t < 0x1F5) {
            f32 f20 = 5.0f;
            u8 *s0 = kerwan_camera_position_us;
            vec_set_length_us(&v90, s0, f20);
            v90.z += f20;
            if (rand_below_us(2) == 0) {
                vec_set_length_us(&va0, s0 + 0x10, -15.0f);
                vec_set_length_us(&vb0, s0 + 0x10, -25.0f);
            } else {
                vec_set_length_us(&va0, s0 + 0x10, 15.0f);
                vec_set_length_us(&vb0, s0 + 0x10, 25.0f);
            }
            if (rand_below_us(5) == 0) {
                kerwan_cinematic_fire(D_L16_001E6EC0_00431C70.mobys[0], &v90, &va0, &vb0, rand_below_us(2) + 2);
            }
            if (D_L16_001E6EC0_00431C70.t % 20 == 0) {
                if (rand_below_us(4) == 0) {
                    *(vu0_q *)&vc0 = 0;
                    vc0.x = 18.0f;
                    vc0.z = -2.0f;
                    scene_explosion_spawn(&vc0, 8.0f, 0.5f, 2.0f);
                }
            }
        }
        sequence_span_set_at_frame_us(0x66, 0x190);
        kerwan_cinematic_exhaust_us();
    } else if (c->st == 1) {
        *(vu0_q *)&v90 = 0;
        *(vu0_q *)&va0 = 0;
        v90.z = 15.0f;
        va0.z = 2.0f;
        kerwan_cinematic_exhaust_us();
        if (c->t == 1) {
            D_L16_001D6C88_00431C70 = 0x730;
        }
        if (c->t == 0xF91) {
            kerwan_cinematic_arcs_init(c->mobys[6]);
        }
        glow_emitter_flicker_update_us(c->mobys[4], 0xC8, 0x40400000, 0x40404040);
        if (c->t == 0xFA5 || c->t == 0xFB4) {
            qzero(&vd0);
            vd0.z += 1.0f;
            vec_add_ab(&vd0, (u8 *)c->mobys[7] + 0x10, &vd0);
        }
        {
        PlayingScene *c2 = &D_L16_001E6EC0_00431C70;
        s32 t2 = c2->t;
        if ((u32)(t2 - 0xF91) < 0x24) {
            s32 i;
            kerwan_cinematic_arc_origin_set(c2->mobys[7], &va0);
            for (i = 0; i < 10; i++) {
                *(vu0_q *)&ve0 = ((vu0_q *)D_L16_001EFAB0_00431C70)[i];
                kerwan_cinematic_arc_set((u8 *)D_L16_001E6EC0_00431C70.mobys[6], &v90, &ve0, D_L16_001EF3D0_00431C70 + i * 0xB0, (s32)&D_L16_001D6C48_00431C70);
                draw_callback2_add(kerwan_cinematic_arcs_draw, 0);
            }
        }
        }
        {
        PlayingScene *c3 = &D_L16_001E6EC0_00431C70;
        s32 t = c3->t;
        if ((u32)(t - 0x730) < 0x10 || (u32)(t - 0xE10) < 0x10) {
            if (t == 0xE10) {
                D_L16_001D6C88_00431C70 = t;
            }
            cutscene_ring_place(c3->mobys[5]);
            draw_callback2_add(cutscene_ring_draw, 0);
        }
        }
        {
        PlayingScene *c4 = &D_L16_001E6EC0_00431C70;
        s32 t = c4->t;
        if (t == 0xFA5) {
            s32 k;
            for (k = 0; k < 100; k++) {
                f32 a, b, r, s;
                vb0 = vd0;
                a = (f32)rand_below_us(0x168) * DEG_TO_RAD(1.0f);
                b = (f32)rand_below_us(0x168) * DEG_TO_RAD(1.0f);
                r = fast_sin_us(b);
                ve0.x = r * 3.0f * fast_cos_us(a);
                ve0.y = r * 3.0f * fast_sin_us(a);
                ve0.z = fast_cos_us(b) * 3.0f;
                vec_set_length_us(&vc0, &ve0, -0.1f);
                vec_add_ab(&vb0, &ve0, &vb0);
                s = rand_range_us(0.5f, 0.7f);
                particle_spawn_drift(&vb0, &vc0, 0x80802010, s, 0x1E, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
            }
        } else if (t == 0xFB4) {
            vd0.x += 0.0f;
            vd0.y += -2.0f;
            moby_shapes_spark_burst_us(c4->mobys[7], 0x80802010, 0x80802010, 0xA, 4.0f, 8.0f, 3.0f);
        }
        }
    } else if (c->st == 2) {
        if (c->t == 0xEF6) {
            vu0_v4 *pv = &v90;
            f32 one = 1.0f;
            qzero(&v90);
            v90.z += 2.0f;
            scene_moby_burst_spawn_us(3, pv, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, one, one, 0x80204080);
            qzero(&v90);
            v90.z += one;
            scene_moby_burst_spawn_us(4, pv, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, one, one, 0x80204080);
        }
        sequence_span_set_at_frame_us(0x4A6, 0xF36);
        {
            u8 *o = scene_moby_by_class(0x1F85);
            if (o != 0) {
                moby_color_pulse_rgb_us(o, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
            }
        }
    } else if (c->st == 3) {
        if (c->t == 0x3E) {
            struct Moby *o = c->mobys[2];
            if (o != 0) {
                    v90 = o->position;
                func_L01_0032FE90_00431C70(&v90, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.5f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
    }
    }
}
/* localdecomp:end func_L16_00431C70 */

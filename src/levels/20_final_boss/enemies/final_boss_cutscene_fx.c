#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_00443730 */
#include "vu0.h"

typedef struct CutsceneMoby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    struct CutsceneMoby *p24;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0xE];
    u16 h44;
    u8 pad46[0x1D];
    u8 b63;
    u8 pad64[4];
    s32 p68;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0xE];
    s16 id;
} CutsceneMoby;
typedef struct PlayingScene {
    u8 pad0[0x30];
    s32 v30;
    s32 v34;
    u8 pad38[0xC];
    s16 n;
    u8 pad46[0x15A];
    CutsceneMoby *list[2];
    CutsceneMoby *l1A8;
    CutsceneMoby *l1AC;
    CutsceneMoby *l1B0;
    u8 pad1B4[8];
    CutsceneMoby *l1BC;
    u8 pad1C0[4];
    CutsceneMoby *l1C4;
} PlayingScene;
typedef struct {
    s16 a0;
    s16 a2;
    f32 a4;
    f32 a8;
    f32 ac;
    f32 b0;
    s32 b4;
    s32 b8;
    s32 bc;
} SparkParams;
typedef struct {
    s16 c80;
    s16 c82;
    f32 c84;
    f32 c88;
    f32 c8C;
    f32 c90;
    s32 c94;
    s32 c98;
    s32 c9C;
} SparkBurstParams;

extern PlayingScene final_boss_playing_scene;
extern CutsceneMoby *D_L20_00239E30[];
__asm__(".extern D_L20_00239E30, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 final_boss_pulse_phase_class_1dee[4];
__asm__(".extern D_L20_001D6AE0, 4");
extern u8 final_boss_pulse_phase_class_1977;
__asm__(".extern D_L20_001D6AE4, 16");
extern u8 final_boss_pulse_phase_class_1766;
__asm__(".extern D_L20_001D6AE8, 16");
extern vu0_q final_boss_burst_position[] __attribute__((section(".sdata")));
extern u8 final_boss_camera_position[];
extern s32 final_boss_linked_classes[] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001D6C50, 4");
extern s32 final_boss_ring_start_frame;
__asm__(".extern D_L20_001D6C6C, 4");
extern u8 final_boss_spark_offset[] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001D6C70, 4");
extern SparkBurstParams final_boss_spark_params __attribute__((section(".sdata")));
__asm__(".extern D_L20_001D6C80, 2");
typedef struct { u8 p0[0x2C]; s32 i2C; u8 p30[0x10]; f32 f40; u8 p44[4]; s32 i48; } SceneCameraShake;
extern SceneCameraShake final_boss_game_camera;

extern void cutscene_joint_scale_by_class();
extern void update_ship_moby();
extern void draw_callback_add();
extern void draw_ship_glass();
extern void moby_colour_pulse(void *, void *, unsigned, unsigned, float);
extern void draw_callback2_add();
extern void moby_joint2_glow_draw();
extern CutsceneMoby *moby_find_class(s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void glow_emitter_flicker_update();
extern void final_boss_scene_moby_scale_in();
extern void cutscene_moby_squash();
extern void moby_frame_rotation_matrix(void *, void *);
extern void final_boss_draw_rings();
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
extern void *particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void cutscene_ring_place(void *);
extern void cutscene_ring_draw();
extern void vec_set_length(void *, void *, f32);
extern u8 *glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void scene_moby_burst_spawn(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void scene_moby_exhaust_emit(s32, s32, f32);
extern void final_boss_scene_glow_draw();

/* Per-frame effects for this level's cutscenes: joint scaling, highlights on certain moby
   classes, and, in level 20, the particles, explosions, beams and shakes timed to the current
   scene number and frame. */
void final_boss_cutscene_fx(void) {
    int i;
    CutsceneMoby *moby;
    int j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < final_boss_playing_scene.n; i++) {
        moby = final_boss_playing_scene.list[i];
        if (moby != 0 && moby->id == 0xE29) moby->flags |= 0x800;
        if (moby->id == 0xD54) {
            moby->b63 = 0;
            for (j = 0; D_L20_00239E30[j] != 0; j++) {
                if (D_L20_00239E30[j]->b63 != 0) D_L20_00239E30[j]->b63 = 1;
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby != 0) {
            if (moby->id == 0xFA0) {
                if (moby->p68 != 0)
                    moby_colour_pulse(moby, (void *)(moby->p68 + 12), 0x80AAAAD2, 0x80396464, 0.0733038336f);
            } else if (moby->id == 0x1DEE || moby->id == 0x19BC) {
                moby_colour_pulse(moby, final_boss_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.0383972451f);
            } else if (moby->id == 0x1977) {
                moby_colour_pulse(moby, &final_boss_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.0453785658f);
            } else if (moby->id == 0x1766) {
                moby_colour_pulse(moby, &final_boss_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.132645041f);
            } else if (moby->id == 0x195B || moby->id == 0x1B58 || moby->id == 0x195C || moby->id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
    if (level_current == 0x14) {
        PlayingScene *g = &final_boss_playing_scene;
        vu0_v4 v;
        if (g->v30 == 1) {
            SparkParams p;
            vu0_v4 c;
            if (g->v34 >= 0x237) {
                int k;
                CutsceneMoby *e;
                for (k = 0; k < 6; k++) {
                    if (final_boss_playing_scene.v34 == ((k * 5 + 0x2A8) * 5 + 2) / 6) {
                        e = moby_find_class(0x1D44);
                        if (e != 0) {
                            if (k == 0) {
                                final_boss_burst_position[0] = *(vu0_q *)&v = e->pos;
                                explosion_spawn(&v, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 3.0f, 0.0f, 0.0f, 2.0f,
                                                  1, 1, 1, 0, 1, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                            } else {
                                vu0_v4 *pv = &v;
                                qzero(pv);
                                vec_jitter(pv, 3.0f);
                                vec_add_ba(pv, final_boss_burst_position, pv);
                                explosion_spawn(pv, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, rand_range(1.0f, 2.0f), 0.0f, 0.0f, 2.0f,
                                                  1, 1, 1, 0, 1, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                            }
                        }
                    }
                }
            }
            if ((u32)(final_boss_playing_scene.v34 - 0x240) < 0x84) {
                int n;
                p.b4 = 0x40505570;
                p.b8 = 0x202020;
                p.a0 = 0xF0;
                p.a2 = 0x78;
                p.bc = 5;
                p.a4 = 300.0f;
                p.a8 = 200.0f;
                p.ac = 0.0200000014f;
                p.b0 = 0.00600000052f;
                for (n = 0; n < p.bc; n++) {
                    vu0_v4 *pv = &v;
                    *(vu0_q *)pv = final_boss_burst_position[0];
                    vec_jitter(pv, 3.0f);
                    c.x = rand_range(-p.b0, p.b0);
                    c.y = rand_range(-p.b0, p.b0);
                    c.z = rand_range(p.ac, p.ac + p.ac);
                    particle_spawn_smoke_puff(pv, &c, p.b4, p.b8, p.a0 + rand_below(p.a2), (s32)p.a8, (s32)p.a4, 0);
                }
            }
            if ((u32)(final_boss_playing_scene.v34 - 0x4E2) < 0x1F7) {
                PlayingScene *h = &final_boss_playing_scene;
                glow_emitter_flicker_update(h->l1AC, 0xFA, 0x40400000, 0x40404040);
                final_boss_scene_moby_scale_in(h->l1AC, 0x5DC, 0x5E1);
                cutscene_moby_squash(h->l1AC, 0x82E, 0x836);
            }
        } else if (g->v30 == 2) {
            if (g->v34 >= 0x3BE) {
                CutsceneMoby *t = g->l1A8;
                moby_frame_rotation_matrix(t, (u8 *)t + 0xC0);
                draw_callback2_add(final_boss_draw_rings, t);
            }
        } else if (g->v30 == 3) {
            vu0_v4 vA0;
            vu0_v4 vB0;
            vu0_v4 vC0;
            vu0_v4 vD0;
            vu0_v4 vE0;
            vu0_v4 vF0;
            u8 m100[0x30] __attribute__((aligned(16)));
            int q;
            *(vu0_q *)&vA0 = *(vu0_q *)&v = 0;
            v.z = 1.0f;
            vA0.z = 1.0f;
            for (q = 0; q < 5; q++) {
                CutsceneMoby *t = moby_find_class(final_boss_linked_classes[q]);
                if (t != 0 && t->p24 != 0) {
                    t->flags &= ~0x41;
                    t->flags |= t->p24->h44 & 0x1000;
                    t->f98 = *(s32 *)((u8 *)t->p24 + 0x10);
                }
            }
            {
            PlayingScene *h = &final_boss_playing_scene;
            if (h->v34 == 0x56) {
                scene_moby_burst_spawn(3, &v, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
            }
            if (h->v34 == 0x538) {
                scene_moby_burst_spawn(3, &v, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
                scene_moby_burst_spawn(2, &vA0, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
            }
            if (h->v34 == 0x557) {
                int r;
                vec_rotate_by_matrix(&vB0, final_boss_spark_offset, final_boss_camera_position + 0x20);
                vec_add_ba(&vB0, &vB0, final_boss_camera_position);
                for (r = 0; r < final_boss_spark_params.c9C; r++) {
                    f32 sp, a, b;
                    s32 nn;
                    qzero(&vC0);
                    vec_add_dir_from_angles(&vC0, &vC0, rand_range(final_boss_spark_params.c90, final_boss_spark_params.c8C) * 0.0200000014f, rand_range(-3.14159274f, 3.14159274f), rand_range(-3.14159274f, 3.14159274f));
                    if (vC0.z < 0.0f) vC0.z = -vC0.z;
                    a = rand_range(final_boss_spark_params.c88, final_boss_spark_params.c84);
                    nn = rand_range(final_boss_spark_params.c82, final_boss_spark_params.c80);
                    particle_spawn_drift(&vB0, &vC0, final_boss_spark_params.c94, a, nn, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
                }
            }
            }
            {
            PlayingScene *h = &final_boss_playing_scene;
            if (h->v34 == 1) final_boss_ring_start_frame = 0x41A;
            if ((u32)(h->v34 - 0x41A) < 0xD) {
                cutscene_ring_place(h->l1C4);
                draw_callback2_add(cutscene_ring_draw, 0);
            }
            if ((u32)(h->v34 - 0x61F) < 0x33 && h->v34 % 10 == 0) {
                *(vu0_q *)&vE0 = *(vu0_q *)&vD0 = 0;
                vD0.x = 30.0f;
                vE0.x = -30.0f;
                vE0.y = 3.0f;
                vE0.z = -3.0f;
                vD0.y = 1.20000005f;
                vD0.z = 2.0f;
                vec_rotate_by_matrix(&vB0, &vD0, final_boss_camera_position + 0x20);
                vec_add_ba(&vB0, final_boss_camera_position, &vB0);
                vec_rotate_by_matrix(&vF0, &vE0, final_boss_camera_position + 0x20);
                vec_set_length(&vC0, &vF0, 1.20000005f);
                glow_shot_spawn(0, &vB0, &vC0, 1, 0x2A, 0, 1.0f, 1.0f, 0.0f);
                explosion_spawn(&vB0, 0, 0, 0, 0, 5, 0, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                if (h->l1B0 != 0) class_sound_play(6, 0, (s32)h->l1B0, 0x199A);
            }
            }
            if ((u32)(final_boss_playing_scene.v34 - 0x638) < 0x33 && final_boss_playing_scene.v34 % 10 == 0) {
                final_boss_game_camera.f40 = rand_range(0.100000001f, 0.200000003f);
                final_boss_game_camera.i48 = 0x15;
                final_boss_game_camera.i2C = 0;
            }
            {
            PlayingScene *h = &final_boss_playing_scene;
            if ((u32)(h->v34 - 0x67A) < 0x5D && h->v34 % 20 == 0) {
                CutsceneMoby *t = h->l1BC;
                if (t != 0) {
                    *(vu0_q *)&vC0 = *(vu0_q *)&vD0 = 0;
                    vC0.y = -8.00000095f;
                    vD0.y = -3.0f;
                    vD0.z = 1.0f;
                    moby_frame_rotation_matrix(t, m100);
                    vec_rotate_by_matrix(&vD0, &vD0, m100);
                    vec_add_ba(&vB0, &vD0, &t->pos);
                    vec_rotate_by_matrix(&vC0, &vC0, m100);
                    glow_shot_spawn(0, &vB0, &vC0, 1, ((50 - (s32)((f32)(h->v34 - 0x7C6) * 0.400000006f)) * 5 + 2) / 6, 0, 1.0f, 3.0f, 0.0f);
                }
            }
            }
            if ((u32)(final_boss_playing_scene.v34 - 0x6A4) < 0x5D && final_boss_playing_scene.v34 % 20 == 0) {
                final_boss_game_camera.f40 = rand_range(0.0500000007f, 0.100000001f);
                final_boss_game_camera.i48 = 0x11;
                final_boss_game_camera.i2C = 0;
            }
            scene_moby_exhaust_emit(7, 0, 1.0f);
            if (final_boss_playing_scene.l1BC != 0) draw_callback2_add(final_boss_scene_glow_draw, 0);
        } else if (g->v30 == 4) {
            if ((u32)(g->v34 - 0x2A) < 9 && !(g->v34 & 1)) {
                CutsceneMoby *t = g->list[0];
                if (t != 0) {
                    vu0_v4 *pv = &v;
                    *(vu0_q *)pv = t->pos;
                    vec_jitter(pv, 5.0f);
                    v.z = v.z + 5.0f;
                    explosion_spawn(pv, 0, 0xF, 0xA, 0xF, 0, 0, 3, rand_range(1.5f, 2.5f), 0.0f, 0.0f, 2.0f,
                                      0, 0, 0, 0, 0, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L20_00443730 */

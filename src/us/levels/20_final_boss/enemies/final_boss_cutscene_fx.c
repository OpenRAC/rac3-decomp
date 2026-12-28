#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/enemies_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_004403A8 */
#include "vu0.h"


extern FinalBossCutsceneFxPlayingScene D_L20_001E71C0_004403A8;
extern FinalBossCutsceneFxCutsceneMoby *D_L20_00239E30_004403A8[];
__asm__(".extern D_L20_00239E30_004403A8, 16");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 D_L20_001D6AE0_004403A8[4];
__asm__(".extern D_L20_001D6AE0_004403A8, 4");
extern u8 D_L20_001D6AE4_004403A8;
__asm__(".extern D_L20_001D6AE4_004403A8, 16");
extern u8 D_L20_001D6AE8_004403A8;
__asm__(".extern D_L20_001D6AE8_004403A8, 16");
extern vu0_q D_L20_001E0070_004403A8[] __attribute__((section(".sdata")));
extern u8 D_L20_001E2E00_004403A8[];
extern s32 D_L20_001D6C50_004403A8[] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001D6C50_004403A8, 4");
extern s32 D_L20_001D6C6C_004403A8;
__asm__(".extern D_L20_001D6C6C_004403A8, 4");
extern u8 D_L20_001D6C70_004403A8[] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001D6C70_004403A8, 4");
extern SparkBurstParams D_L20_001D6C80_004403A8 __attribute__((section(".sdata")));
__asm__(".extern D_L20_001D6C80_004403A8, 2");
typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
} SceneCameraShake;
extern SceneCameraShake D_L20_001E2E80_004403A8;

extern void cutscene_joint_scale_by_class();
extern void update_ship_moby_us();
extern void draw_callback_add();
extern void func_003A26D0();
extern void moby_colour_pulse(void *, void *, unsigned, unsigned, float);
extern void draw_callback2_add();
extern void moby_joint2_glow_draw();
extern FinalBossCutsceneFxCutsceneMoby *moby_find_class(s32);
extern s32 func_L01_0032FE90_004403A8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void glow_emitter_flicker_update_us();
extern void final_boss_scene_moby_scale_in_us();
extern void cutscene_moby_squash_us();
extern void moby_frame_rotation_matrix(void *, void *);
extern void final_boss_draw_rings();
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
extern s32 particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void cutscene_ring_place(void *);
extern void cutscene_ring_draw();
extern void vec_set_length_us(void *, void *, f32);
extern s32 glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void scene_moby_burst_spawn_us(s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void scene_moby_exhaust_emit(s32, s32, f32);
extern void final_boss_scene_glow_draw();

/* Per-frame effects for this level's cutscenes: joint scaling, highlights on certain moby
   classes, and, in level 20, the particles, explosions, beams and shakes timed to the current
   scene number and frame. */
void final_boss_cutscene_fx_us(void) {
    int i;
    FinalBossCutsceneFxCutsceneMoby *o;
    int j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L20_001E71C0_004403A8.n; i++) {
        o = D_L20_001E71C0_004403A8.list[i];
        if (o != 0 && o->id == 0xE29) o->flags |= 0x800;
        if (o->id == 0xD54) {
            o->metal_dist = 0;
            for (j = 0; D_L20_00239E30_004403A8[j] != 0; j++) {
                if (D_L20_00239E30_004403A8[j]->metal_dist != 0) D_L20_00239E30_004403A8[j]->metal_dist = 1;
            }
            update_ship_moby_us(o, 0);
            draw_callback_add(func_003A26D0, o);
        }
        if (o != 0) {
            if (o->id == 0xFA0) {
                if (o->pvar != 0)
                    moby_colour_pulse(o, (void *)(o->pvar + 12), 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            } else if (o->id == 0x1DEE || o->id == 0x19BC) {
                moby_colour_pulse(o, D_L20_001D6AE0_004403A8, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (o->id == 0x1977) {
                moby_colour_pulse(o, &D_L20_001D6AE4_004403A8, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (o->id == 0x1766) {
                moby_colour_pulse(o, &D_L20_001D6AE8_004403A8, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (o->id == 0x195B || o->id == 0x1B58 || o->id == 0x195C || o->id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, o);
            }
        }
    }
    if (level_current_us == 0x14) {
        FinalBossCutsceneFxPlayingScene *g = &D_L20_001E71C0_004403A8;
        vu0_v4 v;
        if (g->slot == 1) {
            SparkParams p;
            vu0_v4 c;
            if (g->frame >= 0x2A8) {
                int k;
                FinalBossCutsceneFxCutsceneMoby *e;
                for (k = 0; k < 6; k++) {
                    if (D_L20_001E71C0_004403A8.frame == k * 5 + 0x2A8) {
                        e = moby_find_class(0x1D44);
                        if (e != 0) {
                            if (k == 0) {
                                D_L20_001E0070_004403A8[0] = *(vu0_q *)&v = e->pos;
                                func_L01_0032FE90_004403A8(&v, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 3.0f, 0.0f, 0.0f, 2.0f,
                                                  1, 1, 1, 0, 1, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                            } else {
                                vu0_v4 *pv = &v;
                                qzero(pv);
                                vec_jitter_us(pv, 3.0f);
                                vec_add_ba(pv, D_L20_001E0070_004403A8, pv);
                                func_L01_0032FE90_004403A8(pv, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, rand_range_us(1.0f, 2.0f), 0.0f, 0.0f, 2.0f,
                                                  1, 1, 1, 0, 1, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                            }
                        }
                    }
                }
            }
            if ((u32)(D_L20_001E71C0_004403A8.frame - 0x2B3) < 0x9F) {
                int n;
                p.color = 0x40505570;
                p.end_rgba = 0x202020;
                p.unk_00 = 0xF0;
                p.unk_02 = 0x78;
                p.bc = 5;
                p.size_growth = 300.0f;
                p.base_size = 200.0f;
                p.ac = NTSC_FRAME_TIME;
                p.b0 = 0.0050000004f;
                for (n = 0; n < p.bc; n++) {
                    vu0_v4 *pv = &v;
                    *(vu0_q *)pv = D_L20_001E0070_004403A8[0];
                    vec_jitter_us(pv, 3.0f);
                    c.x = rand_range_us(-p.b0, p.b0);
                    c.y = rand_range_us(-p.b0, p.b0);
                    c.z = rand_range_us(p.ac, p.ac + p.ac);
                    particle_spawn_smoke_puff(pv, &c, p.color, p.end_rgba, p.unk_00 + rand_below_us(p.unk_02), (s32)p.base_size, (s32)p.size_growth, 0);
                }
            }
            if ((u32)(D_L20_001E71C0_004403A8.frame - 0x5DC) < 0x25B) {
                FinalBossCutsceneFxPlayingScene *h = &D_L20_001E71C0_004403A8;
                glow_emitter_flicker_update_us(h->moby, 0xFA, 0x40400000, 0x40404040);
                final_boss_scene_moby_scale_in_us(h->moby, 0x5DC, 0x5E1);
                cutscene_moby_squash_us(h->moby, 0x82E, 0x836);
            }
        } else if (g->slot == 2) {
            if (g->frame >= 0x47E) {
                struct Moby *t = g->unk_1A8;
                moby_frame_rotation_matrix(t, &t->matrix[0]);
                draw_callback2_add(final_boss_draw_rings, t);
            }
        } else if (g->slot == 3) {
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
                FinalBossCutsceneFxCutsceneMoby *t = moby_find_class(D_L20_001D6C50_004403A8[q]);
                if (t != 0 && t->pclass != 0) {
                    t->flags &= ~0x41;
                    t->flags |= t->pclass->unk_44 & 0x1000;
                    t->collision = *(s32 *)&t->pclass->pos;
                }
            }
            {
            FinalBossCutsceneFxPlayingScene *h = &D_L20_001E71C0_004403A8;
            if (h->frame == 0x66) {
                scene_moby_burst_spawn_us(3, &v, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
            }
            if (h->frame == 0x645) {
                scene_moby_burst_spawn_us(3, &v, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
                scene_moby_burst_spawn_us(2, &vA0, 0xF, 5, 0x64, 0x32, 0x20208000, 0x20408020, 0x50408020, 1.0f, 1.0f);
            }
            if (h->frame == 0x668) {
                int r;
                vec_rotate_by_matrix_us(&vB0, D_L20_001D6C70_004403A8, D_L20_001E2E00_004403A8 + 0x20);
                vec_add_ba(&vB0, &vB0, D_L20_001E2E00_004403A8);
                for (r = 0; r < D_L20_001D6C80_004403A8.c9C; r++) {
                    f32 sp, a, b;
                    s32 nn;
                    qzero(&vC0);
                    vec_add_dir_from_angles(&vC0, &vC0, rand_range_us(D_L20_001D6C80_004403A8.c90, D_L20_001D6C80_004403A8.c8C) * NTSC_FRAME_TIME, rand_range_us(-3.14159274f, 3.14159274f), rand_range_us(-3.14159274f, 3.14159274f));
                    if (vC0.z < 0.0f) vC0.z = -vC0.z;
                    a = rand_range_us(D_L20_001D6C80_004403A8.c88, D_L20_001D6C80_004403A8.c84);
                    nn = rand_range_us(D_L20_001D6C80_004403A8.c82, D_L20_001D6C80_004403A8.c80);
                    particle_spawn_drift(&vB0, &vC0, D_L20_001D6C80_004403A8.color, a, nn, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
                }
            }
            }
            {
            FinalBossCutsceneFxPlayingScene *h = &D_L20_001E71C0_004403A8;
            if (h->frame == 1) D_L20_001D6C6C_004403A8 = 0x4EC;
            if ((u32)(h->frame - 0x4EC) < 0x10) {
                cutscene_ring_place(h->moby2);
                draw_callback2_add(cutscene_ring_draw, 0);
            }
            if ((u32)(h->frame - 0x758) < 0x3D && h->frame % 10 == 0) {
                *(vu0_q *)&vE0 = *(vu0_q *)&vD0 = 0;
                vD0.x = 30.0f;
                vD0.y = 1.20000005f;
                vE0.x = -30.0f;
                vE0.y = 3.0f;
                vE0.z = -3.0f;
                vD0.z = 2.0f;
                vec_rotate_by_matrix_us(&vB0, &vD0, D_L20_001E2E00_004403A8 + 0x20);
                vec_add_ba(&vB0, D_L20_001E2E00_004403A8, &vB0);
                vec_rotate_by_matrix_us(&vF0, &vE0, D_L20_001E2E00_004403A8 + 0x20);
                vec_set_length_us(&vC0, &vF0, 1.0f);
                glow_shot_spawn(0, &vB0, &vC0, 1, 0x32, 0, 1.0f, 1.0f, 0.0f);
                func_L01_0032FE90_004403A8(&vB0, 0, 0, 0, 0, 5, 0, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 0, 0, 0, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                if (h->owner != 0) class_sound_play(6, 0, (s32)h->owner, 0x199A);
            }
            }
            if ((u32)(D_L20_001E71C0_004403A8.frame - 0x776) < 0x3D && D_L20_001E71C0_004403A8.frame % 10 == 0) {
                D_L20_001E2E80_004403A8.unk_40 = rand_range_us(0.100000001f, 0.200000003f);
                D_L20_001E2E80_004403A8.unk_48 = 0x19;
                D_L20_001E2E80_004403A8.unk_2C = 0;
            }
            {
            FinalBossCutsceneFxPlayingScene *h = &D_L20_001E71C0_004403A8;
            if ((u32)(h->frame - 0x7C6) < 0x6F && h->frame % 20 == 0) {
                struct Moby *t = h->unk_1BC;
                if (t != 0) {
                    *(vu0_q *)&vC0 = *(vu0_q *)&vD0 = 0;
                    vC0.y = -6.666667f;
                    vD0.y = -3.0f;
                    vD0.z = 1.0f;
                    moby_frame_rotation_matrix(t, m100);
                    vec_rotate_by_matrix_us(&vD0, &vD0, m100);
                    vec_add_ba(&vB0, &vD0, &t->position);
                    vec_rotate_by_matrix_us(&vC0, &vC0, m100);
                    glow_shot_spawn(0, &vB0, &vC0, 1, 50 - (s32)((f32)(h->frame - 0x7C6) * 0.400000006f), 0, 1.0f, 3.0f, 0.0f);
                }
            }
            }
            if ((u32)(D_L20_001E71C0_004403A8.frame - 0x7F8) < 0x6F && D_L20_001E71C0_004403A8.frame % 20 == 0) {
                D_L20_001E2E80_004403A8.unk_40 = rand_range_us(0.0500000007f, 0.100000001f);
                D_L20_001E2E80_004403A8.unk_48 = 0x14;
                D_L20_001E2E80_004403A8.unk_2C = 0;
            }
            scene_moby_exhaust_emit(7, 0, 1.0f);
            if (D_L20_001E71C0_004403A8.unk_1BC != 0) draw_callback2_add(final_boss_scene_glow_draw, 0);
        } else if (g->slot == 4) {
            if ((u32)(g->frame - 0x32) < 0xB && !(g->frame & 1)) {
                struct Moby *t = g->list[0];
                if (t != 0) {
                    vu0_v4 *pv = &v;
                    *(vu0_q *)pv = *(vu0_q *)&t->position;
                    vec_jitter_us(pv, 5.0f);
                    v.z = v.z + 5.0f;
                    func_L01_0032FE90_004403A8(pv, 0, 0xF, 0xA, 0xF, 0, 0, 3, rand_range_us(1.5f, 2.5f), 0.0f, 0.0f, 2.0f,
                                      0, 0, 0, 0, 0, 0, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L20_004403A8 */

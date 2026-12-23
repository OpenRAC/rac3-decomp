#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_0043D900 */
#include "vu0.h"
/* Tyhrranosis controller update: the moby list pass, then the scripted states of the `playing_scene_record` controller. Each
 * group of state tests reads the controller through its own pointer (retail rebuilds the base per group), and the
 * st 2 test's dead else (o1 = 0) ends cse's path there so the 0x84 group rebuilds it too. */

typedef struct CutsceneMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[4];
    struct CutsceneMoby *p24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0xE];
    u16 f44;
    u8 pad46[0x1D];
    u8 b63;
    u8 pad64[4];
    u8 *f68;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[8];
    s16 hB4;
} CutsceneMoby;

typedef struct PlayingScene {
    u8 pad0[0x30];
    s32 scene;
    s32 frame;
    u8 pad38[0xC];
    s16 moby_count;
    u8 pad46[0x15A];
    CutsceneMoby *mobys[8];
} PlayingScene;

typedef struct SparkParams {
    s16 a;
    s16 b;
    f32 c;
    f32 d;
    f32 e;
    f32 f;
    s32 col1;
    s32 col2;
    s32 count;
} SparkParams;

typedef struct SceneCameraShake {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} SceneCameraShake;

extern PlayingScene playing_scene_record;
extern CutsceneMoby *D_00239BF0[];
extern SceneCameraShake tyhrranosis_game_camera;
extern s32 level_current;
extern vu0_v4 tyhrranosis_puff_positions[6];
extern vu0_v4 tyhrranosis_puff_velocities[6];
extern struct { u8 pad[0x184]; u8 *p; } D_00220018;
extern s32 tyhrranosis_pulse_phase_class_1dee;
__asm__(".extern D_001D6A90, 4");
extern s32 tyhrranosis_pulse_phase_class_1977[] __attribute__((section(".sdata")));
extern s32 tyhrranosis_pulse_phase_class_1766[] __attribute__((section(".sdata")));
extern s32 tyhrranosis_shot_offset;
__asm__(".extern D_001D6B70, 4");
extern s32 tyhrranosis_gas_position;
__asm__(".extern D_001D6B80, 4");
extern s16 tyhrranosis_puff_life_range[2];
__asm__(".extern D_001D6B90, 4");
extern f32 tyhrranosis_puff_size_second;
extern f32 tyhrranosis_puff_size_first;
extern f32 tyhrranosis_puff_spread;

extern s32 cutscene_joint_scale_by_class(void);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_frame_rotation_matrix(void *, void *);
extern u8 * particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void update_ship_moby(void *, s32);
extern void draw_callback_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void moby_sounds_stop(void *, s32);
extern CutsceneMoby *moby_find_class(s32);
extern void moby_joint_smoke_emit(void *, s32);
extern void spawn_splash_burst(void *);
extern void spawn_random_gas_cloud(void *);
extern void draw_ship_glass(void);
extern void moby_joint2_glow_draw(void);

/* Per-frame update of Tyhrranosis cutscenes: sets up color pulses and draw callbacks for the
   scene's mobys by class, then runs the timed effects (smoke, shots, fire, gas clouds) of the
   current scene and frame. */
void cutscene_update_tyhrranosis(void) {
    cutscene_joint_scale_by_class();
    {
        CutsceneMoby *moby;
        s32 j;
        for (j = 0; j < playing_scene_record.moby_count; j++) {
            moby = playing_scene_record.mobys[j];
            if (moby != 0 && moby->oclass == 0xE29) {
                moby->f34 |= 0x800;
            }
            if (moby->oclass == 0xD54) {
                moby->b63 = 0;
                {
                s32 q;
                for (q = 0; D_00239BF0[q] != 0; q++) {
                    if (D_00239BF0[q]->b63 != 0) {
                        D_00239BF0[q]->b63 = 1;
                    }
                }
                }
                update_ship_moby(moby, 0);
                draw_callback_add(draw_ship_glass, moby);
            }
            if (moby == 0) {
                continue;
            }
            if (moby->oclass == 0xFA0) {
                if (moby->f68 != 0) {
                    moby_colour_pulse(moby, moby->f68 + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
                }
            } else if (moby->oclass == 0x1DEE || moby->oclass == 0x19BC) {
                moby_colour_pulse(moby, &tyhrranosis_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (moby->oclass == 0x1977) {
                moby_colour_pulse(moby, tyhrranosis_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (moby->oclass == 0x1766) {
                moby_colour_pulse(moby, tyhrranosis_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (moby->oclass == 0x195B || moby->oclass == 0x1B58 || moby->oclass == 0x195C || moby->oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
    if (level_current != 9) {
        return;
    }
    {
    PlayingScene *c = &playing_scene_record;
    CutsceneMoby *o1;
    CutsceneMoby *o2;
    CutsceneMoby *o3;
    CutsceneMoby *o4;
    CutsceneMoby *o5;
    CutsceneMoby *o6;
    CutsceneMoby *o7;
    CutsceneMoby *o8;
    if (c->scene == 0) {
        SparkParams fx;
        vu0_v4 v20, v30, v40, v50;
        s32 i0;
        s32 k0;
        if (c->frame >= 0) {
            o1 = c->mobys[3];
            if (o1 != 0) {
                moby_joint_smoke_emit(o1, 0);
                moby_joint_smoke_emit(o1, 1);
            }
        }
        {
        PlayingScene *c2 = &playing_scene_record;
        if (c2->frame == 0x124) {
            f32 r = rand_range(0.1f, 0.2f);
            tyhrranosis_game_camera.f40 = r;
            tyhrranosis_game_camera.f48 = 0x32;
            tyhrranosis_game_camera.f2C = 0;
        }
        if ((u32)(c2->frame - 0x124) < 0x33) {
            o2 = c2->mobys[5];
            fx.col1 = 0xC0507080;
            fx.col2 = 0x253040;
            fx.a = 0x78;
            fx.b = 0x3C;
            fx.count = 5;
            fx.c = 150.0f;
            fx.d = 130.0f;
            fx.e = 0.010000001f;
            moby_frame_rotation_matrix(o2, &v50);
            *(vu0_q *)&v40 = *(vu0_q *)&o2->pos;
            for (i0 = 0; i0 < fx.count; i0++) {
                vu0_v4 *p20 = &v20;
                vu0_v4 *p30 = &v30;
                v30.x = rand_range(-2.3f, 2.3f);
                v30.y = rand_range(-2.3f, 2.3f);
                v30.z = 0.0f;
                vec_add_ab(&v30, &v40, &v30);
                vec_scale(p20, &v50, 0.10000001f);
                vec_jitter(p20, fx.e);
                k0 = rand_below(fx.b);
                particle_spawn_smoke_puff(p30, p20, fx.col1, fx.col2, fx.a + k0, (s32)fx.d, (s32)fx.c, 0);
            }
        }
        }
    } else if (c->scene == 1) {
        if (c->frame >= 0) {
            o3 = c->mobys[3];
            if (o3 != 0) {
                moby_joint_smoke_emit(o3, 0);
                moby_joint_smoke_emit(o3, 1);
            }
        }
        {
        PlayingScene *c2 = &playing_scene_record;
        if (c2->frame == 1) {
            o4 = moby_find_class(0x1A46);
            if (o4 != 0) {
                o4->f34 &= 0xFFBE;
                o4->f34 |= o4->p24->f44 & 0x1000;
                o4->f98 = *(s32 *)((u8 *)o4->p24 + 0x10);
            }
            o5 = moby_find_class(0x1A42);
            if (o5 != 0) {
                o5->f34 &= 0xFFBE;
                o5->f34 |= o5->p24->f44 & 0x1000;
                o5->f98 = *(s32 *)((u8 *)o5->p24 + 0x10);
            }
        }
        }
        {
        PlayingScene *c3 = &playing_scene_record;
        s32 t = c3->frame;
        if ((u32)(t - 0xB7) < 0x1A && t % 3 == 0) {
            CutsceneMoby *a = c3->mobys[4];
            CutsceneMoby *b = moby_find_class(0x1A46);
            vu0_v4 v0, v10, v20, v30, v40, v50, d, v70;
            if (a != 0 && b != 0) {
                moby_frame_rotation_matrix(a, &v30);
                vec_rotate_by_matrix(&v20, &tyhrranosis_shot_offset, &v30);
                vec_add_ab(&v0, &v20, &a->pos);
                vec_sub_ba(&v10, &b->pos, &a->pos);
                vec_set_length(&v10, &v10, 4.4f);
                vec_jitter(&v10, 0.040000003f);
                glow_shot_spawn(0, &v0, &v10, 1, 0x43, 3, 1.0f, 3.0f, 0.0f);
                if (c3->frame == 0xB7) {
                    s32 kb;
                    vec_sub_ba(&d, &a->pos, &b->pos);
                    for (kb = 0; kb < 6; kb++) {
                        *(vu0_q *)&tyhrranosis_puff_positions[kb] = *(vu0_q *)&b->pos;
                        *(vu0_q *)&tyhrranosis_puff_velocities[kb] = *(vu0_q *)&d;
                        vec_set_length(&tyhrranosis_puff_velocities[kb], &tyhrranosis_puff_velocities[kb], 1.6f);
                        vec_jitter(&tyhrranosis_puff_velocities[kb], 0.8f);
                    }
                }
            }
        }
        }
        {
        PlayingScene *c4 = &playing_scene_record;
        if (c4->frame == 0xE5) {
            f32 r = rand_range(0.1f, 0.2f);
            tyhrranosis_game_camera.f48 = 0x21;
            tyhrranosis_game_camera.f40 = r;
            tyhrranosis_game_camera.f2C = 0;
            o6 = moby_find_class(0x1A46);
            if (o6 != 0) {
                o6->f98 = 0;
                o6->f34 = (o6->f34 | 0x41) & 0xEFFF;
                moby_sounds_stop(o6, 1);
            }
            o7 = moby_find_class(0x1A42);
            if (o7 != 0) {
                o7->f98 = 0;
                o7->f34 = (o7->f34 | 0x41) & 0xEFFF;
                moby_sounds_stop(o7, 1);
            }
        }
        }
        {
        PlayingScene *c5 = &playing_scene_record;
        s32 t = c5->frame;
        if ((u32)(t - 0xE5) < 0x22) {
            f32 sc = (f32)(0x106 - t) * 0.4f / 40.0f;
            vu0_v4 v0;
            s32 ie;
            for (ie = 0; ie < 6; ie++) {
                if (rand_below(1) == 0) {
                    f32 rr = rand_range(0.0f, 20.0f);
                    s32 n;
                    s32 dir;
                    u8 *p;
                    qzero(&v0);
                    vec_jitter(&v0, tyhrranosis_puff_spread * 0.020000001f);
                    n = rand_range((f32)tyhrranosis_puff_life_range[1], (f32)tyhrranosis_puff_life_range[0]);
                    dir = rand_int(-1, 1);
                    p = particle_spawn_spinning_sprite(&tyhrranosis_puff_positions[ie], &v0, n, dir, 0x7F407FFF, 0x407FFF,
                                          sc * (tyhrranosis_puff_size_first + rr) * 210000.0f, sc * (tyhrranosis_puff_size_second + rr) * 210000.0f, 0.0f, 0);
                    if (p != 0) {
                        p[9] = 0xF2;
                        p[2] = D_00220018.p[3];
                    }
                }
                vec_add_ab(&tyhrranosis_puff_positions[ie], &tyhrranosis_puff_positions[ie], &tyhrranosis_puff_velocities[ie]);
            }
        }
        }
        {
        PlayingScene *c6 = &playing_scene_record;
        if ((u32)(c6->frame - 0x120) < 0xC) {
            SparkParams fx;
            vu0_v4 v20, v30;
            s32 i8, k8;
            fx.col1 = 0x60505570;
            fx.col2 = 0x202020;
            fx.a = 0x12C;
            fx.b = 0xC8;
            fx.count = 5;
            fx.c = 400.0f;
            fx.d = 300.0f;
            fx.e = 0.030000001f;
            fx.f = 0.012000001f;
            o8 = moby_find_class(0x1A46);
            for (i8 = 0; i8 < fx.count; i8++) {
                vu0_v4 *q20 = &v20;
                vu0_v4 *q30 = &v30;
                *(vu0_q *)&v20 = *(vu0_q *)&o8->pos;
                vec_jitter(q20, 5.0f);
                v30.x = rand_range(-fx.f, fx.f);
                v30.y = rand_range(-fx.f, fx.f);
                v30.z = rand_range(fx.f, fx.e);
                k8 = rand_below(fx.b);
                particle_spawn_smoke_puff(q20, q30, fx.col1, fx.col2, fx.a + k8, (s32)fx.d, (s32)fx.c, 0);
            }
        }
        }
    } else if (c->scene == 2) {
        if (c->frame == 0x7B) {
            vu0_v4 v0, off;
            *(vu0_q *)&off = 0;
            off.x = -0.2f;
            off.y = -0.2f;
            off.z = -0.1f;
            vec_add_ab(&v0, &c->mobys[3]->pos, &off);
            spawn_splash_burst(&v0);
            *(vu0_q *)&tyhrranosis_gas_position = *(vu0_q *)&v0;
        } else {
            o1 = 0;
        }
        {
        PlayingScene *c2 = &playing_scene_record;
        if ((u32)(c2->frame - 0x84) < 0x22) {
            spawn_random_gas_cloud(&tyhrranosis_gas_position);
        }
        }
    } else if (c->scene == 3) {
        s32 i3;
        for (i3 = 0; i3 < playing_scene_record.moby_count; i3++) {
            playing_scene_record.mobys[i3]->hB4 = 1;
        }
    }
    }
}
/* localdecomp:end func_L09_0043D900 */

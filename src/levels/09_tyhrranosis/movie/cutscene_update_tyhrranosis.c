#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L09_0043D900 */
#include "vu0.h"
/* Tyhrranosis controller update: the moby list pass, then the scripted states of the `playing_scene_record` controller. Each
 * group of state tests reads the controller through its own pointer (retail rebuilds the base per group), and the
 * st 2 test's dead else (o1 = 0) ends cse's path there so the 0x84 group rebuilds it too. */



extern CutscenePlayback playing_scene_record;
extern CutsceneUpdateTyhrranosisCutsceneMoby *D_00239BF0[];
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
extern CutsceneUpdateTyhrranosisCutsceneMoby *moby_find_class(s32);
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
        CutsceneUpdateTyhrranosisCutsceneMoby *moby;
        s32 j;
        for (j = 0; j < playing_scene_record.actor_count; j++) {
            moby = playing_scene_record.actors[j];
            if (moby != 0 && moby->oclass == 0xE29) {
                moby->mode_flags |= 0x800;
            }
            if (moby->oclass == 0xD54) {
                moby->metal_dist = 0;
                {
                s32 q;
                for (q = 0; D_00239BF0[q] != 0; q++) {
                    if (D_00239BF0[q]->metal_dist != 0) {
                        D_00239BF0[q]->metal_dist = 1;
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
                if (moby->pvar != 0) {
                    moby_colour_pulse(moby, moby->pvar + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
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
    CutscenePlayback *c = &playing_scene_record;
    CutsceneUpdateTyhrranosisCutsceneMoby *o1;
    CutsceneUpdateTyhrranosisCutsceneMoby *o2;
    CutsceneUpdateTyhrranosisCutsceneMoby *o3;
    CutsceneUpdateTyhrranosisCutsceneMoby *o4;
    CutsceneUpdateTyhrranosisCutsceneMoby *o5;
    CutsceneUpdateTyhrranosisCutsceneMoby *o6;
    CutsceneUpdateTyhrranosisCutsceneMoby *o7;
    struct Moby *o8;
    if (c->slot == 0) {
        CutsceneUpdateTyhrranosisSparkParams fx;
        vu0_v4 v20, v30, v40, v50;
        s32 i0;
        s32 k0;
        if (c->frame >= 0) {
            o1 = c->actors[3];
            if (o1 != 0) {
                moby_joint_smoke_emit(o1, 0);
                moby_joint_smoke_emit(o1, 1);
            }
        }
        {
        CutscenePlayback *c2 = &playing_scene_record;
        if (c2->frame == 0x124) {
            f32 r = rand_range(0.1f, 0.2f);
            tyhrranosis_game_camera.unk_40 = r;
            tyhrranosis_game_camera.unk_48 = 0x32;
            tyhrranosis_game_camera.unk_2C = 0;
        }
        if ((u32)(c2->frame - 0x124) < 0x33) {
            o2 = c2->actors[5];
            fx.col1 = 0xC0507080;
            fx.col2 = 0x253040;
            fx.a = 0x78;
            fx.b = 0x3C;
            fx.count = 5;
            fx.size_growth = 150.0f;
            fx.base_size = 130.0f;
            fx.range = 0.010000001f;
            moby_frame_rotation_matrix(o2, &v50);
            v40 = o2->pos;
            for (i0 = 0; i0 < fx.count; i0++) {
                vu0_v4 *p20 = &v20;
                vu0_v4 *p30 = &v30;
                v30.x = rand_range(-2.3f, 2.3f);
                v30.y = rand_range(-2.3f, 2.3f);
                v30.z = 0.0f;
                vec_add_ab(&v30, &v40, &v30);
                vec_scale(p20, &v50, 0.10000001f);
                vec_jitter(p20, fx.range);
                k0 = rand_below(fx.b);
                particle_spawn_smoke_puff(p30, p20, fx.col1, fx.col2, fx.a + k0, (s32)fx.base_size, (s32)fx.size_growth, 0);
            }
        }
        }
    } else if (c->slot == 1) {
        if (c->frame >= 0) {
            o3 = c->actors[3];
            if (o3 != 0) {
                moby_joint_smoke_emit(o3, 0);
                moby_joint_smoke_emit(o3, 1);
            }
        }
        {
        CutscenePlayback *c2 = &playing_scene_record;
        if (c2->frame == 1) {
            o4 = moby_find_class(0x1A46);
            if (o4 != 0) {
                o4->mode_flags &= 0xFFBE;
                o4->mode_flags |= o4->pclass->unk_44 & 0x1000;
                o4->collision = *(s32 *)&o4->pclass->pos.x;
            }
            o5 = moby_find_class(0x1A42);
            if (o5 != 0) {
                o5->mode_flags &= 0xFFBE;
                o5->mode_flags |= o5->pclass->unk_44 & 0x1000;
                o5->collision = *(s32 *)&o5->pclass->pos.x;
            }
        }
        }
        {
        CutscenePlayback *c3 = &playing_scene_record;
        s32 t = c3->frame;
        if ((u32)(t - 0xB7) < 0x1A && t % 3 == 0) {
            struct Moby *a = c3->actors[4];
            struct Moby *b = moby_find_class(0x1A46);
            vu0_v4 v0, v10, v20, v30, v40, v50, d, v70;
            if (a != 0 && b != 0) {
                moby_frame_rotation_matrix(a, &v30);
                vec_rotate_by_matrix(&v20, &tyhrranosis_shot_offset, &v30);
                vec_add_ab(&v0, &v20, &a->position);
                vec_sub_ba(&v10, &b->position, &a->position);
                vec_set_length(&v10, &v10, 4.4f);
                vec_jitter(&v10, 0.040000003f);
                glow_shot_spawn(0, &v0, &v10, 1, 0x43, 3, 1.0f, 3.0f, 0.0f);
                if (c3->frame == 0xB7) {
                    s32 kb;
                    vec_sub_ba(&d, &a->position, &b->position);
                    for (kb = 0; kb < 6; kb++) {
                        tyhrranosis_puff_positions[kb] = b->position;
                        tyhrranosis_puff_velocities[kb] = d;
                        vec_set_length(&tyhrranosis_puff_velocities[kb], &tyhrranosis_puff_velocities[kb], 1.6f);
                        vec_jitter(&tyhrranosis_puff_velocities[kb], 0.8f);
                    }
                }
            }
        }
        }
        {
        CutscenePlayback *c4 = &playing_scene_record;
        if (c4->frame == 0xE5) {
            f32 r = rand_range(0.1f, 0.2f);
            tyhrranosis_game_camera.unk_48 = 0x21;
            tyhrranosis_game_camera.unk_40 = r;
            tyhrranosis_game_camera.unk_2C = 0;
            o6 = moby_find_class(0x1A46);
            if (o6 != 0) {
                o6->collision = 0;
                o6->mode_flags = (o6->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(o6, 1);
            }
            o7 = moby_find_class(0x1A42);
            if (o7 != 0) {
                o7->collision = 0;
                o7->mode_flags = (o7->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(o7, 1);
            }
        }
        }
        {
        CutscenePlayback *c5 = &playing_scene_record;
        s32 t = c5->frame;
        if ((u32)(t - 0xE5) < 0x22) {
            f32 sc = (f32)(0x106 - t) * 0.4f / 40.0f;
            vu0_v4 v0;
            s32 ie;
            for (ie = 0; ie < 6; ie++) {
                /* BUG: a random number below 1 is always 0. */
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
        CutscenePlayback *c6 = &playing_scene_record;
        if ((u32)(c6->frame - 0x120) < 0xC) {
            CutsceneUpdateTyhrranosisSparkParams fx;
            vu0_v4 v20, v30;
            s32 i8, k8;
            fx.col1 = 0x60505570;
            fx.col2 = 0x202020;
            fx.a = 0x12C;
            fx.b = 0xC8;
            fx.count = 5;
            fx.size_growth = 400.0f;
            fx.base_size = 300.0f;
            fx.range = 0.030000001f;
            fx.f = 0.012000001f;
            o8 = moby_find_class(0x1A46);
            for (i8 = 0; i8 < fx.count; i8++) {
                vu0_v4 *q20 = &v20;
                vu0_v4 *q30 = &v30;
                v20 = o8->position;
                vec_jitter(q20, 5.0f);
                v30.x = rand_range(-fx.f, fx.f);
                v30.y = rand_range(-fx.f, fx.f);
                v30.z = rand_range(fx.f, fx.range);
                k8 = rand_below(fx.b);
                particle_spawn_smoke_puff(q20, q30, fx.col1, fx.col2, fx.a + k8, (s32)fx.base_size, (s32)fx.size_growth, 0);
            }
        }
        }
    } else if (c->slot == 2) {
        if (c->frame == 0x7B) {
            vu0_v4 v0, off;
            *(vu0_q *)&off = 0;
            off.x = -0.2f;
            off.y = -0.2f;
            off.z = -0.1f;
            vec_add_ab(&v0, &c->actors[3]->position, &off);
            spawn_splash_burst(&v0);
            *(vu0_q *)&tyhrranosis_gas_position = *(vu0_q *)&v0;
        } else {
            o1 = 0;
        }
        {
        CutscenePlayback *c2 = &playing_scene_record;
        if ((u32)(c2->frame - 0x84) < 0x22) {
            spawn_random_gas_cloud(&tyhrranosis_gas_position);
        }
        }
    } else if (c->slot == 3) {
        s32 i3;
        for (i3 = 0; i3 < playing_scene_record.actor_count; i3++) {
            playing_scene_record.actors[i3]->bolts = 1;
        }
    }
    }
}
/* localdecomp:end func_L09_0043D900 */

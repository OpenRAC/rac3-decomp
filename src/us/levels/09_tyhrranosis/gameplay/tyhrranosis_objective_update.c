#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_00316710 (src/levels/09_tyhrranosis/L09_00316710.c): 0x53 -> 0x64, the
   0x11 sound's last argument 8 -> 10, 0.06 -> 0.05, and the timer test reads `play_time_ticks_us` as it is (PAL scales it
   by 5/6 first) against 216000 (PAL 180000) */

/* localdecomp:start func_L09_00316408 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct ObjectiveClassInterface {
    void (*f0)(void);
    u8 pad4[0x24];
    void (*f28)(u8 *, s32, s32);
    void (*f2C)(u8 *);
    u8 pad30[0x1C];
    s32 (*f4C)(u8 *);
} ObjectiveClassInterface;
typedef struct TyhrranosisObjectiveVars {
    u8 f0, f1, f2, f3;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s32 f10[2];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 f64;
    u8 pad65[7];
    s32 f6C;
    s32 f70;
    s32 f74;
} TyhrranosisObjectiveVars;
typedef struct { u8 pad[0x18]; f32 f18; } SinkingMobyHeight;
typedef struct { u8 pad[0x6BC]; s32 f6BC; } ObjectiveLinkedMobyVars;
typedef struct { u8 pad[0x68]; ObjectiveLinkedMobyVars *vars; u8 pad6C[0x94]; } ObjectiveLinkedMoby;
typedef struct ObjectiveMusicTracks { u8 pad[0x3C]; s16 h3C; u8 pad3E[0xA]; s16 h48; } ObjectiveMusicTracks;
typedef struct ObjectiveStoryFlags { u8 pad[0x18]; u8 f18; u8 f19; u8 pad1A[2]; u8 f1C[4]; u8 pad20[0x1D]; u8 f3D; u8 pad3E[0x94]; u8 fD2; } ObjectiveStoryFlags;

extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 hero_position_us[];
typedef struct { u8 p0[0x80]; u8 f80[0x10]; u8 f90[0x10]; u8 p_a0[0x25C4 - 0xA0]; s32 f25C4; u8 p25C8[0x2850 - 0x25C8]; s32 f2850; } ObjectiveHeroView;
extern ObjectiveHeroView hero_us;
extern ObjectiveStoryFlags story_flags_us;
/* gcse's hash_expr_1 hashes a SYMBOL_REF by its name, pre_delete makes the reaching registers of the four
 * hoisted high halves in bucket order and global_alloc takes them in regno order: s5, s6, s7, fp. Retail has
 * D_142BA0 in s5, D_143D70 in s6, `loaded_chunk_tyhrranosis_us` in s7, `progress_flags_us` in fp (the PAL file, L09_00316710.c, explains
 * it in full). */
/* FAKEMATCH: D_00142BA0_x (an alias of `popup_seen_bits_us`) and D_143D70 (not `level_death_counts_us`) are spelled for gcse's name hash,
 * which orders the four hoisted highs into retail's registers. */
extern u32 D_00142BA0_x[];
extern s32 D_143D70[]; /* FAKEMATCH: spelling chosen for gcse's name hash (see above) */
extern s16 armor_worn_us[];
extern ObjectiveMusicTracks sound_stream_state_us;
extern s32 loaded_chunk_tyhrranosis_us[4];
extern u8 *moby_array_base_tyhrranosis_us;
extern u8 *cuboids_tyhrranosis_us;
extern f32 chunk_fade_tyhrranosis_us;
extern s32 frame_counter_tyhrranosis_us;
extern u8 *D_L09_0016C580[];
extern u8 *veldin_launch_origin_us;
__asm__(".extern D_U_001DC750, 4");
__asm__(".extern D_U_001D9910, 4");
extern f32 D_U_001D9910;
typedef struct { s32 a; s32 b; } S_DFC10;
extern S_DFC10 D_U_001DFC90;
extern s32 hero_state_us[];
extern s32 play_time_ticks_us;
extern s32 help_last_shown_time_us[];
extern u32 radar_help_level_bits_us[];
extern u32 D_001A8420[];
extern u32 D_001A8AE0[];
extern u32 D_001A7F28[];
extern u32 D_001A8D08[];
extern s32 D_L09_00236800[4];
extern u8 D_L09_00239CC0[];
extern u8 D_U_001D98A0[8];
extern u8 gui_empty_screen_us[8];
extern u8 D_U_001D98C0[8];
extern u8 D_U_001D98D0[8];
extern u8 D_U_001D98E0[8];
extern u8 D_U_001D98F0[8];
extern u8 D_U_001D9900[8];

extern s32 func_0037E0F0(void *, s32, s32);
extern void moby_change_state(u8 *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern void ship_sequence_skip(void);
extern s32 moby_state_entered(u8 *);
extern void moby_set_triggered(void *, s32);
extern ObjectiveClassInterface *class_vtable_get(s32, s32, s32);
extern s32 func_00388398(void *);
extern void moby_change_to_state_2(u8 *);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_finished(s32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern s32 func_00399F90(void);
extern f32 vec_distance_squared(void *, void *);
extern void func_00388BD0(void *, void *);
extern void func_003C1130(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
extern void progress_flag_set(s32);
extern void checkpoint_save(void *, void *);
extern s32 game_mode_in_cutscene(void);
extern void level_chunk_load(s32, s32);
extern s32 hero_camera_allowed(void);
extern void help_show(s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern void music_request_track(s32, s32);
extern void ship_set_pose_tyhrranosis(u8 *, f32, s32, s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void radar_create(void);
extern void radar_release(void);
extern void radar_queue_draw(void *, void *);

static __inline__ s32 game_bit(s32 n) {
    u32 w = D_00142BA0_x[(u32)n >> 2];
    return (w & (1 << (n & 0x1F))) != 0;
}
void tyhrranosis_objective_update(u8 *obj) {
    /* FAKEMATCH: vt declared before z, so global_alloc gives z $s1 and vt $s0 as retail */
    ObjectiveClassInterface *vt;
    TyhrranosisObjectiveVars *z = *(TyhrranosisObjectiveVars **)(obj + 0x68);
    u8 *P;
    u8 *pt;
    u8 *q;
    u8 *r;
    s32 s0;
    s32 i;
    s32 act;
    u8 *fl;
    u8 sv20[16] __attribute__((aligned(16)));
    u8 sv30[16] __attribute__((aligned(16)));

    if (z->f24 != -1 && func_0037E0F0(hero_position_us, z->f24, 0) != 0) {
        z->f2 = 2;
        moby_change_state(obj, 5, -1);
    }
    switch (obj[0x20]) {
    case 0:
        obj[0x30] = 0xFF;
        veldin_launch_origin_us = obj;
        z->f3 = 0;
        z->f64 = 0;
        if (z->f50 != -1 && (progress_flags_us[z->f50 + level_current_us * 16] & 0x80) == 0)
            ship_sequence_skip();
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_state_entered(obj) != 0) {
            if (z->f50 != -1 && (progress_flags_us[z->f50 + level_current_us * 16] & 0x80) == 0)
                ship_sequence_skip();
            if (story_flags_us.f18 != 0) {
                moby_set_state(obj, 2, -1);
                break;
            }
            z->f30 = 0x64;
        }
        vt = class_vtable_get(0x1ADD, 0, 0x68);
        if (vt->f4C(moby_array_base_tyhrranosis_us + (z->f60 << 8)) != 0 && (progress_flags_us[z->f50 + level_current_us * 16] & 0x80) != 0 &&
            ((ObjectiveLinkedMoby *)moby_array_base_tyhrranosis_us)[z->f60].vars->f6BC == 3)
            vt->f2C(moby_array_base_tyhrranosis_us + (z->f60 << 8));
        moby_set_triggered(obj, z->f0);
        if (z->f0 == 2) {
            if (story_flags_us.f18 == 0) {
                if (func_00388398(&z->f30) == 0)
                    break;
                if (z->f18 != -1) {
                    moby_change_to_state_2(moby_array_base_tyhrranosis_us + (z->f18 << 8));
                    camera_flythrough_start(z->fC);
                    level_l01_sound_play(0x11, 4, 0, 10);
                    D_U_001DFC90.b = 0;
                }
                story_flags_us.f18 = 1;
                func_00399F90();
            } else {
                if (camera_flythrough_finished(z->fC) == 0)
                    break;
                z->f0 = 0;
                vt = (ObjectiveClassInterface *)(cuboids_tyhrranosis_us + (z->f34 << 7));
                D_U_001DFC90.b = 2;
                if (10000.0f < vec_distance_squared(D_L09_0016C580[0] + 0x10, (u8 *)vt + 0x30)) {
                    *(u128_t *)(D_L09_0016C580[0] + 0x10) = *(u128_t *)((u8 *)vt + 0x30);
                    *(u128_t *)(D_L09_0016C580[0] + 0xF0) = *(u128_t *)((u8 *)vt + 0x70);
                    func_00388BD0(D_L09_0016C580[0] + 0xC0, D_L09_0016C580[0] + 0xF0);
                    D_U_001D9910 = *(f32 *)(D_L09_0016C580[0] + 0x18) + 0.4f;
                    func_003C1130(D_L09_0016C580[0], D_L09_00239CC0, 0, 0, D_U_001D98D0, D_U_001D98E0, D_U_001D98A0, D_U_001D9900, D_U_001D98F0, gui_empty_screen_us, D_U_001D98C0);
                }
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            if (story_flags_us.f19 != 0) {
                for (i = 0; i < 2; i++)
                    ((SinkingMobyHeight *)(moby_array_base_tyhrranosis_us + (z->f10[i] << 8)))->f18 = ((SinkingMobyHeight *)(moby_array_base_tyhrranosis_us + (z->f10[i] << 8)))->f18 - 20.0f;
                moby_set_state(obj, 4, -1);
                break;
            }
            {
            s32 j;
            fl = story_flags_us.f1C;
            for (j = 0; j < 4; j++) {
                if (*fl != 0)
                    z->f0++;
                fl++;
            }
            }
        }
        if (z->f8 != -1 && ((ObjectiveLinkedMoby *)moby_array_base_tyhrranosis_us)[z->f8].pad[0x20] == 3) {
            if (z->f64 == 0) {
                vt = class_vtable_get(0x1ADD, 0, 0x68);
                vt->f28(moby_array_base_tyhrranosis_us + (z->f60 << 8), 0, 0);
                z->f64 = 1;
            }
        } else if (z->f64 != 0) {
            vt = class_vtable_get(0x1ADD, 0, 0x68);
            vt->f2C(moby_array_base_tyhrranosis_us + (z->f60 << 8));
            z->f64 = 0;
        }
        moby_set_triggered(obj, z->f0 + 2);
        if (z->f0 == 4 && z->f1 != 0 && hero_us.f2850 > 0 && hero_us.f25C4 != 0x6A && hero_us.f25C4 != 0x7D) {
            s32 on = game_bit(0x97);
            if (on == 0) {
                if (z->f1C != -1)
                    moby_set_triggered(moby_array_base_tyhrranosis_us + (z->f1C << 8), 1);
            } else {
                /* A named lower bound, as in func_L20_003372C8 (LESSONS: "the lower bound is not a
                 * literal at expand time"). Retail tests `on` again here (beql $v0, $zero). With a
                 * literal (`on`, `on != 0`, `on == 1`, unsigned `on > 0`), cse1 folds the retest
                 * through the jump equivalence of the first test, or (== 1) keeps a bne against 1.
                 * With the bound in a register, cse1/cse2 cannot fold the set-on-less-than (cse.c
                 * find_comparison_args looks through EQ/NE only), and combine, whose LOG_LINK reaches
                 * the bound's set in this block, makes it a copy of `on` (nonzero_bits 1). */
                s32 lo = 0;
                if (on > lo && game_mode_in_cutscene() == 0) {
                    for (i = 0; i < 2; i++)
                        ((SinkingMobyHeight *)(moby_array_base_tyhrranosis_us + (z->f10[i] << 8)))->f18 = ((SinkingMobyHeight *)(moby_array_base_tyhrranosis_us + (z->f10[i] << 8)))->f18 - 20.0f;
                    if (z->f6C != -1)
                        progress_flag_set(z->f6C);
                    if (*(u8 *)((u8 *)&story_flags_us + z->f74) == 0) {
                        *(u8 *)((u8 *)&story_flags_us + z->f74) = 1;
                        func_00399F90();
                    }
                    z->f6C = -1;
                    z->f70 = -1;
                    z->f74 = -1;
                    z->f1 = 0;
                    z->f0 = 0;
                    story_flags_us.f19 = 1;
                    func_00399F90();
                    checkpoint_save(hero_position_us, hero_position_us + 0x10);
                    moby_set_state(obj, 4, -1);
                }
            }
        } else if (z->f1 != 0 && hero_us.f2850 > 0 && hero_us.f25C4 != 0x6A && hero_us.f25C4 != 0x7D) {
            if (z->f6C != -1)
                progress_flag_set(z->f6C);
            {
            u8 *b = (u8 *)&story_flags_us;
            fl = b + z->f74;
            }
            if (*fl == 0) {
                *fl = 1;
                func_00399F90();
            }
            if (z->f70 != -1) {
                u8 *q2 = cuboids_tyhrranosis_us + (z->f70 << 7);
                checkpoint_save(q2 + 0x30, q2 + 0x70);
            } else {
                checkpoint_save(hero_us.f80, hero_us.f90);
            }
            z->f1 = 0;
            z->f6C = -1;
            z->f70 = -1;
        }
        break;
    case 3:
        break;
    case 4:
        s0 = loaded_chunk_tyhrranosis_us[0];
        if (s0 == 1) {
            if (moby_state_entered(obj) != 0) {
                vt = class_vtable_get(0x1ADD, 0, 0x68);
                vt->f28(moby_array_base_tyhrranosis_us + (z->f60 << 8), 2, 0);
                break;
            }
            if (loaded_chunk_tyhrranosis_us[0] == s0)
                break;
        }
        moby_set_state(obj, 4, -1);
        break;
    case 5:
        if (moby_state_entered(obj) != 0)
            obj[0xBC] = 0;
        if (obj[0xBC] == 0) {
            if (1.0f <= chunk_fade_tyhrranosis_us) {
                chunk_fade_tyhrranosis_us = 1.5f;
                obj[0xBC] = obj[0xBC] + 1;
                if (z->f2 == 0) {
                    r = cuboids_tyhrranosis_us + (z->f28 << 7);
                    *(u128_t *)sv20 = *(u128_t *)(r + 0x30);
                    *(u128_t *)sv30 = *(u128_t *)(r + 0x70);
                } else {
                    r = cuboids_tyhrranosis_us + (z->f2C << 7);
                    *(u128_t *)sv20 = *(u128_t *)(r + 0x30);
                    *(u128_t *)sv30 = *(u128_t *)(r + 0x70);
                }
                level_chunk_load(z->f2, 0);
                vt = class_vtable_get(0x1A5B, 0, 4);
                if (vt != 0) {
                    progress_flag_set(z->f38);
                    P = cuboids_tyhrranosis_us + (z->f2C << 7);
                    checkpoint_save(P + 0x30, P + 0x70);
                    vt->f0();
                }
            } else {
                chunk_fade_tyhrranosis_us = chunk_fade_tyhrranosis_us + 0.05f;
            }
        } else {
            chunk_fade_tyhrranosis_us = chunk_fade_tyhrranosis_us - 0.05f;
            if (chunk_fade_tyhrranosis_us <= 0.0f) {
                chunk_fade_tyhrranosis_us = 0.0f;
                moby_set_state(obj, obj[0x94], -1);
            }
        }
        break;
    }
    switch (obj[0xBC]) {
    case 0:
        if (loaded_chunk_tyhrranosis_us[0] == 1)
            moby_set_phase(obj, 2);
        else if (loaded_chunk_tyhrranosis_us[0] == 2)
            moby_set_phase(obj, 1);
        break;
    case 1:
        if ((sound_stream_state_us.h3C == -1 ? sound_stream_state_us.h48 : sound_stream_state_us.h3C) != z->f54)
            music_request_track(z->f54, -1);
        if (loaded_chunk_tyhrranosis_us[0] == 1)
            moby_set_phase(obj, 2);
        break;
    case 2:
        if (((sound_stream_state_us.h3C == -1 ? sound_stream_state_us.h48 : sound_stream_state_us.h3C) != z->f58) && story_flags_us.f3D == 0) {
            music_request_track(z->f58, -1);
        } else if (((sound_stream_state_us.h3C == -1 ? sound_stream_state_us.h48 : sound_stream_state_us.h3C) != z->f54) && story_flags_us.f3D != 0) {
            music_request_track(z->f54, -1);
        }
        if (loaded_chunk_tyhrranosis_us[0] == 2)
            moby_set_phase(obj, 1);
        break;
    }
    if (progress_flags_us[z->f50 + level_current_us * 16] & 0x80) {
        if (frame_counter_tyhrranosis_us < 5) {
            story_flags_us.fD2 = story_flags_us.fD2 | 1;
            func_00399F90();
        }
    }
    if (progress_flags_us[z->f38 + level_current_us * 16] & 0x80) {
        story_flags_us.fD2 = story_flags_us.fD2 | 2;
        func_00399F90();
    }
act = 1; if (loaded_chunk_tyhrranosis_us[0] != 2 || story_flags_us.f3D != 0 || hero_state_us[0] == 0x74 || (D_00142BA0_x[0x25] & 0x400000) == 0 || game_mode_in_cutscene() != 0) act = 0;
    if (act) {
        if (z->f3 == 0) {
            radar_create();
            z->f3 = 1;
        }
        radar_queue_draw(obj, z);
        if ((radar_help_level_bits_us[0] & (1 << level_current_us)) == 0)
            help_show(0xB91, 0x34);
    } else if (z->f3 != 0) {
        radar_release();
        z->f3 = 0;
    }
    if (D_143D70[level_current_us] == 3 && hero_camera_allowed() == 0 && (u32)(play_time_ticks_us - help_last_shown_time_us[0]) > 0x34BC0 &&
        (D_001A8420[0] & (1 << level_current_us)) == 0)
        help_show(0xCD7, 0x80);
    if (D_143D70[level_current_us] == 5 && armor_worn_us[0] < 2 && (D_001A8AE0[0] & (1 << level_current_us)) == 0)
        help_show(0x140E, 0x110);
    if (z->f5C != -1 && point_in_shape_group(hero_position_us, z->f5C) != 0 && (D_001A7F28[0] & (1 << level_current_us)) == 0)
        help_show(0xB42, 0x16);
    if ((D_00142BA0_x[0x26] & 0x1000000) != 0 && game_mode_in_cutscene() == 0 && (D_001A8D08[0] & (1 << level_current_us)) == 0)
        help_show(0x169B, 0x13E);
    if (z->f38 != -1 && (progress_flags_us[z->f38 + level_current_us * 16] & 0x80) != 0) {
        vt = (ObjectiveClassInterface *)(cuboids_tyhrranosis_us + (z->f3C << 7));
        pt = cuboids_tyhrranosis_us + (z->f40 << 7);
        ship_set_pose_tyhrranosis(pt + 0x30, *(f32 *)(pt + 0x78), z->f44, z->f48, z->f4C);
        if (frame_counter_tyhrranosis_us < 5) {
            if (D_L09_00236800[0] == 0) {
                if (loaded_chunk_tyhrranosis_us[0] != 2)
                    level_chunk_load(2, 0);
                hero_teleport((u8 *)vt + 0x30, (u8 *)vt + 0x70, 0, 1);
            }
        }
        z->f38 = -1;
    }
}
/* localdecomp:end func_L09_00316408 */

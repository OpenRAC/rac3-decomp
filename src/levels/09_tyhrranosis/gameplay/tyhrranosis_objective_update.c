#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/09_tyhrranosis/gameplay/tyhrranosis_objective_update.h"

/* localdecomp:start func_L09_00316710 */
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
    u8 objectives_done, report_pending, target_chunk, radar_created;
    u8 pad4[4];
    s32 f8;
    s32 flythrough;
    s32 sinking_mobys[2];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 chunk_cuboid;
    s32 f28;
    s32 f2C;
    s32 intro_timer;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 music_track_a;
    s32 music_track_b;
    s32 f5C;
    s32 f60;
    u8 f64;
    u8 pad65[7];
    s32 report_progress_flag;
    s32 report_checkpoint_cuboid;
    s32 report_save_offset;
} TyhrranosisObjectiveVars;
typedef struct { u8 pad[0x18]; f32 f18; } SinkingMobyHeight;
typedef struct { u8 pad[0x6BC]; s32 f6BC; } ObjectiveLinkedMobyVars;
typedef struct { u8 pad[0x68]; ObjectiveLinkedMobyVars *vars; u8 pad6C[0x94]; } ObjectiveLinkedMoby;
typedef struct ObjectiveMusicTracks { u8 pad[0x3C]; s16 h3C; u8 pad3E[0xA]; s16 h48; } ObjectiveMusicTracks;
typedef struct ObjectiveStoryFlags { u8 pad[0x18]; u8 intro_seen; u8 all_done; u8 pad1A[2]; u8 objective_done[4]; u8 pad20[0x1D]; u8 f3D; u8 pad3E[0x94]; u8 fD2; } ObjectiveStoryFlags;

extern s32 level_current;
extern u8 progress_flags[];
extern u8 hero_position[];
typedef struct { u8 p0[0x80]; u8 f80[0x10]; u8 f90[0x10]; u8 p_a0[0x25C4 - 0xA0]; s32 f25C4; u8 p25C8[0x2850 - 0x25C8]; s32 f2850; } ObjectiveHeroView;
extern ObjectiveHeroView hero;
extern ObjectiveStoryFlags story_flags;
/* `popup_seen_bits` and `level_death_counts` are spelled as retail's assembly of this function names them (lui %hi(`popup_seen_bits`),
 * addiu %lo(`level_death_counts`)); 32 matched files spell `popup_seen_bits` so, among them level 09's L09_004B6B18.c. gcse needs
 * this spelling: hash_expr_1 hashes a SYMBOL_REF by its name ("Different hash values may cause expressions to
 * be recorded in different orders and thus different registers to be used"), pre_delete creates the reaching
 * registers of the four hoisted high halves in bucket order, and global_alloc, for which all four have
 * priority 0 (update_equiv_regs doubles the live length per REG_EQUIV set: 18-20 sets), takes them in regno
 * order: s5, s6, s7, fp. Buckets (of 453): `popup_seen_bits` 222, `loaded_chunk_tyhrranosis` 266, `level_death_counts` 426, `progress_flags` 429,
 * retail's order; `popup_seen_bits` 292 and `level_death_counts` 43 put 142BA0 in s7 and 143D70 in s5. A spelling of an
 * address chosen for what gcse does with it: L31_003480E0.c (D_001A4C60_x). */
/* FAKEMATCH: `popup_seen_bits` (not `popup_seen_bits`) and `level_death_counts` (not `level_death_counts`) are spelled for gcse's name hash, which
 * orders the four hoisted highs into retail's registers (see above). */
extern u32 popup_seen_bits[];
extern s32 level_death_counts[]; /* FAKEMATCH: spelling chosen for gcse's name hash (see `popup_seen_bits`) */
extern s16 armor_worn[];
extern ObjectiveMusicTracks sound_stream_state;
extern s32 loaded_chunk_tyhrranosis[4];
extern u8 *moby_array;
extern u8 *cuboids;
extern f32 chunk_fade_tyhrranosis;
extern s32 frame_counter;
extern u8 *D_L09_0016C580[];
extern u8 *veldin_launch_origin;
__asm__(".extern D_001DC710, 4");
__asm__(".extern D_001D98E0, 4");
extern f32 D_001D98E0;
typedef struct { s32 a; s32 b; } S_DFC10;
extern S_DFC10 D_001DFC10;
extern s32 hero_state[];
extern s32 play_time_ticks;
extern s32 help_last_shown_time[];
extern u32 radar_help_level_bits[];
extern u32 D_001A8420[];
extern u32 D_001A8AE0[];
extern u32 D_001A7F28[];
extern u32 D_001A8D08[];
extern s32 D_L09_00236780[4];
extern u8 D_L09_00239C40[];
extern u8 D_001D9870[8];
extern u8 D_001D9880[8];
extern u8 D_001D9890[8];
extern u8 D_001D98A0[8];
extern u8 D_001D98B0[8];
extern u8 D_001D98C0[8];
extern u8 D_001D98D0[8];

extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_change_state(u8 *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern void ship_sequence_skip(void);
extern s32 moby_state_entered(u8 *);
extern void moby_set_triggered(void *, s32);
extern ObjectiveClassInterface *class_vtable_get(s32, s32, s32);
extern s32 timer_tick(void *);
extern void moby_change_to_state_2(u8 *);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_finished(s32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern s32 objectives_refresh_all(void);
extern f32 vec_distance_squared(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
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
    u32 w = popup_seen_bits[(u32)n >> 2];
    return (w & (1 << (n & 0x1F))) != 0;
}
/* Update for the moby that runs this level's four-part objective. Its state covers the intro
   flythrough, counting the objectives done, the all-done reward (two mobys sink 20 units) and a
   fade that loads another chunk. It also picks the music by chunk, offers help messages and
   creates or frees the on-screen radar. */
void tyhrranosis_objective_update(u8 *obj) {
    TyhrranosisObjectiveVars *pvars = *(TyhrranosisObjectiveVars **)(obj + 0x68);
    ObjectiveClassInterface *vt;
    u8 *arrival_cuboid;
    u8 *pt;
    u8 *q;
    u8 *r;
    s32 chunk;
    s32 i;
    s32 radar_active;
    u8 *done_flag;
    u8 cuboid_position[16] __attribute__((aligned(16)));
    u8 cuboid_rotation[16] __attribute__((aligned(16)));

    if (pvars->chunk_cuboid != -1 && point_in_cuboid(hero_position, pvars->chunk_cuboid, 0) != 0) {
        pvars->target_chunk = 2;
        moby_change_state(obj, 5, -1);
    }
    /* States: 0 set up, 1 intro, 2 objectives in progress, 4 finished, 5 fade and load a chunk. */
    switch (obj[0x20]) {
    case 0:
        obj[0x30] = 0xFF;
        veldin_launch_origin = obj;
        pvars->radar_created = 0;
        pvars->f64 = 0;
        if (pvars->f50 != -1 && (progress_flags[pvars->f50 + level_current * 16] & 0x80) == 0)
            ship_sequence_skip();
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_state_entered(obj) != 0) {
            if (pvars->f50 != -1 && (progress_flags[pvars->f50 + level_current * 16] & 0x80) == 0)
                ship_sequence_skip();
            if (story_flags.intro_seen != 0) {
                moby_set_state(obj, 2, -1);
                break;
            }
            pvars->intro_timer = 0x53;
        }
        vt = class_vtable_get(0x1ADD, 0, 0x68);
        if (vt->f4C(moby_array + (pvars->f60 << 8)) != 0 && (progress_flags[pvars->f50 + level_current * 16] & 0x80) != 0 &&
            ((ObjectiveLinkedMoby *)moby_array)[pvars->f60].vars->f6BC == 3)
            vt->f2C(moby_array + (pvars->f60 << 8));
        moby_set_triggered(obj, pvars->objectives_done);
        if (pvars->objectives_done == 2) {
            if (story_flags.intro_seen == 0) {
                if (timer_tick(&pvars->intro_timer) == 0)
                    break;
                if (pvars->f18 != -1) {
                    moby_change_to_state_2(moby_array + (pvars->f18 << 8));
                    camera_flythrough_start(pvars->flythrough);
                    level_l01_sound_play(0x11, 4, 0, 8);
                    D_001DFC10.b = 0;
                }
                story_flags.intro_seen = 1;
                objectives_refresh_all();
            } else {
                if (camera_flythrough_finished(pvars->flythrough) == 0)
                    break;
                pvars->objectives_done = 0;
                vt = (ObjectiveClassInterface *)(cuboids + (pvars->f34 << 7));
                D_001DFC10.b = 2;
                if (10000.0f < vec_distance_squared(D_L09_0016C580[0] + 0x10, (u8 *)vt + 0x30)) {
                    *(u128_t *)(D_L09_0016C580[0] + 0x10) = *(u128_t *)((u8 *)vt + 0x30);
                    *(u128_t *)(D_L09_0016C580[0] + 0xF0) = *(u128_t *)((u8 *)vt + 0x70);
                    mat3_from_euler_vu0(D_L09_0016C580[0] + 0xC0, D_L09_0016C580[0] + 0xF0);
                    D_001D98E0 = *(f32 *)(D_L09_0016C580[0] + 0x18) + 0.4f;
                    front_moby_wobble_init(D_L09_0016C580[0], D_L09_00239C40, 0, 0, D_001D98A0, D_001D98B0, D_001D9870, D_001D98D0, D_001D98C0, D_001D9880, D_001D9890);
                }
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            if (story_flags.all_done != 0) {
                for (i = 0; i < 2; i++)
                    ((SinkingMobyHeight *)(moby_array + (pvars->sinking_mobys[i] << 8)))->f18 = ((SinkingMobyHeight *)(moby_array + (pvars->sinking_mobys[i] << 8)))->f18 - 20.0f;
                moby_set_state(obj, 4, -1);
                break;
            }
            {
            s32 j;
            done_flag = story_flags.objective_done;
            for (j = 0; j < 4; j++) {
                if (*done_flag != 0)
                    pvars->objectives_done++;
                done_flag++;
            }
            }
        }
        if (pvars->f8 != -1 && ((ObjectiveLinkedMoby *)moby_array)[pvars->f8].pad[0x20] == 3) {
            if (pvars->f64 == 0) {
                vt = class_vtable_get(0x1ADD, 0, 0x68);
                vt->f28(moby_array + (pvars->f60 << 8), 0, 0);
                pvars->f64 = 1;
            }
        } else if (pvars->f64 != 0) {
            vt = class_vtable_get(0x1ADD, 0, 0x68);
            vt->f2C(moby_array + (pvars->f60 << 8));
            pvars->f64 = 0;
        }
        moby_set_triggered(obj, pvars->objectives_done + 2);
        if (pvars->objectives_done == 4 && pvars->report_pending != 0 && hero.f2850 > 0 && hero.f25C4 != 0x6A && hero.f25C4 != 0x7D) {
            s32 gate_bit = game_bit(0x97);
            if (gate_bit == 0) {
                if (pvars->f1C != -1)
                    moby_set_triggered(moby_array + (pvars->f1C << 8), 1);
            } else {
                /* A named lower bound, as in `lightning_l20_bolt_draw` (LESSONS: "the lower bound is not a
                 * literal at expand time"). Retail tests `gate_bit` again here (beql $v0, $zero). With a
                 * literal (`gate_bit`, `on != 0`, `on == 1`, unsigned `on > 0`), cse1 folds the retest
                 * through the jump equivalence of the first test, or (== 1) keeps a bne against 1.
                 * With the bound in a register, cse1/cse2 cannot fold the set-on-less-than (cse.c
                 * find_comparison_args looks through EQ/NE only), and combine, whose LOG_LINK reaches
                 * the bound's set in this block, makes it a copy of `gate_bit` (nonzero_bits 1). */
                s32 lo = 0;
                if (gate_bit > lo && game_mode_in_cutscene() == 0) {
                    for (i = 0; i < 2; i++)
                        ((SinkingMobyHeight *)(moby_array + (pvars->sinking_mobys[i] << 8)))->f18 = ((SinkingMobyHeight *)(moby_array + (pvars->sinking_mobys[i] << 8)))->f18 - 20.0f;
                    if (pvars->report_progress_flag != -1)
                        progress_flag_set(pvars->report_progress_flag);
                    if (*(u8 *)((u8 *)&story_flags + pvars->report_save_offset) == 0) {
                        *(u8 *)((u8 *)&story_flags + pvars->report_save_offset) = 1;
                        objectives_refresh_all();
                    }
                    pvars->report_progress_flag = -1;
                    pvars->report_checkpoint_cuboid = -1;
                    pvars->report_save_offset = -1;
                    pvars->report_pending = 0;
                    pvars->objectives_done = 0;
                    story_flags.all_done = 1;
                    objectives_refresh_all();
                    checkpoint_save(hero_position, hero_position + 0x10);
                    moby_set_state(obj, 4, -1);
                }
            }
        } else if (pvars->report_pending != 0 && hero.f2850 > 0 && hero.f25C4 != 0x6A && hero.f25C4 != 0x7D) {
            if (pvars->report_progress_flag != -1)
                progress_flag_set(pvars->report_progress_flag);
            {
            u8 *b = (u8 *)&story_flags;
            done_flag = b + pvars->report_save_offset;
            }
            if (*done_flag == 0) {
                *done_flag = 1;
                objectives_refresh_all();
            }
            if (pvars->report_checkpoint_cuboid != -1) {
                u8 *checkpoint_cuboid = cuboids + (pvars->report_checkpoint_cuboid << 7);
                checkpoint_save(checkpoint_cuboid + 0x30, checkpoint_cuboid + 0x70);
            } else {
                checkpoint_save(hero.f80, hero.f90);
            }
            pvars->report_pending = 0;
            pvars->report_progress_flag = -1;
            pvars->report_checkpoint_cuboid = -1;
        }
        break;
    case 3:
        break;
    case 4:
        chunk = loaded_chunk_tyhrranosis[0];
        if (chunk == 1) {
            if (moby_state_entered(obj) != 0) {
                vt = class_vtable_get(0x1ADD, 0, 0x68);
                vt->f28(moby_array + (pvars->f60 << 8), 2, 0);
                break;
            }
            if (loaded_chunk_tyhrranosis[0] == chunk)
                break;
        }
        moby_set_state(obj, 4, -1);
        break;
    case 5:
        if (moby_state_entered(obj) != 0)
            obj[0xBC] = 0;
        if (obj[0xBC] == 0) {
            if (1.0f <= chunk_fade_tyhrranosis) {
                chunk_fade_tyhrranosis = 1.5f;
                obj[0xBC] = obj[0xBC] + 1;
                if (pvars->target_chunk == 0) {
                    r = cuboids + (pvars->f28 << 7);
                    *(u128_t *)cuboid_position = *(u128_t *)(r + 0x30);
                    *(u128_t *)cuboid_rotation = *(u128_t *)(r + 0x70);
                } else {
                    r = cuboids + (pvars->f2C << 7);
                    *(u128_t *)cuboid_position = *(u128_t *)(r + 0x30);
                    *(u128_t *)cuboid_rotation = *(u128_t *)(r + 0x70);
                }
                level_chunk_load(pvars->target_chunk, 0);
                vt = class_vtable_get(0x1A5B, 0, 4);
                if (vt != 0) {
                    progress_flag_set(pvars->f38);
                    arrival_cuboid = cuboids + (pvars->f2C << 7);
                    checkpoint_save(arrival_cuboid + 0x30, arrival_cuboid + 0x70);
                    vt->f0();
                }
            } else {
                chunk_fade_tyhrranosis = chunk_fade_tyhrranosis + 0.060000002f;
            }
        } else {
            chunk_fade_tyhrranosis = chunk_fade_tyhrranosis - 0.060000002f;
            if (chunk_fade_tyhrranosis <= 0.0f) {
                chunk_fade_tyhrranosis = 0.0f;
                moby_set_state(obj, obj[0x94], -1);
            }
        }
        break;
    }
    /* Outside state 5 the phase byte (+0xBC) follows the loaded chunk: phase 1 in chunk 2, phase
       2 in chunk 1. */
    switch (obj[0xBC]) {
    case 0:
        if (loaded_chunk_tyhrranosis[0] == 1)
            moby_set_phase(obj, 2);
        else if (loaded_chunk_tyhrranosis[0] == 2)
            moby_set_phase(obj, 1);
        break;
    case 1:
        if ((sound_stream_state.h3C == -1 ? sound_stream_state.h48 : sound_stream_state.h3C) != pvars->music_track_a)
            music_request_track(pvars->music_track_a, -1);
        if (loaded_chunk_tyhrranosis[0] == 1)
            moby_set_phase(obj, 2);
        break;
    case 2:
        if (((sound_stream_state.h3C == -1 ? sound_stream_state.h48 : sound_stream_state.h3C) != pvars->music_track_b) && story_flags.f3D == 0) {
            music_request_track(pvars->music_track_b, -1);
        } else if (((sound_stream_state.h3C == -1 ? sound_stream_state.h48 : sound_stream_state.h3C) != pvars->music_track_a) && story_flags.f3D != 0) {
            music_request_track(pvars->music_track_a, -1);
        }
        if (loaded_chunk_tyhrranosis[0] == 2)
            moby_set_phase(obj, 1);
        break;
    }
    if (progress_flags[pvars->f50 + level_current * 16] & 0x80) {
        if (frame_counter < 5) {
            story_flags.fD2 = story_flags.fD2 | 1;
            objectives_refresh_all();
        }
    }
    if (progress_flags[pvars->f38 + level_current * 16] & 0x80) {
        story_flags.fD2 = story_flags.fD2 | 2;
        objectives_refresh_all();
    }
radar_active = 1; if (loaded_chunk_tyhrranosis[0] != 2 || story_flags.f3D != 0 || hero_state[0] == 0x74 || (popup_seen_bits[0x25] & 0x400000) == 0 || game_mode_in_cutscene() != 0) radar_active = 0;
    if (radar_active) {
        if (pvars->radar_created == 0) {
            radar_create();
            pvars->radar_created = 1;
        }
        radar_queue_draw(obj, pvars);
        if ((radar_help_level_bits[0] & (1 << level_current)) == 0)
            help_show(0xB91, 0x34);
    } else if (pvars->radar_created != 0) {
        radar_release();
        pvars->radar_created = 0;
    }
    if (level_death_counts[level_current] == 3 && hero_camera_allowed() == 0 && (u32)((play_time_ticks * 5 + 2) / 6 - help_last_shown_time[0]) > 0x2BF20 &&
        (D_001A8420[0] & (1 << level_current)) == 0)
        help_show(0xCD7, 0x80);
    if (level_death_counts[level_current] == 5 && armor_worn[0] < 2 && (D_001A8AE0[0] & (1 << level_current)) == 0)
        help_show(0x140E, 0x110);
    if (pvars->f5C != -1 && point_in_shape_group(hero_position, pvars->f5C) != 0 && (D_001A7F28[0] & (1 << level_current)) == 0)
        help_show(0xB42, 0x16);
    if ((popup_seen_bits[0x26] & 0x1000000) != 0 && game_mode_in_cutscene() == 0 && (D_001A8D08[0] & (1 << level_current)) == 0)
        help_show(0x169B, 0x13E);
    if (pvars->f38 != -1 && (progress_flags[pvars->f38 + level_current * 16] & 0x80) != 0) {
        vt = (ObjectiveClassInterface *)(cuboids + (pvars->f3C << 7));
        pt = cuboids + (pvars->f40 << 7);
        ship_set_pose_tyhrranosis(pt + 0x30, *(f32 *)(pt + 0x78), pvars->f44, pvars->f48, pvars->f4C);
        if (frame_counter < 5) {
            if (D_L09_00236780[0] == 0) {
                if (loaded_chunk_tyhrranosis[0] != 2)
                    level_chunk_load(2, 0);
                hero_teleport((u8 *)vt + 0x30, (u8 *)vt + 0x70, 0, 1);
            }
        }
        pvars->f38 = -1;
    }
}
/* localdecomp:end func_L09_00316710 */

/* localdecomp:start func_L09_00317588 */
/* Adds one to the count in the first pvar byte of the objective moby. */
void objective_count_add(void *moby) {
    u8 *pvars;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    *pvars += 1;
}
/* localdecomp:end func_L09_00317588 */

/* localdecomp:start func_L09_003175A0 */
/* Reports an objective to the objective moby: marks a report pending and records the checkpoint
   cuboid, progress flag and save-byte offset for its update to apply. Returns 4 minus the number
   done so far. */
s32 objective_report(void *moby, s32 checkpoint_cuboid, s32 progress_flag, s32 save_offset) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(s8 *)((u8 *)pvars + 1) = 1;
    *(s32 *)((u8 *)pvars + 0x70) = checkpoint_cuboid;
    *(s32 *)((u8 *)pvars + 0x6C) = progress_flag;
    *(s32 *)((u8 *)pvars + 0x74) = save_offset;
    return 4 - (*(u8 *)pvars);
}
/* localdecomp:end func_L09_003175A0 */

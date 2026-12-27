#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/tyhrranosis_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

/*
 * NTSC-U version of `tyhrranosis_objective_update`: 0x53 -> 0x64, the 0x11 sound's last argument 8
 * -> 10, 0.06 -> 0.05, and the timer test reads `play_time_ticks_us` as it is (PAL scales it by
 * 5/6 first) against 216000 (PAL 180000).
 */

/* localdecomp:start func_L09_00316408 */
typedef struct TyhrranosisObjectiveVars {
    u8 counter, unk_01, unk_02, unk_03;
    u8 pad4[4];
    s32 moby_index;
    s32 record_index;
    s32 sinking_mobys[2];
    s32 moby_index2;
    s32 moby_index3;
    s32 unk_20;
    s32 chunk_cuboid;
    s32 cuboid_index;
    s32 cuboid_index2;
    s32 intro_timer;
    s32 cuboid_index3;
    s32 flag;
    s32 cuboid_index4;
    s32 cuboid_index5;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    s32 track;
    s32 track2;
    s32 zone;
    s32 moby_index4;
    u8 unk_64;
    u8 pad65[7];
    s32 flag2;
    s32 report_checkpoint_cuboid;
    s32 report_save_offset;
} TyhrranosisObjectiveVars;

extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 hero_position_us[];
extern struct Hero hero_us;
extern struct StoryFlags story_flags_us;
/* gcse's hash_expr_1 hashes a SYMBOL_REF by its name, pre_delete makes the reaching registers of the four
 * hoisted high halves in bucket order and global_alloc takes them in regno order: s5, s6, s7, fp. Retail has
 * D_142BA0 in s5, D_143D70 in s6, `loaded_chunk_tyhrranosis_us` in s7, `progress_flags_us` in fp (the PAL file, L09_00316710.c, explains
 * it in full). */
/* FAKEMATCH: D_00142BA0_x (an alias of `popup_seen_bits_us`) and D_143D70 (not `level_death_counts_us`) are spelled for gcse's name hash,
 * which orders the four hoisted highs into retail's registers. */
extern u32 D_00142BA0_x[];
extern s32 D_143D70[]; /* FAKEMATCH: spelling chosen for gcse's name hash (see above) */
extern s16 armor_worn_us[];
extern StreamState sound_stream_state_us;
extern s32 loaded_chunk_tyhrranosis_us[4];
extern struct Moby *moby_array_base_tyhrranosis_us;
extern u8 *cuboids_tyhrranosis_us;
extern f32 chunk_fade_tyhrranosis_us;
extern s32 frame_counter_tyhrranosis_us;
extern u8 *D_L09_0016C580[];
extern u8 *veldin_launch_origin_us;
__asm__(".extern D_U_001DC750, 4");
__asm__(".extern D_U_001D9910, 4");
extern f32 D_U_001D9910;
extern TyhrranosisObjectiveUpdateView D_U_001DFC90;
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

extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_change_state(struct Moby *, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_set_phase(struct Moby *, u8);
extern void ship_sequence_skip(void);
extern s32 moby_state_entered(struct Moby *);
extern void moby_set_triggered(void *, s32);
extern ObjectiveClassInterface *class_vtable_get(s32, s32, s32);
extern s32 timer_tick_us(void *);
extern void moby_change_to_state_2(u8 *);
extern void camera_flythrough_start(s32);
extern s32 camera_flythrough_finished(s32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern s32 objectives_refresh_all_us(void);
extern f32 vec_distance_squared(void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void front_moby_wobble_init_us(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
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
    u32 w = D_00142BA0_x[n >> 2];
    return (w & (1 << (n & 0x1F))) != 0;
}
/* Update for the moby that runs this level's four-part objective. Its state covers the intro
   flythrough, counting the objectives done, the all-done reward (two mobys sink 20 units) and a
   fade that loads another chunk. It also picks the music by chunk, offers help messages and
   creates or frees the on-screen radar. */
void tyhrranosis_objective_update_us(struct Moby *obj) {
    /* FAKEMATCH: vt declared before z, so global_alloc gives z $s1 and vt $s0 as retail */
    ObjectiveClassInterface *vt;
    TyhrranosisObjectiveVars *z = obj->pvar;
    u8 *P;
    u8 *pt;
    u8 *q;
    struct TyhrranosisObjectiveRecord *r;
    s32 s0;
    s32 i;
    s32 act;
    u8 *fl;
    u8 sv20[16] __attribute__((aligned(16)));
    u8 sv30[16] __attribute__((aligned(16)));

    if (z->chunk_cuboid != -1 && point_in_cuboid_us(hero_position_us, z->chunk_cuboid, 0) != 0) {
        z->unk_02 = 2;
        moby_change_state(obj, 5, -1);
    }
    switch (obj->state) {
    case 0:
        obj->update_dist = 0xFF;
        veldin_launch_origin_us = obj;
        z->unk_03 = 0;
        z->unk_64 = 0;
        if (z->unk_50 != -1 && (progress_flags_us[z->unk_50 + level_current_us * 16] & 0x80) == 0)
            ship_sequence_skip();
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (moby_state_entered(obj) != 0) {
            if (z->unk_50 != -1 && (progress_flags_us[z->unk_50 + level_current_us * 16] & 0x80) == 0)
                ship_sequence_skip();
            if (story_flags_us.intro_seen != 0) {
                moby_set_state(obj, 2, -1);
                break;
            }
            z->intro_timer = 0x64;
        }
        vt = class_vtable_get(0x1ADD, 0, 0x68);
        if (vt->unk_4C((u8 *)moby_array_base_tyhrranosis_us + (z->moby_index4 << 8)) != 0 && (progress_flags_us[z->unk_50 + level_current_us * 16] & 0x80) != 0 &&
            ((ObjectiveLinkedMobyVars *)moby_array_base_tyhrranosis_us[z->moby_index4].pvar)->unk_6BC == 3)
            vt->unk_2C((u8 *)moby_array_base_tyhrranosis_us + (z->moby_index4 << 8));
        moby_set_triggered(obj, z->counter);
        if (z->counter == 2) {
            if (story_flags_us.intro_seen == 0) {
                if (timer_tick_us(&z->intro_timer) == 0)
                    break;
                if (z->moby_index2 != -1) {
                    moby_change_to_state_2((u8 *)moby_array_base_tyhrranosis_us + (z->moby_index2 << 8));
                    camera_flythrough_start(z->record_index);
                    level_l01_sound_play(0x11, 4, 0, 10);
                    D_U_001DFC90.b = 0;
                }
                story_flags_us.intro_seen = 1;
                objectives_refresh_all_us();
            } else {
                if (camera_flythrough_finished(z->record_index) == 0)
                    break;
                z->counter = 0;
                vt = (ObjectiveClassInterface *)(cuboids_tyhrranosis_us + (z->cuboid_index3 << 7));
                D_U_001DFC90.b = 2;
                if (10000.0f < vec_distance_squared(D_L09_0016C580[0] + 0x10, &vt->unk_30)) {
                    ((DataView2View2 *)D_L09_0016C580[0])->unk_10 = *(vu0_q *)&vt->unk_30;
                    ((DataView2View2 *)D_L09_0016C580[0])->unk_F0 = ((TyhrranosisObjectiveUpdateDataView *)vt)->unk_70;
                    mat3_from_euler_vu0_us(D_L09_0016C580[0] + 0xC0, D_L09_0016C580[0] + 0xF0);
                    D_U_001D9910 = ((struct TyhrranosisObjectiveDL09 *)D_L09_0016C580[0])->unk_10.z + 0.4f;
                    front_moby_wobble_init_us(D_L09_0016C580[0], D_L09_00239CC0, 0, 0, D_U_001D98D0, D_U_001D98E0, D_U_001D98A0, D_U_001D9900, D_U_001D98F0, gui_empty_screen_us, D_U_001D98C0);
                }
                moby_set_state(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            if (story_flags_us.all_done != 0) {
                for (i = 0; i < 2; i++)
                    ((struct Moby *)((u8 *)moby_array_base_tyhrranosis_us + (z->sinking_mobys[i] << 8)))->position.z = ((struct Moby *)((u8 *)moby_array_base_tyhrranosis_us + (z->sinking_mobys[i] << 8)))->position.z - 20.0f;
                moby_set_state(obj, 4, -1);
                break;
            }
            {
            s32 j;
            fl = story_flags_us.objective_done;
            for (j = 0; j < 4; j++) {
                if (*fl != 0)
                    z->counter++;
                fl++;
            }
            }
        }
        if (z->moby_index != -1 && moby_array_base_tyhrranosis_us[z->moby_index].state == 3) {
            if (z->unk_64 == 0) {
                vt = class_vtable_get(0x1ADD, 0, 0x68);
                vt->unk_28((u8 *)moby_array_base_tyhrranosis_us + (z->moby_index4 << 8), 0, 0);
                z->unk_64 = 1;
            }
        } else if (z->unk_64 != 0) {
            vt = class_vtable_get(0x1ADD, 0, 0x68);
            vt->unk_2C((u8 *)moby_array_base_tyhrranosis_us + (z->moby_index4 << 8));
            z->unk_64 = 0;
        }
        moby_set_triggered(obj, z->counter + 2);
        if (z->counter == 4 && z->unk_01 != 0 && hero_us.health > 0 && hero_us.state != 0x6A && hero_us.state != 0x7D) {
            s32 on = game_bit(0x97);
            if (on == 0) {
                if (z->moby_index3 != -1)
                    moby_set_triggered((u8 *)moby_array_base_tyhrranosis_us + (z->moby_index3 << 8), 1);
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
                        ((struct Moby *)((u8 *)moby_array_base_tyhrranosis_us + (z->sinking_mobys[i] << 8)))->position.z = ((struct Moby *)((u8 *)moby_array_base_tyhrranosis_us + (z->sinking_mobys[i] << 8)))->position.z - 20.0f;
                    if (z->flag2 != -1)
                        progress_flag_set(z->flag2);
                    if (*(u8 *)((u8 *)&story_flags_us + z->report_save_offset) == 0) {
                        *(u8 *)((u8 *)&story_flags_us + z->report_save_offset) = 1;
                        objectives_refresh_all_us();
                    }
                    z->flag2 = -1;
                    z->report_checkpoint_cuboid = -1;
                    z->report_save_offset = -1;
                    z->unk_01 = 0;
                    z->counter = 0;
                    story_flags_us.all_done = 1;
                    objectives_refresh_all_us();
                    checkpoint_save(hero_position_us, hero_position_us + 0x10);
                    moby_set_state(obj, 4, -1);
                }
            }
        } else if (z->unk_01 != 0 && hero_us.health > 0 && hero_us.state != 0x6A && hero_us.state != 0x7D) {
            if (z->flag2 != -1)
                progress_flag_set(z->flag2);
            {
            u8 *b = (u8 *)&story_flags_us;
            fl = b + z->report_save_offset;
            }
            if (*fl == 0) {
                *fl = 1;
                objectives_refresh_all_us();
            }
            if (z->report_checkpoint_cuboid != -1) {
                u8 *q2 = cuboids_tyhrranosis_us + (z->report_checkpoint_cuboid << 7);
                checkpoint_save(q2 + 0x30, q2 + 0x70);
            } else {
                checkpoint_save(&hero_us.pos, &hero_us.rot);
            }
            z->unk_01 = 0;
            z->flag2 = -1;
            z->report_checkpoint_cuboid = -1;
        }
        break;
    case 3:
        break;
    case 4:
        s0 = loaded_chunk_tyhrranosis_us[0];
        if (s0 == 1) {
            if (moby_state_entered(obj) != 0) {
                vt = class_vtable_get(0x1ADD, 0, 0x68);
                vt->unk_28((u8 *)moby_array_base_tyhrranosis_us + (z->moby_index4 << 8), 2, 0);
                break;
            }
            if (loaded_chunk_tyhrranosis_us[0] == s0)
                break;
        }
        moby_set_state(obj, 4, -1);
        break;
    case 5:
        if (moby_state_entered(obj) != 0)
            obj->class_byte = 0;
        if (obj->class_byte == 0) {
            if (1.0f <= chunk_fade_tyhrranosis_us) {
                chunk_fade_tyhrranosis_us = 1.5f;
                obj->class_byte = obj->class_byte + 1;
                if (z->unk_02 == 0) {
                    r = cuboids_tyhrranosis_us + (z->cuboid_index << 7);
                    *(vu0_q *)sv20 = *(vu0_q *)&r->unk_30;
                    *(vu0_q *)sv30 = *(vu0_q *)&r->unk_70;
                } else {
                    r = cuboids_tyhrranosis_us + (z->cuboid_index2 << 7);
                    *(vu0_q *)sv20 = *(vu0_q *)&r->unk_30;
                    *(vu0_q *)sv30 = *(vu0_q *)&r->unk_70;
                }
                level_chunk_load(z->unk_02, 0);
                vt = class_vtable_get(0x1A5B, 0, 4);
                if (vt != 0) {
                    progress_flag_set(z->flag);
                    P = cuboids_tyhrranosis_us + (z->cuboid_index2 << 7);
                    checkpoint_save(P + 0x30, P + 0x70);
                    vt->unk_00();
                }
            } else {
                chunk_fade_tyhrranosis_us = chunk_fade_tyhrranosis_us + 0.05f;
            }
        } else {
            chunk_fade_tyhrranosis_us = chunk_fade_tyhrranosis_us - 0.05f;
            if (chunk_fade_tyhrranosis_us <= 0.0f) {
                chunk_fade_tyhrranosis_us = 0.0f;
                moby_set_state(obj, obj->prev_state, -1);
            }
        }
        break;
    }
    switch (obj->class_byte) {
    case 0:
        if (loaded_chunk_tyhrranosis_us[0] == 1)
            moby_set_phase(obj, 2);
        else if (loaded_chunk_tyhrranosis_us[0] == 2)
            moby_set_phase(obj, 1);
        break;
    case 1:
        if ((sound_stream_state_us.queued_track == -1 ? sound_stream_state_us.channels[0].track : sound_stream_state_us.queued_track) != z->track)
            music_request_track(z->track, -1);
        if (loaded_chunk_tyhrranosis_us[0] == 1)
            moby_set_phase(obj, 2);
        break;
    case 2:
        if (((sound_stream_state_us.queued_track == -1 ? sound_stream_state_us.channels[0].track : sound_stream_state_us.queued_track) != z->track2) && story_flags_us.unk_3D == 0) {
            music_request_track(z->track2, -1);
        } else if (((sound_stream_state_us.queued_track == -1 ? sound_stream_state_us.channels[0].track : sound_stream_state_us.queued_track) != z->track) && story_flags_us.unk_3D != 0) {
            music_request_track(z->track, -1);
        }
        if (loaded_chunk_tyhrranosis_us[0] == 2)
            moby_set_phase(obj, 1);
        break;
    }
    if (progress_flags_us[z->unk_50 + level_current_us * 16] & 0x80) {
        if (frame_counter_tyhrranosis_us < 5) {
            story_flags_us.unk_D2 = story_flags_us.unk_D2 | 1;
            objectives_refresh_all_us();
        }
    }
    if (progress_flags_us[z->flag + level_current_us * 16] & 0x80) {
        story_flags_us.unk_D2 = story_flags_us.unk_D2 | 2;
        objectives_refresh_all_us();
    }
act = 1; if (loaded_chunk_tyhrranosis_us[0] != 2 || story_flags_us.unk_3D != 0 || hero_state_us[0] == 0x74 || (D_00142BA0_x[0x25] & 0x400000) == 0 || game_mode_in_cutscene() != 0) act = 0;
    if (act) {
        if (z->unk_03 == 0) {
            radar_create();
            z->unk_03 = 1;
        }
        radar_queue_draw(obj, z);
        if ((radar_help_level_bits_us[0] & (1 << level_current_us)) == 0)
            help_show(0xB91, 0x34);
    } else if (z->unk_03 != 0) {
        radar_release();
        z->unk_03 = 0;
    }
    if (D_143D70[level_current_us] == 3 && hero_camera_allowed() == 0 && (u32)(play_time_ticks_us - help_last_shown_time_us[0]) > 0x34BC0 &&
        (D_001A8420[0] & (1 << level_current_us)) == 0)
        help_show(0xCD7, 0x80);
    if (D_143D70[level_current_us] == 5 && armor_worn_us[0] < 2 && (D_001A8AE0[0] & (1 << level_current_us)) == 0)
        help_show(0x140E, 0x110);
    if (z->zone != -1 && point_in_shape_group(hero_position_us, z->zone) != 0 && (D_001A7F28[0] & (1 << level_current_us)) == 0)
        help_show(0xB42, 0x16);
    if ((D_00142BA0_x[0x26] & 0x1000000) != 0 && game_mode_in_cutscene() == 0 && (D_001A8D08[0] & (1 << level_current_us)) == 0)
        help_show(0x169B, 0x13E);
    if (z->flag != -1 && (progress_flags_us[z->flag + level_current_us * 16] & 0x80) != 0) {
        vt = (ObjectiveClassInterface *)(cuboids_tyhrranosis_us + (z->cuboid_index4 << 7));
        pt = cuboids_tyhrranosis_us + (z->cuboid_index5 << 7);
        ship_set_pose_tyhrranosis(pt + 0x30, ((TyhrranosisObjectiveUpdateData *)pt)->yaw, z->unk_44, z->unk_48, z->unk_4C);
        if (frame_counter_tyhrranosis_us < 5) {
            if (D_L09_00236800[0] == 0) {
                if (loaded_chunk_tyhrranosis_us[0] != 2)
                    level_chunk_load(2, 0);
                hero_teleport(&vt->unk_30, (u8 *)vt + 0x70, 0, 1);
            }
        }
        z->flag = -1;
    }
}
/* localdecomp:end func_L09_00316408 */

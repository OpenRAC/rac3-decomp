#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/effects/debris_update.h"

typedef struct {
    int w[4];
    char pad10[0x21 - 0x10];
    unsigned char b33;
    char pad22[0xA0 - 0x22];
    unsigned char b160[4];
    int w164;
} Sub;
typedef struct {
    char pad0[0x20];
    unsigned char b32;
    char pad21[0x30 - 0x21];
    unsigned char b48;
    char pad31[0x34 - 0x31];
    unsigned short h52;
    char pad36[0x68 - 0x36];
    Sub *p104;
} Obj_00329E70;
typedef int s128_329AA8 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00329AD0 */
#include "vu0.h"
extern u8 coll_hit_normal[];
typedef struct {
    vu0_v4 velocity;
    f32 pitch, yaw;
    s16 timer, duration, scale, alpha;
    s32 colors[4];
    s32 kind, collide, texture;
    s16 a, b;
} DebrisPieceVars;
/* Updates a piece of debris: tumbles and moves it, optionally bouncing off the world at 0.76 of
   its speed, applies a pull scaled from its pvars, sheds particles and shrinks it over the last
   quarter of its life. */
void debris_update(u8 *moby) {
    extern f32 angle_add(f32, f32);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void moby_offset_along_gravity(void *, void *, void *, f32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
    extern void moby_remove(void *);
    extern s32 timer_tick_short(void *);
    DebrisPieceVars *debris = *(DebrisPieceVars **)(moby + 0x68);
    vu0_v4 scratch;
    s32 fade_frames;
    s32 i;
    *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), debris->pitch);
    *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), debris->yaw);
    if (debris->collide) {
        *(vu0_q *)&scratch = *(vu0_q *)(moby + 0x10);
        vec_add_ab(moby + 0x10, moby + 0x10, debris);
        if (coll_line(&scratch, moby + 0x10, 16, moby, 0)) {
            f32 speed;
            vec_reflect(debris, debris, coll_hit_normal);
            speed = vec_length(debris);
            vec_set_length(debris, debris, speed * 0.76f);
        }
    } else {
        vec_add_ab(moby + 0x10, moby + 0x10, debris);
    }
    moby_offset_along_gravity(moby, debris, debris, (f32)debris->alpha * 0.0078125f * 0.0004000000189989805f);
    if (debris->kind == 1) {
        if (rand_below(2)) {
            vu0_v4 random = {0};
            random.x = rand_range(-1.0f, 1.0f);
            random.y = rand_range(-1.0f, 1.0f);
            random.z = rand_range(-1.0f, 1.0f);
            *(vu0_q *)&scratch = *(vu0_q *)&random;
            vec_set_length(&scratch, &scratch, 0.020000001415610313f);
            particle_spawn_smoke_puff(moby + 0x10, &scratch, debris->colors[rand_below(4)], 0, 0x25, debris->a, debris->b, debris->texture);
        }
    }
    if (debris->kind == 4 || debris->kind == 2) {
        for (i = 0; i < 3; i++) {
            vu0_v4 random = {0};
            random.x = rand_range(-1.0f, 1.0f);
            random.y = rand_range(-1.0f, 1.0f);
            random.z = rand_range(-1.0f, 1.0f);
            *(vu0_q *)&scratch = *(vu0_q *)&random;
            vec_set_length(&scratch, &scratch, 0.020000001415610313f);
            particle_spawn_smoke_puff(moby + 0x10, &scratch, debris->colors[rand_below(4)], 0, 0x25, debris->a, debris->b, debris->texture);
        }
    }
    if (*(f32 *)(moby + 0x10) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        moby_remove(moby);
        return;
    }
    fade_frames = debris->duration / 4;
    if (debris->timer < fade_frames)
        *(f32 *)(moby + 0x2C) = (f32)debris->scale * 0.0078125f * (f32)debris->timer / (f32)fade_frames;
    if (timer_tick_short(&debris->timer)) moby_remove(moby);
}
/* localdecomp:end func_L01_00329AD0 */

/* localdecomp:start func_L01_00329E70 */
extern void moby_set_state(void *, s32, s32);



/* On the first frame, gathers the indices of the up to four used target slots into a compact
   list, sets the byte at +0x30 to 255 and mode flag 2 and moves to state 1. */
void func_L01_00329E70(Obj_00329E70 *moby) {
    Sub *pvars;
    int i, used;

    if (moby->b32 == 0) {
        pvars = moby->p104;
        if (pvars->b33 != 0) {
            used = 0;
            for (i = 0; i < 4; i++) {
                if (pvars->w[i] != -1) {
                    pvars->b160[used] = i;
                    used++;
                }
            }
            pvars->w164 = 0;
        }
        moby->b48 = 255;
        moby->h52 |= 2;
        ((void (*)(Obj_00329E70 *, int, int))moby_set_state)(moby, 1, -1);
    }
}
/* localdecomp:end func_L01_00329E70 */

/* localdecomp:start func_L01_00329F00 */
extern u8 *moby_array;
extern u8 *level_cuboids_l01;
extern void controller_retire(u8 *a0, s32 a1);
extern void controller_set_pending_order(u8 *a0, s32 a1);
/* Runs the steps of a scripted action node: for each of its 24 non-zero step bytes, either
   chains to another node (in turn, stored, or after moving a moby to a cuboid), ends the script,
   or hands the runner the step as its next action and returns. */
void script_node_run(u8 *node, u8 *runner) {
    u8 *node_pvars;
    u8 *runner_pvars;
    s8 *targets;
    u8 *step;
    u8 *cuboid;
    u8 *moved;
    s32 step_number;
    s32 value;

    node_pvars = *(u8 **)(node + 104);
    runner_pvars = *(u8 **)(runner + 104);
    targets = (s8 *)(node_pvars + 160);
    for (step_number = 0, step = node_pvars + 16; step_number < 24; step_number++, step++) {
        if (*step == 0) {
            continue;
        }
        if (step_number == 17) {
            value = *(s32 *)(node_pvars + 164);
            if (value >= 4 || targets[value] == -1) {
                *(s32 *)(node_pvars + 164) = 0;
            }
            if (*(s32 *)(node_pvars + 164) != -1) {
                script_node_run(moby_array + (((s32 *)node_pvars)[targets[*(s32 *)(node_pvars + 164)]] << 8), runner);
                *(s32 *)(node_pvars + 164) += 1;
            }
        } else if (step_number == 18) {
            if (*(s32 *)(runner_pvars + 76) != -1) {
                script_node_run(moby_array + (*(s32 *)(runner_pvars + 76) << 8), runner);
            }
        } else if (step_number == 19) {
            controller_retire(runner, 0);
            return;
        } else if (step_number == 21) {
            value = *(s32 *)(node_pvars + 100);
            if (value != -1) {
                cuboid = level_cuboids_l01 + (value << 7);
                moved = moby_array + (*(s32 *)(runner_pvars + 80) << 8);
                *(s128_329AA8 *)(moved + 16) = *(s128_329AA8 *)(cuboid + 48);
                *(s128_329AA8 *)(moved + 240) = *(s128_329AA8 *)(cuboid + 112);
            }
            script_node_run(moby_array + (*(s32 *)node_pvars << 8), runner);
        } else {
            *(s32 *)(runner_pvars + 76) = (*(u8 **)(runner + 184) - moby_array) >> 8;
            *(u8 **)(runner + 184) = node;
            controller_set_pending_order(runner, step_number);
            return;
        }
    }
}
/* localdecomp:end func_L01_00329F00 */

/* localdecomp:start func_L01_0032A0C8 */
/* The integer abs is the game's abs_asm (include/vu0.h): retail runs it on a value it has just
   tested, which the compiler would fold away. */
#include "vu0.h"
extern u8 *moby_array;

/* If the node's signed link byte at slot link_slot is positive, runs the linked node it numbers
   (1-based) on the runner. */
void script_node_run_met_link(void *node, u8 *runner, s32 link_slot) {
    u8 *pvars = *(u8 **)((u8 *)node + 0x68);
    s32 link = *(s8 *)(pvars + link_slot + 0x30);

    if (link > 0) {
        link = abs_asm(link);
        script_node_run(moby_array + (*(s32 *)(pvars + link * 4 - 4) << 8), runner);
    }
}
/* localdecomp:end func_L01_0032A0C8 */

/* localdecomp:start func_L01_0032A118 */
/* The integer abs is the game's abs_asm (include/vu0.h): retail runs it on a value it has just
   tested, which the compiler would fold away. */
#include "vu0.h"
extern u8 *moby_array;

/* If the node's signed link byte at slot link_slot is negative, runs the linked node it numbers
   (1-based) on the runner. */
void script_node_run_unmet_link(void *node, u8 *runner, s32 link_slot) {
    u8 *pvars = *(u8 **)((u8 *)node + 0x68);
    s32 link = *(s8 *)(pvars + link_slot + 0x30);

    if (link < 0) {
        link = abs_asm(link);
        script_node_run(moby_array + (*(s32 *)(pvars + link * 4 - 4) << 8), runner);
    }
}
/* localdecomp:end func_L01_0032A118 */

/* localdecomp:start func_L01_0032A168 */
extern s32 level_current;
#include "vu0.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 b8;
    s8 c9;
    u8 ba;
    s8 cb;
    s8 cc;
    u8 bd;
    u8 pe;
    u8 bf;
    s32 w10;
    s32 w14;
    u8 p18[8];
    s32 w20[4];
    s32 w30;
    s32 w34;
    s8 c38;
    u8 b39;
    u8 b3a;
    u8 b3b;
} CutsceneTriggerVars;

typedef struct {
    u8 p0[0x20];
    u8 b20;
    u8 p21[0x47];
    CutsceneTriggerVars *vars;
    u8 p6c[0x28];
    u8 b94;
    u8 p95[0x1B];
    u8 bb0;
    u8 pb1[0xB];
    u8 bbc;
} CutsceneTriggerMoby;

typedef struct {
    u8 p0[0x80];
    f32 x80;
    f32 y84;
    f32 z88;
    u8 p8c[0xC];
    f32 f98;
    u8 p9c[0x25C4 - 0x9C];
    s32 w25C4;
    u8 p25C8[0x2850 - 0x25C8];
    s32 w2850;
} CutsceneTriggerHeroView;

typedef struct {
    u8 p0[0x26];
    s16 h26;
    u8 p28[0x48];
    vu0_q q70;
} G_32A168;

typedef struct {
    u8 p0[0x24];
    void (*f24)(s32, s32);
    u8 p28[0x1C];
    void (*f44)(s32);
} CutsceneTriggerClassCallbacks;

typedef struct {
    u8 p0[0x30];
    u8 b30;
    u8 p31[3];
    u16 h34;
    u8 p36[0x2E];
    void (*f64)(u8 *);
} CutsceneTriggerWokenMoby;

extern u8 item_owned_flags[8];
__asm__(".extern D_001D5530, 16");
extern u8 progress_flags[][16];
extern u8 *hero_pad;
extern s32 frame_counter;
extern s32 level_occlusion_mode;
extern s32 D_L01_001E1880;
extern s32 ship_sequence_mode_requested;
extern f32 screen_fade_level;
extern s32 cutscene_playing_id[];
extern s32 game_mode_current;
extern s32 game_mode_requested;
extern s32 message_slots[];
extern u8 gravity_boots_owned[];
extern u8 D_0014275D[];
extern u8 D_0014275C[];
extern u8 item_owned[];
extern u8 item_owned_1e_us[];
extern u8 D_00142D62[];
extern u8 story_flags[];
extern u8 D_001BBDA2;
extern u8 D_L01_001DFE82;
extern u32 popup_seen_bits[];
extern u8 popup_queue[];
extern s32 level_chunk_current[];
extern s16 **cutscene_level_scene_lists[];
extern CutsceneTriggerHeroView hero;
extern G_32A168 D_0016C580;
extern u8 hero_position[];

extern void moby_set_triggered(void *, s32);
extern s32 moby_is_triggered(void *);
extern void moby_remove(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
extern void scene_start_fade_begin(void);
extern s32 game_mode_in_cutscene(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void hero_item_grant(s32);
extern void objectives_refresh_all(void);
extern void message_show_from_table(s32, s32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern void request_level_change(s32, s32);
extern void game_mode_push(s32, s32, s32, s32, s32);
extern void autosave_request(s32, s32);
extern void level_chunk_load(s32, s32);
extern CutsceneTriggerClassCallbacks *class_vtable_get_kind0(s32, s32);
extern void item_give(s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void hero_move_to(void *, s32, f32);

/* Update of what is probably a cutscene trigger moby: waits until triggered and allowed, loads
   its scenes, starts them behind a screen fade and, once they end, gives its rewards (items,
   flags, triggered mobys, level change or hero move) and removes itself. */
void cutscene_trigger_update(CutsceneTriggerMoby *moby) {
    CutsceneTriggerVars *pvars;
    s32 i;
    s32 j;
    s32 scene_id;
    s32 granted;
    s32 nothing_to_play;
    s32 granted_early;
    s16 **tbl;
    s16 *p;
    u8 *ratchet;
    CutsceneTriggerWokenMoby *woken;
    vu0_v4 vector;
    CutsceneTriggerClassCallbacks *vt;
    s32 c;
    u32 request;

    pvars = moby->vars;
    if (level_current == 0x11 && moby->b20 == 0 && pvars->w10 != 0 && (progress_flags[level_current][moby->bb0] & 0x80)) {
        for (i = 0; i < 4; i++) {
            if (pvars->w20[i] >= 0) {
                moby_set_triggered(moby_array + (pvars->w20[i] << 8), 1);
            }
        }
        moby_remove(moby);
        return;
    }
    if (frame_counter <= 0) {
        return;
    }
    switch (moby->b20) {
    case 0:
        if (pvars->c9 != -1 && item_owned_flags[pvars->c9] != 0) {
            moby_remove(moby);
            return;
        }
        if (moby->bb0 != 0xFF && (progress_flags[level_current][moby->bb0] & 0x80)) {
            moby_remove(moby);
            return;
        }
        moby_set_state(moby, 1, -1);
    case 1:
        if (pvars->ba == 0 && moby_is_triggered(moby) == 0 && moby->bbc == 0) {
            return;
        }
        pvars->ba = 1;
        moby_set_state(moby, 2, -1);
    case 2:
        if (pvars->w14 != 0) {
            if (gravity_boots_owned[0] == 0) {
                return;
            }
            if (D_0014275D[0] == 0) {
                return;
            }
            if (level_current == 0xD) {
                if ((*(s32 *)(hero_pad + 0x1A4) & 0x10) == 0) {
                    return;
                }
                if (message_slots[0] == 0xC) {
                    return;
                }
            }
        }
        if (level_current == 4 && game_mode_current == 6) {
            return;
        }
        if (pvars->ba == 0) {
            moby_set_state(moby, 1, -1);
            return;
        }
        if (hero.w25C4 == 0x1C) {
            return;
        }
        if (hero.w25C4 == 0x31) {
            return;
        }
        if (hero.w2850 <= 0) {
            return;
        }
        if (game_mode_current != 0) {
            return;
        }
        if (pvars->w0 != -1 && point_in_cuboid(&hero.x80, pvars->w0, 0) == 0) {
            return;
        }
        nothing_to_play = 1;
        D_L01_001E1880 = level_occlusion_mode;
        scene_id = -1;
        if (cutscene_level_scene_lists[level_current] != 0 && cutscene_level_scene_lists[level_current][pvars->b8] != 0) {
            for (j = 0; cutscene_level_scene_lists[level_current][pvars->b8][j] != -1; j++) {
                scene_id = cutscene_level_scene_lists[level_current][pvars->b8][j];
                if (pvars->bd == 0 && (pvars->w34 == -1 || (progress_flags[level_current][pvars->w34] & 0x80)) &&
                    (popup_seen_bits[(u32)scene_id >> 2] & (1 << (scene_id & 0x1F)))) {
                    continue;
                }
                if (popup_queue_push(popup_queue, scene_id) == 0 && j == 0) {
                    return;
                }
                nothing_to_play = 0;
            }
        }
        if (nothing_to_play != 0) {
            pvars->bf = 0;
            moby_set_state(moby, 4, -1);
            return;
        }
        pvars->bf = 1;
        popup_queue_show_next(popup_queue);
        if (frame_counter < 5 || screen_fade_level >= 0.83f) {
            screen_fade_level = 1.5f;
            scene_start_fade_begin();
        }
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (level_current == 3 && pvars->b8 == 0) {
            level_occlusion_mode = 0;
        }
        if (level_current == 0xA && (u32)(cutscene_playing_id[0] - 5) < 2) {
            level_occlusion_mode = 0;
        }
        if (game_mode_current != 2) {
            if (frame_counter < 300 && screen_fade_level > 0.7f) {
                screen_fade_level = 1.5f;
            }
            if (pvars->w14 != 0 && level_current == 0xD && game_mode_requested != 6 && game_mode_current != 6) {
                vector.x = 260.53f;
                vector.y = 268.38f;
                vector.z = 100.0f;
                ship_sequence_mode_requested = 1;
                D_0016C580.h26 = 1;
                D_0016C580.q70 = *(vu0_q *)&vector;
            }
        }
        if (game_mode_in_cutscene() == 0) {
            if (pvars->w4 != -1) {
                hero_teleport(level_cuboids_l01 + (pvars->w4 << 7) + 0x30, level_cuboids_l01 + (pvars->w4 << 7) + 0x70, 0, 1);
            }
            moby_set_state(moby, 4, -1);
        }
        if (level_current != 0 || pvars->c9 == -1 || game_mode_in_cutscene() != 0) {
            goto chk;
        }
        granted_early = 0;
        if (pvars->c9 != -1) {
            hero_item_grant(pvars->c9);
            objectives_refresh_all();
            if (pvars->c9 != 0x18) {
                message_show_from_table(pvars->c9, 0);
            }
            granted_early = 1;
        }
        if (moby->bb0 != 0xFF && (progress_flags[level_current][moby->bb0] & 0x80) == 0) {
            progress_flag_set(moby->bb0);
            granted_early = 1;
        }
        if (pvars->cb != 0) {
            if (*(u32 *)((u8 *)pvars + 0xC) & 0xFFFF0000) {
                if (pvars->w4 != -1) {
                    checkpoint_save(level_cuboids_l01 + (pvars->w4 << 7) + 0x30, level_cuboids_l01 + (pvars->w4 << 7) + 0x70);
                } else {
                    checkpoint_save((u8 *)moby + 0x10, (u8 *)moby + 0xF0);
                }
            }
        }
        if (pvars->cc != -1) {
            if (pvars->b39 == 0) {
                request_level_change(pvars->cc, 1);
            } else {
                game_mode_current = 3;
                game_mode_requested = -2;
                game_mode_push(6, 2, 1, pvars->cc, 0);
            }
        } else if (granted_early != 0 || pvars->bf != 0) {
            autosave_request(0, -1);
        }
    chk:
        if (moby->b20 != 4) {
            break;
        }
    case 4:
        level_occlusion_mode = D_L01_001E1880;
        granted = 0;
        if (pvars->c9 != -1) {
            hero_item_grant(pvars->c9);
            objectives_refresh_all();
            message_show_from_table(pvars->c9, 0);
            if (pvars->c38 != -1) {
                hero_item_grant(pvars->c38);
                objectives_refresh_all();
                message_show_from_table(pvars->c38, 1);
            }
            granted = 1;
        }
        if (moby->bb0 != 0xFF && (progress_flags[level_current][moby->bb0] & 0x80) == 0) {
            progress_flag_set(moby->bb0);
            granted = 1;
        }
        if (pvars->w10 != 0) {
            if (level_current == 0x13) {
                story_flags[0x82] |= 1;
                objectives_refresh_all();
            } else if (level_current == 0x11) {
                if (item_owned[0x22] == 0) {
                    item_owned[0x22] = 1;
                    D_00142D62[0] = 1;
                    objectives_refresh_all();
                    message_slot_show(0, 0xF, 0x14EB, 0x96, 0, 0, 0);
                }
            } else if (level_current == 7) {
                if (item_owned_1e_us[0] == 0) {
                    item_give(0x1E);
                    message_slot_show(0, 0xF, 0xAF0, 0x96, 0, 0, 0);
                }
            } else {
                D_0014275C[0] = 1;
            }
            granted = 1;
        }
        if (pvars->cb > 0 && (*(u32 *)((u8 *)pvars + 0xC) & 0xFFFF0000)) {
            if (pvars->w4 != -1) {
                checkpoint_save(level_cuboids_l01 + (pvars->w4 << 7) + 0x30, level_cuboids_l01 + (pvars->w4 << 7) + 0x70);
            } else {
                checkpoint_save(hero_position, hero_position + 0x10);
            }
        }
        for (i = 0; i < 4; i++) {
            if (pvars->w20[i] >= 0) {
                moby_set_triggered(moby_array + (pvars->w20[i] << 8), 1);
            }
        }
        if (level_current == 0x16) {
            if (pvars->w20[0] >= 0) {
                vt = class_vtable_get_kind0(0x19E1, 0x6C);
                vt->f24(0, 0);
                vt->f44(1);
                progress_flags[0x16][2] = 0x80;
                D_L01_001DFE82 = 0x80;
                request = ((level_current & 0x1F) << 11) | 0x64;
                story_flags[0x72] = request;
                story_flags[0x71] = request >> 8;
            }
        }
        if (pvars->cc != -1) {
            if (level_current == 0xA && pvars->b8 == 0) {
                level_chunk_load(1, 0);
            } else if (pvars->cc == level_current) {
                if (level_chunk_current[3] > 0) {
                    level_chunk_load(1 - level_chunk_current[0], 0);
                } else {
                    goto lab_a40;
                }
            } else {
            lab_a40:
                if (pvars->b39 == 0) {
                    request_level_change(pvars->cc, 1);
                } else {
                    game_mode_current = 3;
                    game_mode_requested = -2;
                    game_mode_push(6, 2, 1, pvars->cc, 0);
                }
            }
        } else if (granted != 0 || pvars->bf != 0) {
            if (pvars->cb != pvars->cc) {
                autosave_request(0, -1);
            }
        }
        if (pvars->w30 != -1) {
            woken = (CutsceneTriggerWokenMoby *)(moby_array + (pvars->w30 << 8));
            moby_set_triggered(woken, 1);
            woken->h34 &= ~2;
            woken->b30 = 0xFF;
            woken->f64((u8 *)woken);
        }
        if (pvars->b3a != 0) {
            vec_scale(&vector, &hero, 3.0f);
            vec_add_ab(&vector, &vector, &hero.x80);
            vector.z += 0.5f;
            vector.z = raycast_down_height_front(&vector, 0, 0, 0.5f);
            if (fabs_asm(hero.z88 - vector.z) > 0.3f) {
                return;
            }
            hero_move_to(&vector, 1, hero.f98);
        }
        if (pvars->b3b != 0 && moby->b94 == 3) {
            game_mode_push(5, 1, 6, 0, 0);
        }
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L01_0032A168 */

/* localdecomp:start func_L01_0032AD70 */
extern s32 level_current;
extern s16 **cutscene_level_scene_lists[];

/* Returns the first id of the moby's scene list for the current level, or 0 without one. */
s32 cutscene_trigger_first_scene(u8 *moby) {
    s16 **level_lists = cutscene_level_scene_lists[level_current];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *list;

    if (level_lists != 0) {
        list = level_lists[pvars[8]];
        if (list != 0) {
            return *list;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0032AD70 */

/* localdecomp:start func_L01_0032ADC0 */
extern u8 D_L01_001DCE18;
__asm__(".extern D_L01_001DCE18, 4");

/* For a1 of 0, stores 4 through size and returns D_L01_001DCE18; otherwise returns 0. */
u8 *func_L01_0032ADC0(s32 a0, s32 a1, s32 *size) {
    if (a1 == 0) {
        *size = 4;
        return &D_L01_001DCE18;
    }
    return 0;
}
/* localdecomp:end func_L01_0032ADC0 */

LINKER_REMNANT("asm/levels", func_L01_0032ADE0);

/* localdecomp:start func_L01_0032ADE8 */
/* from rac2-decomp's func_001203C0, renamed */
void func_L01_0032ADE8(void) {
}
/* localdecomp:end func_L01_0032ADE8 */

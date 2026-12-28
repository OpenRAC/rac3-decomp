#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d67b4.h"
#include "names/levels/single/d_l01_001d67c0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/gameplay/mission_controller_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/veldin_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

typedef struct {
    u8 pad_00[0x34];
    s32 moby_group_index;
    u8 pad_38[0xd8];
    f32 unk_110;
    f32 unk_114;
    f32 unk_118;
    f32 unk_11C;
    s32 unk_120[16];
    s32 unk_160[16];
    u8 pad1[0x140];
    u16 unk_2E0[16];
    u8 unk_300[16][3];
} S_324F38;
typedef struct {
    u8 pad[12];
    void (*fn)(u8 *);
} Vt003254A8;
typedef void (*Func00325CE8Cb)(void *, s32, s32);
typedef struct {
    u8 pad0[8];
    s32 (*check)(s32);
} EnemyClassVtable;
typedef struct {
    s32 unk_00;
    s32 next;
} EnemyPoolLink;
typedef struct {
    u8 pad0[352];
    EnemyClassVtable *vt[16];
    s32 free[32];
    s32 count[16];
    s32 stamp[16];
    s32 head[16];
} EnemyPools;
typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 zone;
} A_00325F68;
typedef struct {
    s32 unk_00;
    u8 pad4[32];
    s32 w36;
} HelpState;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 p1[3];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 p2[0xC];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 p3[0x62];
    /* 0x98 */ s32 unk_98;
} M_326F30;
typedef struct {
    char pad0[0x58];
    void (*fn88)(int);
    char pad5C[0x60 - 0x5C];
    void (*fn96)(int);
} Iface;
typedef struct {
    char pad0[0x14];
    int index;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Obj;
typedef struct Node_003290D8 {
    u8 pad[104];
    struct Node_003290D8 *link;
    struct Node_003290D8 *next;
} Node_003290D8;
typedef struct {
    s32 pad0;
    Node_003290D8 *head;
    Node_003290D8 *found;
    s32 index;
} MissionList;
typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ s32 unk_30;
} O_329180;

typedef struct {
    u8 pad[0x20];
    s32 (*fn20)(u8 *);
} Vt_00327608;

typedef struct {
    u8 unk_00[0x14];
    s32 index;
    s32 unk_18;
} Vars_00327678;
typedef struct {
    u8 unk_00[0x68];
    Vars_00327678 *vars;
} Obj_00327678;
typedef struct {
    u8 unk_00[0x28];
    void (*fn)(s32, s32, s32);
} Iface_00327678;

typedef struct {
    u8 pad0[0x40];
    s32 (*fn40)(u8 *);
} Vt_00327968;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 index;
    /* 0x18 */ s32 unk_18;
} V_003279D8;
typedef struct {
    /* 0x00 */ u8 pad0[0x68];
    /* 0x68 */ V_003279D8 *vars;
} O_003279D8;
typedef struct {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ s32 (*fn44)(s32, s32);
} I_003279D8;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 index;
} Vars_00327A78;
typedef struct {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ Vars_00327A78 *vars;
} Obj_00327A78;
typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 (*fn48)(s32);
} Iface_00327A78;


/* localdecomp:start func_L01_003241A0 */
#include "vu0.h"


extern s32 level_current;
extern u8 story_flags[];
extern u8 progress_flags[];
extern struct HeroPosition hero_position[];
extern struct Hero hero;
extern u8 *moby_array;
extern u8 *level_cuboids_l01;
extern f32 screen_fade_level __attribute__((section(".sdata")));
extern s32 frame_counter;
extern s32 game_mode_current;
extern s32 game_mode_previous_l01;
extern s32 game_mode_requested;
extern u8 level_progress_flags_copy[8];
extern s32 message_slots[];

/*
 * Update of what is probably the mission controller moby: a state machine (state byte) that waits
 * for the hero in its area, shows the mission menu with a scripted camera and a screen fade,
 * starts the chosen mission and handles it while it runs.
 */
void mission_controller_update(struct Moby *moby) {
    extern void mission_controller_init(struct Moby *, struct MissionVars *);
    extern s32 class_vtable_get(s32, s32, s32);
    extern Iface2 *class_vtable_get_kind0(s32, s32);
    extern void mission_level_story_flag_set_003241A0(void);
    extern s32 game_mode_in_cutscene(void);
    extern void ship_sequence_skip(void);
    extern void hero_teleport(void *, void *, s32, s32);
    extern s32 mission_select_by_id_003241A0(void *, void *, s32);
    extern void moby_set_state(void *, s32, s32);
    extern s32 mission_hero_can_start_003241A0(void *, void *);
    extern s32 mission_request_consume_003241A0(void *, void *);
    extern s32 mission_has_completion(void *);
    extern s32 mission_is_completed(void *);
    extern void mission_linked_value_set_003241A0(s32, s32);
    extern void mission_link_call_10_003241A0(s32);
    extern s32 moby_is_triggered(void *);
    extern s32 point_in_cuboid(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern s32 hero_change_state_003241A0(s32, s32);
    extern void items_refill_ammo(void);
    extern void timer_tick(s32 *);
    extern void vec_set_length(void *, void *, f32);
    extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
    extern void level_sound_play(s32, s32, s32);
    extern void game_mode_push(s32, s32, s32, s32, s32);
    extern void camera_scripted_set_position(s32, void *);
    extern void camera_end_current(s32, s32);
    extern void checkpoint_reached_003241A0(void *, void *, void *);
    extern void mission_hud_elements_create_003241A0(void *, void *);
    extern s32 challenge_terminal_is_finished(s32);
    extern void mission_end_003241A0(void *, void *, void *, void *);
    extern void mission_challenge_start_003241A0(void *, void *);
    extern void mission_hud_update_003241A0(void *, void *);
    extern void mission_camera_update_003241A0(void *, void *);
    extern void mission_voice_queue_update_003241A0(void *, void *);
    extern void mission_select_unfinished(void *, void *);
    extern s32 hero_move_to_status(void);
    extern void frame_draw_callback_add(void *, void *);
    extern void mission_controller_draw(void);
    struct MissionVars *data = moby->pvar;
    u8 *linked_moby;
    MissionLinkedVtable *linked_iface;
    vu0_v4 view_origin, view_dir, camera_pos, look_target;
    s32 linked_index;

    if (moby->state == 0) {
        mission_controller_init(moby, data);
        return;
    }
    linked_index = data->linked_index;
    if (linked_index != -1) {
        linked_moby = moby_array + (linked_index << 8);
        linked_iface = class_vtable_get(0x1ADD, 0, 0x68);
    } else {
        linked_moby = 0;
        linked_iface = 0;
    }
    switch (moby->state) {
    case 1: {
        f32 s;
        s32 f;
        if (level_current == 12 && story_flags[0xCF] == 0) {
            u8 hi = 0x64;
            u8 lo = 0x60;
            story_flags[0x71] = lo;
            story_flags[0x72] = hi;
            mission_level_story_flag_set_003241A0();
        }
        if ((story_flags[0x71] != 0 || story_flags[0x72] != 0) && game_mode_in_cutscene() == 0) {
            s32 t = (story_flags[0x71] << 8) + story_flags[0x72];
            s32 k = (t >> 11) & 0x1F;
            s = 2.0f;
            screen_fade_level = s;
            if (frame_counter < 3) {
                if (k == level_current) {
                    ship_sequence_skip();
                    break;
                }
                story_flags[0x71] = 0;
                story_flags[0x72] = 0;
            } else {
                if (k == level_current) {
                    t &= 0x7FF;
                    if (t == 0x7FF) {
                        struct MissionControllerRecord *p;
                        ship_sequence_skip();
                        p = level_cuboids_l01 + (data->cuboid_index2 << 7);
                        hero_teleport(&p->position, &p->angles, 0x74, 1);
                    } else if (mission_select_by_id_003241A0(moby, data, t) != 0) {
                        if (linked_moby != 0) data->triggered = 1;
                        moby_set_state(moby, 6, -1);
                        screen_fade_level = s;
                    }
                }
                story_flags[0x71] = 0;
                story_flags[0x72] = 0;
                if (moby->state != 1) {
                    mission_level_story_flag_set_003241A0();
                    break;
                }
            }
        }
        if (mission_hero_can_start_003241A0(moby, data) != 0) {
            mission_level_story_flag_set_003241A0();
            if ((story_flags[0xE5] != 0 || story_flags[0xE6] != 0) && mission_request_consume_003241A0(moby, data) != 0) break;
            f = 1;
            if (data->unk_40 != 0 && &data->mission->bsphere != 0) {
                if (mission_has_completion(&data->mission->bsphere) != 0) {
                    if (mission_is_completed(&data->mission->bsphere) != 0) f = 0;
                }
                if (f != 0) screen_fade_level = 2.0f;
            }
            if (f != 0) {
                if (linked_moby != 0) {
                    if (data->unk_40 != 0) {
                        s32 r = linked_iface->unk_50();
                        if (r == data->unk_18) {
                            mission_linked_value_set_003241A0(r, 0);
                            mission_link_call_10_003241A0(0);
                        }
                    } else if (linked_iface->unk_50() >= 0 && linked_iface->unk_54(linked_moby) == 0) {
                        s32 r = linked_iface->unk_50();
                        mission_linked_value_set_003241A0(r, 0);
                        mission_link_call_10_003241A0(0);
                        if (linked_iface->unk_50() != data->unk_18) linked_iface->unk_58(linked_moby);
                    } else {
                        Iface2 *o2 = class_vtable_get_kind0(0x19E1, 0x6C);
                        if (o2->unk_20() != data->unk_18) {
                            mission_linked_value_set_003241A0(data->unk_18, 0);
                            mission_link_call_10_003241A0(0);
                        }
                    }
                }
                data->triggered = 1;
                moby_set_state(moby, 3, -1);
                break;
            }
        }
        if (data->triggered == 0 && ((linked_moby != 0 && moby_is_triggered(linked_moby) != 0) || (data->cuboid_index != -1 && point_in_cuboid(hero_position, data->cuboid_index, 0) != 0))) {
            if (linked_moby != 0) data->triggered = 1;
            mission_level_story_flag_set_003241A0();
            moby_set_state(moby, 2, -1);
        } else {
            if (linked_moby != 0) {
                if (moby_is_triggered(linked_moby) == 0) data->triggered = 0;
            }
            break;
        }
    }
    case 2:
        if (moby_state_entered(moby) != 0) {
            data->counter = 0x19;
            hero_change_state_003241A0(0x74, 1);
            items_refill_ammo();
        }
        if (((s32 (*)(s32 *))timer_tick)(&data->counter) == 0) {
            screen_fade_level = (1.0f - (f32)data->counter / 25.0f) * 1.1f;
            break;
        }
        screen_fade_level = 2.0f;
        moby_set_state(moby, 3, -1);
    case 3: {
        f32 s;
        if (data->unk_40 != 0) {
            mission_select_unfinished(moby, data);
            moby_set_state(moby, 6, -1);
            screen_fade_level = 2.0f;
            break;
        }
        if (linked_moby != 0 && data->cuboid_index3 == -1) {
            linked_iface->unk_04(linked_moby, &view_dir);
            linked_iface->unk_08(linked_moby, &look_target);
            linked_iface->unk_0C(linked_moby, &view_origin);
            s = 5.0f;
        } else {
            struct MissionControllerRecord *p = level_cuboids_l01 + (data->cuboid_index3 << 7);
            s = 5.0f;
            look_target = p->angles;
            view_dir = p->view_dir;
            view_origin = p->position;
            if (linked_moby != 0) s = 1.13f;
        }
        if (moby_state_entered(moby) != 0) {
            if (data->unk_40 == 0) {
                if (linked_moby != 0 && data->cuboid_index3 == -1) {
                    linked_iface->unk_00(linked_moby);
                } else {
                    struct MissionControllerRecord *p = level_cuboids_l01 + (data->cuboid_index2 << 7);
                    if (linked_moby != 0) hero_teleport(&p->position, &p->angles, 0x31, 1);
                    else hero_teleport(&p->position, &p->angles, 0x74, 1);
                }
                vec_set_length(&camera_pos, &view_dir, -s);
                vec_add_ab(&camera_pos, &camera_pos, &view_origin);
                camera_scripted_set(0, &camera_pos, &look_target, 1, 0, 0);
                level_sound_play(0x12, 0, 0);
            }
            data->counter = 0x19;
        }
        if (((s32 (*)(s32 *))timer_tick)(&data->counter) != 0) {
            screen_fade_level = 0;
            if (message_slots[0] != 0xF) moby_set_state(moby, 4, -1);
            qzero(&camera_pos);
        } else {
            f32 t = (f32)data->counter / 25.0f * 1.1f;
            screen_fade_level = t;
            if (1.0f < t) screen_fade_level = 1.0f;
            vec_set_length(&camera_pos, &view_dir, -s * screen_fade_level * screen_fade_level);
        }
        vec_add_ab(&camera_pos, &camera_pos, &view_origin);
        camera_scripted_set_position(0, &camera_pos);
        break;
    }
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (&data->mission->bsphere == 0) mission_select_unfinished(moby, data);
            data->counter = 0;
            data->unk_44 = 5;
            game_mode_push(3, 1, 0xE, 0, 0);
        }
        if (&data->mission->bsphere == 0) mission_select_unfinished(moby, data);
        data->counter = 0;
        data->unk_44 = 5;
        if (game_mode_current == 5) break;
        if (game_mode_previous_l01 == 5) break;
        if (game_mode_requested == 5) break;
        game_mode_push(3, 1, 0xE, 0, 0);
        break;
    case 5: {
        f32 s;
        if (linked_moby != 0 && data->cuboid_index3 == -1) {
            linked_iface->unk_04(linked_moby, &view_dir);
            linked_iface->unk_08(linked_moby, &look_target);
            linked_iface->unk_0C(linked_moby, &view_origin);
            s = 5.0f;
        } else {
            struct MissionControllerRecord *p = level_cuboids_l01 + (data->cuboid_index3 << 7);
            s = 5.0f;
            look_target = p->angles;
            view_dir = p->view_dir;
            view_origin = p->position;
            if (linked_moby != 0) s = 1.13f;
        }
        s *= 0.68f;
        if (moby_state_entered(moby) != 0) {
            if (linked_moby != 0 && moby_is_triggered(linked_moby) != 0) linked_iface->unk_30(linked_moby);
            data->counter = 0x11;
        }
        if (((s32 (*)(s32 *))timer_tick)(&data->counter) != 0) {
            screen_fade_level = 2.0f;
            moby_set_state(moby, 6, -1);
            break;
        } else {
            f32 t = (1.0f - (f32)data->counter / 17.0f) * 1.1f;
            screen_fade_level = t;
            if (1.0f < t) screen_fade_level = 1.0f;
            vec_set_length(&camera_pos, &view_dir, -s * screen_fade_level * screen_fade_level);
        }
        vec_add_ab(&camera_pos, &camera_pos, &view_origin);
        camera_scripted_set_position(0, &camera_pos);
        break;
    }
    case 6:
        if (moby_state_entered(moby) != 0) {
            s32 a1 = data->unk_64;
            if (a1 != 0 && data->unk_68 != -1 && a1 != *(s32 *)data->mission->pvar) {
                progress_flags[data->unk_68 + (level_current << 4)] &= 0x7F;
                level_progress_flags_copy[data->unk_68] &= 0x7F;
            }
        }
        camera_end_current(0, 2);
        checkpoint_reached_003241A0(moby, data, &data->mission->bsphere);
        mission_hud_elements_create_003241A0(moby, data);
        moby_set_state(moby, 7, -1);
        break;
    case 7:
        if (challenge_terminal_is_finished(data->moby) != 0) {
            mission_end_003241A0(moby, data, linked_moby, linked_iface);
            break;
        }
        mission_challenge_start_003241A0(moby, data);
        mission_hud_update_003241A0(moby, data);
        if (linked_moby == 0 || linked_iface->unk_34(linked_moby) == 0) mission_camera_update_003241A0(moby, data);
        mission_voice_queue_update_003241A0(moby, data);
        break;
    case 8:
        if (moby_state_entered(moby) != 0) data->counter = 0x11;
        if (((s32 (*)(s32 *))timer_tick)(&data->counter) != 0) {
            screen_fade_level = 2.0f;
            moby_set_state(moby, 9, -1);
            break;
        }
        screen_fade_level = (1.0f - (f32)data->counter / 17.0f) * 1.1f;
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            if (linked_moby != 0) {
                linked_iface->unk_10(linked_moby, 0);
                linked_iface->unk_38(linked_moby, &hero, -100.0f);
            }
            data->counter = 0x19;
        }
        if (hero_move_to_status() == 0) linked_iface->unk_38(linked_moby, 0, -100.0f);
        if (((s32 (*)(s32 *))timer_tick)(&data->counter) != 0) {
            screen_fade_level = 0;
            moby_set_state(moby, 10, -1);
            break;
        }
        screen_fade_level = (f32)data->counter / 25.0f * 1.1f;
        break;
    case 10:
        if (moby_state_entered(moby) != 0) data->counter = 8;
        if (hero_move_to_status() == 0) linked_iface->unk_38(linked_moby, 0, -100.0f);
        if (((s32 (*)(s32 *))timer_tick)(&data->counter) != 0) {
            linked_iface->unk_38(linked_moby, &hero, -8.0f);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) data->counter = 0;
        if (game_mode_in_cutscene() != 0) goto clr;
        data->counter++;
        if (data->counter >= 2) {
            moby_set_state(moby, 1, -1);
        } else {
            screen_fade_level = 2.0f;
        }
        break;
    default:
        break;
    clr:
        data->counter = 0;
        break;
    }
    frame_draw_callback_add(mission_controller_draw, moby);
}
/* localdecomp:end func_L01_003241A0 */

/* localdecomp:start func_L01_00324E50 */
typedef struct {
    /* 0x00 */ u8 pad[0x58];
    /* 0x58 */ f32 weight;
} Weight_00324E50;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 *unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[12];
    /* 0x1C */ s32 moby_group_index;
    /* 0x20 */ u8 unk_20[16];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[12];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[16];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[20];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 unk_78[12];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
} Vars_00324E50;
extern u16 *moby_groups[];
extern s32 moby_group_total;
extern void enemy_pools_init(void *, S_324F38 *);
extern void mission_area_mobys_hide(s32, struct MissionAreaMobysHideData *);
extern s32 mission_controller_moby;
extern void mission_list_build(u8 *, struct MissionListBuildRecord *);
extern void moby_set_state(void *, s32, s32);
/* First-frame setup of the controller: builds the sorted mission list, picks the first
   selection, clears the run state and fills the enemy pools. If any moby of the pool group has a
   negative weight in its pvars, every member's weight is set to an equal share. */
void mission_controller_init(struct Moby *moby, struct MissionVars *data_bytes) {
    Vars_00324E50 *data = (Vars_00324E50 *)data_bytes;
    u16 *member;
    struct Moby *member_moby;   /* the group member, then its vars */
    s32 member_count, has_negative;
    f32 share;
    mission_list_build(moby, data);
    mission_controller_moby = (s32)moby;
    if (data->unk_40) {
        data->unk_08 = moby_array + ((*moby_groups[data->moby_group_index] & 0x7FFF) << 8);
    } else {
        data->unk_08 = 0;
    }
    data->unk_0C = -1;
    data->unk_5C = -1;
    data->unk_84 = -1;
    data->unk_30 = 0;
    data->unk_74 = 0;
    data->unk_54 = 0;
    data->unk_88 = 0;
    moby->update_dist = 0xFF;
    enemy_pools_init(moby, (S_324F38 *)data);
    mission_area_mobys_hide((s32)moby, data);
    if (data->unk_58) {
        has_negative = 0;
        member_count = 0;
        member = moby_groups[data->moby_group_index];
        while ((data->moby_group_index & 0xFF) != 0xFF && data->moby_group_index <= moby_group_total && member != 0 && ((s16)member[-1] >= 0 || member == moby_groups[data->moby_group_index])) {
            member_moby = (struct Moby *)(moby_array + ((*member & 0x7FFF) << 8));
            if (member_moby == 0) break;
            member_count++;
            member_moby = member_moby->pvar;
            if (((Weight_00324E50 *)member_moby)->weight < 0.0f) has_negative = 1;
            member++;
        }
        if (has_negative) {
            u16 *entry;
            share = 1.0f / (f32)member_count;
            entry = moby_groups[data->moby_group_index];
            while ((data->moby_group_index & 0xFF) != 0xFF && data->moby_group_index <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[data->moby_group_index])) {
                member_moby = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
                if (member_moby == 0) break;
                member_moby = member_moby->pvar;
                ((Weight_00324E50 *)member_moby)->weight = share;
                entry++;
            }
        }
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L01_00324E50 */

/* localdecomp:start func_L01_003250A8 */
extern struct MissionTable mission_table[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} MissionControllerUpdateEntry;


/* Returns the index of the mission table entry whose level is the current one and whose mission
   id equals *mission_id, or 0xFF when the table ends first. */
s32 mission_table_find(struct Mission2Vars *mission_id) {
    u8 *entry = (u8 *)mission_table;
    s32 i = 0;
    while (*(s32 *)entry > 0) {
        if (*(s32 *)entry == level_current && ((MissionControllerUpdateEntry *)entry)->unk_04 == mission_id->mission_id) {
            break;
        }
        entry += 56;
        i++;
    }
    return *(s32 *)entry < 0 ? 0xFF : i;
}
/* localdecomp:end func_L01_003250A8 */

/* localdecomp:start func_L01_00325110 */
typedef struct MissionVarsLocal {
    s32 mission_id;
    u8 pad4[0x4F];
    u8 table_index;
    u8 pad54[0x14];
    u8 *prev;
    u8 *next;
} MissionVars;
/* Counts the moby group at data +0x1C, clears each member's mission links, then builds a doubly
   linked list of them sorted by mission id, with its head at data +4. Each member also gets its
   mission table index. */
void mission_list_build(u8 *unused, struct MissionListBuildRecord *data) {
    struct Mission2Vars *mission;
    u16 *entry;
    u16 *clear_entry;
    struct Moby *moby;
    MissionVars *node;
    struct Moby *node_moby;
    s32 count;
    s32 group;
    MissionVars *neighbor;
    data->counter = 0;
    data->node_moby = 0;
    clear_entry = moby_groups[data->group];
    while (((u8)(group = data->group) != 255) &&
           moby_group_total >= group && clear_entry &&
           ((s16)clear_entry[-1] >= 0 || clear_entry == moby_groups[group])) {
        moby = moby_array + ((*clear_entry & 0x7FFF) << 8);
        if (!moby) break;
        mission = moby->pvar;
        mission->table_index = 255;
        mission->prev = 0;
        mission->next = 0;
        (data->counter)++;
        clear_entry++;
    }
    entry = moby_groups[data->group];
    count = 0;
    node_moby = 0;
    node = 0;
    while (((u8)(group = data->group) != 255) &&
           moby_group_total >= group && entry &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[group])) {
        moby = moby_array + ((*entry & 0x7FFF) << 8);
        if (!moby) break;
        mission = moby->pvar;
        mission->table_index = mission_table_find(mission);
        if (count == 0) {
            node_moby = moby;
            data->node_moby = node_moby;
            count = 1;
            node = node_moby->pvar;
        } else {
            while (mission->mission_id < node->mission_id && node->prev) {
                node_moby = node->prev;
                node = node_moby->pvar;
            }
            if (!node->prev && mission->mission_id < node->mission_id) {
                node->prev = moby;
                mission->next = node_moby;
                data->node_moby = moby;
            } else {
                while (node->mission_id < mission->mission_id && node->next) {
                    node_moby = node->next;
                    node = node_moby->pvar;
                }
                if (!node->next && node->mission_id < mission->mission_id) {
                    node->next = moby;
                    mission->prev = node_moby;
                } else if (mission->mission_id < node->mission_id) {
                    mission->prev = node->prev;
                    mission->next = node_moby;
                    if (node->prev) {
                        neighbor = ((struct Moby *)node->prev)->pvar;
                        neighbor->next = moby;
                    }
                    node->prev = moby;
                } else {
                    mission->prev = node_moby;
                    mission->next = node->next;
                    if (node->next) {
                        neighbor = ((struct Moby *)node->prev)->pvar;
                        neighbor->prev = moby;
                    }
                    node->next = moby;
                }
            }
            count++;
        }
        entry++;
    }
}
/* localdecomp:end func_L01_00325110 */

/* localdecomp:start func_L01_00325438 */

extern s32 class_vtable_get(s32, s32, s32);
extern s32 moby_pool_link(void *);
extern struct DamageRecord *moby_damage_record(void *);

/* Returns the enemy pool slot of the moby's class, setting up a new slot (class interface,
   health and three more bytes from its damage record) when the class has none. Returns -1 when
   all 16 slots are taken or the moby cannot be pooled. */
s32 enemy_pool_slot_for(void *controller, S_324F38 *pools, struct Moby *moby) {
    s32 slot;
    s32 iface;
    struct DamageRecord *damage;

    for (slot = 0; pools->unk_120[slot] != -1 && slot < 16; slot++) {
        if (moby->oclass == pools->unk_120[slot]) {
            return slot;
        }
    }
    if (slot == 16) {
        return -1;
    }
    iface = class_vtable_get(moby->oclass, 1, 28);
    pools->unk_160[slot] = iface;
    if (iface == 0 || moby_pool_link(moby) == 0) {
        return -1;
    }
    pools->unk_120[slot] = moby->oclass;
    damage = moby_damage_record(moby);
    if (damage != 0) {
        pools->unk_2E0[slot] = damage->max_health;
        pools->unk_300[slot][0] = damage->damage;
        pools->unk_300[slot][1] = damage->damage2;
        pools->unk_300[slot][2] = damage->damage3;
    } else {
        pools->unk_2E0[slot] = 0;
        pools->unk_300[slot][0] = 0;
        pools->unk_300[slot][1] = 0;
        pools->unk_300[slot][2] = 0;
    }
    return slot;
}
/* localdecomp:end func_L01_00325438 */

/* localdecomp:start func_L01_00325570 */
typedef struct {
    /* 0x000 */ u8 pad[0x120];
    /* 0x120 */ s32 ids[16];
    /* 0x160 */ s32 classes[16];
    /* 0x1A0 */ s32 heads[16];
    /* 0x1E0 */ s32 counts[16];
    /* 0x220 */ s32 totals[16];
    /* 0x260 */ s32 unk_260[16];
    /* 0x2A0 */ s32 unk_2A0[16];
} State_00325570;
/* Clears the 16 enemy pool slots, then walks the moby group at data +0x34 and pushes each
   poolable member onto its class slot's free list, counting it. */
void enemy_pools_init(void *controller, S_324F38 *data) {
    extern s32 enemy_pool_slot_for(void *, S_324F38 *, struct Moby *);
    State_00325570 *pools = (State_00325570 *)data;
    s32 i;
    s32 *heads = pools->heads;
    s32 *counts = pools->counts;
    s32 *totals = pools->totals;
    u16 *entry;
    struct Moby *moby;
    s32 link;
    for (i = 0; i < 16; i++) {
        pools->ids[i] = -1;
        pools->classes[i] = 0;
        pools->heads[i] = 0;
        pools->counts[i] = 0;
        pools->totals[i] = 0;
        pools->unk_260[i] = 0;
        pools->unk_2A0[i] = 0;
    }
    if (data->moby_group_index != -1) {
        for (entry = moby_groups[data->moby_group_index];
             (data->moby_group_index & 0xFF) != 0xFF &&
             data->moby_group_index <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[data->moby_group_index]); entry++) {
            moby = moby_array + ((*entry & 0x7FFF) << 8);
            if (moby == 0) break;
            i = enemy_pool_slot_for(controller, data, moby);
            if (i != -1) {
                link = moby_pool_link(moby);
                ((struct EnemyPoolsLink *)link)->moby = *(s32 *)((u8 *)heads + (i << 2));
                *(s32 *)((u8 *)heads + (i << 2)) = (s32)moby;
                *(s32 *)((u8 *)counts + (i << 2)) += 1;
                *(s32 *)((u8 *)totals + (i << 2)) += 1;
            }
        }
    }
}
/* localdecomp:end func_L01_00325570 */

/* localdecomp:start func_L01_00325708 */
extern u8 *moby_list_head;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 *moby;
} MissionControllerUpdateLink;

__asm__(".extern D_L01_001E0028, 4");
/* Walks all mobys and, for those that `moby_is_class_500_to_540` accepts and that are inside the controller's
   area with pvars +0xB0 clear, saves their position and rotation, links them into the list at
   data +0x6C and hides them. */
void mission_area_mobys_hide(s32 unused, struct MissionAreaMobysHideData *data) {
    extern s32 class_vtable_get(s32, s32, s32);
    extern s32 moby_is_class_500_to_540(void *);
    extern s32 point_in_shape_group(void *, s32);
    extern s32 moby_pool_link(void *);
    extern void moby_hide(M_326F30 *);
    struct Moby *moby;
    struct MissionAreaMobysHideVars *pvars;
    MissionControllerUpdateLink *link;
    data->moby = 0;
    if (class_vtable_get(500, 1, 28) != 0) {
        moby = moby_list_head;
        while (moby != 0) {
            if (moby_is_class_500_to_540(moby) != 0 && point_in_shape_group(&moby->position, data->zone) != 0) {
                pvars = moby->pvar;
                if (pvars->unk_B0 == 0) {
                    link = (u8 *)moby_pool_link(moby);
                    link->moby = data->moby;
                    data->moby = moby;
                    pvars = moby->pvar;
                    pvars->position = moby->position;
                    pvars->rotation = moby->rotation;
                    pvars->unk_B0 = -2;
                    pvars->unk_BE = 7;
                    moby_hide(moby);
                }
            }
            moby = moby->next;
        }
    }
}
/* localdecomp:end func_L01_00325708 */

/* localdecomp:start func_L01_003257E8 */
/* Returns the controller moby recorded by its update setup. */
s32 mission_controller_get(void) {
    return mission_controller_moby;
}
/* localdecomp:end func_L01_003257E8 */

/* localdecomp:start func_L01_003257F0 */
/* For every pool slot, calls `enemy_spawner_despawn_moby` on each live moby that the class's check says is
   not finished, then moves the finished ones back to the free list. Ends by calling
   `challenge_reset_rounds` on the active mission moby. */
void enemy_pools_update(void *controller, struct MissionRecord *data) {
    extern s32 moby_pool_link(void *);
    extern void enemy_spawner_despawn_moby(void *, void *);
    extern void enemy_pool_reclaim(s32 a0, EnemyPools *s, s32 i);
    extern void challenge_reset_rounds(void *);
    s32 i;
    s32 moby;
    struct EnemyPoolsLink *link;
    EnemyClassVtable *iface;
    EnemyPools *s = (EnemyPools *)data;
    for (i = 0; i < 16; i++) {
        s32 head = s->head[i];
        if (head != 0) {
            moby = head;
            iface = s->vt[i];
            do {
                link = moby_pool_link((void *)moby);
                if (iface->check(moby) == 0) {
                    enemy_spawner_despawn_moby(link->owner, (void *)moby);
                }
                moby = link->moby;
            } while (moby != 0);
            enemy_pool_reclaim((s32)controller, s, i);
        }
    }
    challenge_reset_rounds(data->terminal);
}
/* localdecomp:end func_L01_003257F0 */

/* localdecomp:start func_L01_003258E8 */
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
extern void mat3_from_euler_vu0(u8 *a0, u8 *a1);
extern void pool_moby_reset(s32 a0, struct Moby *a1, s32 a2);
extern void moby_update_bounds(struct Moby *a0);
/* Brings back every moby on the list at data +0x6C: restores its saved position and rotation,
   updates its matrix and bounds and resets its mode flags from its class. */
void mission_hidden_mobys_restore(s32 a0, struct MissionRecord *data) {
    struct Moby *moby;
    struct EnemyPoolsLink *link;
    struct MissionHiddenMobysRestoreVars *pvars;
    struct MobyClass *moby_class;
    if (class_vtable_get(500, 1, 28) != 0) {
        moby = data->moby;
        while (moby != 0) {
            link = (struct EnemyPoolsLink *)((u8 * (*)(u8 *a0))moby_pool_link)(moby);
            pvars = moby->pvar;
            moby->position = pvars->position;
            moby->rotation = pvars->rotation;
            mat3_from_euler_vu0(moby->matrix, &moby->rotation);
            pool_moby_reset(0, moby, 0);
            moby->mode_flags &= 0xFFBE;
            moby_class = moby->pclass;
            moby->mode_flags |= moby_class->mode_flags & 0x1000;
            moby->collision = moby_class->collision;
            moby_update_bounds(moby);
            moby = link->moby;
        }
    }
}
/* localdecomp:end func_L01_003258E8 */

/* localdecomp:start func_L01_003259A8 */
/*
 * Calls the class 500 interface function on every moby of the list at data +0x6C whose state is
 * not 7.
 */
void mission_hidden_mobys_call_handler(s32 a0, struct MissionRecord *data) {
    Vt003254A8 *iface;
    struct Moby *moby;
    struct EnemyPoolsLink *link;
    iface = ((Vt003254A8 * (*)(s32 a0, struct MissionRecord *data, s32 a2))class_vtable_get)(500, 1, 28);
    if (iface != 0) {
        moby = data->moby;
        while (moby != 0) {
            link = ((u8 * (*)(u8 *a0))moby_pool_link)(moby);
            if (moby->state != 7) {
                iface->fn(moby);
            }
            moby = link->moby;
        }
    }
}
/* localdecomp:end func_L01_003259A8 */

/* localdecomp:start func_L01_00325A40 */
extern s32 point_in_shape_group(void *, s32);

/* Tests whether the moby's position is inside the controller's area (shape group at data +0x24). */
void mission_area_contains_moby(struct Moby *moby) {
    struct MissionVars *data = ((struct MissionControllerMoby *)mission_controller_get())->pvar;

    point_in_shape_group(&moby->position, data->zone);
}
/* localdecomp:end func_L01_00325A40 */

/* localdecomp:start func_L01_00325A78 */
extern void weapon_objects_end();
extern void mission_area_contains_moby();

/* Passes the in-area test `mission_area_contains_moby` to `weapon_objects_end` as a callback. */
void mission_area_register_moby_test(void) {
    weapon_objects_end(mission_area_contains_moby, 0);
}
/* localdecomp:end func_L01_00325A78 */

/* localdecomp:start func_L01_00325AA0 */
/* Returns the index of the enemy pool slot that holds class id class_id, or 16 when none does. */
int enemy_pool_slot_index(char *pools, int class_id) {
    int i;
    for (i = 0; i < 16; i++) {
        if (class_id == ((int *)(pools + 288))[i]) {
            break;
        }
    }
    return i;
}
/* localdecomp:end func_L01_00325AA0 */

/* localdecomp:start func_L01_00325AD8 */

extern struct MissionTable mission_table_00325AD8[];
extern s32 challenge_current_index;
extern s32 challenge_start_ticks;
extern s32 D_001D4C38_sda;
__asm__(".extern D_001D4C38_sda, 4");

/*
 * If the running mission has a table entry whose word is non-zero, copies it to
 * `challenge_current_index` and stamps `challenge_start_ticks` with `play_time_ticks`.
 */
void mission_challenge_start(s32 a0, struct MissionVars *data) {
    s32 table_index = data->table_index;
    s32 value;

    if (table_index >= 0) {
        value = ((struct MissionTable *)((u8 *)mission_table_00325AD8 + table_index * 56))->unk_18;
        if (value != 0) {
            challenge_current_index = value;
            challenge_start_ticks = D_001D4C38_sda;
        }
    }
}
/* localdecomp:end func_L01_00325AD8 */

typedef struct {
    u8 pad0[0x24];
    s32 cuboid;        /* 0x24 */
    s32 spawn;         /* 0x28: its spawn point among `level_cuboids_l01`'s */
    u8 pad2C[4];
    u8 *moby;          /* 0x30: the checkpoint reached */
    u8 pad_34[0x2c];
    s32 unk_60;
    u8 pad_64[0x1c];
    u8 last_area;      /* 0x80 */
    u8 pad81[3];
    s32 unk_84;
    s32 unk_88;
    s32 unk_8C;
    s32 unk_90[16];
    u8 padD0[0x260];
    u8 unk_330[32];
} Save_00325F60;

/* localdecomp:start func_L01_00325B18 */
typedef struct {
    s32 level;
    u8 pad04[0x14];
    s32 index;
    u8 pad1C[4];
    s32 health;
    s32 maximum;
    u8 pad28[0x10];
} MissionTableEntry;
extern u16 challenge_base_kill_bolts[];
extern u16 challenge_kills_per_bolt_step[];
/* Called when a mission starts: records its table index at data +0x5C (-1 when it has none or
   has already been reached), computes the entry's two counters once, and writes them into
   `challenge_kills_per_bolt_step` and `challenge_base_kill_bolts`. */
void mission_challenge_bolts_setup(u8 *checkpoint, Save_00325F60 *data, struct Moby *moby) {
    extern s32 challenge_terminal_enemy_total(struct Moby *);
    s32 *words = (s32 *)data;
    struct Mission3Vars *mission = moby->pvar;
    MissionTableEntry *entry;
    if (mission->reached != 0) {
        words[23] = -1;
        return;
    }
    if (words[22] <= 0) {
        words[23] = -1;
        return;
    }
    if (mission->factor <= 0.0f) {
        words[23] = -1;
        return;
    }
    if (mission->gate == 0xFF) {
        words[23] = -1;
        return;
    }
    entry = (MissionTableEntry *)((u8 *)mission_table + mission->gate * 56);
    if (entry->level <= 0) {
        words[23] = -1;
        return;
    }
    words[23] = mission->gate;
    if (entry->health < 0 || entry->maximum < 0) {
        entry->health = challenge_terminal_enemy_total(moby);
        entry->maximum = (s32)((f32)words[22] * mission->factor / (f32)entry->health * 32.0f);
    }
    challenge_kills_per_bolt_step[entry->index] = entry->health;
    challenge_base_kill_bolts[entry->index] = entry->maximum;
}
/* localdecomp:end func_L01_00325B18 */

/* localdecomp:start func_L01_00325C40 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 node;
} MissionControllerUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 node;
} MissionControllerUpdateNode;


/* Returns 1 when moby the given one is already on the list at data +0x60. */
s32 mission_linked_list_contains(s32 a0, MissionControllerUpdateData *data, s32 moby) {
    s32 node = data->node;
    while (node) {
        if (node == moby) {
            return 1;
        }
        node = ((MissionControllerUpdateNode *)((u8 * (*)(s32 a0))((u8 * (*)(u8 *a0))moby_pool_link))(node))->node;
    }
    return 0;
}
/* localdecomp:end func_L01_00325C40 */

/* localdecomp:start func_L01_00325C88 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ s32 link;
} LinkedMemberVars;
typedef struct {
    /* 0x00 */ s32 next;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 group;
} SpawnChainVars;
extern s32 mission_linked_list_contains(s32, MissionControllerUpdateData *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} MissionControllerUpdateTargetLink;

/* Rebuilds the list at data +0x60: follows the mission's chain of spawn-group mobys, clears the
   links of the mobys their group members point at, then pushes each of those once. */
void mission_linked_list_build(u8 *checkpoint, Save_00325F60 *data, struct Moby *moby) {
    struct Mission3Vars *mission;
    struct Moby *chain_moby;
    SpawnChainVars *chain;
    u16 *entry;
    s32 member;   /* the group member; in the first pass then its link */

    data->unk_60 = 0;
    mission = moby->pvar;
    if (mission->moby_index == -1) {
        return;
    }
    chain_moby = (struct Moby *)(moby_array + (mission->moby_index << 8));
    while (chain_moby != 0 && chain_moby->oclass != 0x19E4) {
        chain = chain_moby->pvar;
        if (chain->group != -1) {
            entry = moby_groups[chain->group];
            while ((chain->group & 0xFF) != 0xFF && chain->group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[chain->group])) {
                member = (s32)(moby_array + ((*entry & 0x7FFF) << 8));
                if (member == 0) break;
                member = ((LinkedMemberVars *)((struct Moby *)member)->pvar)->link;
                if (member != -1) {
                    u8 *target_link = (u8 *)moby_pool_link(moby_array + (member << 8));
                    ((MissionControllerUpdateTargetLink *)target_link)->unk_04 = 0;
                }
                entry++;
            }
        }
        if (chain->next == -1) break;
        chain_moby = (struct Moby *)(moby_array + (chain->next << 8));
    }
    chain_moby = (struct Moby *)(moby_array + (mission->moby_index << 8));
    while (chain_moby != 0 && chain_moby->oclass != 0x19E4) {
        chain = (SpawnChainVars *)chain_moby->pvar;
        if (chain->group != -1) {
            u16 *entry2 = moby_groups[chain->group];
            while ((chain->group & 0xFF) != 0xFF && chain->group <= moby_group_total && entry2 != 0 && ((s16)entry2[-1] >= 0 || entry2 == moby_groups[chain->group])) {
                s32 link;
                member = (s32)(moby_array + ((*entry2 & 0x7FFF) << 8));
                if (member == 0) break;
                link = ((LinkedMemberVars *)((struct Moby *)member)->pvar)->link;
                if (link != -1) {
                    u8 *target = moby_array + (link << 8);
                    if (mission_linked_list_contains((s32)checkpoint, (u8 *)data, (s32)target) == 0) {
                        u8 *target_link = (u8 *)moby_pool_link(target);
                        ((MissionControllerUpdateTargetLink *)target_link)->unk_04 = data->unk_60;
                        *(u8 **)&data->unk_60 = target;
                    }
                }
                entry2++;
            }
        }
        if (chain->next == -1) break;
        chain_moby = (struct Moby *)(moby_array + (chain->next << 8));
    }
}
/* localdecomp:end func_L01_00325C88 */

/* localdecomp:start func_L01_00325F60 */


__asm__(".extern D_L01_001D67B4, 4");
__asm__(".extern D_L01_001D67C0, 4");
__asm__(".extern D_L01_001DCA14, 4");
extern s32 skill_point_15_kill_count;
extern s32 skill_point_21_kill_count;
extern s32 mission_last_checkpoint_id;
extern s32 area_deaths[][16];
extern StreamState sound_stream_state;
extern s32 checkpoint_saved_record[];
extern s32 help_checkpoint_refund(s32 area);
extern void mission_challenge_bolts_setup(u8 *checkpoint, Save_00325F60 *save, struct Moby *moby);
extern void objectives_refresh_all(void);
extern void mission_linked_list_build(u8 *checkpoint, Save_00325F60 *save, struct Moby *moby);
extern void challenge_terminal_activate(struct Moby *moby);
extern void checkpoint_save(u8 *pos, u8 *rotation);
extern void message_show(s32, s32, s32);

/*
 * Makes the checkpoint's area the hero's and, at one other than the last, takes
 * help_checkpoint_refund off that area's deaths (at least 0); then resets the level's state and
 * sets the respawn point.
 */
void checkpoint_reached(u8 *checkpoint, Save_00325F60 *save, struct Moby *moby)
{
    struct Mission3Vars *vars = moby->pvar;
    s32 i;
    struct CheckpointReachedGate *gate;
    u8 *spawn;
    StreamState *camera;

    if (level_current == 12) {
        skill_point_15_kill_count = 0;
    } else if (level_current == 18) {
        skill_point_21_kill_count = 0;
    }
    if (vars->reached == 0) {
        if (hero.area != checkpoint[0xB0]) {
            save->last_area = hero.area;
            hero.area = checkpoint[0xB0];
        }
        if (mission_last_checkpoint_id != vars->unk_00) {
            area_deaths[level_current][checkpoint[0xB0]] -= help_checkpoint_refund(checkpoint[0xB0]);
            if (area_deaths[level_current][checkpoint[0xB0]] < 0) {
                area_deaths[level_current][checkpoint[0xB0]] = 0;
            }
            mission_last_checkpoint_id = vars->unk_00;
        }
    }
    for (i = 0; i < 16; i++) {
        save->unk_90[i] = -1;
    }
    save->unk_84 = -1;
    save->unk_8C = 0;
    save->unk_88 = 0;
    camera = &sound_stream_state;
    if ((u32)(*(u16 *)&camera->channels[1].state - 6) >= 2) {
        camera->channels[1].state = 5;
    }
    if ((u32)(*(u16 *)&camera->channels[2].state - 6) >= 2) {
        camera->channels[2].state = 5;
    }
    for (i = 0; i < 32; i++) {
        save->unk_330[i] = 0xFF;
    }
    save->moby = moby;
    mission_challenge_bolts_setup(checkpoint, save, moby);
    gate = (u8 *)mission_table + vars->gate * 56;
    if (gate != 0) {
        switch (gate->state) {
        case 0:
            break;
        case 1:
            story_flags[gate->story_flag_index] = 1;
            objectives_refresh_all();
            break;
        }
    }
    mission_linked_list_build(checkpoint, save, moby);
    mission_hidden_mobys_restore((s32)checkpoint, (u8 *)save);
    challenge_terminal_activate(moby);
    if (checkpoint_saved_record[0] != 0 && point_in_shape_group(&checkpoint_saved_record[4], save->cuboid) != 0) {
        return;
    }
    spawn = level_cuboids_l01 + save->spawn * 128;
    checkpoint_save(spawn + 0x30, spawn + 0x70);
    message_show(0x25A, 0x5A, 0);
}
/* localdecomp:end func_L01_00325F60 */

/* localdecomp:start func_L01_003261E8 */
extern void mission_list_skip_completed(s32 x, O_329180 *o);
extern void mission_hud_elements_release(s32 a0, struct MissionRecord *a1);
extern void mission_hidden_mobys_call_handler(s32 a0, struct MissionRecord *a1);
extern void mission_area_register_moby_test(void);

extern void challenge_terminal_reset(void *);
extern void enemy_pools_update(void *, struct MissionRecord *);
extern s32 mission_hero_can_start(void *, struct MissionVars *);
extern void hero_change_state(s32, s32);
extern s32 hero_state[];
extern u8 hero_area[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ void *unk_28;
} MissionControllerUpdateLinkedIface;


/* Ends the running mission: cleans up the markers, pools and hidden mobys, then either returns
   to the mission menu (when the hero is in the area) or goes back to the waiting state, and
   clears the active mission. */
void mission_end(void *controller, struct MissionVars *data, void *linked_moby, MissionControllerUpdateLinkedIface *linked_iface) {
    struct MissionEndMission *mission;

    mission = ((struct Moby *)data->moby)->pvar;
    ((void (*)(void *, u8 *))mission_list_skip_completed)(controller, data);
    challenge_terminal_reset((void *)(struct Moby *)data->moby);
    ((void (*)(void *, u8 *))mission_hud_elements_release)(controller, data);
    enemy_pools_update(controller, data);
    ((void (*)(void *, u8 *))mission_hidden_mobys_call_handler)(controller, data);
    ((void (*)(void *, u8 *))mission_area_register_moby_test)(controller, data);
    if (data->unk_40 == 0 && mission_hero_can_start(controller, data) != 0) {
        hero_change_state(116, 1);
        moby_set_state(controller, 3, -1);
        screen_fade_level = 2.0f;
        if (linked_moby != 0) {
            (*(Func00325CE8Cb *)&linked_iface->unk_28)(linked_moby, data->unk_18, 0);
        }
    } else {
        if (mission->unk_30 == 0 || mission->unk_2C == 0.0f) {
            if (hero_state[0] != 176) {
                hero_change_state(0, 1);
            }
        }
        moby_set_state(controller, 1, -1);
    }
    data->moby = 0;
    if (mission->unk_30 == 0) {
        hero_area[0] = data->unk_80;
    }
}
/* localdecomp:end func_L01_003261E8 */

/* localdecomp:start func_L01_00326348 */


/* At most once a frame for slot i, moves every finished moby from the slot's live list back to
   its free list. */
void enemy_pool_reclaim(s32 controller, EnemyPools *pools, s32 slot)
{
    s32 prev;
    s32 moby;
    s32 next;
    EnemyPoolLink *link;
    EnemyClassVtable *iface;

    if (pools->head[slot] == 0) {
        return;
    }
    if (pools->stamp[slot] == frame_counter) {
        return;
    }
    pools->stamp[slot] = frame_counter;
    prev = 0;
    moby = pools->head[slot];
    iface = pools->vt[slot];
    while (moby != 0) {
        link = ((EnemyPoolLink * (*)(s32))((u8 * (*)(s32 controller))((u8 * (*)(u8 *controller))moby_pool_link)))(moby);
        next = link->next;
        if (iface->check(moby) != 0) {
            if (prev != 0) {
                ((EnemyPoolLink * (*)(s32))((u8 * (*)(s32 controller))((u8 * (*)(u8 *controller))moby_pool_link)))(prev)->next = next;
            } else {
                pools->head[slot] = next;
            }
            link->next = pools->free[slot];
            pools->free[slot] = moby;
            pools->count[slot]++;
            moby = next;
        } else {
            prev = moby;
            moby = next;
        }
    }
}
/* localdecomp:end func_L01_00326348 */

/* localdecomp:start func_L01_00326468 */

extern struct CameraTransform camera_transform[];
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);

/* Sets this frame's follow camera distance, height and look height for the running mission,
   unless the camera is in another mode or the hero is in the data +0x70 area. */
void mission_camera_update(void *controller, A_00325F68 *data) {
    struct CameraTransform *camera = &camera_transform[0];
    f32 blend;
    f32 gain;

    if (camera->object->unk_86 != 0) {
        return;
    }
    if (data->zone != -1 && point_in_shape_group(hero_position, data->zone) != 0) {
        return;
    }
    gain = 0.003f;
    camera_set_distance(0, 0, 8.0f, gain);
    camera_set_height(0, 4.0f, gain);
    if (camera->pitch < 0.15f) {
        blend = (camera->pitch - 0.15f) / -0.3f;
        if (blend > 1.0f) {
            blend = 1.0f;
        } else if (blend < 0.0f) {
            blend = 0.0f;
        }
        camera_set_look_height(0, 0, blend * -1.5f + 2.5f, 0.005f);
    } else {
        camera_set_look_height(0, 0, 2.5f, 0.005f);
    }
}
/* localdecomp:end func_L01_00326468 */

/* localdecomp:start func_L01_003265C8 */


extern HelpState help_state;
extern void timer_tick(s32 *);
extern s32 stream_voice_play_preloaded(void);
extern void stream_voice_request(s32, s32);

/* Runs the queue of up to 16 delayed lines (probably voice lines): counts their delays down,
   starts the next due one when the game is free to play it, and clears the queue flag when
   nothing is left. */
void mission_voice_queue_update(void *controller, MissionVoiceQueue *data) {
    s32 i;

    if (data->w136 == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (data->arr144[i] != -1) {
            timer_tick(&data->arr208[i]);
        }
    }
    if (data->w140 != 0) {
        if (sound_stream_state.channels[1].state != 0 || sound_stream_state.channels[2].state != 3 || sound_stream_state.channels[2].track >= 7000) {
            return;
        }
        stream_voice_play_preloaded();
        data->w140 = 0;
        data->w132 = -1;
    } else if (data->w132 != -1) {
        if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0
            && help_state.unk_00 == 0 && help_state.w36 == sound_stream_state.voice_request) {
            stream_voice_request((data->w132 & 0x3FFF) + 6000, 0);
            data->w140 = 1;
        }
    } else {
        data->w136 = 0;
        for (i = 0; i < 16; i++) {
            if (data->arr144[i] != -1) {
                data->w136 = 1;
                if (data->arr208[i] == 0) {
                    data->w132 = data->arr144[i];
                    data->arr144[i] = -1;
                    return;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_003265C8 */

/* localdecomp:start func_L01_00326770 */
/* Sets the current level's byte in the `story_flags` flags (levels 1, 4, 12, 18, 26 and 29 only)
   and calls `objectives_refresh_all`. */
void mission_level_story_flag_set(void) {
    extern void objectives_refresh_all(void);
    switch(level_current) {
    case 1:
        story_flags[0xCC]=1;
        objectives_refresh_all();
        break;
    case 4:
        story_flags[0xCD]=1;
        objectives_refresh_all();
        break;
    case 12:
        story_flags[0xCF]=1;
        objectives_refresh_all();
        break;
    case 18:
        story_flags[0xD1]=1;
        objectives_refresh_all();
        break;
    case 26:
        story_flags[0xD0]=1;
        objectives_refresh_all();
        break;
    case 29:
        story_flags[0xCE]=1;
        objectives_refresh_all();
        break;
    }
}
/* localdecomp:end func_L01_00326770 */

/* localdecomp:start func_L01_00326840 */
extern s32 hero_move_to_status(void);
/* Returns 1 when the hero is inside the controller's area, the word at `hero_position` +0x2544 is not
   0xB0 and no scripted hero move is in progress. */
s32 mission_hero_can_start(void *controller, struct MissionVars *data) {
    if (point_in_shape_group(hero_position, data->zone) != 0 && hero_position->state != 0xB0) {
        return hero_move_to_status() == 0;
    }
    return 0;
}
/* localdecomp:end func_L01_00326840 */

/* localdecomp:start func_L01_00326898 */
__asm__(".extern D_L01_001E001C, 16");
extern s32 mission_select_by_id(s32 a, MissionList *l, s32 key);
extern void moby_set_triggered(void *, s32);
/* Consumes the request in `story_flags` bytes 0xE5 and 0xE6 (level in the top bits, mission id in
   the low 11). If it names a mission of this level, follows its chain to the class 0x19E4 moby,
   activates that moby's target, sets the controller to state 11 and returns 1. */
s32 mission_request_consume(s32 controller, struct MissionVars *data) {
    s32 request = (story_flags[0xE5] << 8) + story_flags[0xE6];
    s32 mission_id;
    s32 level;
    s32 chain_index;
    struct Moby *moby;
    struct MissionRequestConsumeVars *pvars;
    story_flags[0xE5] = 0;
    story_flags[0xE6] = 0;
    mission_id = request & 0x7FF;
    level = (request >> 11) & 31;
    if (data->unk_40 != 0) return 0;
    if (level != level_current) return 0;
    if (!mission_select_by_id(controller, (MissionList *)data, mission_id)) return 0;
    chain_index = ((struct MissionHudElementsReleaseVars *)data->mission->pvar)->chain_index;
    if (chain_index == -1) return 0;
    moby = moby_array + (chain_index << 8);
    while (moby != 0) {
        if (moby->oclass == 0x19E4) break;
        pvars = moby->pvar;
        if (pvars->moby_index == -1) break;
        moby = moby_array + (pvars->moby_index << 8);
    }
    if (moby != 0 && moby->oclass == 0x19E4) {
        struct MissionRequestConsumeVars *target_vars = moby->pvar;
        s32 target = target_vars->target;
        if (target != -1) {
            struct Moby *result = moby_array + (target << 8);
            result->update_dist = 255;
            result->mode_flags &= 0xFFFD;
            moby_set_triggered(result, 1);
            moby_set_state((void *)controller, 11, -1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00326898 */

/* localdecomp:start func_L01_00326A10 */
/* Takes a moby of class class_id from its enemy pool, reclaiming finished ones if the free list
   is empty, moves it to the live list and returns it, or 0 when none is free. */
s32 enemy_pool_take(s32 class_id) {
    extern s32 mission_controller_get(void);
    extern int enemy_pool_slot_index(char *, int);
    extern void enemy_pool_reclaim(s32, EnemyPools *, s32);
    extern s32 moby_pool_link(void *);
    s32 controller = mission_controller_get();
    EnemyPools *pools = ((struct Moby *)controller)->pvar;
    s32 slot = enemy_pool_slot_index((char *)pools, class_id);
    s32 moby;
    EnemyPoolLink *link;
    if (pools->free[slot] == 0) {
        enemy_pool_reclaim(controller, pools, slot);
        if (pools->free[slot] == 0) {
            return 0;
        }
    }
    moby = pools->free[slot];
    link = (EnemyPoolLink *)moby_pool_link((void *)moby);
    pools->free[slot] = link->next;
    pools->count[slot]--;
    link->next = pools->head[slot];
    pools->head[slot] = moby;
    return moby;
}
/* localdecomp:end func_L01_00326A10 */

/* localdecomp:start func_L01_00326AF0 */
/* Writes the pooled class's health and three further bytes into the record at out, scaled by one
   of two factor pairs according to nanotech_amount_pick for class 5 mobys. Non-zero originals
   never scale down to 0. */
void enemy_pool_apply_stats(struct Moby *moby, struct EnemyPoolApplyRecord *out) {
    extern s32 mission_controller_get(void);
    extern int enemy_pool_slot_index(char *, int);
    extern s32 nanotech_amount_pick(s32);
    s32 controller = mission_controller_get();
    S_324F38 *data = ((struct Moby *)controller)->pvar;
    s32 slot = enemy_pool_slot_index((char *)data, moby->oclass);
    s16 health = (s16)data->unk_2E0[slot];
    u8 extra[3];
    struct MobyClass *moby_class = (struct MobyClass *)moby->pclass;
    extra[0] = data->unk_300[slot][0];
    extra[1] = data->unk_300[slot][1];
    extra[2] = data->unk_300[slot][2];
    if (moby_class != 0 && moby_class->kind == 5) {
        switch (nanotech_amount_pick(((struct Moby *)controller)->mission)) {
        case 2:
            health *= data->unk_110;
            extra[0] *= data->unk_118;
            extra[1] *= data->unk_118;
            extra[2] *= data->unk_118;
            break;
        case 1:
            health *= data->unk_114;
            extra[0] *= data->unk_11C;
            extra[1] *= data->unk_11C;
            extra[2] *= data->unk_11C;
            break;
        }
    }
    if ((s16)data->unk_2E0[slot] != 0 && health < 1) health = 1;
    if (data->unk_300[slot][0] != 0 && extra[0] == 0) extra[0] = 1;
    if (data->unk_300[slot][1] != 0 && extra[1] == 0) extra[1] = 1;
    if (data->unk_300[slot][2] != 0 && extra[2] == 0) extra[2] = 1;
    out->health = health;
    out->unk_14 = extra[0];
    out->unk_15 = extra[1];
    out->unk_16 = extra[2];
}
/* localdecomp:end func_L01_00326AF0 */

/* localdecomp:start func_L01_00326D78 */
/* Looks up the class interface (kind 1, size 28) of class class_id. */
void enemy_class_vtable_get(s32 class_id) {
    ((void (*)(s32, s32, s32))((Vt003254A8 * (*)(s32 class_id, s32 a1, s32 a2))class_vtable_get))(class_id, 1, 28);
}
/* localdecomp:end func_L01_00326D78 */

/* localdecomp:start func_L01_00326D98 */
/* Looks up the class interface (kind 1, size 28) of class 6476. */
void mission_class_interface_get(void) {
    ((void (*)(s32, s32, s32))((Vt003254A8 * (*)(s32 a0, s32 a1, s32 a2))class_vtable_get))(6476, 1, 28);
}
/* localdecomp:end func_L01_00326D98 */

LINKER_REMNANT("asm/levels", func_L01_00326DC0);

/* localdecomp:start func_L01_00326DD0 */
extern s32 mission_controller_get(void);
extern int enemy_pool_slot_index();
extern void enemy_pool_reclaim();

typedef struct {
    u8 pad0[0x220];
    s32 free_count[16];
} S_00326DD0;

/* Returns how many mobys of class class_id are free in its pool, reclaiming finished ones first
   when fewer than wanted are. */
s32 enemy_pool_free_count(s32 class_id, s32 wanted) {
    s32 controller;
    S_00326DD0 *pools;
    s32 slot;
    s32 free_count;

    controller = mission_controller_get();
    pools = ((struct Moby *)controller)->pvar;
    slot = enemy_pool_slot_index(pools, class_id);
    free_count = pools->free_count[slot];
    if (free_count < wanted) {
        enemy_pool_reclaim(controller, pools, slot);
        free_count = pools->free_count[slot];
    }
    return free_count;
}
/* localdecomp:end func_L01_00326DD0 */

/* localdecomp:start func_L01_00326E50 */
extern void progress_flag_set(s32);
extern s32 mission_select_by_id(s32, MissionList *, s32);

/* Marks a mission as completed: sets its progress flag, raises its completion byte (at most
   100), applies the first-time reward or follow-up, sets `story_flags`[0xBD] once every mission is
   done, and saves a checkpoint at the controller's spawn point. */
void mission_complete(struct Moby *mission_moby) {
    struct MissionCompleteRecord *mission = mission_moby->pvar;
    s32 controller = mission_controller_get();
    struct MissionVars *data = ((struct Moby *)controller)->pvar;
    struct MissionCompleteTableEntry *table_entry;
    s32 i;
    u8 *cuboid;
    if (mission->unk_44 != 0) return;
    if (mission->flag != -1) progress_flag_set(mission->flag);
    if (mission->mission_index == 255) return;
    table_entry = (struct MissionCompleteTableEntry *)&mission_table[mission->mission_index];
    if (table_entry->story_flag_index == 0) return;
    story_flags[table_entry->story_flag_index]++;
    if (story_flags[table_entry->story_flag_index] > 100) story_flags[table_entry->story_flag_index] = 100;
    if (story_flags[table_entry->story_flag_index] == 1) {
        switch (table_entry->state) {
        case 1:
            story_flags[0x71] = 255;
            story_flags[0x72] = -1;
            break;
        case 2:
            mission_select_by_id(controller, (MissionList *)data, table_entry->mission_id);
            break;
        }
    }
    if (table_entry->story_flag_index2 != 0) story_flags[table_entry->story_flag_index2] = 1;
    i = 0;
    if (*(s32 *)&mission_table[0] >= 0) {
        do {
            s32 done_flag = mission_table[i].story_flag_index;
            if (done_flag != 0 && done_flag != 47 && done_flag != 192) {
                if (story_flags[done_flag] == 0) break;
            }
            i++;
        } while (*(s32 *)&mission_table[i] >= 0);
    }
    if (*(s32 *)&mission_table[i] == -1) {
        story_flags[0xBD] = 1;
        /* `objectives_refresh_all` returns s32 (frontbin 39EED8.c); the file declares it void */
        ((s32 (*)(void))objectives_refresh_all)();
    }
    ((s32 (*)(void))objectives_refresh_all)();
    cuboid = level_cuboids_l01 + (data->cuboid_index2 << 7);
    checkpoint_save(cuboid + 48, cuboid + 112);
}
/* localdecomp:end func_L01_00326E50 */

/* localdecomp:start func_L01_00327038 */
/* Trigger that queues up to four delayed lines on the controller, skipping those whose progress
   flag is set or whose watched moby is finished. With its reset byte set it first empties the
   queue. Delays are in seconds, at 50 frames each. */
void mission_voice_queue_add(struct Moby *trigger)
{
    extern s32 mission_controller_get(void);
    extern s32 enemy_spawner_counts_for_win(struct Moby *);
    extern f32 enemy_spawner_kill_progress(struct Moby *, s32, s32, s32, s32);
    extern s32 enemy_spawner_is_mark_objective(struct Moby *);
    extern s32 enemy_spawner_all_marked(struct Moby *, s32);
    struct Moby *controller = (struct Moby *)mission_controller_get();
    MissionVoiceTriggerVars *trigger_data = trigger->pvar;
    MissionVoiceQueue *data = controller->pvar;
    s32 i, j;
    StreamState *camera;
    struct Moby *watched;
    if (trigger_data->reset) {
        for (j = 15; j >= 0; j--) data->arr144[j] = -1;
        data->w132 = -1;
        data->w140 = 0;
        data->w136 = 0;
        camera = &sound_stream_state;
        if ((u32)(*(u16 *)&camera->channels[1].state - 6) >= 2) camera->channels[1].state = 5;
        if ((u32)(*(u16 *)&camera->channels[2].state - 6) >= 2) camera->channels[2].state = 5;
    }
    for (i = 0; i < 4; i++) {
        if (trigger_data->ids[i] == -1) continue;
        if (trigger_data->flags[i] != -1 && (progress_flags[trigger_data->flags[i] + (level_current << 4)] & 0x80)) continue;
        if (trigger_data->mobys[i] != -1) {
            watched = moby_array + (trigger_data->mobys[i] << 8);
            if (watched->oclass == 0x19E5) {
                if (enemy_spawner_counts_for_win(watched)) {
                    if (enemy_spawner_kill_progress(watched, 0, 0, 0, 0) == 1.0f) continue;
                } else if (enemy_spawner_is_mark_objective(watched)) {
                    if (enemy_spawner_all_marked(watched, 0)) continue;
                }
            } else if (watched == 0 || watched->state == 0xFE || watched->state == 0xFD) continue;
        }
        for (j = 0; j < 16; j++) {
            if (data->arr144[j] == -1) {
                data->arr144[j] = trigger_data->ids[i];
                data->arr208[j] = trigger_data->times[i] * 50;
                break;
            }
        }
        data->w136 = 1;
    }
}
/* localdecomp:end func_L01_00327038 */

/* localdecomp:start func_L01_003272A8 */
extern s32 moby_group_is_empty(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x330];
    /* 0x330 */ u8 unk_330;
} MissionControllerUpdateIndex;


/* Returns the controller's byte index of the table at data +0x330, first resetting it to 0xFF if
   `moby_group_is_empty` reports it as gone. */
u8 mission_group_slot_get(s32 index) {
    u8 *table = ((struct MissionControllerMoby *)mission_controller_get())->pvar + 0x330;
    u8 *entry = table + index;
    if (moby_group_is_empty(*entry) != 0) {
        *entry = 0xFF;
    }
    return *entry;
}
/* localdecomp:end func_L01_003272A8 */

/* localdecomp:start func_L01_003272F0 */
/* Stores value as byte index of the controller's table at data +0x330. */
void mission_group_slot_set(s32 index, u8 value) {
    ((MissionControllerUpdateIndex *)((s32)((struct MissionControllerMoby *)mission_controller_get())->pvar + index))->unk_330 = value;
}
/* localdecomp:end func_L01_003272F0 */

/* localdecomp:start func_L01_00327330 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ u8 *moby_class;
} MissionControllerUpdateHead;


/* Returns 1 while any live moby of a class of type 5 (probably an enemy) is still not finished. */
s32 enemy_pools_any_alive(void) {
    EnemyPools *pools;
    s32 slot;
    s32 moby;
    s32 head;
    u8 *moby_class;
    EnemyClassVtable *iface;

    pools = ((struct MissionControllerMoby *)mission_controller_get())->pvar;
    for (slot = 0; slot < 16; slot++) {
        head = pools->head[slot];
        if (head == 0) {
            continue;
        }
        moby = head;
        moby_class = ((MissionControllerUpdateHead *)head)->moby_class;
        if (moby_class == 0) {
            continue;
        }
        if (moby_class[70] != 5) {
            continue;
        }
        iface = pools->vt[slot];
        do {
            if (iface->check(moby) == 0) {
                return 1;
            }
            moby = ((EnemyPoolLink *)moby_pool_link(moby))->next;
        } while (moby != 0);
    }
    return 0;
}
/* localdecomp:end func_L01_00327330 */

/* localdecomp:start func_L01_003273E8 */

/* Returns the byte (the area) of the controller moby. */
s32 mission_controller_area_get(void) {
    return ((struct MissionControllerMoby *)mission_controller_get())->mission;
}
/* localdecomp:end func_L01_003273E8 */

/* localdecomp:start func_L01_00327408 */

/* Returns the word of the controller's data. */
s32 mission_data_value_get(void) {
    return ((struct EnemyPoolMobyChallengeCheckRecord *)((struct MissionControllerMoby *)mission_controller_get())->pvar)->unk_40;
}
/* localdecomp:end func_L01_00327408 */

/* localdecomp:start func_L01_00327430 */
extern void moby_sounds_stop(M_326F30 *, s32);
/*
 * Hides a moby: state 253 and mode flag 2; if it has collision or class data, also clears +0x98,
 * changes more mode flags and stops its sounds.
 */
void moby_hide(struct Moby *moby) {
    moby->state = 253;
    moby->mode_flags |= 2;
    if ((s32)moby->pclass != 0) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    }
}
/* localdecomp:end func_L01_00327430 */

/* localdecomp:start func_L01_00327480 */
extern void enemy_spawner_on_death(void *, void *);
/* Calls `enemy_spawner_on_death` on the pool link's owner for the given moby, if it has one. */
void enemy_pool_moby_on_death(struct Moby *moby) {
    struct EnemyPoolsLink *link = (struct EnemyPoolsLink *)moby_pool_link(moby);
    void *owner = link->owner;

    if (owner != 0) {
        enemy_spawner_on_death(owner, moby);
    }
}
/* localdecomp:end func_L01_00327480 */

/* localdecomp:start func_L01_003274B8 */
extern void enemy_spawner_set_mark(u8 *, struct Moby *, s32);

/* Calls `enemy_spawner_set_mark` with a1 on the pool link's owner for the given moby, if it has one. */
void enemy_pool_moby_set_mark(struct Moby *moby, s32 a1) {
    u8 *owner = *(u8 **)&((struct Moby *)((u8 * (*)(void *))moby_pool_link)(moby))->bsphere.z;
    if (owner != 0) {
        enemy_spawner_set_mark(owner, moby, a1);
    }
}
/* localdecomp:end func_L01_003274B8 */

/* localdecomp:start func_L01_00327500 */
extern void enemy_spawner_forget_moby(u8 *, struct Moby *);

/* Calls `enemy_spawner_forget_moby` on the pool link's owner for the given moby. */
void enemy_pool_moby_forget(struct Moby *moby) {
    struct EnemyPoolsLink *link = (struct EnemyPoolsLink *)((u8 * (*)(void *))moby_pool_link)(moby);
    enemy_spawner_forget_moby(link->owner, moby);
}
/* localdecomp:end func_L01_00327500 */

/* localdecomp:start func_L01_00327530 */
extern void enemy_spawner_despawn_moby(void *, void *);

/* Calls `enemy_spawner_despawn_moby` on the pool link's owner for the given moby. */
void enemy_pool_moby_despawn(struct Moby *moby) {
    enemy_spawner_despawn_moby(*(void **)&((struct Moby *)((u8 * (*)(void *))moby_pool_link)(moby))->bsphere.z, moby);
}
/* localdecomp:end func_L01_00327530 */

/* localdecomp:start func_L01_00327560 */
extern void level_chunk_load(s32, s32);

/* Loads level the given chunk, or the chunk stored in the first word of the controller's data
   when chunk is negative. */
void mission_chunk_load(s32 chunk) {
    s32 *data = ((struct MissionControllerMoby *)mission_controller_get())->pvar;

    if (chunk < 0) {
        level_chunk_load(*data, 0);
    } else {
        level_chunk_load(chunk, 0);
    }
}
/* localdecomp:end func_L01_00327560 */

/* localdecomp:start func_L01_003275B0 */
/* Runs the enemy pool update on the controller. */
void enemy_pools_update_current(void) {
    struct Moby *controller = (struct Moby *)mission_controller_get();

    enemy_pools_update(controller, controller->pvar);
}
/* localdecomp:end func_L01_003275B0 */

/* localdecomp:start func_L01_003275D8 */
/* Returns 1 when the controller has a linked moby (index at data +0x14). */
s32 mission_has_linked_moby(void) {
    struct Moby *controller = (struct Moby *)mission_controller_get();
    return ((struct MissionAreaContainsHeroVars *)controller->pvar)->unk_14 != -1;
}
/* localdecomp:end func_L01_003275D8 */

/* localdecomp:start func_L01_00327608 */

/* Returns the linked class 0x1ADD moby's interface function +0x20 result, or -1 without a linked
   moby. */
s32 mission_linked_value_get(void) {
    struct MissionVars *data = ((struct MissionControllerMoby *)((u8 * (*)(void))mission_controller_get)())->pvar;

    if (data->linked_index == -1) {
        return -1;
    }
    {
        Vt_00327608 *iface = ((Vt_00327608 * (*)(s32, s32, s32))class_vtable_get)(0x1ADD, 0, 0x68);
        return iface->fn20(moby_array + (data->linked_index << 8));
    }
}
/* localdecomp:end func_L01_00327608 */

/* localdecomp:start func_L01_00327678 */


/* Calls interface function +0x28 of the linked moby with value (-2 means the default at data
   +0x18) and a1. */
void mission_linked_value_set(s32 value, s32 a1) {
    Obj_00327678 *controller = (Obj_00327678 *)mission_controller_get();
    Vars_00327678 *data = controller->vars;
    Iface_00327678 *iface;

    if (data->index != -1) {
        iface = (Iface_00327678 *)((s32 (*)(s32, s32, s32))class_vtable_get)(0x1ADD, 0, 0x68);
        if (value == -2) {
            iface->fn((*(s32 *)&moby_array) + (data->index << 8), data->unk_18, a1);
        } else {
            iface->fn((*(s32 *)&moby_array) + (data->index << 8), value, a1);
        }
    }
}
/* localdecomp:end func_L01_00327678 */

/* localdecomp:start func_L01_00327728 */
typedef struct Fn_00327728 {
    u8 pad0[0x10];
    void (*unk_10)(u8 *, s32, u8 *);
} Fn_00327728;
__asm__(".extern D_L01_001E001C, 16");

/* Calls interface function +0x10 of the linked moby with value and the moby table base. */
void mission_link_call_10(s32 value) {
    struct Moby *controller = (struct Moby *)mission_controller_get();
    struct MissionVars *data = controller->pvar;
    Fn_00327728 *iface;

    if (data->linked_index != -1) {
        iface = ((Fn_00327728 * (*)(s32, s32, s32))class_vtable_get)(0x1ADD, 0, 0x68);
        iface->unk_10(moby_array + (data->linked_index << 8), value, moby_array);
    }
}
/* localdecomp:end func_L01_00327728 */

/* localdecomp:start func_L01_00327798 */

typedef struct {
    u8 unk_00[0x38];
    void (*fn)(s32, s32, f32);
} Iface_00327798;

/* Calls interface function +0x38 of the linked moby with value and amount. */
void mission_link_call_38(s32 value, f32 amount) {
    Obj_00327A78 *controller = (Obj_00327A78 *)mission_controller_get();
    Vars_00327A78 *data = controller->vars;
    Iface_00327798 *iface;

    if (data->index != -1) {
        iface = (Iface_00327798 *)((s32 (*)(s32, s32, s32))class_vtable_get)(0x1ADD, 0, 0x68);
        iface->fn((*(s32 *)&moby_array) + (data->index << 8), value, amount);
    }
}
/* localdecomp:end func_L01_00327798 */

/* localdecomp:start func_L01_00327818 */
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ s32 (*first)(u8 *);
    /* 0x24 */ s32 (*second)(u8 *);
} Table_00327818;
/* Tests the linked moby's current value (interface +0x20, falling back to +0x24) against wanted;
   -2 means the default at data +0x18 and -3 is always false. Returns -1 without a linked moby. */
s32 mission_linked_value_is(s32 wanted) {
    extern s32 mission_controller_get(void);
    extern s32 class_vtable_get(s32, s32, s32);
    struct MissionLinkedValueIsData *data;
    Table_00327818 *iface;
    s32 value;
    if (wanted == -3) return 0;
    data = ((struct MissionControllerMoby *)mission_controller_get())->pvar;
    if (data->moby_index == -1) return -1;
    iface = (Table_00327818 *)class_vtable_get(0x1ADD, 0, 0x68);
    value = iface->first(moby_array + (data->moby_index << 8));
    if (value == -1 && wanted != -1) {
        value = iface->second(moby_array + (data->moby_index << 8));
    }
    if (wanted == -2) return value == data->unk_18;
    return value == wanted;
}
/* localdecomp:end func_L01_00327818 */

/* localdecomp:start func_L01_003278F8 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} MissionControllerUpdateIface;


/* Returns the linked moby's interface function +0x3C result, or 0 without a linked moby. */
s32 mission_link_call_3c(void) {
    struct MissionVars *data = ((struct MissionControllerMoby *)mission_controller_get())->pvar;
    MissionControllerUpdateIface *iface;
    s32 base;

    if (data->linked_index == -1) {
        return 0;
    }
    iface = (u8 *)class_vtable_get(0x1ADD, 0, 0x68);
    base = (s32)moby_array;
    return ((s32 (*)(s32))(iface->unk_3C))(
        base + (data->linked_index << 8));
}
/* localdecomp:end func_L01_003278F8 */

/* localdecomp:start func_L01_00327968 */

/* Returns the linked moby's interface function +0x40 result, or 1 without a linked moby. */
s32 mission_link_call_40(void) {
    struct MissionVars *data = ((struct MissionControllerMoby *)((u8 * (*)(void))mission_controller_get)())->pvar;
    Vt_00327968 *iface;

    if (data->linked_index == -1) {
        return 1;
    }
    iface = ((Vt_00327968 * (*)(s32, s32, s32))class_vtable_get)(6877, 0, 104);
    return iface->fn40(moby_array + (data->linked_index << 8));
}
/* localdecomp:end func_L01_00327968 */

/* localdecomp:start func_L01_003279D8 */

/* Passes value (-2 means the default at data +0x18) to the linked moby's interface function
   +0x44 and returns the result, or 0 without a linked moby. */
s32 mission_link_call_44(s32 value) {
    O_003279D8 *controller = ((O_003279D8 * (*)(s32))mission_controller_get)(value);
    V_003279D8 *data = controller->vars;
    I_003279D8 *iface;

    if (data->index == -1) {
        return 0;
    }
    iface = (I_003279D8 *)class_vtable_get(6877, 0, 104);
    if (value == -2) {
        return iface->fn44((s32)(moby_array + (data->index << 8)), data->unk_18);
    }
    return iface->fn44((s32)(moby_array + (data->index << 8)), value);
}
/* localdecomp:end func_L01_003279D8 */

/* localdecomp:start func_L01_00327A78 */

/* Returns the linked moby's interface function +0x48 result, or 1 without a linked moby. */
s32 mission_link_call_48(void) {
    Vars_00327A78 *data = ((Obj_00327A78 *)mission_controller_get())->vars;
    Iface_00327A78 *iface;

    if (data->index == -1) {
        return 1;
    }
    iface = (Iface_00327A78 *)class_vtable_get(6877, 0, 104);
    return iface->fn48((s32)(moby_array + (data->index << 8)));
}
/* localdecomp:end func_L01_00327A78 */

/* localdecomp:start func_L01_00327AE8 */


/* Calls interface function +0x60 of the linked moby, then +0x58 as well when also_second is
   non-zero. */
void mission_link_call_60(int also_second) {
    Vars *data = ((Obj * (*)(int))((u8 * (*)(void *))mission_controller_get))(also_second)->vars;
    Iface *iface;

    if (data->index != -1) {
        iface = ((Iface * (*)(int, int, int))class_vtable_get)(6877, 0, 104);
        iface->fn96((*(int *)&moby_array) + data->index * 256);
        if (also_second != 0) {
            iface->fn88((*(int *)&moby_array) + data->index * 256);
        }
    }
}
/* localdecomp:end func_L01_00327AE8 */

/* localdecomp:start func_L01_00327B78 */
extern s32 challenge_member_check(s32, s32);

/* For a pooled moby passed in the first argument register, while a mission is active, returns
   `challenge_member_check`(owner, 1) for the pool link's owner; otherwise 0. */
s32 enemy_pool_moby_challenge_check(void) {
    struct EnemyPoolsLink *link = (struct EnemyPoolsLink *)((u8 * (*)(void))moby_pool_link)();

    if (link == 0) return 0;
    if (((struct EnemyPoolMobyChallengeCheckRecord *)((struct MissionControllerMoby *)((u8 * (*)(void))mission_controller_get)())->pvar)->unk_30 == 0) return 0;
    return challenge_member_check((s32)(link)->owner, 1);
}
/* localdecomp:end func_L01_00327B78 */

/* localdecomp:start func_L01_00327BD8 */
/* Tests whether the hero's position is inside the controller's area. */
void mission_area_contains_hero(void) {
    struct Moby *controller = (struct Moby *)((char * (*)(void))mission_controller_get)();
    ((void (*)(void *, s32))point_in_shape_group)(((char *)&hero_position), ((struct MissionAreaContainsHeroVars *)controller->pvar)->unk_24);
}
/* localdecomp:end func_L01_00327BD8 */

/* localdecomp:start func_L01_00327C08 */
/* Tests whether the point is inside the controller's area. */
void mission_area_contains_point(u8 *point) {
    struct Moby *controller = (struct Moby *)((u8 * (*)(void *))mission_controller_get)(point);
    ((void (*)(void *, s32))point_in_shape_group)(point, ((struct MissionAreaContainsHeroVars *)controller->pvar)->unk_24);
}
/* localdecomp:end func_L01_00327C08 */

/* localdecomp:start func_L01_00327C40 */
extern s32 mission_menu_option_pressed(struct Moby *, struct MissionMenuVars *);
extern s32 mission_menu_confirm_pressed(struct Moby *a0, struct MissionMenuVars *a1);
extern void level_sound_play(s32, s32, s32);

/* Handles the mission menu buttons: the linked-moby option switches the controller to state 8,
   starting the mission to state 5. Returns 1 when either was chosen. */
s32 mission_menu_input(void) {
    struct Moby *controller = (struct Moby *)mission_controller_get();
    struct MissionMenuVars *data = controller->pvar;
    if (mission_menu_option_pressed(controller, data) != 0) {
        level_sound_play(0x14, 0, 0);
        moby_set_state(controller, 8, -1);
        return 1;
    }
    if (mission_menu_confirm_pressed(controller, data) != 0) {
        moby_set_state(controller, 5, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00327C40 */

/* localdecomp:start func_L01_00327CD0 */
extern s32 mission_is_unlocked(u8 *);

/* Returns the number of unlocked missions in the list. */
s32 mission_count_unlocked(void) {
    s32 count = 0;
    struct Mission2Vars *mission = (struct Mission2Vars *)((struct EnemyPoolMobyChallengeCheckRecord *)((struct MissionControllerMoby *)((u8 * (*)(void))mission_controller_get)())->pvar)->mission;

    while (mission) {
        struct MissionMenuVars2 *pvars = (struct MissionMenuVars2 *)mission->prev;
        if (mission_is_unlocked((u8 *)mission)) count++;
        mission = pvars->mission;
    }
    return count;
}
/* localdecomp:end func_L01_00327CD0 */

/* localdecomp:start func_L01_00327D30 */
extern s32 mission_second_objective_open(u8 *);
extern s32 *list_widget_get(s32);
extern char *list_widget_cell(s32 *, s32, s32);
extern void list_widget_set_row_state(s32 *, s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern char mission_menu_name_format[];
extern char mission_menu_unknown_text[];

/* Fills the mission menu rows with each unlocked mission's name (text at pvars +0x1C) and an
   icon that marks those `mission_second_objective_open` accepts. */
void mission_menu_fill_list(void) {
    struct Mission2Vars *mission;
    struct MissionMenuVars2 *pvars;
    s32 row;
    char *text;

    row = 0;
    mission = (struct Mission2Vars *)((struct EnemyPoolMobyChallengeCheckRecord *)((struct MissionControllerMoby *)((u8 * (*)(void))mission_controller_get)())->pvar)->mission;
    while (mission != 0) {
        pvars = mission->prev;
        if (mission_is_unlocked((u8 *)mission) == 0) {
            mission = pvars->mission;
            continue;
        }
        if (pvars->unk_1C != 0) {
            text = list_widget_cell(list_widget_get(0), 0, row);
            libc_sprintf(text, mission_menu_name_format, text_get(pvars->unk_1C));
        } else {
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), mission_menu_unknown_text);
        }
        if (mission_second_objective_open((u8 *)mission) != 0) {
            list_widget_set_row_state(list_widget_get(0), row, 4);
        } else {
            list_widget_set_row_state(list_widget_get(0), row, 0);
        }
        mission = pvars->mission;
        row++;
    }
}
/* localdecomp:end func_L01_00327D30 */

/* localdecomp:start func_L01_00327E70 */
/* Returns the position of the selected mission among the unlocked ones, or 0 when it is not
   found. */
s32 mission_selected_row(void) {
    s32 row = 0;
    struct MissionSelectedRowData *data = ((struct MissionControllerMoby *)((u8 * (*)(void))mission_controller_get)())->pvar;
    struct Mission2Vars *mission = (struct Mission2Vars *)data->mission;
    while (mission) {
        struct MissionVars2 *pvars = mission->prev;
        if (!mission_is_unlocked((u8 *)mission)) {
            mission = pvars->mission;
        } else {
            if (mission == data->unk_08) {
                return row;
            }
            mission = pvars->mission;
            row++;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00327E70 */

/* localdecomp:start func_L01_00327F00 */
typedef struct {
    /* 0x00 */ u8 pad[0x18];
    /* 0x18 */ s32 (*first)(u8 *);
    /* 0x1C */ s32 (*second)(u8 *);
} I_00327F00;
extern char mission_menu_unknown_text[], mission_menu_empty_text[], mission_menu_reward_format[];
extern char mission_menu_reward_text[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1860, 4");
/* Selects the mission on the highlighted menu row and updates the details panel: picture, texts,
   reward and the button for the linked moby or level. */
void mission_menu_update_details(void) {
    extern s32 mission_controller_get(void);
    extern s32 *list_widget_get(s32);
    extern s32 list_widget_selected_row(s32 *);
    extern s32 mission_is_unlocked(u8 *);
    extern s32 gui_element_set_sprite(s32, s32);
    extern char *text_get(s32);
    extern s32 gui_element_set_text(s32, char *);
    extern void gui_element_set_flags(s32, s32, s32);
    extern s32 mission_reward(u8 *);
    extern s32 libc_sprintf(char *, char *, ...);
    extern s32 class_vtable_get(s32, s32, s32);
    struct MissionMenuUpdateRecord *data;
    struct Mission2Vars *mission;
    struct MissionMenuVars2 *pvars;
    s32 row=0;
    s32 highlighted;
    I_00327F00 *iface;
    data=((struct MissionControllerMoby *)mission_controller_get())->pvar;
    highlighted=list_widget_selected_row(list_widget_get(0));
    mission=data->mission_4;
    while(mission) {
        if(mission_is_unlocked((u8 *)mission)) {
            if(row==highlighted)break;
            row++;
        }
        mission=mission->prev;
        mission=mission->next;
    }
    data->mission_8=mission;
    if(mission) {
        pvars=mission->prev;
        gui_element_set_sprite(0x1A0014,pvars->sprite);
        if(pvars->unk_1C) {
            gui_element_set_text(0x1A0010,text_get(pvars->unk_20));
            if(pvars->unk_30)gui_element_set_text(0x1A000F,0);
            else gui_element_set_text(0x1A000F,text_get(0xCA8));
        } else {
            gui_element_set_text(0x1A000F,mission_menu_empty_text);
            gui_element_set_text(0x1A0010,mission_menu_unknown_text);
        }
#ifdef VERSION_KR
        if(pvars->unk_24)
            gui_element_set_text(0x1A0011,text_get(pvars->unk_24));
        else if(pvars->unk_1C==0xC8B)
            gui_element_set_text(0x1A0011,text_get(0xC8B));
#else
        if(pvars->unk_24)
            gui_element_set_text(0x1A0011,text_get(pvars->unk_24));
#endif
        else gui_element_set_text(0x1A0011,0);
        if(pvars->unk_54) {
            gui_element_set_flags(0x1A0015,1,1);
            gui_element_set_flags(0x1A0017,1,1);
            libc_sprintf(mission_menu_reward_text,mission_menu_reward_format,mission_reward(data->mission_8));
            gui_element_set_text(0x1A0016,mission_menu_reward_text);
        } else {
            gui_element_set_flags(0x1A0015,1,0);
            gui_element_set_flags(0x1A0017,1,0);
            gui_element_set_text(0x1A0016,0);
        }
    } else {
        gui_element_set_text(0x1A000F,0);
        gui_element_set_text(0x1A0011,0);
        gui_element_set_flags(0x1A0015,1,0);
        gui_element_set_flags(0x1A0017,1,0);
        gui_element_set_text(0x1A0016,0);
    }
    if(level_current==12 || level_current==18) {
        gui_element_set_flags(0x1A0008,1,1);
        gui_element_set_text(0x1A0008,text_get(0x100));
    } else if(level_current==20 || level_current==26 || level_current==29) {
        gui_element_set_flags(0x1A0008,1,0);
    } else if(data->moby_index!=-1) {
        struct Moby *moby=moby_array+(data->moby_index<<8);
        iface=(I_00327F00 *)class_vtable_get(0x1ADD,0,0x68);
        if(iface->first(moby) || iface->second(moby)) {
            gui_element_set_flags(0x1A0008,1,1);
            gui_element_set_text(0x1A0008,text_get(0x177));
        } else gui_element_set_flags(0x1A0008,1,0);
    } else gui_element_set_flags(0x1A0008,1,0);
}
/* localdecomp:end func_L01_00327F00 */

/* localdecomp:start func_L01_00328248 */

/* Selects the mission with mission_id. */
void mission_controller_select(s32 mission_id) {
    s32 controller = mission_controller_get();
    mission_select_by_id(controller, ((struct Moby *)controller)->pvar, mission_id);
}
/* localdecomp:end func_L01_00328248 */

/* localdecomp:start func_L01_00328280 */
extern f32 mission_hud_x;
extern f32 mission_hud_y;
extern f32 mission_hud_width;
extern f32 mission_hud_height;
__asm__(".extern D_L01_001DCA34, 4");
__asm__(".extern D_L01_001DCA38, 4");
__asm__(".extern D_L01_001DCA3C, 4");
__asm__(".extern D_L01_001DCA40, 4");
extern void moby_empty_update_20(s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 hud_gui_movie_block_get(void);
extern s32 gui_element_set_flags_l01(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);

/* When the active mission's pvars +0x30 is 0, creates three overlapping GUI elements (0x30001 to
   0x30003) with their sprites, place, colors and size, and attaches them to group 0x30000 in
   slot 21. */
void mission_hud_elements_create(s32 unused, struct MissionVars *data) {
    if (((struct MissionHudElementsReleaseVars *)((struct Moby *)data->moby)->pvar)->unk_30 == 0) {
        moby_empty_update_20(1);
        gui_container_create(0x30000);
        gui_create_model(0x30001);
        gui_create_model(0x30002);
        gui_create_model(0x30003);
        gui_element_set_flags_l01(0x30001, hud_gui_movie_block_get(), 0x2F);
        gui_element_set_flags_l01(0x30002, hud_gui_movie_block_get(), 0x30);
        gui_element_set_flags_l01(0x30003, hud_gui_movie_block_get(), 0x31);
        gui_element_set_position(0x30001, mission_hud_x, mission_hud_y);
        gui_element_set_position(0x30002, mission_hud_x, mission_hud_y);
        gui_element_set_position(0x30003, mission_hud_x, mission_hud_y);
        gui_element_set_colour(0x30001, 0x332299DE);
        gui_element_set_colour(0x30002, 0x331465B7);
        gui_element_set_colour(0x30003, 0x331465B7);
        gui_element_set_size(0x30001, mission_hud_width, mission_hud_height);
        gui_element_set_size(0x30002, mission_hud_width, mission_hud_height);
        gui_element_set_size(0x30003, mission_hud_width, mission_hud_height);
        gui_container_add(0x30000, 0x30002);
        gui_container_add(0x30000, 0x30001);
        gui_container_add(0x30000, 0x30003);
        gui_slot_assign(0x15, 0x30000);
        moby_empty_update_20(0);
    }
}
/* localdecomp:end func_L01_00328280 */

/* localdecomp:start func_L01_00328428 */
extern void gui_slot_release(s32);
/* Releases GUI slot 21 when the active mission's pvars +0x30 is 0. */
void mission_hud_elements_release(s32 a0, struct MissionRecord *data) {
    if (((struct MissionHudElementsReleaseVars *)data->terminal->pvar)->unk_30 == 0) {
        gui_slot_release(21);
    }
}
/* localdecomp:end func_L01_00328428 */

/* localdecomp:start func_L01_00328458 */
extern s32 weapon_upgrade_flags[] __attribute__((section(".sdata")));
extern s32 D_L01_001DF95C;
extern s32 gui_manager_l01[];
typedef struct {
    /* 0x0000 */ u8 pad[0x951C];
    /* 0x951C */ u16 flag;
} State_00328458;
extern State_00328458 help_slots;
extern s32 mission_link_call_48(void);
extern s32 mission_link_call_40(void);
extern s32 *gui_manager_init(void);
extern void gui_manager_add_callback(s32 *, void *);
extern s32 help_show(s32, s32);
extern void radar_draw(void);

/* While a mission with pvars +0x30 of 0 runs and nothing else blocks the HUD, registers the
   radar drawing callback. On level 4, mission 500, it also shows a help message once, 300 frames
   after the frame stored in the mission. */
void mission_hud_update(s32 unused, struct MissionVars *data) {
    struct MissionHudRecord *mission = ((struct Moby *)data->moby)->pvar;
    s32 *gui;
    State_00328458 *help;
    s32 start_frame;

    if (mission->unk_30 != 0) return;
    if (!mission_link_call_48()) return;
    if (!mission_link_call_40()) return;
    if (hero_state[0] == 116) return;
    if (hero_state[0] == 101) return;
    if (weapon_upgrade_flags[1] != 0) return;
    if (D_L01_001DF95C != 0) return;
    gui = gui_manager_l01;
    if (gui[1] == 0) gui = gui_manager_init();
    gui_manager_add_callback(gui, radar_draw);
    if (level_current != 4) return;
    if (mission->unk_00 != 500) return;
    help = &help_slots;
    if (help->flag != 0) return;
    start_frame = mission->start_frame;
    if (start_frame == 0) return;
    if (frame_counter - start_frame < 301) return;
    if (!help_show(3181, 87)) return;
    if (help->flag != 0) return;
    help->flag = 1;
}
/* localdecomp:end func_L01_00328458 */

#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d67b4.h"
#include "names/levels/single/d_l01_001d67c0.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/gameplay/mission_controller_update.h"

typedef struct {
    u8 pad0[0x120];
    s32 x120[16];
    s32 x160[16];
    u8 pad1[0x140];
    u16 x2E0[16];
    u8 x300[16][3];
} S_324F38;
typedef int u128_t __attribute__((mode(TI)));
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
    s32 unk0;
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
typedef struct { u8 p0[0x86]; s16 h86; } P_00325F68;
typedef struct { u8 p0[0x14]; f32 f14; u8 p18[0x50 - 0x18]; P_00325F68 *p50; } S_00325F68;
typedef struct { u8 p0[0x70]; s32 w70; } A_00325F68;
typedef struct {
    u8 pad0[36];
    s32 w36;
    u8 pad28[68];
    s32 w108;
    u8 pad70[6];
    s16 h118;
    u8 pad78[28];
    s32 w148;
    s16 h152;
    u8 pad9A[4];
    s16 h158;
} SoundStreamState;
typedef struct {
    s32 w0;
    u8 pad4[32];
    s32 w36;
} HelpState;
typedef struct {
    u8 pad0[132];
    s32 w132;
    s32 w136;
    s32 w140;
    s32 arr144[16];
    s32 arr208[16];
} MissionVoiceQueue;
typedef struct { u8 p0[0x20]; u8 b20; u8 p1[3]; s32 w24; u8 p2[0xC]; u16 h34; u8 p3[0x62]; s32 w98; } M_326F30;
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
typedef struct { u8 pad[0x30]; s32 x30; } O_329180;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x13]; u16 h34; } M_329358;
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

typedef struct {
    u8 pad[0x20];
    s32 (*fn20)(u8 *);
} Vt_00327608;

typedef struct {
    u8 p0[0x14];
    s32 index;
    s32 w18;
} Vars_00327678;
typedef struct {
    u8 p0[0x68];
    Vars_00327678 *vars;
} Obj_00327678;
typedef struct {
    u8 p0[0x28];
    void (*fn)(s32, s32, s32);
} Iface_00327678;

typedef struct {
    u8 pad0[0x40];
    s32 (*fn40)(u8 *);
} Vt_00327968;

typedef struct { u8 pad0[0x14]; s32 index; s32 w18; } V_003279D8;
typedef struct { u8 pad0[0x68]; V_003279D8 *vars; } O_003279D8;
typedef struct { u8 pad0[0x44]; s32 (*fn44)(s32, s32); } I_003279D8;

typedef struct { u8 p0[0x14]; s32 index; } Vars_00327A78;
typedef struct { u8 p0[0x68]; Vars_00327A78 *vars; } Obj_00327A78;
typedef struct { u8 p0[0x48]; s32 (*fn48)(s32); } Iface_00327A78;

typedef struct {
    u8 p0[8];
    s32 w8;
    u8 p12[0x53 - 12];
    u8 b53;
} L_00329038;
typedef struct {
    u8 p0[12];
    s32 w12;
    u8 p16[40];
} E_00329038;

/* localdecomp:start func_L01_003241A0 */
#include "vu0.h"

typedef struct { u8 p0[0x68]; s32 *p68; } MissionMoby;
typedef struct {
    u8 p0[8];
    MissionMoby *f8;
    u8 pC[4];
    s32 f10;
    s32 f14;
    s32 f18;
    u8 p1C[0x28 - 0x1C];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 p34[8];
    s32 f3C;
    s32 f40;
    s32 f44;
    u8 p48[0x54 - 0x48];
    s32 f54;
    u8 p58[0x64 - 0x58];
    s32 f64;
    s32 f68;
} MissionControllerVars;
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *, void *);
    void (*f8)(void *, void *);
    void (*fC)(void *, void *);
    void (*f10)(void *, s32);
    u8 p14[0x30 - 0x14];
    void (*f30)(void *);
    s32 (*f34)(void *);
    void (*f38)(void *, void *, f32);
    u8 p3C[0x50 - 0x3C];
    s32 (*f50)(void);
    s32 (*f54)(void *);
    void (*f58)(void *);
} MissionLinkedVtable;
typedef struct {
    u8 p0[0x20];
    s32 (*f20)(void);
} Iface2_3241A0;

extern s32 level_current;
extern u8 story_flags[];
extern u8 progress_flags[];
extern u8 hero_position[];
extern u8 hero[];
extern u8 *moby_array;
extern u8 *level_cuboids_l01;
extern f32 screen_fade_level __attribute__((section(".sdata")));
extern s32 frame_counter;
extern s32 game_mode_current;
extern s32 game_mode_previous_l01;
extern s32 game_mode_requested;
extern u8 level_progress_flags_copy[8];
extern s32 message_slots[];

/* Update of what is probably the mission controller moby: a state machine (state byte at +0x20)
   that waits for the hero in its area, shows the mission menu with a scripted camera and a
   screen fade, starts the chosen mission and handles it while it runs. */
void mission_controller_update(u8 *moby) {
    extern void mission_controller_init(u8 *, u8 *);
    extern s32 class_vtable_get(s32, s32, s32);
    extern Iface2_3241A0 *class_vtable_get_kind0(s32, s32);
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
    extern void func_L01_00327728_003241A0(s32);
    extern s32 moby_is_triggered(void *);
    extern s32 point_in_cuboid(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern s32 hero_change_state_003241A0(s32, s32);
    extern void items_refill_ammo(void);
    extern void timer_tick(s32 *);
    extern void vec_set_length(void *, void *, f32);
    extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
    extern void level_sound_play(s32, s32, s32);
    extern void func_L01_0045A590_003241A0(s32, s32, s32, s32, s32);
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
    MissionControllerVars *data = *(MissionControllerVars **)(moby + 0x68);
    u8 *linked_moby;
    MissionLinkedVtable *linked_iface;
    vu0_v4 view_origin, view_dir, camera_pos, look_target;
    s32 linked_index;

    if (moby[0x20] == 0) {
        mission_controller_init(moby, (u8 *)data);
        return;
    }
    linked_index = data->f14;
    if (linked_index != -1) {
        linked_moby = moby_array + (linked_index << 8);
        linked_iface = (MissionLinkedVtable *)class_vtable_get(0x1ADD, 0, 0x68);
    } else {
        linked_moby = 0;
        linked_iface = 0;
    }
    switch (moby[0x20]) {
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
                        u8 *p;
                        ship_sequence_skip();
                        p = level_cuboids_l01 + (data->f28 << 7);
                        hero_teleport(p + 0x30, p + 0x70, 0x74, 1);
                    } else if (mission_select_by_id_003241A0(moby, data, t) != 0) {
                        if (linked_moby != 0) data->f54 = 1;
                        moby_set_state(moby, 6, -1);
                        screen_fade_level = s;
                    }
                }
                story_flags[0x71] = 0;
                story_flags[0x72] = 0;
                if (moby[0x20] != 1) {
                    mission_level_story_flag_set_003241A0();
                    break;
                }
            }
        }
        if (mission_hero_can_start_003241A0(moby, data) != 0) {
            mission_level_story_flag_set_003241A0();
            if ((story_flags[0xE5] != 0 || story_flags[0xE6] != 0) && mission_request_consume_003241A0(moby, data) != 0) break;
            f = 1;
            if (data->f40 != 0 && data->f8 != 0) {
                if (mission_has_completion(data->f8) != 0) {
                    if (mission_is_completed(data->f8) != 0) f = 0;
                }
                if (f != 0) screen_fade_level = 2.0f;
            }
            if (f != 0) {
                if (linked_moby != 0) {
                    if (data->f40 != 0) {
                        s32 r = linked_iface->f50();
                        if (r == data->f18) {
                            mission_linked_value_set_003241A0(r, 0);
                            func_L01_00327728_003241A0(0);
                        }
                    } else if (linked_iface->f50() >= 0 && linked_iface->f54(linked_moby) == 0) {
                        s32 r = linked_iface->f50();
                        mission_linked_value_set_003241A0(r, 0);
                        func_L01_00327728_003241A0(0);
                        if (linked_iface->f50() != data->f18) linked_iface->f58(linked_moby);
                    } else {
                        Iface2_3241A0 *o2 = class_vtable_get_kind0(0x19E1, 0x6C);
                        if (o2->f20() != data->f18) {
                            mission_linked_value_set_003241A0(data->f18, 0);
                            func_L01_00327728_003241A0(0);
                        }
                    }
                }
                data->f54 = 1;
                moby_set_state(moby, 3, -1);
                break;
            }
        }
        if (data->f54 == 0 && ((linked_moby != 0 && moby_is_triggered(linked_moby) != 0) || (data->f10 != -1 && point_in_cuboid(hero_position, data->f10, 0) != 0))) {
            if (linked_moby != 0) data->f54 = 1;
            mission_level_story_flag_set_003241A0();
            moby_set_state(moby, 2, -1);
        } else {
            if (linked_moby != 0) {
                if (moby_is_triggered(linked_moby) == 0) data->f54 = 0;
            }
            break;
        }
    }
    case 2:
        if (moby_state_entered(moby) != 0) {
            data->f3C = 0x19;
            hero_change_state_003241A0(0x74, 1);
            items_refill_ammo();
        }
        if (((s32 (*)(s32 *))timer_tick)(&data->f3C) == 0) {
            screen_fade_level = (1.0f - (f32)data->f3C / 25.0f) * 1.1f;
            break;
        }
        screen_fade_level = 2.0f;
        moby_set_state(moby, 3, -1);
    case 3: {
        f32 s;
        if (data->f40 != 0) {
            mission_select_unfinished(moby, data);
            moby_set_state(moby, 6, -1);
            screen_fade_level = 2.0f;
            break;
        }
        if (linked_moby != 0 && data->f2C == -1) {
            linked_iface->f4(linked_moby, &view_dir);
            linked_iface->f8(linked_moby, &look_target);
            linked_iface->fC(linked_moby, &view_origin);
            s = 5.0f;
        } else {
            u8 *p = level_cuboids_l01 + (data->f2C << 7);
            s = 5.0f;
            *(vu0_q *)&look_target = *(vu0_q *)(p + 0x70);
            *(vu0_q *)&view_dir = *(vu0_q *)(p + 0);
            *(vu0_q *)&view_origin = *(vu0_q *)(p + 0x30);
            if (linked_moby != 0) s = 1.13f;
        }
        if (moby_state_entered(moby) != 0) {
            if (data->f40 == 0) {
                if (linked_moby != 0 && data->f2C == -1) {
                    linked_iface->f0(linked_moby);
                } else {
                    u8 *p = level_cuboids_l01 + (data->f28 << 7);
                    if (linked_moby != 0) hero_teleport(p + 0x30, p + 0x70, 0x31, 1);
                    else hero_teleport(p + 0x30, p + 0x70, 0x74, 1);
                }
                vec_set_length(&camera_pos, &view_dir, -s);
                vec_add_ab(&camera_pos, &camera_pos, &view_origin);
                camera_scripted_set(0, &camera_pos, &look_target, 1, 0, 0);
                level_sound_play(0x12, 0, 0);
            }
            data->f3C = 0x19;
        }
        if (((s32 (*)(s32 *))timer_tick)(&data->f3C) != 0) {
            screen_fade_level = 0;
            if (message_slots[0] != 0xF) moby_set_state(moby, 4, -1);
            qzero(&camera_pos);
        } else {
            f32 t = (f32)data->f3C / 25.0f * 1.1f;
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
            if (data->f8 == 0) mission_select_unfinished(moby, data);
            data->f3C = 0;
            data->f44 = 5;
            func_L01_0045A590_003241A0(3, 1, 0xE, 0, 0);
        }
        if (data->f8 == 0) mission_select_unfinished(moby, data);
        data->f3C = 0;
        data->f44 = 5;
        if (game_mode_current == 5) break;
        if (game_mode_previous_l01 == 5) break;
        if (game_mode_requested == 5) break;
        func_L01_0045A590_003241A0(3, 1, 0xE, 0, 0);
        break;
    case 5: {
        f32 s;
        if (linked_moby != 0 && data->f2C == -1) {
            linked_iface->f4(linked_moby, &view_dir);
            linked_iface->f8(linked_moby, &look_target);
            linked_iface->fC(linked_moby, &view_origin);
            s = 5.0f;
        } else {
            u8 *p = level_cuboids_l01 + (data->f2C << 7);
            s = 5.0f;
            *(vu0_q *)&look_target = *(vu0_q *)(p + 0x70);
            *(vu0_q *)&view_dir = *(vu0_q *)(p + 0);
            *(vu0_q *)&view_origin = *(vu0_q *)(p + 0x30);
            if (linked_moby != 0) s = 1.13f;
        }
        s *= 0.68f;
        if (moby_state_entered(moby) != 0) {
            if (linked_moby != 0 && moby_is_triggered(linked_moby) != 0) linked_iface->f30(linked_moby);
            data->f3C = 0x11;
        }
        if (((s32 (*)(s32 *))timer_tick)(&data->f3C) != 0) {
            screen_fade_level = 2.0f;
            moby_set_state(moby, 6, -1);
            break;
        } else {
            f32 t = (1.0f - (f32)data->f3C / 17.0f) * 1.1f;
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
            s32 a1 = data->f64;
            if (a1 != 0 && data->f68 != -1 && a1 != *data->f8->p68) {
                progress_flags[data->f68 + (level_current << 4)] &= 0x7F;
                level_progress_flags_copy[data->f68] &= 0x7F;
            }
        }
        camera_end_current(0, 2);
        checkpoint_reached_003241A0(moby, data, data->f8);
        mission_hud_elements_create_003241A0(moby, data);
        moby_set_state(moby, 7, -1);
        break;
    case 7:
        if (challenge_terminal_is_finished(data->f30) != 0) {
            mission_end_003241A0(moby, data, linked_moby, linked_iface);
            break;
        }
        mission_challenge_start_003241A0(moby, data);
        mission_hud_update_003241A0(moby, data);
        if (linked_moby == 0 || linked_iface->f34(linked_moby) == 0) mission_camera_update_003241A0(moby, data);
        mission_voice_queue_update_003241A0(moby, data);
        break;
    case 8:
        if (moby_state_entered(moby) != 0) data->f3C = 0x11;
        if (((s32 (*)(s32 *))timer_tick)(&data->f3C) != 0) {
            screen_fade_level = 2.0f;
            moby_set_state(moby, 9, -1);
            break;
        }
        screen_fade_level = (1.0f - (f32)data->f3C / 17.0f) * 1.1f;
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            if (linked_moby != 0) {
                linked_iface->f10(linked_moby, 0);
                linked_iface->f38(linked_moby, hero, -100.0f);
            }
            data->f3C = 0x19;
        }
        if (hero_move_to_status() == 0) linked_iface->f38(linked_moby, 0, -100.0f);
        if (((s32 (*)(s32 *))timer_tick)(&data->f3C) != 0) {
            screen_fade_level = 0;
            moby_set_state(moby, 10, -1);
            break;
        }
        screen_fade_level = (f32)data->f3C / 25.0f * 1.1f;
        break;
    case 10:
        if (moby_state_entered(moby) != 0) data->f3C = 8;
        if (hero_move_to_status() == 0) linked_iface->f38(linked_moby, 0, -100.0f);
        if (((s32 (*)(s32 *))timer_tick)(&data->f3C) != 0) {
            linked_iface->f38(linked_moby, hero, -8.0f);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) data->f3C = 0;
        if (game_mode_in_cutscene() != 0) goto clr;
        data->f3C++;
        if (data->f3C >= 2) {
            moby_set_state(moby, 1, -1);
        } else {
            screen_fade_level = 2.0f;
        }
        break;
    default:
        break;
    clr:
        data->f3C = 0;
        break;
    }
    frame_draw_callback_add(mission_controller_draw, moby);
}
/* localdecomp:end func_L01_003241A0 */

/* localdecomp:start func_L01_00324E50 */
typedef struct { u8 pad[0x58]; f32 weight; } Weight_00324E50;
typedef struct { u8 pad[0x68]; Weight_00324E50 *vars; } Moby_00324E50;
typedef struct { u8 p0[8]; u8 *f8; s32 fC; u8 p10[12]; s32 f1C; u8 p20[16]; s32 f30; u8 p34[12]; s32 f40; u8 p44[16]; s32 f54; s32 f58; s32 f5C; u8 p60[20]; s32 f74; u8 p78[12]; s32 f84; s32 f88; } Vars_00324E50;
extern u8 *moby_array;
extern u16 *moby_groups[];
extern s32 moby_group_total;
extern void enemy_pools_init(void *, S_324F38 *);
extern void mission_area_mobys_hide(s32, u8 *);
extern s32 mission_controller_moby;
extern void mission_list_build(u8 *, u8 *);
extern void moby_set_state(void *, s32, s32);
/* First-frame setup of the controller: builds the sorted mission list, picks the first
   selection, clears the run state and fills the enemy pools. If any moby of the pool group has a
   negative weight in its pvars, every member's weight is set to an equal share. */
void mission_controller_init(u8 *moby, u8 *data_bytes) {
    Vars_00324E50 *data = (Vars_00324E50 *)data_bytes;
    u16 *member;
    Moby_00324E50 *member_moby;   /* the group member, then its vars */
    s32 member_count, has_negative;
    f32 share;
    mission_list_build(moby, (u8 *)data);
    mission_controller_moby = (s32)moby;
    if (data->f40) {
        data->f8 = moby_array + ((*moby_groups[data->f1C] & 0x7FFF) << 8);
    } else {
        data->f8 = 0;
    }
    data->fC = -1;
    data->f5C = -1;
    data->f84 = -1;
    data->f30 = 0;
    data->f74 = 0;
    data->f54 = 0;
    data->f88 = 0;
    moby[0x30] = 0xFF;
    enemy_pools_init(moby, (S_324F38 *)data);
    mission_area_mobys_hide((s32)moby, (u8 *)data);
    if (data->f58) {
        has_negative = 0;
        member_count = 0;
        member = moby_groups[data->f1C];
        while ((data->f1C & 0xFF) != 0xFF && data->f1C <= moby_group_total && member != 0 && ((s16)member[-1] >= 0 || member == moby_groups[data->f1C])) {
            member_moby = (Moby_00324E50 *)(moby_array + ((*member & 0x7FFF) << 8));
            if (member_moby == 0) break;
            member_count++;
            member_moby = (Moby_00324E50 *)member_moby->vars;
            if (((Weight_00324E50 *)member_moby)->weight < 0.0f) has_negative = 1;
            member++;
        }
        if (has_negative) {
            u16 *entry;
            share = 1.0f / (f32)member_count;
            entry = moby_groups[data->f1C];
            while ((data->f1C & 0xFF) != 0xFF && data->f1C <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[data->f1C])) {
                member_moby = (Moby_00324E50 *)(moby_array + ((*entry & 0x7FFF) << 8));
                if (member_moby == 0) break;
                member_moby = (Moby_00324E50 *)member_moby->vars;
                ((Weight_00324E50 *)member_moby)->weight = share;
                entry++;
            }
        }
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L01_00324E50 */

/* localdecomp:start func_L01_003250A8 */
extern s32 level_current;
extern E_00329038 mission_table[];

/* Returns the index of the mission table entry whose level is the current one and whose mission
   id equals *mission_id, or 0xFF when the table ends first. */
s32 mission_table_find(s32 *mission_id) {
    u8 *entry = (u8 *)mission_table;
    s32 i = 0;
    while (*(s32 *)entry > 0) {
        if (*(s32 *)entry == level_current && *(s32 *)(entry + 4) == *mission_id) {
            break;
        }
        entry += 56;
        i++;
    }
    return *(s32 *)entry < 0 ? 0xFF : i;
}
/* localdecomp:end func_L01_003250A8 */

/* localdecomp:start func_L01_00325110 */
typedef struct MissionVars {
    s32 mission_id;
    u8 pad4[0x4F];
    u8 table_index;
    u8 pad54[0x14];
    u8 *prev;
    u8 *next;
} MissionVars;
extern u8 *moby_array;
extern u16 *moby_groups[];
extern s32 moby_group_total;
/* Counts the moby group at data +0x1C, clears each member's mission links, then builds a doubly
   linked list of them sorted by mission id, with its head at data +4. Each member also gets its
   mission table index. */
void mission_list_build(u8 *unused, u8 *data) {
    MissionVars *mission;
    u16 *entry;
    u16 *clear_entry;
    u8 *moby;
    MissionVars *node;
    u8 *node_moby;
    s32 count;
    s32 group;
    MissionVars *neighbor;
    *(s32 *)(data + 32) = 0;
    *(u8 **)(data + 4) = 0;
    clear_entry = moby_groups[*(s32 *)(data + 28)];
    while (((u8)(group = *(s32 *)(data + 28)) != 255) &&
           moby_group_total >= group && clear_entry &&
           ((s16)clear_entry[-1] >= 0 || clear_entry == moby_groups[group])) {
        moby = moby_array + ((*clear_entry & 0x7FFF) << 8);
        if (!moby) break;
        mission = *(MissionVars **)(moby + 104);
        mission->table_index = 255;
        mission->prev = 0;
        mission->next = 0;
        (*(s32 *)(data + 32))++;
        clear_entry++;
    }
    entry = moby_groups[*(s32 *)(data + 28)];
    count = 0;
    node_moby = 0;
    node = 0;
    while (((u8)(group = *(s32 *)(data + 28)) != 255) &&
           moby_group_total >= group && entry &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[group])) {
        moby = moby_array + ((*entry & 0x7FFF) << 8);
        if (!moby) break;
        mission = *(MissionVars **)(moby + 104);
        mission->table_index = mission_table_find((s32 *)mission);
        if (count == 0) {
            node_moby = moby;
            *(u8 **)(data + 4) = node_moby;
            count = 1;
            node = *(MissionVars **)(node_moby + 104);
        } else {
            while (mission->mission_id < node->mission_id && node->prev) {
                node_moby = node->prev;
                node = *(MissionVars **)(node_moby + 104);
            }
            if (!node->prev && mission->mission_id < node->mission_id) {
                node->prev = moby;
                mission->next = node_moby;
                *(u8 **)(data + 4) = moby;
            } else {
                while (node->mission_id < mission->mission_id && node->next) {
                    node_moby = node->next;
                    node = *(MissionVars **)(node_moby + 104);
                }
                if (!node->next && node->mission_id < mission->mission_id) {
                    node->next = moby;
                    mission->prev = node_moby;
                } else if (mission->mission_id < node->mission_id) {
                    mission->prev = node->prev;
                    mission->next = node_moby;
                    if (node->prev) {
                        neighbor = *(MissionVars **)(node->prev + 104);
                        neighbor->next = moby;
                    }
                    node->prev = moby;
                } else {
                    mission->prev = node_moby;
                    mission->next = node->next;
                    if (node->next) {
                        neighbor = *(MissionVars **)(node->prev + 104);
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
extern u8 *moby_damage_record(void *);

/* Returns the enemy pool slot of the moby's class, setting up a new slot (class interface,
   health and three more bytes from its damage record) when the class has none. Returns -1 when
   all 16 slots are taken or the moby cannot be pooled. */
s32 enemy_pool_slot_for(void *controller, S_324F38 *pools, u8 *moby) {
    s32 slot;
    s32 iface;
    u8 *damage;

    for (slot = 0; pools->x120[slot] != -1 && slot < 16; slot++) {
        if (*(s16 *)(moby + 0xAA) == pools->x120[slot]) {
            return slot;
        }
    }
    if (slot == 16) {
        return -1;
    }
    iface = class_vtable_get(*(s16 *)(moby + 0xAA), 1, 28);
    pools->x160[slot] = iface;
    if (iface == 0 || moby_pool_link(moby) == 0) {
        return -1;
    }
    pools->x120[slot] = *(s16 *)(moby + 0xAA);
    damage = moby_damage_record(moby);
    if (damage != 0) {
        pools->x2E0[slot] = *(u16 *)(damage + 4);
        pools->x300[slot][0] = damage[20];
        pools->x300[slot][1] = damage[21];
        pools->x300[slot][2] = damage[22];
    } else {
        pools->x2E0[slot] = 0;
        pools->x300[slot][0] = 0;
        pools->x300[slot][1] = 0;
        pools->x300[slot][2] = 0;
    }
    return slot;
}
/* localdecomp:end func_L01_00325438 */

/* localdecomp:start func_L01_00325570 */
typedef struct { u8 pad[0x120]; s32 ids[16]; s32 classes[16]; s32 heads[16]; s32 counts[16]; s32 totals[16]; s32 a260[16]; s32 a2A0[16]; } State_00325570;
extern u8 *moby_array;
extern u16 *moby_groups[];
extern s32 moby_group_total;
/* Clears the 16 enemy pool slots, then walks the moby group at data +0x34 and pushes each
   poolable member onto its class slot's free list, counting it. */
void enemy_pools_init(void *controller, S_324F38 *data) {
    extern s32 enemy_pool_slot_for(void *, S_324F38 *, u8 *);
    State_00325570 *pools = (State_00325570 *)data;
    s32 i;
    s32 *heads = pools->heads;
    s32 *counts = pools->counts;
    s32 *totals = pools->totals;
    u16 *entry;
    u8 *moby;
    s32 link;
    for (i = 0; i < 16; i++) {
        pools->ids[i] = -1;
        pools->classes[i] = 0;
        pools->heads[i] = 0;
        pools->counts[i] = 0;
        pools->totals[i] = 0;
        pools->a260[i] = 0;
        pools->a2A0[i] = 0;
    }
    if (*(s32 *)((u8 *)data + 0x34) != -1) {
        for (entry = moby_groups[*(s32 *)((u8 *)data + 0x34)];
             (*(s32 *)((u8 *)data + 0x34) & 0xFF) != 0xFF &&
             *(s32 *)((u8 *)data + 0x34) <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[*(s32 *)((u8 *)data + 0x34)]); entry++) {
            moby = moby_array + ((*entry & 0x7FFF) << 8);
            if (moby == 0) break;
            i = enemy_pool_slot_for(controller, data, moby);
            if (i != -1) {
                link = moby_pool_link(moby);
                *(s32 *)(link + 4) = *(s32 *)((u8 *)heads + (i << 2));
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
__asm__(".extern D_L01_001E0028, 4");
/* Walks all mobys and, for those that `moby_is_class_500_to_540` accepts and that are inside the controller's
   area with pvars +0xB0 clear, saves their position and rotation, links them into the list at
   data +0x6C and hides them. */
void mission_area_mobys_hide(s32 unused, u8 *data) {
    extern s32 class_vtable_get(s32, s32, s32);
    extern s32 moby_is_class_500_to_540(void *);
    extern s32 point_in_shape_group(void *, s32);
    extern s32 moby_pool_link(void *);
    extern void moby_hide(M_326F30 *);
    u8 *moby, *pvars, *link;
    *(u8 **)(data + 0x6C) = 0;
    if (class_vtable_get(500, 1, 28) != 0) {
        moby = moby_list_head;
        while (moby != 0) {
            if (moby_is_class_500_to_540(moby) != 0 && point_in_shape_group(moby + 0x10, *(s32 *)(data + 0x24)) != 0) {
                pvars = *(u8 **)(moby + 0x68);
                if (*(s32 *)(pvars + 0xB0) == 0) {
                    link = (u8 *)moby_pool_link(moby);
                    *(u8 **)(link + 4) = *(u8 **)(data + 0x6C);
                    *(u8 **)(data + 0x6C) = moby;
                    pvars = *(u8 **)(moby + 0x68);
                    *(u128_t *)(pvars + 0x100) = *(u128_t *)(moby + 0x10);
                    *(u128_t *)(pvars + 0x110) = *(u128_t *)(moby + 0xF0);
                    *(s32 *)(pvars + 0xB0) = -2;
                    pvars[0xBE] = 7;
                    moby_hide((M_326F30 *)moby);
                }
            }
            moby = *(u8 **)(moby + 0x28);
        }
    }
}
/* localdecomp:end func_L01_00325708 */

/* localdecomp:start func_L01_003257E8 */
extern s32 mission_controller_moby;
/* Returns the controller moby recorded by its update setup. */
s32 mission_controller_get(void) {
    return mission_controller_moby;
}
/* localdecomp:end func_L01_003257E8 */

/* localdecomp:start func_L01_003257F0 */
/* For every pool slot, calls `enemy_spawner_despawn_moby` on each live moby that the class's check says is
   not finished, then moves the finished ones back to the free list. Ends by calling
   `challenge_reset_rounds` on the active mission moby. */
void enemy_pools_update(void *controller, u8 *data) {
    extern s32 moby_pool_link(void *);
    extern void enemy_spawner_despawn_moby(void *, void *);
    extern void enemy_pool_reclaim(s32 a0, EnemyPools *s, s32 i);
    extern void challenge_reset_rounds(void *);
    s32 i;
    s32 moby;
    u8 *link;
    EnemyClassVtable *iface;
    EnemyPools *s = (EnemyPools *)data;
    for (i = 0; i < 16; i++) {
        s32 head = s->head[i];
        if (head != 0) {
            moby = head;
            iface = s->vt[i];
            do {
                link = (u8 *)moby_pool_link((void *)moby);
                if (iface->check(moby) == 0) {
                    enemy_spawner_despawn_moby(*(void **)(link + 8), (void *)moby);
                }
                moby = *(s32 *)(link + 4);
            } while (moby != 0);
            enemy_pool_reclaim((s32)controller, s, i);
        }
    }
    challenge_reset_rounds(*(void **)(data + 0x30));
}
/* localdecomp:end func_L01_003257F0 */

/* localdecomp:start func_L01_003258E8 */
extern s32 moby_pool_link(void *);
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
extern void mat3_from_euler_vu0(u8 *a0, u8 *a1);
extern void pool_moby_reset(s32 a0, u8 *a1, s32 a2);
extern void moby_update_bounds(u8 *a0);
/* Brings back every moby on the list at data +0x6C: restores its saved position and rotation,
   updates its matrix and bounds and resets its mode flags from its class. */
void mission_hidden_mobys_restore(s32 a0, u8 *data) {
    u8 *moby;
    u8 *link;
    u8 *pvars;
    u8 *moby_class;
    if (class_vtable_get(500, 1, 28) != 0) {
        moby = *(u8 **)(data + 108);
        while (moby != 0) {
            link = ((u8 * (*)(u8 *a0))moby_pool_link)(moby);
            pvars = *(u8 **)(moby + 104);
            *(u128_t *)(moby + 16) = *(u128_t *)(pvars + 256);
            *(u128_t *)(moby + 240) = *(u128_t *)(pvars + 272);
            mat3_from_euler_vu0(moby + 192, moby + 240);
            pool_moby_reset(0, moby, 0);
            *(u16 *)(moby + 52) &= 0xFFBE;
            moby_class = *(u8 **)(moby + 36);
            *(u16 *)(moby + 52) |= *(u16 *)(moby_class + 68) & 0x1000;
            *(s32 *)(moby + 152) = *(s32 *)(moby_class + 16);
            moby_update_bounds(moby);
            moby = *(u8 **)(link + 4);
        }
    }
}
/* localdecomp:end func_L01_003258E8 */

/* localdecomp:start func_L01_003259A8 */
extern s32 moby_pool_link(void *);
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
/* Calls the class 500 interface function at +0xC on every moby of the list at data +0x6C whose
   state is not 7. */
void mission_hidden_mobys_call_handler(s32 a0, u8 *data) {
    Vt003254A8 *iface;
    u8 *moby;
    u8 *link;
    iface = ((Vt003254A8 * (*)(s32 a0, s32 data, s32 a2))class_vtable_get)(500, 1, 28);
    if (iface != 0) {
        moby = *(u8 **)(data + 108);
        while (moby != 0) {
            link = ((u8 * (*)(u8 *a0))moby_pool_link)(moby);
            if (moby[32] != 7) {
                iface->fn(moby);
            }
            moby = *(u8 **)(link + 4);
        }
    }
}
/* localdecomp:end func_L01_003259A8 */

/* localdecomp:start func_L01_00325A40 */
extern s32 point_in_shape_group(void *, s32);

/* Tests whether the moby's position is inside the controller's area (shape group at data +0x24). */
void mission_area_contains_moby(u8 *moby) {
    u8 *data = *(u8 **)((u8 *)mission_controller_get() + 0x68);

    point_in_shape_group(moby + 0x10, *(s32 *)(data + 0x24));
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
typedef struct {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1C[0x38 - 0x1C];
} E_00325AD8;

extern E_00325AD8 mission_table_00325AD8[];
extern s32 challenge_current_index;
extern s32 challenge_start_ticks;
extern s32 D_001D4C38_sda;
__asm__(".extern D_001D4C38_sda, 4");

/* If the running mission has a table entry whose word at +0x18 is non-zero, copies it to
   `challenge_current_index` and stamps `challenge_start_ticks` with `play_time_ticks`. */
void mission_challenge_start(s32 a0, u8 *data) {
    s32 table_index = *(s32 *)(data + 0x5C);
    s32 value;

    if (table_index >= 0) {
        value = ((E_00325AD8 *)((u8 *)mission_table_00325AD8 + table_index * 56))->w18;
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
    u8 pad34[0x4C];
    u8 last_area;      /* 0x80 */
    u8 pad81[3];
    s32 x84;
    s32 x88;
    s32 x8C;
    s32 x90[16];
    u8 padD0[0x260];
    u8 x330[32];
} Save_00325F60;

/* localdecomp:start func_L01_00325B18 */
typedef struct {
    u8 pad[0x30];
    s32 reached;
    u8 pad34[0x1F];
    u8 gate;
    u8 pad54[4];
    f32 factor;
} Vars_00325B18;
typedef struct {
    s32 level;
    u8 pad04[0x14];
    s32 index;
    u8 pad1C[4];
    s32 health;
    s32 maximum;
    u8 pad28[0x10];
} MissionTableEntry;
extern E_00329038 mission_table[];
extern u16 challenge_base_kill_bolts[];
extern u16 challenge_kills_per_bolt_step[];
/* Called when a mission starts: records its table index at data +0x5C (-1 when it has none or
   has already been reached), computes the entry's two counters once, and writes them into
   `challenge_kills_per_bolt_step` and `challenge_base_kill_bolts`. */
void mission_challenge_bolts_setup(u8 *checkpoint, Save_00325F60 *data, u8 *moby) {
    extern s32 challenge_terminal_enemy_total(u8 *);
    s32 *words = (s32 *)data;
    Vars_00325B18 *mission = *(Vars_00325B18 **)(moby + 0x68);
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
extern s32 moby_pool_link(void *);
/* Returns 1 when moby the given one is already on the list at data +0x60. */
s32 mission_linked_list_contains(s32 a0, u8 *data, s32 moby) {
    s32 node = *(s32 *)(data + 96);
    while (node) {
        if (node == moby) {
            return 1;
        }
        node = *(s32 *)(((u8 * (*)(s32 a0))((u8 * (*)(u8 *a0))moby_pool_link))(node) + 4);
    }
    return 0;
}
/* localdecomp:end func_L01_00325C40 */

/* localdecomp:start func_L01_00325C88 */
typedef struct { u8 p0[0x6C]; s32 link; } LinkedMemberVars;
typedef struct { u8 p0[0x68]; void *vars; u8 p6C[0xAA - 0x6C]; s16 kind; } SpawnChainMoby;
typedef struct { s32 next; u8 p4[8]; s32 group; } SpawnChainVars;
extern s32 moby_pool_link(void *);
extern s32 mission_linked_list_contains(s32, u8 *, s32);
extern u8 *moby_array;
extern u16 *moby_groups[];
extern s32 moby_group_total;
/* Rebuilds the list at data +0x60: follows the mission's chain of spawn-group mobys, clears the
   links of the mobys their group members point at, then pushes each of those once. */
void mission_linked_list_build(u8 *checkpoint, Save_00325F60 *data, u8 *moby) {
    u8 *mission;
    SpawnChainMoby *chain_moby;
    SpawnChainVars *chain;
    u16 *entry;
    s32 member;   /* the group member; in the first pass then its link */

    *(s32 *)((u8 *)data + 0x60) = 0;
    mission = *(u8 **)(moby + 0x68);
    if (*(s32 *)(mission + 0x18) == -1) {
        return;
    }
    chain_moby = (SpawnChainMoby *)(moby_array + (*(s32 *)(mission + 0x18) << 8));
    while (chain_moby != 0 && chain_moby->kind != 0x19E4) {
        chain = (SpawnChainVars *)chain_moby->vars;
        if (chain->group != -1) {
            entry = moby_groups[chain->group];
            while ((chain->group & 0xFF) != 0xFF && chain->group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[chain->group])) {
                member = (s32)(moby_array + ((*entry & 0x7FFF) << 8));
                if (member == 0) break;
                member = ((LinkedMemberVars *)((SpawnChainMoby *)member)->vars)->link;
                if (member != -1) {
                    u8 *target_link = (u8 *)moby_pool_link(moby_array + (member << 8));
                    *(s32 *)(target_link + 4) = 0;
                }
                entry++;
            }
        }
        if (chain->next == -1) break;
        chain_moby = (SpawnChainMoby *)(moby_array + (chain->next << 8));
    }
    chain_moby = (SpawnChainMoby *)(moby_array + (*(s32 *)(mission + 0x18) << 8));
    while (chain_moby != 0 && chain_moby->kind != 0x19E4) {
        chain = (SpawnChainVars *)chain_moby->vars;
        if (chain->group != -1) {
            u16 *entry2 = moby_groups[chain->group];
            while ((chain->group & 0xFF) != 0xFF && chain->group <= moby_group_total && entry2 != 0 && ((s16)entry2[-1] >= 0 || entry2 == moby_groups[chain->group])) {
                s32 link;
                member = (s32)(moby_array + ((*entry2 & 0x7FFF) << 8));
                if (member == 0) break;
                link = ((LinkedMemberVars *)((SpawnChainMoby *)member)->vars)->link;
                if (link != -1) {
                    u8 *target = moby_array + (link << 8);
                    if (mission_linked_list_contains((s32)checkpoint, (u8 *)data, (s32)target) == 0) {
                        u8 *target_link = (u8 *)moby_pool_link(target);
                        *(s32 *)(target_link + 4) = *(s32 *)((u8 *)data + 0x60);
                        *(u8 **)((u8 *)data + 0x60) = target;
                    }
                }
                entry2++;
            }
        }
        if (chain->next == -1) break;
        chain_moby = (SpawnChainMoby *)(moby_array + (chain->next << 8));
    }
}
/* localdecomp:end func_L01_00325C88 */

/* localdecomp:start func_L01_00325F60 */

typedef struct {
    s32 id;            /* 0x00 */
    u8 pad4[0x2C];
    s32 reached;       /* 0x30 */
    u8 pad34[0x1F];
    u8 gate;           /* 0x53: its entry in `mission_table`, 0xFF for none */
} CheckpointVars_00325F60;

__asm__(".extern D_L01_001D67B4, 4");
__asm__(".extern D_L01_001D67C0, 4");
__asm__(".extern D_L01_001DCA14, 4");
extern s32 skill_point_15_kill_count;
extern s32 skill_point_21_kill_count;
extern s32 mission_last_checkpoint_id;
extern s32 level_current;
extern s32 area_deaths[][16];
extern u8 hero[];
extern E_00329038 mission_table[];
extern u8 story_flags[];
extern SoundStreamState sound_stream_state;
extern s32 checkpoint_saved_record[];
extern u8 *level_cuboids_l01;
extern s32 help_checkpoint_refund(s32 area);
extern void mission_challenge_bolts_setup(u8 *checkpoint, Save_00325F60 *save, u8 *moby);
extern void objectives_refresh_all(void);
extern void mission_linked_list_build(u8 *checkpoint, Save_00325F60 *save, u8 *moby);
extern void challenge_terminal_activate(u8 *moby);
extern s32 point_in_shape_group(void *, s32);
extern void checkpoint_save(u8 *pos, u8 *rotation);
extern void message_show(s32, s32, s32);

/* checkpoint_reached: makes the checkpoint's area (its +0xB0) the hero's and, at one other
   than the last, takes help_checkpoint_refund off that area's deaths (at least 0); then
   resets the level's state and sets the respawn point. */
void checkpoint_reached(u8 *checkpoint, Save_00325F60 *save, u8 *moby)
{
    CheckpointVars_00325F60 *vars = *(CheckpointVars_00325F60 **)(moby + 0x68);
    s32 i;
    u8 *gate;
    u8 *spawn;
    SoundStreamState *camera;

    if (level_current == 12) {
        skill_point_15_kill_count = 0;
    } else if (level_current == 18) {
        skill_point_21_kill_count = 0;
    }
    if (vars->reached == 0) {
        if (hero[0x25F7] != checkpoint[0xB0]) {
            save->last_area = hero[0x25F7];
            hero[0x25F7] = checkpoint[0xB0];
        }
        if (mission_last_checkpoint_id != vars->id) {
            area_deaths[level_current][checkpoint[0xB0]] -= help_checkpoint_refund(checkpoint[0xB0]);
            if (area_deaths[level_current][checkpoint[0xB0]] < 0) {
                area_deaths[level_current][checkpoint[0xB0]] = 0;
            }
            mission_last_checkpoint_id = vars->id;
        }
    }
    for (i = 0; i < 16; i++) {
        save->x90[i] = -1;
    }
    save->x84 = -1;
    save->x8C = 0;
    save->x88 = 0;
    camera = &sound_stream_state;
    if ((u32)(*(u16 *)&camera->h118 - 6) >= 2) {
        *(u16 *)&camera->h118 = 5;
    }
    if ((u32)(*(u16 *)&camera->h158 - 6) >= 2) {
        *(u16 *)&camera->h158 = 5;
    }
    for (i = 0; i < 32; i++) {
        save->x330[i] = 0xFF;
    }
    save->moby = moby;
    mission_challenge_bolts_setup(checkpoint, save, moby);
    gate = (u8 *)mission_table + vars->gate * 56;
    if (gate != 0) {
        switch (*(s32 *)(gate + 0x30)) {
        case 0:
            break;
        case 1:
            story_flags[*(s32 *)(gate + 0x34)] = 1;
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
extern void mission_hud_elements_release(s32 a0, char *a1);
extern void mission_hidden_mobys_call_handler(s32 a0, u8 *a1);
extern void mission_area_register_moby_test(void);

extern void challenge_terminal_reset(void *);
extern void enemy_pools_update(void *, u8 *);
extern s32 mission_hero_can_start(void *, u8 *);
extern void hero_change_state(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 screen_fade_level __attribute__((section(".sdata")));
extern s32 hero_state[];
extern u8 hero_area[];

/* Ends the running mission: cleans up the markers, pools and hidden mobys, then either returns
   to the mission menu (when the hero is in the area) or goes back to the waiting state, and
   clears the active mission. */
void mission_end(void *controller, u8 *data, void *linked_moby, u8 *linked_iface) {
    u8 *mission;

    mission = *(u8 **)(*(u8 **)(data + 48) + 104);
    ((void (*)(void *, u8 *))mission_list_skip_completed)(controller, data);
    challenge_terminal_reset(*(void **)(data + 48));
    ((void (*)(void *, u8 *))mission_hud_elements_release)(controller, data);
    enemy_pools_update(controller, data);
    ((void (*)(void *, u8 *))mission_hidden_mobys_call_handler)(controller, data);
    ((void (*)(void *, u8 *))mission_area_register_moby_test)(controller, data);
    if (*(s32 *)(data + 64) == 0 && mission_hero_can_start(controller, data) != 0) {
        hero_change_state(116, 1);
        moby_set_state(controller, 3, -1);
        screen_fade_level = 2.0f;
        if (linked_moby != 0) {
            (*(Func00325CE8Cb *)(linked_iface + 40))(linked_moby, *(s32 *)(data + 24), 0);
        }
    } else {
        if (*(s32 *)(mission + 48) == 0 || *(f32 *)(mission + 44) == 0.0f) {
            if (hero_state[0] != 176) {
                hero_change_state(0, 1);
            }
        }
        moby_set_state(controller, 1, -1);
    }
    *(s32 *)(data + 48) = 0;
    if (*(s32 *)(mission + 48) == 0) {
        hero_area[0] = data[128];
    }
}
/* localdecomp:end func_L01_003261E8 */

/* localdecomp:start func_L01_00326348 */
extern s32 moby_pool_link(void *);



extern s32 frame_counter;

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

extern S_00325F68 camera_transform[];
extern u8 hero_position[];
extern s32 point_in_shape_group(void *, s32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);

/* Sets this frame's follow camera distance, height and look height for the running mission,
   unless the camera is in another mode or the hero is in the data +0x70 area. */
void mission_camera_update(void *controller, A_00325F68 *data) {
    S_00325F68 *camera = &camera_transform[0];
    f32 blend;
    f32 gain;

    if (camera->p50->h86 != 0) {
        return;
    }
    if (data->w70 != -1 && point_in_shape_group(hero_position, data->w70) != 0) {
        return;
    }
    gain = 0.003f;
    camera_set_distance(0, 0, 8.0f, gain);
    camera_set_height(0, 4.0f, gain);
    if (camera->f14 < 0.15f) {
        blend = (camera->f14 - 0.15f) / -0.3f;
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



extern SoundStreamState sound_stream_state;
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
        if (sound_stream_state.h118 != 0 || sound_stream_state.h158 != 3 || sound_stream_state.h152 >= 7000) {
            return;
        }
        stream_voice_play_preloaded();
        data->w140 = 0;
        data->w132 = -1;
    } else if (data->w132 != -1) {
        if (sound_stream_state.w108 == 0 && sound_stream_state.w36 == -1 && sound_stream_state.w148 == 0
            && help_state.w0 == 0 && help_state.w36 == sound_stream_state.w36) {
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
extern u8 hero_position[];
extern s32 point_in_shape_group(void *, s32);
extern s32 hero_move_to_status(void);
/* Returns 1 when the hero is inside the controller's area, the word at `hero_position` +0x2544 is not
   0xB0 and no scripted hero move is in progress. */
s32 mission_hero_can_start(void *controller, u8 *data) {
    if (point_in_shape_group(hero_position, *(s32 *)(data + 0x24)) != 0 && *(s32 *)(hero_position + 0x2544) != 0xB0) {
        return hero_move_to_status() == 0;
    }
    return 0;
}
/* localdecomp:end func_L01_00326840 */

/* localdecomp:start func_L01_00326898 */
extern u8 story_flags[];
extern s32 level_current;
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C, 16");
extern s32 mission_select_by_id(s32 a, MissionList *l, s32 key);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);
/* Consumes the request in `story_flags` bytes 0xE5 and 0xE6 (level in the top bits, mission id in
   the low 11). If it names a mission of this level, follows its chain to the class 0x19E4 moby,
   activates that moby's target, sets the controller to state 11 and returns 1. */
s32 mission_request_consume(s32 controller, u8 *data) {
    s32 request = (story_flags[0xE5] << 8) + story_flags[0xE6];
    s32 mission_id;
    s32 level;
    s32 chain_index;
    u8 *moby;
    u8 *pvars;
    story_flags[0xE5] = 0;
    story_flags[0xE6] = 0;
    mission_id = request & 0x7FF;
    level = (request >> 11) & 31;
    if (*(s32 *)(data + 0x40) != 0) return 0;
    if (level != level_current) return 0;
    if (!mission_select_by_id(controller, (MissionList *)data, mission_id)) return 0;
    chain_index = *(s32 *)(*(u8 **)(*(u8 **)(data + 8) + 0x68) + 0x18);
    if (chain_index == -1) return 0;
    moby = moby_array + (chain_index << 8);
    while (moby != 0) {
        if (*(s16 *)(moby + 0xAA) == 0x19E4) break;
        pvars = *(u8 **)(moby + 0x68);
        if (*(s32 *)pvars == -1) break;
        moby = moby_array + (*(s32 *)pvars << 8);
    }
    if (moby != 0 && *(s16 *)(moby + 0xAA) == 0x19E4) {
        u8 *target_vars = *(u8 **)(moby + 0x68);
        s32 target = *(s32 *)(target_vars + 0x18);
        if (target != -1) {
            u8 *result = moby_array + (target << 8);
            result[0x30] = 255;
            *(u16 *)(result + 0x34) &= 0xFFFD;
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
    EnemyPools *pools = *(EnemyPools **)(controller + 0x68);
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
void enemy_pool_apply_stats(u8 *moby, u8 *out) {
    extern s32 mission_controller_get(void);
    extern int enemy_pool_slot_index(char *, int);
    extern s32 nanotech_amount_pick(s32);
    s32 controller = mission_controller_get();
    S_324F38 *data = *(S_324F38 **)(controller + 0x68);
    s32 slot = enemy_pool_slot_index((char *)data, *(s16 *)(moby + 0xAA));
    s16 health = (s16)data->x2E0[slot];
    u8 extra[3];
    u8 *moby_class = *(u8 **)(moby + 0x24);
    extra[0] = data->x300[slot][0];
    extra[1] = data->x300[slot][1];
    extra[2] = data->x300[slot][2];
    if (moby_class != 0 && moby_class[0x46] == 5) {
        switch (nanotech_amount_pick(*(u8 *)(controller + 0xB0))) {
        case 2:
            health *= *(f32 *)((u8 *)data + 0x110);
            extra[0] *= *(f32 *)((u8 *)data + 0x118);
            extra[1] *= *(f32 *)((u8 *)data + 0x118);
            extra[2] *= *(f32 *)((u8 *)data + 0x118);
            break;
        case 1:
            health *= *(f32 *)((u8 *)data + 0x114);
            extra[0] *= *(f32 *)((u8 *)data + 0x11C);
            extra[1] *= *(f32 *)((u8 *)data + 0x11C);
            extra[2] *= *(f32 *)((u8 *)data + 0x11C);
            break;
        }
    }
    if ((s16)data->x2E0[slot] != 0 && health < 1) health = 1;
    if (data->x300[slot][0] != 0 && extra[0] == 0) extra[0] = 1;
    if (data->x300[slot][1] != 0 && extra[1] == 0) extra[1] = 1;
    if (data->x300[slot][2] != 0 && extra[2] == 0) extra[2] = 1;
    *(s16 *)(out + 4) = health;
    out[0x14] = extra[0];
    out[0x15] = extra[1];
    out[0x16] = extra[2];
}
/* localdecomp:end func_L01_00326AF0 */

/* localdecomp:start func_L01_00326D78 */
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
/* Looks up the class interface (kind 1, size 28) of class class_id. */
void enemy_class_vtable_get(s32 class_id) {
    ((void (*)(s32, s32, s32))((Vt003254A8 * (*)(s32 class_id, s32 a1, s32 a2))class_vtable_get))(class_id, 1, 28);
}
/* localdecomp:end func_L01_00326D78 */

/* localdecomp:start func_L01_00326D98 */
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
/* Looks up the class interface (kind 1, size 28) of class 6476. */
void func_L01_00326D98(void) {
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
    pools = *(S_00326DD0 **)(controller + 0x68);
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
extern E_00329038 mission_table[];
extern u8 story_flags[];
extern u8 *level_cuboids_l01;
extern s32 mission_controller_get(void);
extern void progress_flag_set(s32);
extern s32 mission_select_by_id(s32, MissionList *, s32);
extern void checkpoint_save(u8 *pos, u8 *rotation);

/* Marks a mission as completed: sets its progress flag, raises its completion byte (at most
   100), applies the first-time reward or follow-up, sets `story_flags`[0xBD] once every mission is
   done, and saves a checkpoint at the controller's spawn point. */
void mission_complete(u8 *mission_moby) {
    u8 *mission = *(u8 **)(mission_moby + 0x68);
    s32 controller = mission_controller_get();
    u8 *data = *(u8 **)(controller + 0x68);
    u8 *table_entry;
    s32 i;
    u8 *cuboid;
    if (*(s32 *)(mission + 0x44) != 0) return;
    if (*(s32 *)(mission + 8) != -1) progress_flag_set(*(s32 *)(mission + 8));
    if (mission[0x53] == 255) return;
    table_entry = (u8 *)&mission_table[mission[0x53]];
    if (*(s32 *)(table_entry + 12) == 0) return;
    story_flags[*(s32 *)(table_entry + 12)]++;
    if (story_flags[*(s32 *)(table_entry + 12)] > 100) story_flags[*(s32 *)(table_entry + 12)] = 100;
    if (story_flags[*(s32 *)(table_entry + 12)] == 1) {
        switch (*(s32 *)(table_entry + 40)) {
        case 1:
            story_flags[0x71] = 255;
            story_flags[0x72] = -1;
            break;
        case 2:
            mission_select_by_id(controller, (MissionList *)data, *(s32 *)(table_entry + 44));
            break;
        }
    }
    if (*(s32 *)(table_entry + 20) != 0) story_flags[*(s32 *)(table_entry + 20)] = 1;
    i = 0;
    if (*(s32 *)&mission_table[0] >= 0) {
        do {
            s32 done_flag = mission_table[i].w12;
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
    cuboid = level_cuboids_l01 + (*(s32 *)(data + 40) << 7);
    checkpoint_save(cuboid + 48, cuboid + 112);
}
/* localdecomp:end func_L01_00326E50 */

/* localdecomp:start func_L01_00327038 */
typedef struct { u8 p0[0x6C]; u8 reset; u8 p6D[0x43]; s32 ids[4], times[4], flags[4], mobys[4]; } MissionVoiceTriggerVars;
extern SoundStreamState sound_stream_state;
extern s32 level_current;
extern u8 progress_flags[];
extern u8 *moby_array;
/* Trigger that queues up to four delayed lines on the controller, skipping those whose progress
   flag is set or whose watched moby is finished. With its reset byte set it first empties the
   queue. Delays are in seconds, at 50 frames each. */
void mission_voice_queue_add(u8 *trigger)
{
    extern s32 mission_controller_get(void);
    extern s32 enemy_spawner_counts_for_win(u8 *);
    extern f32 enemy_spawner_kill_progress(u8 *, s32, s32, s32, s32);
    extern s32 enemy_spawner_is_mark_objective(u8 *);
    extern s32 enemy_spawner_all_marked(u8 *, s32);
    u8 *controller = (u8 *)mission_controller_get();
    MissionVoiceTriggerVars *trigger_data = *(MissionVoiceTriggerVars **)(trigger + 0x68);
    MissionVoiceQueue *data = *(MissionVoiceQueue **)(controller + 0x68);
    s32 i, j;
    SoundStreamState *camera;
    u8 *watched;
    if (trigger_data->reset) {
        for (j = 15; j >= 0; j--) data->arr144[j] = -1;
        data->w132 = -1;
        data->w140 = 0;
        data->w136 = 0;
        camera = &sound_stream_state;
        if ((u32)(*(u16 *)&camera->h118 - 6) >= 2) *(u16 *)&camera->h118 = 5;
        if ((u32)(*(u16 *)&camera->h158 - 6) >= 2) *(u16 *)&camera->h158 = 5;
    }
    for (i = 0; i < 4; i++) {
        if (trigger_data->ids[i] == -1) continue;
        if (trigger_data->flags[i] != -1 && (progress_flags[trigger_data->flags[i] + (level_current << 4)] & 0x80)) continue;
        if (trigger_data->mobys[i] != -1) {
            watched = moby_array + (trigger_data->mobys[i] << 8);
            if (*(s16 *)(watched + 0xAA) == 0x19E5) {
                if (enemy_spawner_counts_for_win(watched)) {
                    if (enemy_spawner_kill_progress(watched, 0, 0, 0, 0) == 1.0f) continue;
                } else if (enemy_spawner_is_mark_objective(watched)) {
                    if (enemy_spawner_all_marked(watched, 0)) continue;
                }
            } else if (watched == 0 || watched[0x20] == 0xFE || watched[0x20] == 0xFD) continue;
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
extern s32 mission_controller_get(void);
extern s32 moby_group_is_empty(s32);

/* Returns the controller's byte index of the table at data +0x330, first resetting it to 0xFF if
   `moby_group_is_empty` reports it as gone. */
u8 mission_group_slot_get(s32 index) {
    u8 *table = *(u8 **)(mission_controller_get() + 0x68) + 0x330;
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
    *(u8 *)(*(s32 *)(mission_controller_get() + 104) + index + 0x330) = value;
}
/* localdecomp:end func_L01_003272F0 */

/* localdecomp:start func_L01_00327330 */
extern s32 mission_controller_get(void);
extern s32 moby_pool_link(void *);

/* Returns 1 while any live moby of a class of type 5 (probably an enemy) is still not finished. */
s32 enemy_pools_any_alive(void) {
    EnemyPools *pools;
    s32 slot;
    s32 moby;
    s32 head;
    u8 *moby_class;
    EnemyClassVtable *iface;

    pools = *(EnemyPools **)(mission_controller_get() + 104);
    for (slot = 0; slot < 16; slot++) {
        head = pools->head[slot];
        if (head == 0) {
            continue;
        }
        moby = head;
        moby_class = *(u8 **)(head + 36);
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
extern s32 mission_controller_get(void);

/* Returns the byte at +0xB0 (the area) of the controller moby. */
s32 mission_controller_area_get(void) {
    return *(u8 *)((u8 *)mission_controller_get() + 0xB0);
}
/* localdecomp:end func_L01_003273E8 */

/* localdecomp:start func_L01_00327408 */
extern s32 mission_controller_get(void);

/* Returns the word at +0x40 of the controller's data. */
s32 func_L01_00327408(void) {
    return *(s32 *)(*(u8 **)((u8 *)mission_controller_get() + 0x68) + 0x40);
}
/* localdecomp:end func_L01_00327408 */

/* localdecomp:start func_L01_00327430 */
extern void moby_sounds_stop(M_326F30 *, s32);
/* Hides a moby: state 253 and mode flag 2; if it has collision or class data (+0x24), also
   clears +0x98, changes more mode flags and stops its sounds. */
void moby_hide(M_326F30 *moby) {
    moby->b20 = 253;
    moby->h34 |= 2;
    if (moby->w24 != 0) {
        moby->w98 = 0;
        moby->h34 = (moby->h34 | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    }
}
/* localdecomp:end func_L01_00327430 */

/* localdecomp:start func_L01_00327480 */
extern s32 moby_pool_link(void *);
extern void enemy_spawner_on_death(void *, void *);
/* Calls `enemy_spawner_on_death` on the pool link's owner for the given moby, if it has one. */
void enemy_pool_moby_on_death(void *moby) {
    u8 *link = (u8 *)moby_pool_link(moby);
    void *owner = *(void **)(link + 8);

    if (owner != 0) {
        enemy_spawner_on_death(owner, moby);
    }
}
/* localdecomp:end func_L01_00327480 */

/* localdecomp:start func_L01_003274B8 */
extern s32 moby_pool_link(void *);
extern void enemy_spawner_set_mark(u8 *, u8 *, s32);

/* Calls `enemy_spawner_set_mark` with a1 on the pool link's owner for the given moby, if it has one. */
void enemy_pool_moby_set_mark(u8 *moby, s32 a1) {
    u8 *owner = *(u8 **)(((u8 * (*)(void *))moby_pool_link)(moby) + 8);
    if (owner != 0) {
        enemy_spawner_set_mark(owner, moby, a1);
    }
}
/* localdecomp:end func_L01_003274B8 */

/* localdecomp:start func_L01_00327500 */
extern s32 moby_pool_link(void *);
extern void enemy_spawner_forget_moby(u8 *, u8 *);

/* Calls `enemy_spawner_forget_moby` on the pool link's owner for the given moby. */
void enemy_pool_moby_forget(u8 *moby) {
    u8 *link = ((u8 * (*)(void *))moby_pool_link)(moby);
    enemy_spawner_forget_moby(*(u8 **)(link + 8), moby);
}
/* localdecomp:end func_L01_00327500 */

/* localdecomp:start func_L01_00327530 */
extern void enemy_spawner_despawn_moby(void *, void *);

/* Calls `enemy_spawner_despawn_moby` on the pool link's owner for the given moby. */
void enemy_pool_moby_despawn(void *moby) {
    enemy_spawner_despawn_moby(*(void **)(((u8 * (*)(void *))moby_pool_link)(moby) + 8), moby);
}
/* localdecomp:end func_L01_00327530 */

/* localdecomp:start func_L01_00327560 */
extern void level_chunk_load(s32, s32);

/* Loads level the given chunk, or the chunk stored in the first word of the controller's data
   when chunk is negative. */
void mission_chunk_load(s32 chunk) {
    s32 *data = *(s32 **)(mission_controller_get() + 0x68);

    if (chunk < 0) {
        level_chunk_load(*data, 0);
    } else {
        level_chunk_load(chunk, 0);
    }
}
/* localdecomp:end func_L01_00327560 */

/* localdecomp:start func_L01_003275B0 */
extern s32 mission_controller_get(void);
extern void enemy_pools_update(void *, u8 *);
/* Runs the enemy pool update on the controller. */
void enemy_pools_update_current(void) {
    u8 *controller = (u8 *)mission_controller_get();

    enemy_pools_update(controller, *(u8 **)(controller + 0x68));
}
/* localdecomp:end func_L01_003275B0 */

/* localdecomp:start func_L01_003275D8 */
/* Returns 1 when the controller has a linked moby (index at data +0x14). */
s32 mission_has_linked_moby(void) {
    u8 *controller = (u8 *)mission_controller_get();
    return *(s32 *)(*(u8 **)(controller + 0x68) + 0x14) != -1;
}
/* localdecomp:end func_L01_003275D8 */

/* localdecomp:start func_L01_00327608 */
extern s32 mission_controller_get(void);
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
extern u8 *moby_array;

/* Returns the linked class 0x1ADD moby's interface function +0x20 result, or -1 without a linked
   moby. */
s32 mission_linked_value_get(void) {
    u8 *data = *(u8 **)(((u8 * (*)(void))mission_controller_get)() + 0x68);

    if (*(s32 *)(data + 0x14) == -1) {
        return -1;
    }
    {
        Vt_00327608 *iface = ((Vt_00327608 * (*)(s32, s32, s32))class_vtable_get)(0x1ADD, 0, 0x68);
        return iface->fn20(moby_array + (*(s32 *)(data + 0x14) << 8));
    }
}
/* localdecomp:end func_L01_00327608 */

/* localdecomp:start func_L01_00327678 */
extern s32 mission_controller_get(void);
extern u8 *moby_array;


/* Calls interface function +0x28 of the linked moby with value (-2 means the default at data
   +0x18) and a1. */
void mission_linked_value_set(s32 value, s32 a1) {
    Obj_00327678 *controller = (Obj_00327678 *)mission_controller_get();
    Vars_00327678 *data = controller->vars;
    Iface_00327678 *iface;

    if (data->index != -1) {
        iface = (Iface_00327678 *)((s32 (*)(s32, s32, s32))class_vtable_get)(0x1ADD, 0, 0x68);
        if (value == -2) {
            iface->fn((*(s32 *)&moby_array) + (data->index << 8), data->w18, a1);
        } else {
            iface->fn((*(s32 *)&moby_array) + (data->index << 8), value, a1);
        }
    }
}
/* localdecomp:end func_L01_00327678 */

/* localdecomp:start func_L01_00327728 */
typedef struct Fn_00327728 {
    u8 pad0[0x10];
    void (*f10)(u8 *, s32, u8 *);
} Fn_00327728;
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C, 16");

/* Calls interface function +0x10 of the linked moby with value and the moby table base. */
void func_L01_00327728(s32 value) {
    u8 *controller = (u8 *)mission_controller_get();
    u8 *data = *(u8 **)(controller + 0x68);
    Fn_00327728 *iface;

    if (*(s32 *)(data + 0x14) != -1) {
        iface = ((Fn_00327728 * (*)(s32, s32, s32))class_vtable_get)(0x1ADD, 0, 0x68);
        iface->f10(moby_array + (*(s32 *)(data + 0x14) << 8), value, moby_array);
    }
}
/* localdecomp:end func_L01_00327728 */

/* localdecomp:start func_L01_00327798 */
extern s32 mission_controller_get(void);
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
extern u8 *moby_array;

typedef struct {
    u8 p0[0x14];
    s32 index;
} Vars_00327798;
typedef struct {
    u8 p0[0x68];
    Vars_00327798 *vars;
} Obj_00327798;
typedef struct {
    u8 p0[0x38];
    void (*fn)(s32, s32, f32);
} Iface_00327798;

/* Calls interface function +0x38 of the linked moby with value and amount. */
void func_L01_00327798(s32 value, f32 amount) {
    Obj_00327798 *controller = (Obj_00327798 *)mission_controller_get();
    Vars_00327798 *data = controller->vars;
    Iface_00327798 *iface;

    if (data->index != -1) {
        iface = (Iface_00327798 *)((s32 (*)(s32, s32, s32))class_vtable_get)(0x1ADD, 0, 0x68);
        iface->fn((*(s32 *)&moby_array) + (data->index << 8), value, amount);
    }
}
/* localdecomp:end func_L01_00327798 */

/* localdecomp:start func_L01_00327818 */
typedef struct { u8 pad[0x20]; s32 (*first)(u8 *); s32 (*second)(u8 *); } Table_00327818;
extern u8 *moby_array;
/* Tests the linked moby's current value (interface +0x20, falling back to +0x24) against wanted;
   -2 means the default at data +0x18 and -3 is always false. Returns -1 without a linked moby. */
s32 mission_linked_value_is(s32 wanted) {
    extern s32 mission_controller_get(void);
    extern s32 class_vtable_get(s32, s32, s32);
    u8 *data;
    Table_00327818 *iface;
    s32 value;
    if (wanted == -3) return 0;
    data = *(u8 **)((u8 *)mission_controller_get() + 0x68);
    if (*(s32 *)(data + 0x14) == -1) return -1;
    iface = (Table_00327818 *)class_vtable_get(0x1ADD, 0, 0x68);
    value = iface->first(moby_array + (*(s32 *)(data + 0x14) << 8));
    if (value == -1 && wanted != -1) {
        value = iface->second(moby_array + (*(s32 *)(data + 0x14) << 8));
    }
    if (wanted == -2) return value == *(s32 *)(data + 0x18);
    return value == wanted;
}
/* localdecomp:end func_L01_00327818 */

/* localdecomp:start func_L01_003278F8 */
extern s32 mission_controller_get(void);
extern s32 class_vtable_get(s32, s32, s32);
extern u8 *moby_array;

/* Returns the linked moby's interface function +0x3C result, or 0 without a linked moby. */
s32 func_L01_003278F8(void) {
    u8 *data = *(u8 **)((u8 *)mission_controller_get() + 0x68);
    u8 *iface;
    s32 base;

    if (*(s32 *)(data + 0x14) == -1) {
        return 0;
    }
    iface = (u8 *)class_vtable_get(0x1ADD, 0, 0x68);
    base = (s32)moby_array;
    return ((s32 (*)(s32))(*(s32 *)(iface + 0x3C)))(
        base + (*(s32 *)(data + 0x14) << 8));
}
/* localdecomp:end func_L01_003278F8 */

/* localdecomp:start func_L01_00327968 */
extern s32 class_vtable_get(s32, s32, s32);
extern s32 mission_controller_get(void);
extern u8 *moby_array;

/* Returns the linked moby's interface function +0x40 result, or 1 without a linked moby. */
s32 func_L01_00327968(void) {
    u8 *data = *(u8 **)(((u8 * (*)(void))mission_controller_get)() + 104);
    Vt_00327968 *iface;

    if (*(s32 *)(data + 20) == -1) {
        return 1;
    }
    iface = ((Vt_00327968 * (*)(s32, s32, s32))class_vtable_get)(6877, 0, 104);
    return iface->fn40(moby_array + (*(s32 *)(data + 20) << 8));
}
/* localdecomp:end func_L01_00327968 */

/* localdecomp:start func_L01_003279D8 */
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
extern s32 mission_controller_get(void);
extern u8 *moby_array;

/* Passes value (-2 means the default at data +0x18) to the linked moby's interface function
   +0x44 and returns the result, or 0 without a linked moby. */
s32 func_L01_003279D8(s32 value) {
    O_003279D8 *controller = ((O_003279D8 * (*)(s32))mission_controller_get)(value);
    V_003279D8 *data = controller->vars;
    I_003279D8 *iface;

    if (data->index == -1) {
        return 0;
    }
    iface = (I_003279D8 *)class_vtable_get(6877, 0, 104);
    if (value == -2) {
        return iface->fn44((s32)(moby_array + (data->index << 8)), data->w18);
    }
    return iface->fn44((s32)(moby_array + (data->index << 8)), value);
}
/* localdecomp:end func_L01_003279D8 */

/* localdecomp:start func_L01_00327A78 */
extern s32 mission_controller_get(void);
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
extern u8 *moby_array;

/* Returns the linked moby's interface function +0x48 result, or 1 without a linked moby. */
s32 func_L01_00327A78(void) {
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
extern s32 class_vtable_get(s32 a0, s32 a1, s32 a2);
extern s32 mission_controller_get(void);
extern u8 *moby_array;




/* Calls interface function +0x60 of the linked moby, then +0x58 as well when also_second is
   non-zero. */
void func_L01_00327AE8(int also_second) {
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
extern s32 mission_controller_get(void);
extern s32 moby_pool_link(void *);
extern s32 challenge_member_check(s32, s32);

/* For a pooled moby passed in the first argument register, while a mission is active, returns
   `challenge_member_check`(owner, 1) for the pool link's owner; otherwise 0. */
s32 enemy_pool_moby_challenge_check(void) {
    u8 *link = ((u8 * (*)(void))moby_pool_link)();

    if (link == 0) return 0;
    if (*(s32 *)(*(u8 **)(((u8 * (*)(void))mission_controller_get)() + 104) + 48) == 0) return 0;
    return challenge_member_check(*(s32 *)(link + 8), 1);
}
/* localdecomp:end func_L01_00327B78 */

/* localdecomp:start func_L01_00327BD8 */
extern s32 point_in_shape_group(void *, s32);
extern s32 mission_controller_get(void);
extern u8 hero_position[];
/* Tests whether the hero's position is inside the controller's area. */
void mission_area_contains_hero(void) {
    char *controller = ((char * (*)(void))mission_controller_get)();
    ((void (*)(void *, s32))point_in_shape_group)(((char *)&hero_position), *(s32 *)(*(char **)(controller + 104) + 36));
}
/* localdecomp:end func_L01_00327BD8 */

/* localdecomp:start func_L01_00327C08 */
extern s32 point_in_shape_group(void *, s32);
extern s32 mission_controller_get(void);
/* Tests whether the point is inside the controller's area. */
void mission_area_contains_point(u8 *point) {
    u8 *controller = ((u8 * (*)(void *))mission_controller_get)(point);
    ((void (*)(void *, s32))point_in_shape_group)(point, *(s32 *)(*(u8 **)(controller + 104) + 36));
}
/* localdecomp:end func_L01_00327C08 */

/* localdecomp:start func_L01_00327C40 */
extern s32 mission_controller_get(void);
extern s32 mission_menu_option_pressed(u8 *, u8 *);
extern s32 mission_menu_confirm_pressed(u8 *a0, u8 *a1);
extern void level_sound_play(s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Handles the mission menu buttons: the linked-moby option switches the controller to state 8,
   starting the mission to state 5. Returns 1 when either was chosen. */
s32 mission_menu_input(void) {
    u8 *controller = (u8 *)mission_controller_get();
    u8 *data = *(u8 **)(controller + 0x68);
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
extern s32 mission_controller_get(void);
extern s32 mission_is_unlocked(u8 *);

/* Returns the number of unlocked missions in the list. */
s32 mission_count_unlocked(void) {
    s32 count = 0;
    u8 *mission = *(u8 **)(*(u8 **)(((u8 * (*)(void))mission_controller_get)() + 104) + 4);

    while (mission) {
        u8 *pvars = *(u8 **)(mission + 104);
        if (mission_is_unlocked(mission)) count++;
        mission = *(u8 **)(pvars + 108);
    }
    return count;
}
/* localdecomp:end func_L01_00327CD0 */

/* localdecomp:start func_L01_00327D30 */
extern s32 mission_controller_get(void);
extern s32 mission_is_unlocked(u8 *);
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
    u8 *mission;
    u8 *pvars;
    s32 row;
    char *text;

    row = 0;
    mission = *(u8 **)(*(u8 **)(((u8 * (*)(void))mission_controller_get)() + 104) + 4);
    while (mission != 0) {
        pvars = *(u8 **)(mission + 104);
        if (mission_is_unlocked(mission) == 0) {
            mission = *(u8 **)(pvars + 108);
            continue;
        }
        if (*(s32 *)(pvars + 28) != 0) {
            text = list_widget_cell(list_widget_get(0), 0, row);
            libc_sprintf(text, mission_menu_name_format, text_get(*(s32 *)(pvars + 28)));
        } else {
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), mission_menu_unknown_text);
        }
        if (mission_second_objective_open(mission) != 0) {
            list_widget_set_row_state(list_widget_get(0), row, 4);
        } else {
            list_widget_set_row_state(list_widget_get(0), row, 0);
        }
        mission = *(u8 **)(pvars + 108);
        row++;
    }
}
/* localdecomp:end func_L01_00327D30 */

/* localdecomp:start func_L01_00327E70 */
extern s32 mission_controller_get(void);
extern s32 mission_is_unlocked(u8 *);
/* Returns the position of the selected mission among the unlocked ones, or 0 when it is not
   found. */
s32 mission_selected_row(void) {
    s32 row = 0;
    u8 *data = *(u8 **)(((u8 * (*)(void))mission_controller_get)() + 104);
    u8 *mission = *(u8 **)(data + 4);
    while (mission) {
        u8 *pvars = *(u8 **)(mission + 104);
        if (!mission_is_unlocked(mission)) {
            mission = *(u8 **)(pvars + 108);
        } else {
            if (mission == *(u8 **)(data + 8)) {
                return row;
            }
            mission = *(u8 **)(pvars + 108);
            row++;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00327E70 */

/* localdecomp:start func_L01_00327F00 */
typedef struct { u8 pad[0x18]; s32 (*first)(u8 *); s32 (*second)(u8 *); } I_00327F00;
extern s32 level_current;
extern u8 *moby_array;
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
    u8 *data;
    u8 *mission;
    u8 *pvars;
    s32 row=0;
    s32 highlighted;
    I_00327F00 *iface;
    data=*(u8 **)((u8 *)mission_controller_get()+0x68);
    highlighted=list_widget_selected_row(list_widget_get(0));
    mission=*(u8 **)(data+4);
    while(mission) {
        if(mission_is_unlocked(mission)) {
            if(row==highlighted)break;
            row++;
        }
        mission=*(u8 **)(mission+0x68);
        mission=*(u8 **)(mission+0x6C);
    }
    *(u8 **)(data+8)=mission;
    if(mission) {
        pvars=*(u8 **)(mission+0x68);
        gui_element_set_sprite(0x1A0014,*(s32 *)(pvars+0x28));
        if(*(s32 *)(pvars+0x1C)) {
            gui_element_set_text(0x1A0010,text_get(*(s32 *)(pvars+0x20)));
            if(*(s32 *)(pvars+0x30))gui_element_set_text(0x1A000F,0);
            else gui_element_set_text(0x1A000F,text_get(0xCA8));
        } else {
            gui_element_set_text(0x1A000F,mission_menu_empty_text);
            gui_element_set_text(0x1A0010,mission_menu_unknown_text);
        }
        if(*(s32 *)(pvars+0x24))
            gui_element_set_text(0x1A0011,text_get(*(s32 *)(pvars+0x24)));
        else gui_element_set_text(0x1A0011,0);
        if(*(s32 *)(pvars+0x54)) {
            gui_element_set_flags(0x1A0015,1,1);
            gui_element_set_flags(0x1A0017,1,1);
            libc_sprintf(mission_menu_reward_text,mission_menu_reward_format,mission_reward(*(u8 **)(data+8)));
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
    } else if(*(s32 *)(data+0x14)!=-1) {
        u8 *moby=moby_array+(*(s32 *)(data+0x14)<<8);
        iface=(I_00327F00 *)class_vtable_get(0x1ADD,0,0x68);
        if(iface->first(moby) || iface->second(moby)) {
            gui_element_set_flags(0x1A0008,1,1);
            gui_element_set_text(0x1A0008,text_get(0x177));
        } else gui_element_set_flags(0x1A0008,1,0);
    } else gui_element_set_flags(0x1A0008,1,0);
}
/* localdecomp:end func_L01_00327F00 */

/* localdecomp:start func_L01_00328248 */
extern s32 mission_controller_get(void);
extern s32 mission_select_by_id(s32, MissionList *, s32);

/* Selects the mission with mission_id. */
void mission_controller_select(s32 mission_id) {
    s32 controller = mission_controller_get();
    mission_select_by_id(controller, *(MissionList **)(controller + 0x68), mission_id);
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
extern void func_L01_00516468_00328280(s32);
extern s32 gui_container_create(s32);
extern s32 gui_create_model(s32);
extern s32 func_00392A18(void);
extern s32 func_L01_00517448(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);

/* When the active mission's pvars +0x30 is 0, creates three overlapping GUI elements (0x30001 to
   0x30003) with their sprites, place, colors and size, and attaches them to group 0x30000 in
   slot 21. */
void mission_hud_elements_create(s32 unused, u8 *data) {
    if (*(s32 *)(*(u8 **)(*(u8 **)(data + 0x30) + 0x68) + 0x30) == 0) {
        func_L01_00516468_00328280(1);
        gui_container_create(0x30000);
        gui_create_model(0x30001);
        gui_create_model(0x30002);
        gui_create_model(0x30003);
        func_L01_00517448(0x30001, func_00392A18(), 0x2F);
        func_L01_00517448(0x30002, func_00392A18(), 0x30);
        func_L01_00517448(0x30003, func_00392A18(), 0x31);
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
        func_L01_00516468_00328280(0);
    }
}
/* localdecomp:end func_L01_00328280 */

/* localdecomp:start func_L01_00328428 */
extern void gui_slot_release(s32);
/* Releases GUI slot 21 when the active mission's pvars +0x30 is 0. */
void mission_hud_elements_release(s32 a0, char *data) {
    if (*(s32 *)(*(char **)(*(char **)(data + 48) + 104) + 48) == 0) {
        gui_slot_release(21);
    }
}
/* localdecomp:end func_L01_00328428 */

/* localdecomp:start func_L01_00328458 */
extern s32 hero_state[];
extern s32 level_current;
extern s32 weapon_upgrade_flags[] __attribute__((section(".sdata")));
extern s32 D_L01_001DF95C;
extern s32 gui_manager_l01[];
extern s32 frame_counter;
typedef struct { u8 pad[0x951C]; u16 flag; } State_00328458;
extern State_00328458 help_slots;
extern s32 func_L01_00327A78(void);
extern s32 func_L01_00327968(void);
extern s32 *gui_manager_init(void);
extern void gui_manager_add_callback(s32 *, void *);
extern s32 help_show(s32, s32);
extern void radar_draw(void);

/* While a mission with pvars +0x30 of 0 runs and nothing else blocks the HUD, registers the
   radar drawing callback. On level 4, mission 500, it also shows a help message once, 300 frames
   after the frame stored in the mission. */
void mission_hud_update(s32 unused, u8 *data) {
    u8 *mission = *(u8 **)(*(u8 **)(data + 0x30) + 0x68);
    s32 *gui;
    State_00328458 *help;
    s32 start_frame;

    if (*(s32 *)(mission + 0x30) != 0) return;
    if (!func_L01_00327A78()) return;
    if (!func_L01_00327968()) return;
    if (hero_state[0] == 116) return;
    if (hero_state[0] == 101) return;
    if (weapon_upgrade_flags[1] != 0) return;
    if (D_L01_001DF95C != 0) return;
    gui = gui_manager_l01;
    if (gui[1] == 0) gui = gui_manager_init();
    gui_manager_add_callback(gui, radar_draw);
    if (level_current != 4) return;
    if (*(s32 *)mission != 500) return;
    help = &help_slots;
    if (help->flag != 0) return;
    start_frame = *(s32 *)(mission + 0x60);
    if (start_frame == 0) return;
    if (frame_counter - start_frame < 301) return;
    if (!help_show(3181, 87)) return;
    if (help->flag != 0) return;
    help->flag = 1;
}
/* localdecomp:end func_L01_00328458 */

#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_003AAD60 (src/levels/shared/L03_003AAD60.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003A9438 */
typedef struct RingGameRound {
    f32 x0;
    s32 x4;
    s32 x8;
    f32 xC;
    s32 x10;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 x18;
    u8 x19;
    u8 x1A;
    u8 pad1B;
    s32 x1C;
} RingGameRound;


typedef struct RingGameMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x30 - 0x21];
    u8 x30;
    u8 x31;
    u8 pad32[0x34 - 0x32];
    u16 x34;
    u8 pad36[0x68 - 0x36];
    void *x68;
    u8 pad6C[0x78 - 0x6C];
    s32 x78;
    u8 pad7C[0x96 - 0x7C];
    u16 x96;
    u8 pad98[0xAA - 0x98];
    s16 xAA;
    u8 padAC[0xB2 - 0xAC];
    u16 xB2;
    u8 padB4[0xC0 - 0xB4];
    u8 xC0[0x30];
    u8 padF0[0xF8 - 0xF0];
    f32 xF8;
} RingGameMoby;

typedef struct W_003AAD60 {
    s32 x0;
    s32 x4;
    s32 x8;
} W_003AAD60;

typedef struct RingGameHeroView {
    u8 pad0[0x40];
    u8 x40[0x40];
    vu0_v4 pos;
    u8 pad90[0x98 - 0x90];
    u8 x98[0x100 - 0x98];
    vu0_v4 x100;
    u8 pad110[0x222 - 0x110];
    u16 x222;
    u8 pad224[0x238 - 0x224];
    s32 x238;
    u8 pad23C[0xC08 - 0x23C];
    s32 xC08;
    u8 padC0C[0x1228 - 0xC0C];
    s32 x1228;
    u8 pad122C[0x25C0 - 0x122C];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x25F8 - 0x25C8];
    s32 x25F8;
} RingGameHeroView;

typedef struct G_003AAD60 {
    u8 pad0[0x14];
    u8 x14;
} G_003AAD60;

typedef struct T_003AAD60 {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0xF0 - 0x14];
} T_003AAD60;

typedef struct C_003AAD60 {
    u8 pad0[0x3C];
    s16 x3C;
    u8 pad3E[0x48 - 0x3E];
    s16 x48;
    u8 pad4A[0x76 - 0x4A];
    u16 x76;
    u8 pad78[0x9E - 0x78];
    u16 x9E;
} C_003AAD60;

typedef struct K_003AAD60 {
    u8 pad0[0xE04];
    u16 xE04;
    u8 padE06[0x10608 - 0xE06];
    u16 x10608;
} K_003AAD60;

typedef struct E_003AAD60 {
    s32 x0;
    u8 pad4[0x24 - 0x4];
    s32 x24;
} E_003AAD60;

typedef struct RingGameVars {
    RingGameMoby *x0;
    s32 x4;
    u8 pad8[0x14 - 0x8];
    f32 x14;
    s32 x18;
    RingGameMoby *x1C;
    u8 pad20[4];
    s32 x24;
    s32 x28;
    s32 x2C;
    RingGameMoby *x30;
    RingGameMoby *x34;
    RingGameMoby *x38;
    RingGameMoby *x3C;
    RingGameMoby *x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 x50;
    s32 x54;
    f32 x58;
    f32 x5C;
    u8 x60;
    u8 x61;
    u8 x62;
    u8 pad63;
    s32 x64;
    s32 x68;
    u8 pad6C[0x70 - 0x6C];
    u8 x70[0xD0 - 0x70];
    f32 xD0;
    u8 padD4[0x1F0 - 0xD4];
    RingGameRound rec[4];
    u8 pad270[0x830 - 0x270];
    s32 x830;
    s32 x834;
    s32 x838;
    u8 pad83C[4];
    s32 x840;
    s32 x844;
    s32 x848;
} RingGameVars;

typedef struct { u8 pad[0x464]; u8 spent[1]; } S_003AAD60;
extern S_003AAD60 D_L03_00235A80;
extern u8 moby_kill_counts_us[];
extern s32 level_current_us;
extern u8 *hero_pad_us;
extern RingGameHeroView hero_us;
extern G_003AAD60 item_weapon_rows_us;
extern u8 D_00142CB4[];
extern u16 D_00143954[];
extern u8 sound_slots_base_us[];
extern C_003AAD60 sound_stream_state_us;
extern K_003AAD60 help_slots_us;
extern T_003AAD60 weapon_table_l03_us[];
extern E_003AAD60 help_state_phoenix_us;
extern f32 coll_hit_point_starship_phoenix_us[];
extern f32 D_L03_001E2964[];
extern u8 game_camera_position_us[];
extern u8 ring_game_label_seed_us[];
extern u8 ring_game_label_round_count_us[];
extern u8 ring_game_label_round_heading_us[];
extern u8 ring_game_label_speed_us[];
extern u8 ring_game_label_seed_offset_us[];
extern u8 ring_game_label_interval_us[];
extern u8 ring_game_label_pickup_percent_us[];
extern u8 ring_game_label_hazard_percent_us[];
extern u8 ring_game_label_blocker_percent_us[];
extern u8 ring_game_label_ramp_mode_us[];
extern u8 ring_game_label_max_per_wave_us[];
extern u8 ring_game_label_min_per_wave_us[];
extern u8 D_L03_001DE738_003A9438[];
extern u8 D_L03_001DE748_003A9438[];
__asm__(".extern D_L03_001DE600, 4");
extern s32 ring_game_blocker_shot_count_us;
__asm__(".extern D_L03_001DE604, 4");
extern s32 ring_game_pickup_shot_count_us;
__asm__(".extern D_L03_001DE614, 4");
extern s32 ring_game_spawn_distance_us;
__asm__(".extern D_L03_001DE61C, 4");
extern f32 ring_game_dim_rate_us;
__asm__(".extern D_L03_001DE640, 4");
extern f32 ring_game_label_round_count;
__asm__(".extern D_L03_001DE650, 8");
extern vu0_v4 ring_game_hero_offset_us __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DE660, 8");
extern vu0_v4 ring_game_camera_offset_us __attribute__((section(".sdata")));
extern f32 screen_dim_level_l03_us[1];
extern f32 phoenix_saved_fog_near_intensity_us;
extern f32 phoenix_saved_fog_far_intensity_us;
extern u8 phoenix_saved_fog_red_us;
extern u8 phoenix_saved_fog_green_us;
extern u8 phoenix_saved_fog_blue_us;
extern s32 level_frame_count_us;

extern void ring_game_draw_prompt(void);
extern void ring_game_draw_beams(void);
extern void ring_game_draw_fail_tint(void);

extern void snd_queue_command_16(s32);
extern void snd_queue_command_17(s32);
extern void rand_seed_set(s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern void func_0037E568(s32, s32, s32, f32, f32, f32, f32);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_00395C48(s32);
extern s32 func_00395E18(s32);
extern s32 func_0039BEC0_003A9438(s32, s32, void *, s32, s32);
extern void func_0039BF98(s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BD360(void *);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_003BF640(void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_end_current(s32, s32);
extern void fx_frame_reset_thunk(void *);
extern void draw_callback2_add(void *, void *);
extern void draw_callback_add(void *, void *);
extern s32 help_show(s32, s32);
extern void func_L01_00418028(void);
extern void moby_set_state(u8 *, s32, s32);
extern void StepAngleTowardTarget(void *, void *, f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void music_request_track(s32, s32);
extern void pad_history_clear(void *);
extern s32 hud_bolts_dismiss(void);
extern void hud_bolts_resume(void);
extern s32 hud_health_dismiss(void);
extern s32 hud_health_resume(void);
extern s32 hud_weapon_dismiss(void);
extern void hud_weapon_resume(void);
extern void func_L03_004E9B18_003A9438(s32, s32);
extern void hero_change_to_idle(s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern u8 *tweak_menu_create(void *);
extern void MuseumTweakMenuAddItem(void *, void *, void *, s32, s32, s32);
extern u8 *ring_game_spawn_ring(u8 *, f32);
extern u8 *ring_game_spawn_pointer(u8 *, void *, s32);
extern u8 *ring_game_spawn_cover(u8 *, u8 *);
extern void ring_game_handle_input(u8 *);
extern s32 ring_game_step_turn_us(u8 *);
extern void ring_game_update_mobys(void);
extern void ring_game_remove_mobys(s32);
extern void ring_game_tint_round(void *, s32);
extern s32 ring_game_spawn_wave(u8 *, s32, s32, s32, s32);
extern void ring_game_signal_won(u8 *);
extern void ring_game_reset_aim(u8 *);
extern void ring_game_restart_round(u8 *);
extern void ring_game_reset(void *);
extern void ring_game_freeze_projectiles(void);
extern void ring_game_pause(u8 *);
extern void ring_game_resume(u8 *);
extern void ring_game_pulse_ring_us(u8 *, s32, s32);
extern void ring_game_hud_create(u8 *);
extern void ring_game_hud_show(s32);
extern void ring_game_hud_show_fail_prompt(s32);
extern void ring_game_hud_swap_prompt(s32);
extern void ring_game_update_hit_text(u8 *);
extern void ring_game_update_round_text(void *);
extern void ring_game_draw_hits_gauge(u8 *);
extern void ring_game_init_beams(u8 *);
extern void ring_game_init_beam_params(u8 *);
extern s32 PulseColor(s32, s32, f32);

void ring_game_update_us(RingGameMoby *a0) {
    RingGameVars *v = a0->x68;
    vu0_v4 b;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    RingGameRound *rec;
    s32 i;
    s32 k;

    switch (a0->x20) {
    case 0: {
        s32 id; s32 bits;
        v->x48 = 0;
        ring_game_reset(a0);
        id = a0->xB2;
        if (D_L03_00235A80.spent[(s16)id] != 0
            || (bits = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)],
                (id & 1) ? (bits >> 4) & 7 : bits & 7)) {
            ring_game_signal_won((u8 *)a0);
        }
        ring_game_init_beam_params((u8 *)a0);
        *(vu0_q *)&a = *(vu0_q *)&b = *(vu0_q *)&a0->pos;
        a.z += 1.0f;
        b.z -= 1.0f;
        if (func_003CE740(&a, &b, 2, a0, 0) != 0) {
            a0->pos.z = coll_hit_point_starship_phoenix_us[2];
        }
        v->x2C = 0;
        v->x18 = -1;
        if (v->x24 == -1) {
            v->x24 = func_0037E1D8(1000);
        }
        v->x834 = 0;
        moby_set_state((u8 *)a0, 1, -1);
        break;
    }
    case 1: {
        s32 bits; T_003AAD60 *tab;
        if (func_00388800(&hero_us.pos, &a0->pos) <= 2.5f
            && func_00389468(a0->xF8, func_00388A28(hero_us.pos.x - a0->pos.x, hero_us.pos.y - a0->pos.y)) < 1.5707964f
            && D_00142CB4[0] != 0) {
            if (!(D_L03_00235A80.spent[(s16)a0->xB2] != 0
                  || (bits = moby_kill_counts_us[((s16)a0->xB2 >> 1) + (level_current_us << 10)],
                      (a0->xB2 & 1) ? (bits >> 4) & 7 : bits & 7))
                || ((D_L03_00235A80.spent[(s16)a0->xB2] != 0
                     || (bits = moby_kill_counts_us[((s16)a0->xB2 >> 1) + (level_current_us << 10)],
                         (a0->xB2 & 1) ? (bits >> 4) & 7 : bits & 7))
                    && (*(s32 *)(hero_pad_us + 0x1A0) & 8))
                || (level_current_us == 0x18 && v->x68 == 1)) {
                message_slot_show(0, 0xD, 0x87A, 1, 0, 0, 0);
                if (level_current_us == 0x18 && v->x64 == 1) {
                    draw_callback_add(ring_game_draw_prompt, a0);
                }
                tab = weapon_table_l03_us;
                if (func_00395E18(tab[item_weapon_rows_us.x14].x10) == 0) {
                    func_00395C48(tab[item_weapon_rows_us.x14].x10);
                    hud_weapon_dismiss();
                    break;
                }
                if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
                    if (level_current_us == 0x18 || (*(s32 *)(hero_pad_us + 0x1A0) & 8)) {
                        v->x838 = 0;
                    } else {
                        v->x838 = 1;
                    }
                    v->x4C = hero_us.x1228;
                    hero_us.x25F8 = 0x14;
                    hud_weapon_dismiss();
                    hero_us.x238 = 0x25;
                    moby_set_state((u8 *)a0, 0xD, -1);
                    break;
                }
                if (level_current_us == 0x18) {
                    if (*(s32 *)(hero_pad_us + 0x1A0) & 1) {
                        if (*(s32 *)(hero_pad_us + 0x1A0) & 2) {
                            if (v->x64 == 1) {
                                moby_set_state((u8 *)a0, 0xA, -1);
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    case 4: {
        s32 n;
        rec = &v->rec[v->x2C];
        if (moby_state_entered(a0)) {
            rec->x8 = rec->x10;
            rec->xC = rec->x0;
        }
        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x800) {
            ring_game_pause((u8 *)a0);
            break;
        }
        n = v->x24 + v->x2C + v->x54 * v->x24;
        if (rec->x4 != -1) {
            n += rec->x4;
        }
        rand_seed_set(n);
        v->x0->x34 &= 0xFF7F;
        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
            moby_set_state((u8 *)a0, 9, -1);
            break;
        }
        switch (rec->x17) {
        case 1:
            if (v->x54 % rec->x10 == 1) {
                s32 cnt = v->x54 / rec->x1C;
                if (rec->x18 < cnt) {
                    cnt = rec->x18;
                } else if (cnt < rec->x19) {
                    cnt = rec->x19;
                }
                ring_game_spawn_wave((u8 *)a0, func_0037E208(cnt - 1, cnt), rec->x14, rec->x15, rec->x16);
            }
            break;
        case 0:
        default:
            if (v->x54 % rec->x8 == 1) {
                ring_game_spawn_wave((u8 *)a0, func_0037E208(rec->x19, rec->x18), rec->x14, rec->x15, rec->x16);
            }
            if (v->x54 % rec->x1C == 1) {
                rec->x8 -= 20;
                if (rec->x8 < 60) {
                    rec->x8 = 60;
                }
            }
            break;
        }
        if (((W_003AAD60 *)v->x0->x68)->x8 == 4 || ring_game_step_turn_us((u8 *)a0)) {
            ring_game_handle_input((u8 *)a0);
        }
        ring_game_tint_round(v->x1C, v->x2C);
        ring_game_update_mobys();
        ring_game_pulse_ring_us((u8 *)a0, 0x604040, 0x403030);
        v->x54++;
        ring_game_draw_hits_gauge((u8 *)a0);
        if (v->x50 >= rec->x1A) {
            moby_set_state((u8 *)a0, 5, -1);
        }
        break;
    }
    case 16: {
        if (moby_state_entered(a0)) {
            ring_game_hud_show(0);
            v->x38 = (RingGameMoby *)ring_game_spawn_ring((u8 *)a0, ring_game_spawn_distance_us * 2);
            v->x40 = (RingGameMoby *)ring_game_spawn_cover((u8 *)a0, (u8 *)v->x38);
            v->x3C = (RingGameMoby *)ring_game_spawn_pointer((u8 *)a0, v->x38, v->x4);
            v->x44 = 0x55200000;
            v->x4 = 0x20;
            ring_game_remove_mobys(0);
        }
        func_003BDA38(v->x38, 0x42, &a);
        *(vu0_q *)&b = *(vu0_q *)game_camera_position_us;
        func_00388830(&c, v->x38->xC0, ring_game_spawn_distance_us);
        vec_add_ab(&b, &c, &b);
        if (func_003887C8(&a, &b) <= 0.5f) {
            func_003BD360(v->x0);
            func_003BD360(v->x30);
            func_003BD360(v->x1C);
            v->x0 = v->x38;
            v->x30 = v->x40;
            v->x1C = v->x3C;
            v->x38 = 0;
            v->x40 = 0;
            v->x3C = 0;
            v->x54 = 0;
            v->x50 = 0;
            ring_game_update_hit_text((u8 *)a0);
            ring_game_hud_show(1);
            moby_set_state((u8 *)a0, 4, -1);
            break;
        }
        vec_sub_ab(&d, &b, &a);
        func_00388830(&d, &d, ring_game_dim_rate_us * (1.0f / 60.0f));
        func_00388830(&e, &d, (ring_game_dim_rate_us + 2.0f) * (1.0f / 60.0f));
        vec_add_ab(&v->x0->pos, &v->x0->pos, &e);
        vec_add_ab(&v->x38->pos, &v->x38->pos, &d);
        vec_add_ab(&v->x30->pos, &v->x30->pos, &e);
        vec_add_ab(&v->x40->pos, &v->x40->pos, &d);
        vec_add_ab(&v->x1C->pos, &v->x1C->pos, &e);
        vec_add_ab(&v->x3C->pos, &v->x3C->pos, &d);
        ring_game_tint_round(v->x1C, v->x2C - 1);
        ring_game_tint_round(v->x3C, v->x2C);
        ring_game_update_mobys();
        break;
    }
    case 5: {
        s32 id;
        if (moby_state_entered(a0)) {
            func_0039FE80(8, 0, a0);
            moby_set_triggered(v->x30, 1);
            ring_game_freeze_projectiles();
            v->x2C++;
            ring_game_update_round_text(a0);
            if (v->x2C >= v->x28) {
                id = a0->xB2;
                if (id & 1) {
                    if (((moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)] >> 4) & 7) != 7)
                        moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)] += 0x10;
                } else {
                    if ((moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)] & 7) != 7)
                        moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)] += 1;
                }
                ring_game_signal_won((u8 *)a0);
                moby_set_state((u8 *)a0, 6, -1);
            } else {
                if (v->x838 == 1) {
                    v->x834 = 0;
                }
                moby_set_state((u8 *)a0, 0x10, -1);
            }
            return;
        }
        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
            moby_set_state((u8 *)a0, 9, -1);
            break;
        }
        ring_game_tint_round(v->x1C, v->x2C);
        ring_game_update_mobys();
        ring_game_pulse_ring_us((u8 *)a0, 0x406040, 0x304030);
        break;
    }
    case 6: {
        if (moby_state_entered(a0)) {
            ring_game_hud_show(0);
            ring_game_remove_mobys(0);
        }
        func_003BDA38(v->x0, 0x40, &a);
        *(vu0_q *)&b = *(vu0_q *)game_camera_position_us;
        if (func_003887C8(&a, &b) <= 0.5f) {
            moby_set_state((u8 *)a0, 9, -1);
        } else {
            vec_sub_ab(&c, &b, &a);
            func_00388830(&c, &c, (ring_game_dim_rate_us + ring_game_dim_rate_us) * (1.0f / 60.0f));
            vec_add_ab(&v->x0->pos, &v->x0->pos, &c);
            vec_add_ab(&v->x30->pos, &v->x30->pos, &c);
            vec_add_ab(&v->x1C->pos, &v->x1C->pos, &c);
            ring_game_update_mobys();
        }
        ring_game_pulse_ring_us((u8 *)a0, 0x406040, 0x304030);
        break;
    }
    case 19: {
        if (moby_state_entered(a0)) {
            ring_game_init_beams((u8 *)a0);
        }
        func_003BDA38(v->x0, 0x41, &b);
        draw_callback2_add(ring_game_draw_beams, a0);
        break;
    }
    case 7: {
        if (moby_state_entered(a0)) {
            func_0039FE80(9, 0, a0);
            ring_game_hud_show_fail_prompt(1);
            if (v->x838 == 1) {
                v->x834 += 10;
                if (v->x834 > 50) {
                    v->x834 = 50;
                } else if (v->x834 < 0) {
                    v->x834 = 0;
                }
            }
            if (level_current_us == 3) {
                if (ring_game_pickup_shot_count_us >= 3) {
                    help_show(0x10A9, 0xE6);
                    screen_dim_level_l03_us[0] = 0.5f;
                    ring_game_hud_swap_prompt(1);
                    ring_game_pickup_shot_count_us = 0;
                } else if (ring_game_blocker_shot_count_us >= 3) {
                    help_show(0x10A8, 0xE5);
                    screen_dim_level_l03_us[0] = 0.5f;
                    ring_game_hud_swap_prompt(1);
                    ring_game_blocker_shot_count_us = 0;
                }
            }
        }
        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x10) {
            func_L01_00418028();
            moby_set_state((u8 *)a0, 9, -1);
            break;
        }
        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x40) {
            W_003AAD60 *w;
            func_L01_00418028();
            ring_game_hud_swap_prompt(0);
            screen_dim_level_l03_us[0] = 0.0f;
            ring_game_remove_mobys(0);
            ring_game_reset_aim((u8 *)a0);
            w = v->x0->x68;
            w->x8 = func_0037E1D8(2);
            pad_history_clear(hero_pad_us);
            ring_game_hud_show_fail_prompt(0);
            moby_set_state((u8 *)a0, 8, -1);
            break;
        }
        ring_game_tint_round(v->x1C, v->x2C);
        ring_game_update_mobys();
        draw_callback2_add(ring_game_draw_fail_tint, a0);
        ring_game_pulse_ring_us((u8 *)a0, 0x202060, 0x202040);
        break;
    }
    case 8: {
        if (ring_game_step_turn_us((u8 *)a0)) {
            func_003BEBF8(&v->x14, 1.0f, ring_game_label_round_count * (1.0f / 60.0f));
            screen_dim_level_l03_us[0] = v->x14;
            if (1.0f <= v->x14) {
                ring_game_restart_round((u8 *)a0);
                moby_set_state((u8 *)a0, 3, -1);
            }
        }
        ring_game_tint_round(v->x1C, v->x2C);
        ring_game_update_mobys();
        ring_game_pulse_ring_us((u8 *)a0, 0x604040, 0x403030);
        break;
    }
    case 9: {
        s32 t;
        ring_game_reset(a0);
        a0->x30 = 0x40;
        phoenix_saved_fog_near_intensity_us = v->x58;
        phoenix_saved_fog_far_intensity_us = v->x5C;
        phoenix_saved_fog_red_us = v->x60;
        phoenix_saved_fog_green_us = v->x61;
        phoenix_saved_fog_blue_us = v->x62;
        v->x2C = 0;
        ring_game_update_round_text(a0);
        ring_game_remove_mobys(1);
        hero_change_to_idle(0);
        func_003BDA38(a0, 0, &hero_us.pos);
        if (v->x18 >= 0x34) {
            v->x18 = -1;
        }
        t = v->x18;
        if (t != -1) {
            u8 *s = sound_slots_base_us + t * 0x80;
            if (*(RingGameMoby **)(s + 0xDC) == a0 && s[0xD0] != 0) {
                func_0039FB08(t);
            }
        }
        v->x18 = -1;
        func_003BD360(v->x0);
        func_003BD360(v->x1C);
        func_003BD360(v->x30);
        ring_game_pickup_shot_count_us = 0;
        hero_us.x25F8 = v->x4C;
        ring_game_blocker_shot_count_us = 0;
        fx_frame_reset_thunk(a0);
        music_request_track(v->x848, v->x844);
        snd_queue_command_17(0x4D);
        moby_set_state((u8 *)a0, 0xB, -1);
        break;
    }
    case 11: {
        func_0039BF98(0, 0);
        hud_health_resume();
        hud_weapon_resume();
        hud_bolts_resume();
        moby_set_state((u8 *)a0, 1, -1);
        break;
    }
    case 13: {
        s32 r;
        hero_us.x238 = 0x25;
        if (moby_state_entered(a0)) {
            func_003888C8(&b, &ring_game_hero_offset_us, a0->xC0);
            vec_add_ab(&b, &b, &a0->pos);
            hero_move_to(&b, 0, func_00389380(a0->xF8, 3.1415927f));
        }
        r = hero_move_to_status();
        if (r == 2 && hero_us.x25C0[0x42] == hero_us.x25C0[0x43]) {
            T_003AAD60 *tab = weapon_table_l03_us;

            if (func_00395E18(tab[item_weapon_rows_us.x14].x10) == 0) {
                func_00395C48(tab[item_weapon_rows_us.x14].x10);
            }
            hero_us.x25F8 = 0x14;
            hud_weapon_dismiss();
            moby_set_state((u8 *)a0, 0xE, -1);
            break;
        }
        if (a0->x96++ >= 0x12d) {
            hero_change_to_idle(0);
            hero_us.x25F8 = v->x4C;
            moby_set_state((u8 *)a0, 1, -1);
            break;
        }
        if (r == 0) {
            hero_us.x25F8 = v->x4C;
            moby_set_state((u8 *)a0, 1, -1);
        }
        break;
    }
    case 14: {
        hero_us.x238 = 0x25;
        if (moby_state_entered(a0)) {
            hud_bolts_dismiss();
            hud_weapon_dismiss();
            hud_health_dismiss();
            func_L03_004E9B18_003A9438(0x74, 1);
            hero_anim_set(0x4B, 0, 0.0f);
            vec_sub_ab(&b, game_camera_position_us, &hero_us.pos);
            func_003888C8(&b, &b, hero_us.x40);
            camera_scripted_set(0, game_camera_position_us, game_camera_position_us, 3, 120, 0);
            func_0039FE80(0xC, 0, a0);
            v->x14 = 0.0f;
        }
        func_003888C8(&b, &ring_game_hero_offset_us, a0->xC0);
        vec_add_ab(&b, &b, &a0->pos);
        vec_sub_ab(&hero_us.x100, &b, &hero_us.pos);
        hero_us.x100.z = 0.0f;
        func_003BF640(&hero_us.x100, 0.012500001f);
        StepAngleTowardTarget(hero_us.x98, 0, func_00389380(a0->xF8, 3.1415927f), 0.0174532942f);
        hero_us.x222 = 3;
        if (hero_us.xC08 & 2) {
            hero_anim_set(0x4C, 0, 7.0f);
        }
        if (hero_us.x25C4 != 0x74) {
            camera_end_current(0, 3);
            hero_us.x25F8 = v->x4C;
            moby_set_state((u8 *)a0, 1, -1);
        }
        func_003888C8(&a, &ring_game_camera_offset_us, &hero_us);
        vec_add_ab(&a, &a, &hero_us.pos);
        qzero(&c);
        func_003BDA38(a0, 1, &d);
        c.z = func_00388A28(d.x - a.x, d.y - a.y);
        c.y = -func_00388A28(func_00388800(&a, &d), d.z - a.z);
        camera_scripted_set_position(0, &a);
        camera_scripted_set_angles(0, &c);
        if (a0->x96++ >= 0x3d) {
            moby_set_state((u8 *)a0, 0xF, -1);
        }
        break;
    }
    case 15: {
        hero_us.x238 = 0x25;
        func_003BDA38(a0, 0, &b);
        if (hero_us.xC08 & 2) {
            hero_anim_set(0x4C, 0, 0.0f);
        }
        if (moby_state_entered(a0)) {
            D_L03_001E2964[0] = 0.017453292f;
            func_0037E568(0, 0x28, 1, 0.017453292f, 0.005f, 0.2f, 0.0f);
        }
        hero_us.x222 = 3;
        if (a0->x96++ < 0x15) break;
        func_003BEBF8(&v->x14, 1.0f, 0.116666675f);
        screen_dim_level_l03_us[0] = v->x14;
        if (a0->x96 < 0x29) break;
        D_L03_001E2964[0] = 1.1100293f;
        func_0037E568(0, 1, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
        camera_end_current(0, 3);
        moby_set_state((u8 *)a0, 2, -1);
        break;
    }
    case 3: {
        if (moby_state_entered(a0)) {
            v->x830 = 0;
            if (sound_stream_state_us.x76 != 6 && sound_stream_state_us.x76 != 7) {
                sound_stream_state_us.x76 = 5;
            }
            if (sound_stream_state_us.x9E != 6 && sound_stream_state_us.x9E != 7) {
                sound_stream_state_us.x9E = 5;
            }
            func_L01_00418028();
        }
        v->x0->x34 &= 0xFF7F;
        v->x1C->x34 &= 0xFF7F;
        ring_game_pulse_ring_us((u8 *)a0, 0x604040, 0x403030);
        ring_game_tint_round(v->x1C, v->x2C);
        ring_game_update_mobys();
        func_003BEBF8(&v->x14, 0.0f, ring_game_label_round_count * (1.0f / 60.0f));
        screen_dim_level_l03_us[0] = v->x14;
        if (v->x14 == 0.0f) {
            if (level_current_us == 3 && help_slots_us.xE04 == 0 && D_00143954[0] != 0) {
                if (help_show(0x15D6, 0x12B)) {
                    if (help_slots_us.x10608 == 0) {
                        help_slots_us.x10608 = 1;
                    }
                    ring_game_hud_swap_prompt(1);
                    moby_set_state((u8 *)a0, 0x11, -1);
                } else if (++v->x830 >= 0x1f) {
                    moby_set_state((u8 *)a0, 4, -1);
                }
            } else {
                moby_set_state((u8 *)a0, 4, -1);
            }
        }
        break;
    }
    case 17: {
        if ((help_state_phoenix_us.x0 == 0 && help_state_phoenix_us.x24 == -1)
            || (*(unsigned long *)(hero_pad_us + 0x1A0) & 0xF000000000)) {
            func_L01_00418028();
            pad_history_clear(hero_pad_us);
            ring_game_hud_swap_prompt(0);
            screen_dim_level_l03_us[0] = 0.0f;
            moby_set_state((u8 *)a0, 4, -1);
        }
        break;
    }
    case 2: {
        if (func_0039BEC0_003A9438(7, 1, a0, 4, 0) == 0) {
            a0->x30 = 0xFF;
            a0->x34 &= 0xFF7F;
            v->x0 = (RingGameMoby *)ring_game_spawn_ring((u8 *)a0, ring_game_spawn_distance_us);
            v->x30 = (RingGameMoby *)ring_game_spawn_cover((u8 *)a0, (u8 *)v->x0);
            v->x4 = 0x20;
            v->x1C = (RingGameMoby *)ring_game_spawn_pointer((u8 *)a0, v->x0, 0x20);
            v->x58 = phoenix_saved_fog_near_intensity_us;
            v->x5C = phoenix_saved_fog_far_intensity_us;
            phoenix_saved_fog_near_intensity_us = 100.0f;
            phoenix_saved_fog_far_intensity_us = 255.0f;
            v->x60 = phoenix_saved_fog_red_us;
            v->x61 = phoenix_saved_fog_green_us;
            v->x62 = phoenix_saved_fog_blue_us;
            phoenix_saved_fog_red_us = 0x3C;
            phoenix_saved_fog_green_us = 0x3F;
            phoenix_saved_fog_blue_us = 0x41;
            ring_game_hud_create((u8 *)a0);
            v->x848 = sound_stream_state_us.x3C == -1 ? sound_stream_state_us.x48 : sound_stream_state_us.x3C;
            music_request_track(v->x840, v->x844);
            snd_queue_command_16(0x4D);
            moby_set_state((u8 *)a0, 3, -1);
        } else {
            screen_dim_level_l03_us[0] = 0.0f;
            moby_set_state((u8 *)a0, 1, -1);
        }
        break;
    }
    case 18: {
        if (*(s32 *)(hero_pad_us + 0x1A4) & 0x800) {
            ring_game_resume((u8 *)a0);
        }
        break;
    }
    case 10: {
        RingGameMoby *m;
        if (moby_state_entered(a0)) {
            v->x34 = (RingGameMoby *)tweak_menu_create(a0);
            MuseumTweakMenuAddItem(v->x34, &v->x24, ring_game_label_seed_us, 0, 1, 1000000);
            MuseumTweakMenuAddItem(v->x34, &v->x28, ring_game_label_round_count_us, 0, 1, 4);
            for (i = 0; i < 4; i++) {
                s32 *p = &v->rec[i].x10;
                MuseumTweakMenuAddItem(v->x34, p, ring_game_label_round_heading_us, 4, *p, *p);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x0, ring_game_label_speed_us, 1, 1, 4);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x4, ring_game_label_seed_offset_us, 0, -1, 1000000);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x10, ring_game_label_interval_us, 0, 1, 1000);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x14, ring_game_label_pickup_percent_us, 2, 0, 100);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x15, ring_game_label_hazard_percent_us, 2, 10, 100);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x16, ring_game_label_blocker_percent_us, 2, 0, 100);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x17, ring_game_label_ramp_mode_us, 2, 0, 1);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x18, ring_game_label_max_per_wave_us, 2, 1, 8);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x19, ring_game_label_min_per_wave_us, 2, 0, 7);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x1A, D_L03_001DE738_003A9438, 2, 0, 100);
                MuseumTweakMenuAddItem(v->x34, &v->rec[i].x1C, D_L03_001DE748_003A9438, 0, 0, 1000);
            }
        }
        message_slot_show(0, 1, 0, 1, 0, 0, 0);
        m = v->x34;
        if (m == 0 || m->xAA != 0x118A || m->x20 == 0xFE || m->x20 == 0xFD) {
            moby_set_state((u8 *)a0, 1, -1);
        }
        break;
    }
    }
    v->xD0 = (level_frame_count_us % 359) * 0.017453292f;
    joint_layer_drive(a0, v->x70, 3, 0.03f, 0.3f);
    if (a0->x31 != 0) {
        s32 period = 120;
        k = level_frame_count_us % period;
        a0->x78 = PulseColor(0x404040, 0x202020, k * 6.2831855f / period - 3.1415927f);
    }
    a0->x96++;
}
/* localdecomp:end func_L03_003A9438 */

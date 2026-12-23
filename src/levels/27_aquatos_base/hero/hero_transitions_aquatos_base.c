#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_27.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l27_001d6740.h"
#include "names/levels/single/d_l27_001dbdb0.h"
#include "names/levels/single/d_l27_002f8a50.h"
#include "vu0.h"

/* localdecomp:start func_L27_004D7CD8 */
/* `hero_transitions_aquatos_base`: the hero's state decider (Aquatos), a 178-way switch on the state at `hero`+0x25C4
   (Opus family B, 2026-11-08; built from retail and the rac2 decider twins, case bodies in retail's order).
   The file needs @ps2as and its div.s padding row (config/levels/divs_nops.txt). The tuning floats at
   0x1DBxxx are read as a small-data array (docs/GLOBALS.md); abs.s is fabs_asm() at every site (vu0.h). */
typedef int u128_t __attribute__((mode(TI)));
typedef u128_t s128;
#define NULL ((void *)0)
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern u8 item_weapon_rows[];
extern char D_00188660[];
extern char hero[];
extern char D_00189F10[];
extern u8 quick_select_pause[];
extern u8 heli_pack_owned[];
extern s32 D_001A79F0;
extern f32 hero_walk_tunables[] __attribute__((section(".sdata")));
extern f32 D_L27_001DBCD0;
__asm__(".extern D_L27_001DBCD0, 4");
extern s32 hero_walk_start_keyframe_second;
__asm__(".extern D_L27_001DBDB4, 16");
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L27_001D6740, 16");
extern s32 level_custom_gravity;
__asm__(".extern D_L27_001D673C, 16");
extern u8 camera_setting[];
extern f32 hero_death_fall_height;
__asm__(".extern D_L27_001DE9B0, 16");
extern s32 D_L27_002D3EF0[];
extern s32 D_L27_001DE8C8;
extern u8 D_001D60F8;
extern s32 D_L27_001DBC50[2];
__asm__(".extern D_L27_001DBC50, 8");
extern s32 D_L27_001DBC60[2];
__asm__(".extern D_L27_001DBC60, 8");
extern s32 hero_walk_start_keyframes[2];
__asm__(".extern D_L27_001DBDB0, 8");
extern char hero_fidget_rows_aquatos_base[];
extern char D_L27_002F6CC0[];
typedef struct { s32 w[11]; } Rec2C;
extern Rec2C hero_attack_rows[];
extern char weapon_data_table_aquatos_base[];
extern char camera_transform_aquatos_base[];
s32 func_002761F8(void *, void *, s32, void *, s32);
s32 func_00277258(void *, s32, void *, f32);
s32 timer_tick(void *);
s32 timer_tick_short(s16 *);
void func_00282CC0(void *, void *, void *);
void vec_scale(void *, void *, f32);
f32 vec_length(void *);
f32 func_00282E20(void *);
f32 vec_length_xy(void *);
f32 vec_distance(void *, void *);
f32 vec_distance_xy(void *, void *);
void func_00282F20(void *, void *, f32);
f32 fast_cos(f32);
f32 fast_sin(f32);
f32 angle_add(f32 a0, f32 a1);
f32 angle_between(f32 a0, f32 a1);
void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
void quick_select_ring_init(u8 *object);
void quick_select_ring_update(s8 *);
s32 quick_select_ring_draw(s8 *);
void clank_ring_init(void *a0);
void clank_ring_update(u8 *object);
void clank_ring_draw();
void moby_point_position(s8 *a0, s32 a1, s8 *a2);
void moby_anim_blend(u8 *object, s32 animation, s32 frame, s32 rate);
s32 rand_int(s32 a0, s32 a1);
f32 rand_range(f32 a0, f32 a1);
f32 approach_float(f32 *value, f32 target, f32 step);
void vec_clamp_length(f32 *, f32);
s32 pad_button_for(s32 a0, s32 a1);
s32 hero_pad_button_for(s32 a0);
s32 hero_idle_anim(s32 arg);
u32 hero_sequence_passthrough(u32 param_1);
void hero_footstep_with_delayed_entry(void);
void hero_footstep_sound(s32 kind, s32 side, s32 play_sound, s32 duration);
void hero_sounds_stop(void);
void hero_anim_rate_to_frame(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void hero_water_splash(s32 dust, s32 debris, s32 model);
s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
s32 hero_detect_ledge(s8 *, s8 *, s8 *);
s32 hero_item_in_slot(s32 index);
void hero_fire_stop(void);
void hero_death_done(void);
s32 moby_is_wrench(u8 *object);
s32 hero_camera_allowed(void);
s32 hero_strafe_off_camera(f32 x);
s32 func_L00_002B3998(f32 value);
void hero_stick_move(s32, f32);
void hero_walk_target(void);
s32 hero_play_sound(s32 index, s32 flags);
s32 hero_flip_window(void);
s32 hero_strafe_side(void);
void hero_sound_stop(s32);
void hero_item_switch(s32);
s32 hero_change_state_aquatos_base(s32, s32);
void hero_change_to_idle(s32 a0);
s32 hero_glove_throw_check(void);
s32 hero_leave_water(void);
s32 hero_enter_water(void);
s32 func_L27_004D59A0(void);
s32 hero_walk_jump(s32 arg0, s32 arg1);
void hero_walk_anim(void);
void hero_show_back_mobys(void);
s32 hero_fidget_pick(s32 *selected);
void hero_stand_transitions(void);
s32 hero_crouch_jump(void);
s32 hero_ground_ahead(void);
s32 func_L01_00507268(void);
void hero_lock_on(void);
void hero_quick_switch_button(void);
void hero_quick_switch(void);
void clank_fidget(void);
void hero_anim_set(s32 a0, s32 a1, f32 f12);
void hero_clear_queued_sequence(void);
void hero_anim_jump_next_step(s32 value);
f32 hero_ticks_to_land(f32 time, f32 acceleration, f32 height);
void configure_hero_point_effect_emission(s16, u8, u8, u8, f32, f32);
void func_L00_002D36E0(f32 *p, s32 flag, f32 x, f32 y, f32 z);
f32 hero_up_component(s8 *in);
void hero_set_up_component(void *dst, void *src, f32 k);
f32 hero_ticks_to_apex(f32 *a0, f32 *a1, s32 *out, f32 scale);
void hud_bolts_show(s32 argument);
void hud_health_show(s32 argument);
f32 func_L00_0031B9F8(f32 *a0, f32 *a1, s32 *a2, f32 factor);
f32 func_L00_0031CDD0(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
void moby_set_triggered(u8 *entity, s32 enabled);
s32 pad_pressed_within(s32 mask, s32 arg1, s32 a2, s32 a3);
void func_002E59F8(s32 a0);
void *particle_spawn_jet(s8 *object,void *position,f32 *velocity,s32 *config,s32 flag);
s32 func_L00_00341820(void *path, void *out, s32 *index, f32 *offset, s32 wrap, f32 step);
s32 func_L00_00341FA8(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
void func_L00_0038B888(void *position,s32 count);
s32 camera_look_blocked(s32);
s32 hero_hit_check(s32);
s32 func_L00_002AD868(s8 *, void **, s128 *, void *, void *, s32 *, void *, s32, s32);

void func_L18_002C4000(void);
void hero_transitions_aquatos_base(void) {
    f32 point[4] __attribute__((aligned(16)));
    f32 point_b[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 fidget_index;
    s32 press_age;
    s32 apex_ticks;
    s32 jump_press_age;
    s32 apex_ticks_45;
    s32 apex_ticks_54;
    u8 *ratchet_moby;
    s32 entry_state_type;
    s32 entry_substate;
    s32 anim;
    s32 prev_state;

    ratchet_moby = FLD(hero, u8 *, 0x25C0);
    entry_state_type = FLD(hero, s32, 0x25CC);
    entry_substate = FLD(hero, s32, 0x25C8);
    anim = FLD(ratchet_moby, u8, 0x43);
    if (FLD(hero, s32, 0x234) != 0) {
        hero_hit_check(0);
    } else if (hero_hit_check(1) != 0) {
        goto end;
    }
    hero_lock_on();
    if ((FLD(hero, s32, 0x2850) <= 0) && ((FLD(hero, s32, 0x25C4) == 0) || (FLD(hero, s32, 0x25C4) == 2))) {
        hero_change_state_aquatos_base(0x39, 1);
        goto end;
    }
    if (func_L27_004D59A0() != 0) {
        goto end;
    }
    if ((hero_enter_water() != 0) || (hero_leave_water() != 0) || (hero_glove_throw_check() != 0)) {
        goto end;
    }
    if (((FLD(hero_pad, s32, 0x1A4) & 0x10) || (FLD(hero_pad, s32, 0x1C4) & 0x10)) && (FLD(hero, u8, 0x121C) != 2)
        && (D_L27_002D3EF0[0] == 0) && (quick_select_pause[0] == 0) && (D_L27_001DE8C8 >= 8) && (FLD(hero, s32, 0x25C4) != 0x58)) {
        if (((FLD(hero, u8, 0x25ED) == 0) || (FLD(hero, u8, 0x25E4) == 1) || (FLD(hero, s16, 0x1D2) != 0))
            && ((FLD(hero, u8, 0x25E8) == 0) || (FLD(hero, u8, 0x25E4) == 1) || (FLD(hero, s16, 0x1D2) != 0))
            ) {
            switch (FLD(hero, u8, 0x25E4)) {
            case 0:
            case 3:
                if (FLD(hero, s16, 0x2882) != 0) {
                    FLD(hero, s16, 0x287E) = 0x16;
                } else {
                    FLD(hero, s16, 0x287E) = 0xC;
                }
                front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
                hud_health_show(0x12C);
                hud_bolts_show(0x96);
                break;
            case 1:
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
                break;
            }
        }
    }
    hero_quick_switch_button();
    hero_quick_switch();
    if ((FLD(hero, f32, 0x88) < hero_death_fall_height) && (FLD(hero, f32, 0x33C) > 2.0f) && (FLD(hero, u8, 0x25E4) != 2)
        && (FLD(hero, s32, 0x25C4) != 0x79)) {
        hero_change_state_aquatos_base(0x79, 1);
        goto end;
    }
    /* One case per hero state; `hero_change_state_aquatos_base` changes the state (enums/hero_state.h names the
       common ones). */
    switch (FLD(hero, u32, 0x25C4)) {
    case 0x0:
    {
        s32 cur;
        u8 *back_moby;
        if ((FLD(hero_pad, s32, 0x1A0) & hero_pad_button_for(pad_button_for(4, 0)))
            && ((FLD(hero, u8, 0x25E4) != 0) || (camera_setting[0] != 2) || (FLD(hero, s32, 0x1228) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_aquatos_base(1, 1);
            goto end;
        }
        hero_clear_queued_sequence();
        if (FLD(hero, u8, 0x2877) != 0) {
            hero_change_state_aquatos_base(0x87, 1);
            goto end;
        }
        {
        s32 one = 1;
        FLD(hero, s8, 0x1436) = 0;
        if (FLD(hero, s32, 0x1314) == 2) {
            back_moby = FLD(hero, u8 *, 0x12F0);
            if ((back_moby != NULL) && (FLD(back_moby, u8, 0x60) & 2) && (FLD(back_moby, u8, 0x43) != one)) {
                moby_anim_blend(back_moby, one, 0, 6);
            }
            back_moby = FLD(hero, u8 *, 0x12F4);
            if ((back_moby != NULL) && (FLD(back_moby, u8, 0x60) & 2) && (FLD(back_moby, u8, 0x43) != 1)) {
                moby_anim_blend(back_moby, 1, 0, 6);
            }
        }
        }
        if ((FLD(D_L27_002F6CC0, f32, 0x258) > 0.61086524f) || (FLD(D_L27_002F6CC0, f32, 0x254) > 0.43633232f)) {
            back_moby = FLD(hero, u8 *, 0x12F0);
            if ((back_moby != NULL) && (FLD(back_moby, u8, 0x43) != 1)) {
                moby_anim_blend(back_moby, 1, 0, 0xA);
            }
            back_moby = FLD(hero, u8 *, 0x12F4);
            if ((back_moby != NULL) && (FLD(back_moby, u8, 0x43) != 1)) {
                moby_anim_blend(back_moby, 1, 0, 0xA);
            }
        }
        cur = hero_sequence_passthrough(FLD(ratchet_moby, u8, 0x43));
        if ((cur == hero_idle_anim(0)) && (FLD(hero, s32, 0x1228) != 0x12)) {
            if (hero_fidget_pick(&fidget_index) != 0) {
                u8 *row;
                FLD(hero, s16, 0x208) = 0x64;
                FLD(hero, s32, 0x27F8) = fidget_index;
                row = hero_fidget_rows_aquatos_base + fidget_index * 0x70;
                FLD(row, s32, 0x60) = FLD(row, f32, 0x5C) * 50.0f;
                if (FLD(row, s32, 0x44) != 0) {
                    hero_change_state_aquatos_base(0x3C, 1);
                } else {
                    hero_anim_set(FLD(row, s32, 0x48), 0, 10.0f);
                }
            }
        } else if (FLD(hero, s32, 0xC08) & 2) {
            s32 keep_firing = 0;
            if ((FLD(hero, u8, 0x25E9) != 0) && (FLD(hero, u8, 0x25EB) != 0) && ((FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) == FLD(hero, s32, 0x2830)) || (FLD(hero, s32, 0xE78) != 0))) {
                keep_firing = 1;
            }
            if (keep_firing == 0) {
                FLD(hero, s8, 0x25E9) = 0;
                if (hero_idle_anim(0) == 0x4A) {
                    hero_anim_set(hero_idle_anim(0), 0, 15.0f);
                } else {
                    hero_anim_set(hero_idle_anim(0), 0, -2.0f);
                }
            }
        }
        if (FLD(hero, s32, 0x1B8) >= 9) {
            u8 *back_clank = FLD(hero, u8 *, 0x12F4);
            if ((back_clank != NULL) && (FLD(back_clank, u8, 0x43) == 1) && (timer_tick(hero + 0x2870) != 0) && (FLD(D_L27_002F6CC0, f32, 0x258) < 0.55850536f) && (FLD(D_L27_002F6CC0, f32, 0x254) < 0.34906584f) && (FLD(hero, s32, 0x1314) == 2)) {
                FLD(hero, s32, 0x2870) = rand_int(0x5C, 0xE1);
                clank_fidget();
            }
        }
        if ((FLD(hero, u8, 0x25E9) != 0) && (FLD(hero, s32, 0xC0C) == 0) && (FLD(hero, u8, 0x25EB) != 0) && (FLD(hero, s16, 0x2874) == 0)
            && ((camera_setting[0] != 1) || (fabs_asm(FLD(hero, f32, 0x15A0)) < 0.17453292f))) {
            s32 back_item = hero_item_in_slot(0);
            if (back_item != FLD(hero, s32, 0x2834)) {
                hero_fire_stop();
            } else {
                s32 a = FLD(weapon_data_table_aquatos_base + item_weapon_rows[back_item] * 0xF0, s32, 0x24);
                if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != a) {
                    if (FLD(hero, s32, 0xE78) != 0) {
                        FLD(hero, s32, 0xE84) = 1;
                    }
                    FLD(hero, s32, 0x2830) = a;
                    hero_anim_set(a, 0, -4.0f);
                }
            }
        }
        hero_stick_move(0, 1.0f);
        if ((FLD(hero, u8, 0x147C) != 0) && (FLD(hero, s16, 0x36C) == 0)) {
            hero_change_state_aquatos_base(0x7B, 1);
            goto end;
        }
        if ((FLD(hero, s16, 0x36E) >= 4) && (FLD(hero, f32, 0x33C) > 0.4f)) {
            if ((FLD(hero, s32, 0x25D0) != 8) || (FLD(hero, s32, 0x1B8) >= 0xC)) {
                hero_change_state_aquatos_base(6, 1);
                goto end;
            }
            break;
        }
        if (FLD(hero, s16, 0x1E0) != 0) {
            break;
        }
        {
            s32 ok = 1;
            if ((FLD(hero, s32, 0x25D0) == 1) || (FLD(hero, s32, 0x25D0) == 0x1D)) {
                if (FLD(hero, s32, 0x1B8) <= 3) {
                    ok = 0;
                }
            }
            if (ok && (FLD(hero, s16, 0x368) != 1)) {
                if (hero_walk_jump((FLD(hero, s16, 0x1EE) != 0) ? 1 : 6, 0) != 0) {
                    break;
                }
            }
        }
        if ((FLD(hero, s16, 0x368) == 1) && (gravity_cylinder_mode == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0)) {
            hero_change_state_aquatos_base(0x73, 1);
            goto end;
        }
        if ((FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0)) && (FLD(hero, s32, 0x360) != 0)) {
            if ((FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != 0x1A) || !(FLD(hero, f32, 0xC18) < 108.0f)) {
                hero_change_state_aquatos_base(4, 1);
                goto end;
            }
        }
        {
            s32 go = 1;
            s32 off_camera;
            if (((FLD(hero, s32, 0x25D0) == 1) || (FLD(hero, s32, 0x25D0) == 0x1D)) && (FLD(hero, s32, 0x1B8) < 0x14) && (FLD(hero, s16, 0x368) != 1)) {
                hero_stick_move(0, 1.0f);
                if ((angle_between(FLD(hero, f32, 0x1A0), FLD(camera_transform_aquatos_base, f32, 0x18)) > 1.2217305f) && (vec_distance(hero + 0x80, camera_transform_aquatos_base) < 2.5f)) {
                    go = 0;
                }
            }
            off_camera = hero_strafe_off_camera(0.17453292f);
            if (go == 0) {
                break;
            }
            if ((off_camera != 0) || (FLD(hero, f32, 0x2838) > 0.22f)) {
                s32 side = FLD(hero, u8, 0x147F);
                hero_footstep_sound(side, 0, 0, 0x1E);
                hero_footstep_sound(side, 1, 0, 0x1E);
                hero_change_state_aquatos_base(2, 1);
                goto end;
            }
        }
        break;
    }
    case 0x3C:
        if ((FLD(hero_pad, s32, 0x1A0) & hero_pad_button_for(pad_button_for(4, 0))) && ((FLD(hero, u8, 0x25E4) != 0) || (camera_setting[0] != 2) || (FLD(hero, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_aquatos_base(1, 1);
            break;
        }
        if ((FLD(hero, s16, 0x36E) != 0) || (FLD(hero_pad, s32, 0x1A0) & pad_button_for(0x40, 0)) || (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
            hero_change_state_aquatos_base(0x3D, 1);
            break;
        }
        hero_walk_target();
        if (FLD(hero, f32, 0x1B0) > 0.0f) {
            hero_change_state_aquatos_base(0x3D, 1);
            break;
        }
        if (FLD(hero, s32, 0xC08) & 2) {
            hero_show_back_mobys();
            hero_change_state_aquatos_base(0, 1);
        }
        break;

    case 0x3D:
        if (FLD(hero, s32, 0x1B8) < 8) {
            break;
        }
        hero_show_back_mobys();
        if (FLD(hero, s16, 0x36E) != 0) {
            hero_change_state_aquatos_base(6, 1);
            break;
        }
        if (hero_walk_jump(6, 0) != 0) {
            break;
        }
        if (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0)) {
            hero_change_state_aquatos_base(4, 1);
            break;
        }
        hero_walk_target();
        if (FLD(hero, f32, 0x1B0) > 0.0f) {
            hero_change_state_aquatos_base(2, 1);
            break;
        }
        hero_change_state_aquatos_base(0, 1);
        break;

    case 0x39:
    case 0x43:
    case 0x56:
    case 0x63:
    case 0x6C:
    case 0x82:
    case 0x84:
    case 0x9F:
    case 0xA0:
        if ((FLD(hero, s32, 0xC08) & 2) || (FLD(hero, u8, 0x25F1) != 0)) {
            if (FLD(hero, s16, 0x21E) != 0) {
                FLD(hero, u8, 0x25F1) = 1;
                FLD(hero, s32, 0xC00) = 0;
                timer_tick_short(hero + 0x21E);
                return;
            }
            if ((FLD(hero, s32, 0x25C4) == 0xA0) && (FLD(hero, s32, 0x1B8) < 0x44)) {
                return;
            }
            hero_death_done();
            return;
        }
        if (timer_tick(hero + 0x23C) == 2) {
            hero_death_done();
        }
        break;
    case 0x32:
    case 0x34:
    {
        u32 cur_state = FLD(hero, u32, 0x25C4);
        if (cur_state == 0x32) {
            f32 h;
            FLD(hero, f32, 0xC00) = FLD(hero, f32, 0x1B4) * 12.5f;
            if (FLD(hero, f32, 0xC00) < 0.25f) {
                FLD(hero, f32, 0xC00) = 0.25f;
            }
            if (FLD(hero, f32, 0xC00) > 0.75f) {
                FLD(hero, f32, 0xC00) = 0.75f;
            }
            if ((FLD(hero, u32, 0x25C4) == cur_state) && !(FLD(hero_pad, s32, 0x1A0) & 0xC0) && ((h = FLD(hero, f32, 0xC18)) > 9.0f) && (h < 19.0f) && (FLD(hero, s32, 0x25C8) != 1) && (FLD(hero, f32, 0x2838) < 0.1f) && (FLD(hero, f32, 0x1B4) < 0.040000003f)) {
                hero_change_state_aquatos_base(0x33, 1);
                break;
            }
        }
        if ((FLD(hero, s16, 0x2884) == 0) && (FLD(hero_pad, s32, 0x1A0) & 0xA)) {
            if ((FLD(hero, u32, 0x25C4) == 0x32) && (FLD(hero, s32, 0x1B8) >= 0x12)) {
                hero_change_state_aquatos_base(0x34, 1);
                break;
            }
        } else if (FLD(hero, u32, 0x25C4) == 0x34) {
            if (FLD(hero, f32, 0x2838) > 0.5f) {
                hero_change_state_aquatos_base(0x32, 1);
                break;
            }
        }
        if (FLD(hero, u32, 0x25C4) == 0x34) {
            s32 pad = FLD(hero_pad, s32, 0x1A0);
            if (!(pad & 0xC0) && (FLD(hero, s32, 0x25C8) != 1) && (FLD(hero, f32, 0x2838) < 0.7f) && !(pad & 0xA)) {
                hero_change_state_aquatos_base(0x33, 1);
            }
        }
        break;
    }

    case 0x33:
    {
        s32 pad;
        if ((FLD(hero, s32, 0xC08) & 2) && (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != 0x37)) {
            hero_anim_set(0x37, 0, 9.0f);
        }
        if ((FLD(hero, f32, 0x2838) > 0.2f) || ((pad = FLD(hero_pad, s32, 0x1A0)) & 0xC0) || ((FLD(hero, s16, 0x2884) == 0) && (pad & 0xA))) {
            if (FLD(hero, s16, 0x2884) != 0) {
                hero_change_state_aquatos_base(0x32, 1);
            } else if (FLD(hero_pad, s32, 0x1A0) & 0xA) {
                hero_change_state_aquatos_base(0x34, 1);
            } else {
                hero_change_state_aquatos_base(0x32, 1);
            }
        }
        break;
    }

    case 0x36:
        if ((FLD(hero, s16, 0x1F8) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (FLD(hero, s32, 0x1B8) >= 9)) {
            hero_change_state_aquatos_base(0x12, 1);
            break;
        }
        FLD(hero, u8, 0x25E8) = 1;
        if ((FLD(hero, s16, 0x1FE) == 0) && (FLD(FLD(FLD(hero, u8 *, 0x25C0), u8 *, 0x24), s32, 0x120) != 0)) {
            if ((pad_pressed_within(0x80, 6, 0, 0) != 0) || ((FLD(hero, s16, 0x2884) == 0) && (pad_pressed_within(0xA, 6, 0, 0) != 0))) {
                if (FLD(hero, s16, 0x2884) != 0) {
                    hero_change_state_aquatos_base(0x32, 1);
                } else if (FLD(hero_pad, s32, 0x1A0) & 0xA) {
                    hero_change_state_aquatos_base(0x34, 1);
                } else {
                    hero_change_state_aquatos_base(0x32, 1);
                }
                break;
            }
        }
        if ((FLD(hero, u8, 0x25EA) != 0) && (FLD(hero, f32, 0x2848) < 0.4f) && (hero_change_state_aquatos_base(0, 0) != 0)) {
            hero_anim_set(hero_idle_anim(0), 0, 15.0f);
        }
        if ((FLD(hero, f32, 0x2838) > 0.2f) && (FLD(hero, s32, 0x1B8) >= 9)) {
            hero_change_state_aquatos_base(0x35, 1);
        }
        break;

    case 0x35:
        if ((FLD(hero, s16, 0x1F8) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0)) {
            hero_change_state_aquatos_base(0x12, 1);
            break;
        }
        if ((FLD(hero, s16, 0x1FE) == 0) && (FLD(FLD(FLD(hero, u8 *, 0x25C0), u8 *, 0x24), s32, 0x120) != 0) && (pad_pressed_within(0x80, 6, 0, 0) != 0)) {
            if (FLD(hero, s16, 0x2884) != 0) {
                hero_change_state_aquatos_base(0x32, 1);
            } else if (FLD(hero_pad, s32, 0x1A0) & 0xA) {
                hero_change_state_aquatos_base(0x34, 1);
            } else {
                hero_change_state_aquatos_base(0x32, 1);
            }
            break;
        }
        if ((FLD(hero, f32, 0x2838) < 0.1f) && (FLD(hero, f32, 0x1B4) == 0.0f) && (FLD(hero, s32, 0x728) == 0)) {
            hero_change_state_aquatos_base(0x36, 1);
        }
        break;

    case 0x78:
        if (FLD(hero, s32, 0x2850) <= 0) {
            hero_change_state_aquatos_base(0x6C, 1);
            hero_anim_set(0x4F, 0x28, 15.0f);
        } else if (FLD(hero, s32, 0xC08) & 2) {
            hero_change_state_aquatos_base(0x33, 1);
        } else if (FLD(hero, s32, 0x1B8) >= 0x2B) {
            hero_change_state_aquatos_base(0x33, 0);
        }
        break;
    case 0x77:
        if (FLD(hero, s32, 0x2850) <= 0) {
            hero_change_state_aquatos_base(0x6C, 1);
            hero_anim_set(0x4F, 0x25, 15.0f);
        } else if (FLD(hero, s32, 0x1B8) >= 0x2B) {
            hero_change_state_aquatos_base(0x36, 0);
        }
        break;
    case 0x1:
    {
        u8 *p;
        s32 ok;
        s32 timed_out;
        s32 anim;
        if ((FLD(hero, u8, 0x25E4) == 0) && ((FLD(hero, u8, 0x25EB) == 0) || (FLD(hero, u8, 0x25E5) != 0))) {
            if (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0)) {
                hero_anim_set(0xD, 0, 7.0f);
            } else {
                s32 a = hero_idle_anim(1);
                if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != a) {
                    hero_anim_set(a, 0, 7.0f);
                }
            }
        }
        p = FLD(hero, u8 *, 0x1200);
        ok = 1;
        if ((p != NULL) && (moby_is_wrench(p) != 0)) {
            if ((FLD(p, u8, 0x20) != 0) && (hero_camera_allowed() == 0)) {
                ok = 0;
            }
        }
        timed_out = 0;
        if (FLD(hero, u8, 0x25E5) == 0) {
            timed_out = FLD(hero, s32, 0x1B8) >= 0x1A;
        }
        if ((!(FLD(hero_pad, s32, 0x1A0) & pad_button_for(4, 0)) && ok) || timed_out) {
            if (FLD(hero, u8, 0x25E4) != 0) {
                hero_change_to_idle(0);
            } else if (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0)) {
                hero_change_state_aquatos_base(4, 1);
            } else {
                hero_change_state_aquatos_base(0, 0);
                anim = hero_idle_anim(1);
                if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != anim) {
                    hero_anim_set(anim, 0, 7.0f);
                }
            }
        }
        break;
    }

    case 0x2F:
        if (!(FLD(hero_pad, s32, 0x1A0) & FLD(hero, s32, 0x1210)) && (FLD(hero, s16, 0x1EC) == 0)) {
            if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) == 0x31) {
                hero_change_state_aquatos_base(0, 0);
            } else {
                hero_change_state_aquatos_base(0, 1);
            }
        }
        break;

    case 0x14:
    {
        u8 *row;
        s32 press_window;
        if (FLD(hero, u32, 0x25C4) == 0x14) {
            s32 n = (s32)(hero_ticks_to_land(60.0f, 0.052f, -1.0f));
            f32 c00 = FLD(hero, f32, 0xBE0);
            s32 top = 0x1A;
            if (c00 == 0.0f) {
                FLD(hero, f32, 0xC00) = 0.33f;
            } else if ((c00 != 0.0f) && (FLD(hero, s16, 0x36E) != 0) && (n != 0) && (((f32)top - FLD(hero, f32, 0xC18)) > 1.0f)) {
                hero_anim_rate_to_frame((f32)top, (f32)n, 0.5f, -1.0f);
                if ((FLD(hero, f32, 0x33C) < 0.7f) && (FLD(hero, f32, 0xC00) < 0.75f)) {
                    FLD(hero, f32, 0xC00) = 0.75f;
                }
            } else if ((FLD(hero, s16, 0x36E) == 0) && (FLD(hero, f32, 0xC18) < (f32)top)) {
                FLD(hero, f32, 0xC00) = 2.0f;
            } else {
                FLD(hero, f32, 0xC00) = 1.0f;
            }
        }
        row = (u8 *)&hero_attack_rows[FLD(hero, s16, 0xBDC)];
        press_window = ((s32)(FLD(hero, f32, 0xC18)) - FLD(row, s32, 0xC)) * 2;
        if ((f32)FLD(row, s32, 0x14) < FLD(hero, f32, 0xC18)) {
            if (FLD(hero, s32, 0xC0C) != 0) {
                break;
            }
            if (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) {
                if (!(FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
                    hero_change_state_aquatos_base(7, 1);
                    break;
                }
                if (hero_crouch_jump() != 0) {
                    break;
                }
            }
        }
        if ((FLD(hero, s32, 0xC0C) == 0) && ((f32)FLD(row, s32, 0x18) < FLD(hero, f32, 0xC18))) {
            hero_change_state_aquatos_base(0, 0);
        }
        break;
    }

    case 0x13:
    case 0x15:
    {
        u8 *row = (u8 *)&hero_attack_rows[FLD(hero, s16, 0xBDC)];
        s32 press_window = ((s32)(FLD(hero, f32, 0xC18)) - FLD(row, s32, 0xC)) * 2;
        u32 cur_state = FLD(hero, u32, 0x25C4);
        s32 lim;
        f32 h;
        if (cur_state == 0x15) {
            press_window = 7;
        }
        if ((f32)FLD(row, s32, 0x14) < FLD(hero, f32, 0xC18)) {
            if (FLD(hero, s32, 0xC0C) != 0) {
                goto tail13;
            }
            if ((cur_state != 0x15) || (FLD(hero, s16, 0x368) != 1)) {
                if (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) {
                    if (!(FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
                        hero_change_state_aquatos_base(7, 1);
                        break;
                    }
                    if (hero_crouch_jump() != 0) {
                        break;
                    }
                }
            }
        }
        if (FLD(hero, s32, 0xC0C) != 0) {
            goto tail13;
        }
        if (FLD(hero, f32, 0xC18) > 34.0f) {
            if (FLD(hero, f32, 0x2838) > 0.9f) {
                hero_change_state_aquatos_base(2, 0);
                if (FLD(hero, u32, 0x25C4) == 2) {
                    hero_anim_set(3, hero_walk_start_keyframes[FLD(hero, s32, 0x25C8)], 11.0f);
                }
                break;
            }
        }
        if (FLD(hero, s32, 0xC0C) != 0) {
            goto tail13;
        }
        lim = FLD(row, s32, 0x18);
        h = FLD(hero, f32, 0xC18);
        if ((f32)lim < h) {
            if (FLD(hero, f32, 0x2838) > 0.8f) {
                hero_change_state_aquatos_base(2, 1);
                break;
            }
            if (((f32)(lim + 5) < h) || (FLD(hero, s32, 0xC08) & 2)) {
                hero_change_state_aquatos_base(0, 0);
            }
            break;
        }
    tail13:
        if (FLD(hero, u32, 0x25C4) == 0x15) {
            if ((FLD(hero, s32, 0x1228) != 9) && (FLD(hero, s32, 0x1228) != 0x7F)) {
                hero_change_state_aquatos_base(0, 1);
                break;
            }
            if ((FLD(hero, u32, 0x25C4) == 0x15) && (FLD(hero, s32, 0x1B8) >= 0x54) && (FLD(hero, s32, 0xC24) < 0x1A)) {
                hero_anim_jump_next_step(2);
                FLD(hero, s32, 0xC24) = 0x1A;
            }
        }
        break;
    }

    case 0x88:
        if (FLD(hero, f32, 0xC18) > 37.0f) {
            if (FLD(hero, s32, 0xC0C) != 0) {
                goto tail88;
            }
            if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) {
                if (!(FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
                    hero_change_state_aquatos_base(7, 1);
                    break;
                }
                if (hero_crouch_jump() != 0) {
                    break;
                }
            }
        }
        if (FLD(hero, s32, 0xC0C) != 0) {
            goto tail88;
        }
        if (FLD(hero, f32, 0xC18) > 37.0f) {
            hero_change_state_aquatos_base(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, 12.0f);
            break;
        }
    tail88:
        if ((FLD(hero, u32, 0x25C4) == 0x15) && (FLD(hero, s32, 0x1B8) >= 0x54) && (FLD(hero, s32, 0xC24) < 0x1A)) {
            hero_anim_jump_next_step(2);
            FLD(hero, s32, 0xC24) = 0x1A;
        }
        break;
    case 0x7C:
        if (FLD(hero, s32, 0xC08) & 2) {
            hero_change_state_aquatos_base(0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x75:
    {
        s32 n;
        s32 off_camera;
        u32 cur_state;
        if ((FLD(hero, u8, 0x3EE) != 0) && ((FLD(ratchet_moby, f32, 0x44) > 0.9f) || (FLD(ratchet_moby, u8, 0x42) != 0xFF))) {
            FLD(hero, u8, 0x3EE) = 0;
        }
        if ((FLD(hero, u8, 0x147C) != 0) && (FLD(hero, s16, 0x36C) == 0)) {
            hero_change_state_aquatos_base(0x7B, 1);
            break;
        }
        if ((FLD(hero, s16, 0x36E) >= 6) && ((FLD(hero, s32, 0x25D4) != 0x12) || (FLD(hero, u8, 0x25EA) == 0)) && (FLD(hero, f32, 0x33C) > 1.35f) && (hero_ground_ahead() == 0)) {
            hero_change_state_aquatos_base(6, 1);
            break;
        }
        n = 7;
        if (FLD(hero, s16, 0x1EE) != 0) {
            n = 1;
        }
        if ((pad_pressed_within(pad_button_for(0x40, 0), n, 0, 0) != 0) && ((FLD(hero, s16, 0x36E) < 7) || (FLD(hero, f32, 0x33C) < 0.5f) || (FLD(hero, s16, 0x202) != 0))) {
            hero_stick_move(0, 1.0f);
            if (hero_walk_jump(n, 1) != 0) {
                break;
            }
            if ((FLD(hero, f32, 0x2838) > 0.85f) && (FLD(hero, s16, 0x1434) == 0) && ((FLD(hero, s32, 0x16B0) != 1) || (pad_pressed_within(0x28, 2, 0, 0) == 0))) {
                hero_change_state_aquatos_base(9, 1);
            } else {
                hero_change_state_aquatos_base(7, 1);
            }
            break;
        }
        if (FLD(hero, s16, 0x36E) != 0) {
            break;
        }
        if (((FLD(hero, u8, 0x1474) == 0) || ((FLD(hero, f32, 0x174) < 0.040000003f) && (FLD(hero, f32, 0x340) < 0.08726646f))) && (FLD(hero_pad, s32, 0x1A0) & hero_pad_button_for(pad_button_for(4, 0))) && ((FLD(hero, u8, 0x25E4) != 0) || (camera_setting[0] != 2) || (FLD(hero, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_aquatos_base(1, 1);
            break;
        }
        if (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0)) {
            hero_change_state_aquatos_base(4, 1);
            break;
        }
        off_camera = hero_strafe_off_camera(0.034906585f);
        cur_state = FLD(hero, u32, 0x25C4);
        if (cur_state == 2) {
            if (((FLD(hero, f32, 0x2838) < 0.17f) || (FLD(hero, s16, 0x1E0) != 0)) && (off_camera == 0) && ((FLD(hero, s32, 0x3F0) == 0) || (fabs_asm(FLD(hero, f32, 0x1A8)) < 0.017453292f))) {
                s32 anim;
                if (func_L01_00507268() != 0) {
                    break;
                }
                if (hero_change_state_aquatos_base(0, 0) != 0) {
                    vec_clamp_length(hero + 0x160, 0.030000001f);
                    if (FLD(hero, f32, 0x1B4) > 0.030000001f) {
                        FLD(hero, f32, 0x1B4) = 0.030000001f;
                    }
                    anim = hero_idle_anim(1);
                    if (anim == 0x4A) {
                        hero_anim_set(0x4A, 0, 12.0f);
                    } else {
                        hero_anim_set(anim, 0, -1.0f);
                    }
                }
            } else {
                hero_walk_anim();
            }
        }
        if ((FLD(hero, s16, 0x368) == 0) && (FLD(hero, s32, 0x1278) == 0xD) && (FLD(hero, s32, 0x2634) != 0)) {
            FLD(hero, s32, 0x2650) = 1;
        }
        break;
    }
    case 0x80:
    {
        s32 one = 1;
        s32 flag = 0;
        if (FLD(hero, s16, 0x368) != 0) {
            flag = 1;
        }
        if (!(FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
            if (FLD(hero, s32, 0x1B8) >= 0x33) {
                flag = one;
            }
        }
        if (FLD(hero, u8, 0x25E9) != 0) {
            flag = one;
        }
        if (flag != 0) {
            if (FLD(hero, s32, 0x2634) != 0) {
                FLD(hero, s32, 0x2650) = one;
            }
            hero_play_sound(9, 0);
            FLD(hero, s16, 0x1E0) = 0x19;
            hero_change_state_aquatos_base(3, 0);
            hero_anim_set(6, 4, 9.0f);
        } else if (FLD(hero, s32, 0x984) != 0) {
            hero_change_state_aquatos_base(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, -2.0f);
        } else {
            if (FLD(hero, u8, 0x2A7) != 0) {
                f32 a = vec_length(hero + 0x110);
                if (a < vec_length(hero + 0xF0) * 0.75f) {
                    hero_change_state_aquatos_base(0x7C, 1);
                    break;
                }
                if (hero_wall_probe(NULL, 1.0f, 1.25f) != 0) {
                    hero_change_state_aquatos_base(0x7C, 1);
                    break;
                }
            }
            *(s128 *)velocity = 0;
            velocity[0] = -0.10000001f;
            moby_point_position(FLD(hero, s8 *, 0x25C0), 0x16, (s8 *)point);
            moby_point_position(FLD(hero, s8 *, 0x25C0), 0x17, (s8 *)point_b);
            particle_spawn_jet(FLD(hero, s8 *, 0x25C0), point, velocity, (s32 *)D_L27_001DBC50, 1);
            particle_spawn_jet(FLD(hero, s8 *, 0x25C0), point, velocity, (s32 *)D_L27_001DBC60, 1);
            particle_spawn_jet(FLD(hero, s8 *, 0x25C0), point_b, velocity, (s32 *)D_L27_001DBC50, 1);
            particle_spawn_jet(FLD(hero, s8 *, 0x25C0), point_b, velocity, (s32 *)D_L27_001DBC60, 1);
        }
        break;
    }
    case 0x66:
        if (level_custom_gravity != 0) {
            if (vec_distance(hero + 0x80, hero + 0x80 + 0x1AC0) < 0.4f) {
                if (FLD(hero, f32, 0x170) < 0.054000005f) {
                    hero_change_state_aquatos_base(0x68, 1);
                } else if ((FLD(hero, u8, 0x25E4) != 0) && (FLD(hero, f32, 0x170) >= 0.054000005f)) {
                    hero_change_state_aquatos_base(0x67, 1);
                }
                break;
            }
        } else if (vec_distance_xy(hero + 0x80, hero + 0x80 + 0x1AC0) < 0.3f) {
            if ((FLD(hero, f32, 0x170) < 0.054000005f) && (angle_between(FLD(hero, f32, 0x98), FLD(hero, f32, 0x1B4C)) < 0.034906585f)) {
                hero_change_state_aquatos_base(0x68, 1);
            } else if ((FLD(hero, u8, 0x25E4) != 0) && (FLD(hero, f32, 0x170) >= 0.054000005f)) {
                hero_change_state_aquatos_base(0x67, 1);
            }
            break;
        }
        hero_walk_anim();
        break;
    case 0x67:
        if (FLD(hero, s32, 0xC08) & 2) {
            hero_change_state_aquatos_base(0x66, 1);
        }
        break;
    case 0x68:
    {
        if ((FLD(hero, s32, 0xC08) & 2) || (FLD(hero, s32, 0x1B50) != 0)) {
            hero_change_state_aquatos_base(0, 1);
        }
        if (level_custom_gravity != 0) {
            if (vec_distance(hero + 0x80, hero + 0x80 + 0x1AC0) > 0.4f) {
                hero_change_state_aquatos_base(0x66, 1);
            }
        } else if (vec_distance_xy(hero + 0x80, hero + 0x80 + 0x1AC0) > 0.3f) {
            hero_change_state_aquatos_base(0x66, 1);
        }
        break;
    }
    case 0x6A:
        if ((FLD(hero, s32, 0x1B70) < 3) && ((FLD(hero, s32, 0x1B70) * 6 + 8) < FLD(hero, s32, 0x1B8)) && (pad_pressed_within(pad_button_for(0x40, 0), 6, &press_age, 0) != 0)) {
            hero_change_state_aquatos_base(0x6B, 1);
        }
        if (!(FLD(hero, f32, 0x88) < (FLD(hero, f32, 0x354) - 1.2f)) && (FLD(hero, s32, 0x1B8) < 0x8F)) {
            break;
        }
        hero_death_done();
        return;
    case 0x7D:
        if (!(FLD(hero, f32, 0x88) < (FLD(hero, f32, 0x354) - 1.2f)) && (FLD(hero, s32, 0x1B8) < 0x7E)) {
            break;
        }
        hero_death_done();
        return;
    case 0x3:
        if ((FLD(hero_pad, s32, 0x1A0) & hero_pad_button_for(pad_button_for(4, 0))) && ((FLD(hero, u8, 0x25E4) != 0) || (camera_setting[0] != 2) || (FLD(hero, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_aquatos_base(1, 1);
            break;
        }
        if ((FLD(hero, s16, 0x1E0) == 0) && (FLD(hero_pad, s32, 0x1A4) & pad_button_for(0x40, 0))) {
            hero_change_state_aquatos_base(7, 1);
            break;
        }
        if ((FLD(hero, s16, 0x1E0) == 0) && (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
            hero_change_state_aquatos_base(4, 1);
            break;
        }
        if ((FLD(hero, s16, 0x36E) >= 8) && (FLD(hero, f32, 0x33C) > 0.3f)) {
            hero_change_state_aquatos_base(6, 1);
            break;
        }
        if (FLD(hero, s32, 0xC08) & 2) {
            hero_change_state_aquatos_base(0, 1);
            break;
        }
        if (!(FLD(hero, f32, 0x2838) > 0.2f) || (FLD(hero, s16, 0x1E0) != 0)) {
            break;
        }
        if (hero_idle_anim(0) != 0x4A) {
            if (FLD(hero, f32, 0x1B4) == 0.0f) {
                hero_change_state_aquatos_base(0, 0);
                break;
            }
        } else if ((FLD(hero, f32, 0xC18) > 10.0f) && (hero_change_state_aquatos_base(0, 0) != 0)) {
            hero_anim_set(hero_idle_anim(0), 0, 14.0f);
        }
        if (FLD(hero, f32, 0x2838) > 0.5f) {
            hero_change_state_aquatos_base(2, 1);
        }
        break;

    case 0x4:
        if ((FLD(hero_pad, s32, 0x1A0) & hero_pad_button_for(pad_button_for(4, 0))) && ((FLD(hero, u8, 0x25E4) != 0) || (camera_setting[0] != 2) || (FLD(hero, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_aquatos_base(1, 1);
            break;
        }
        if ((FLD(hero, s32, 0x1B8) >= 0xA) && !(FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
            hero_change_state_aquatos_base(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, -2.0f);
            break;
        }
        if (FLD(hero, u8, 0x147C) != 0) {
            if (FLD(hero, s16, 0x36C) == 0) {
                hero_change_state_aquatos_base(0x7B, 1);
                break;
            }
        } else if (hero_crouch_jump() != 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 0xC, 0, 0) != 0) && (FLD(hero, u8, 0x121A) == 0) && (FLD(hero, s32, 0x1228) == 9)) {
            hero_change_state_aquatos_base(0x15, 1);
        }
        if (FLD(hero, s16, 0x36E) >= 8) {
            if ((FLD(hero, s32, 0x25D0) != 8) || (FLD(hero, s32, 0x1B8) >= 0xC)) {
                hero_change_state_aquatos_base(6, 1);
            }
        }
        break;

    case 0x17:
        if (FLD(hero, f32, 0xC18) > 12.0f) {
            hero_change_state_aquatos_base(0x18, 0);
        }
        break;

    case 0x18:
        if ((FLD(hero, s32, 0xC08) & 2) && (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) == 0x20)) {
            hero_anim_set(0x21, 0, 4.0f);
        }
        hero_stick_move(0, 1.0f);
        if (hero_detect_ledge((s8 *)(hero + 0x80), (s8 *)(hero + 0x90), NULL) == 0) {
            hero_change_state_aquatos_base(6, 1);
            FLD(hero, s16, 0x1D0) = 8;
            break;
        }
        if (((FLD(hero, f32, 0x2838) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(FLD(hero, f32, 0x1A0), FLD(hero, f32, 0x98)) > 2.3561945f)) || (FLD(hero_pad, s32, 0x1A4) & pad_button_for(8, 0))) {
            hero_change_state_aquatos_base(6, 1);
            FLD(hero, s8, 0x25F0) = 1;
            FLD(hero, s16, 0x1D0) = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 0xE, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x1B, 1);
            break;
        }
        if (FLD(hero, f32, 0x2838) > 0.5f) {
            if (angle_between(FLD(hero, f32, 0x1A0), angle_add(FLD(hero, f32, 0x98), 1.57079637f)) < 0.785398185f) {
                *(s128 *)point = *(s128 *)(hero + 0x80);
                point[0] += fast_cos(angle_add(FLD(hero, f32, 0x98), 1.57079637f)) * 0.3f;
                point[1] += fast_sin(angle_add(FLD(hero, f32, 0x98), 1.57079637f)) * 0.3f;
                if (hero_detect_ledge((s8 *)point, (s8 *)(hero + 0x90), NULL) != 0) {
                    hero_change_state_aquatos_base(0x19, 1);
                }
                break;
            }
        }
        if (FLD(hero, f32, 0x2838) > 0.5f) {
            if (angle_between(FLD(hero, f32, 0x1A0), angle_add(FLD(hero, f32, 0x98), -1.57079637f)) < 0.785398185f) {
                *(s128 *)point = *(s128 *)(hero + 0x80);
                point[0] += fast_cos(angle_add(FLD(hero, f32, 0x98), -1.57079637f)) * 0.3f;
                point[1] += fast_sin(angle_add(FLD(hero, f32, 0x98), -1.57079637f)) * 0.3f;
                if (hero_detect_ledge((s8 *)point, (s8 *)(hero + 0x90), NULL) != 0) {
                    hero_change_state_aquatos_base(0x1A, 1);
                }
            }
        }
        break;

    case 0x19:
    case 0x1A:
    {
        f32 side;
        *(s128 *)point = FLD(hero + 0x80, s128, 0);
        side = 1.57079637f;
        if (FLD(hero, u32, 0x25C4) == 0x1A) {
            side = -1.57079637f;
        }
        point[0] += fast_cos(angle_add(FLD(hero, f32, 0x98), side)) * 0.3f;
        point[1] += fast_sin(angle_add(FLD(hero, f32, 0x98), side)) * 0.3f;
        hero_stick_move(0, 1.0f);
        if ((FLD(hero, f32, 0x2838) < 0.5f) || (angle_between(FLD(hero, f32, 0x1A0), angle_add(FLD(hero, f32, 0x98), side)) > 0.785398185f) || (hero_detect_ledge((s8 *)point, (s8 *)(hero + 0x90), NULL) == 0)) {
            if (FLD(hero, s32, 0xC08) & 2) {
                hero_change_state_aquatos_base(0x18, 1);
                break;
            }
        }
        if ((FLD(hero, f32, 0x2838) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(FLD(hero, f32, 0x1A0), FLD(hero, f32, 0x98)) > 2.3561945f)) {
            hero_change_state_aquatos_base(6, 1);
            FLD(hero, s8, 0x25F0) = 1;
            FLD(hero, s16, 0x1D0) = 0x21;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x1B, 1);
        }
        break;
    }

    case 0x7B:
        if (FLD(hero, s32, 0x1B8) >= 0xFB) {
            hero_death_done();
        }
        if (FLD(hero, u8, 0x147C) == 0) {
            if (FLD(hero, s16, 0x36E) != 0) {
                hero_change_state_aquatos_base(6, 1);
            } else {
                hero_change_state_aquatos_base(0, 1);
            }
        }
        break;
    case 0x6:
    case 0x2C:
        if ((FLD(hero, s32, 0x25C8) == 0) && ((FLD(hero, s32, 0x1B8) >= 0xF) || (FLD(hero, f32, 0x33C) > 1.75f))) {
            hero_anim_set(0xB, 0, 13.0f);
            FLD(hero, s32, 0x25C8) = 1;
            if (FLD(hero, u32, 0x25C4) == 0x2C) {
                FLD(hero, s32, 0x280C) = 7;
            } else {
                FLD(hero, s32, 0x280C) = 0;
            }
        }
        if (FLD(hero, s16, 0x36E) == 0) {
            hero_footstep_with_delayed_entry();
            if (FLD(hero, f32, 0x118) < -0.180000007f) {
                FLD(hero, f32, 0x118) = -0.180000007f;
            }
            if (FLD(hero, f32, 0xF8) < -0.180000007f) {
                FLD(hero, f32, 0xF8) = -0.180000007f;
            }
            if (FLD(hero, s32, 0x2850) <= 0) {
                hero_change_state_aquatos_base(0x39, 1);
            } else {
                s32 one = 1;
                s32 low = FLD(hero, s32, 0x35C) == 0;
                if (FLD(hero, s32, 0x1B8) >= 0x4B) {
                    if (hero_change_state_aquatos_base(0, 0) != 0) {
                        hero_anim_set(0xC, 4, 5.0f);
                    }
                    if (low != 0) {
                        FLD(hero, s16, 0x1E0) = 0x12;
                    }
                    configure_hero_point_effect_emission(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if (FLD(hero, s32, 0x25C8) == one) {
                    if (hero_change_state_aquatos_base(0, 0) != 0) {
                        hero_anim_set(0xC, 9, -1.0f);
                    }
                    hero_set_up_component(hero + 0x160, hero + 0x160, 0.0f);
                    vec_clamp_length((f32 *)(hero + 0x160), 0.140000015f);
                    FLD(hero, s16, 0x1E0) = 6;
                    if (FLD(hero, s32, 0x25D0) == 0x2C) {
                        FLD(hero, s16, 0x1E0) = 8;
                    }
                    if ((low != 0) && (FLD(hero, s32, 0x1B8) >= 0x2B)) {
                        FLD(hero, s16, 0x1E0) = 0xF;
                    }
                    configure_hero_point_effect_emission(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if ((FLD(hero, f32, 0x2838) > 0.5f) && (FLD(hero, s16, 0x1E0) == 0)) {
                    hero_change_state_aquatos_base(2, 1);
                    configure_hero_point_effect_emission(7, 2, 0, 1, 0.016f, 0.002f);
                } else if (FLD(hero, f32, 0x174) > 0.0600000024f) {
                    if (hero_change_state_aquatos_base(3, 0) != 0) {
                        hero_anim_set(6, 0, 10.0f);
                        vec_clamp_length((f32 *)(hero + 0x160), 0.154000014f);
                    }
                } else {
                    hero_change_state_aquatos_base(0, 1);
                    configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if (FLD(hero, s32, 0x2850) > 0) {
            if ((FLD(hero_pad, s32, 0x1A0) & pad_button_for(0x40, 0)) && (heli_pack_owned[0] != 0) && (hero_item_in_slot(3) != 4) && (FLD(hero, s16, 0x2884) == 0) && (FLD(hero, s16, 0x1E0) == 0) && (FLD(hero, f32, 0x33C) > 0.6f)) {
                hero_change_state_aquatos_base(8, 1);
                break;
            }
            if ((FLD(hero, s16, 0x202) >= 0x22) && (hero_walk_jump((FLD(hero, s16, 0x1EE) != 0) ? 1 : 5, 0) != 0)) {
                break;
            }
            if (FLD(hero, s32, 0x528) != 0) {
                hero_change_state_aquatos_base(0x17, 1);
                break;
            }
        }
        break;

    case 0x79:
        if (FLD(hero, s32, 0x1B8) < 0x65) {
            break;
        }
        hero_death_done();
        return;
    case 0x8:
        if ((FLD(hero, s32, 0x1D4) != 0) && (FLD(hero, s32, 0x1B8) < 7)) {
            s32 prev = FLD(hero, s32, 0x25D0);
            s32 ok = 0;
            if ((prev == 7) || (prev == 9) || (prev == 0xE) || (prev == 0x11)) {
                ok = 1;
            }
            if (ok != 0) {
                hero_change_state_aquatos_base(0x11, 1);
            }
            break;
        }
        if ((FLD(hero, s32, 0x1B8) >= 0x1A) && (FLD(hero, s16, 0x22C) == 0) && !(FLD(hero_pad, s32, 0x1A0) & pad_button_for(0x40, 0)) && !(FLD(hero_pad, s32, 0x1C0) & pad_button_for(0x40, 0))) {
            hero_change_state_aquatos_base(6, 1);
            break;
        }
        if (FLD(hero, s32, 0x528) != 0) {
            hero_change_state_aquatos_base(0x17, 1);
            break;
        }
        if ((FLD(hero, s16, 0x36E) != 0) && !(FLD(hero, f32, 0x33C) < 0.4f)) {
            break;
        }
        if (FLD(hero, s32, 0x1B8) < 8) {
            FLD(hero, s16, 0x1EE) = 0xA - FLD(hero, u16, 0x1B8);
        }
        hero_stick_move(0, 1.0f);
        if ((FLD(hero, s32, 0x25D0) == 0x10) && (FLD(hero, s32, 0x1B8) < 3)) {
            if (hero_change_state_aquatos_base(3, 0) != 0) {
                hero_anim_set(5, 0, -1.0f);
                FLD(hero, s16, 0x1E0) = 0x1C;
            }
            break;
        }
        if (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0)) {
            hero_change_state_aquatos_base(4, 1);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((hero_walk_tunables[2] < FLD(hero, f32, 0x1B0)) && (angle_between(FLD(hero, f32, 0x1A0), FLD(hero, f32, 0x98)) < 1.5707964f)) {
            if ((FLD(hero, u8, 0x1474) != 0) || (FLD(hero, u8, 0x25EA) != 0)) {
                hero_change_state_aquatos_base(2, 1);
                break;
            }
            hero_change_state_aquatos_base(2, 0);
            if (FLD(hero, u32, 0x25C4) == 2) {
                FLD(hero, s32, 0x25C8) = 1;
                hero_anim_set(4, 2, 7.0f);
                FLD(hero, s8, 0x3EE) = 1;
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_walk_tunables[2] < FLD(hero, f32, 0x1B0)) {
            if ((FLD(hero, u8, 0x1474) != 0) || (FLD(hero, u8, 0x25EA) != 0)) {
                hero_change_state_aquatos_base(2, 1);
                break;
            }
            hero_change_state_aquatos_base(2, 0);
            if (FLD(hero, u32, 0x25C4) == 2) {
                FLD(hero, s32, 0x25C8) = 1;
                hero_anim_set(4, hero_walk_start_keyframe_second, 10.0f);
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (FLD(hero, s16, 0x36E) == 0) {
            if (hero_change_state_aquatos_base(0, 0) != 0) {
                hero_anim_set(hero_idle_anim(0), 0, -2.0f);
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero_change_state_aquatos_base(0, 0) != 0) {
            hero_anim_set(7, 0x17, 7.0f);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
        }
        break;

    case 0x7:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1B:
    case 0x38:
    case 0x6B:
    case 0x73:
    case 0x86:
    {
        s32 near;
        s16 push_frames;
        s32 state_ticks;
        u32 sa;
        u32 sc;
        s32 lim;
        s32 press_window;
        if (FLD(hero, u8, 0x4FE) != 0) {
            s32 n = hero_flip_window();
            if ((n > 0) && ((FLD(hero, s32, 0x1B8) < n) || (FLD(hero, u8, 0x46C) != 0)) && (FLD(hero, s32, 0x360) != 0)) {
                if ((FLD(hero, u32, 0x25C4) != 0xB) || (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0)) {
                    s32 go = 1;
                    if ((FLD(hero, u32, 0x25C4) == 0x1B) || (FLD(hero, u8, 0x46C) != 0)) {
                        if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) == 0) {
                            go = 0;
                        }
                    }
                    if (FLD(hero, u32, 0x25C4) == 0xB) {
                        if (FLD(hero, u8, 0x46C) == 0) {
                            go = 0;
                        }
                    }
                    if ((go != 0) && (pad_pressed_within(0x1F000, 4, 0, 0) != 0) && (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
                        hero_change_state_aquatos_base(0xB, 1);
                        break;
                    }
                }
            }
        }
        if ((FLD(hero, u32, 0x25C4) == 0x1B) && (FLD(hero, s32, 0x1B8) >= 0xC) && (FLD(hero, f32, 0x298) > 1.3f)) {
            FLD(hero, s8, 0x25F0) = 0;
            FLD(hero, s8, 0x25ED) = 0;
        }
        if ((FLD(hero, s32, 0x1B8) < 2) && (pad_pressed_within(pad_button_for(8, 0), 2, 0, 0) != 0) && ((sa = FLD(hero, u32, 0x25C4)) != 0x10) && (sa != 0xA) && (sa != 0x12) && (sa != 0x38) && (sa != 0x11) && (sa != 0xE) && (sa != 0x6B)) {
            if ((hero_item_in_slot(3) == 2) && (heli_pack_owned[0] != 0) && (FLD(hero, s16, 0x2884) == 0) && (FLD(hero, f32, 0x178) > 0.0180000011f)) {
                hero_change_state_aquatos_base(0xA, 1);
            } else if ((hero_item_in_slot(3) == 3) && (FLD(hero, s16, 0x2884) == 0) && (FLD(hero, f32, 0x178) > 0.0180000011f) && (FLD(hero, s16, 0x1E4) == 0)) {
                hero_change_state_aquatos_base(0x10, 1);
            }
        }
        if (FLD(hero, s16, 0x4EA) < FLD(hero, s32, 0x1B8)) {
            if (FLD(hero, u8, 0x46C) == 0) {
                hero_change_state_aquatos_base(6, 1);
                break;
            }
        } else if ((FLD(hero, u8, 0x46C) == 0) && ((FLD(hero, u32, 0x25C4) == 0xA) || (FLD(hero, u32, 0x25C4) == 0x10)) && (FLD(hero, f32, 0x298) < 0.9f) && (FLD(hero, u8, 0x2A7) != 0) && (vec_length(hero + 0xF0) > 0.140000015f)) {
            f32 a = vec_length(hero + 0x110);
            if ((a < vec_length(hero + 0xF0) * 0.5f) && (FLD(hero, s32, 0x528) == 0) && (FLD(hero, f32, 0x33C) < 2.0f)) {
                hero_sound_stop(0x19);
                hero_change_state_aquatos_base(0x7C, 1);
                break;
            }
        }
        near = 0;
        if ((FLD(hero, u32, 0x25C4) == 0xE) && (FLD(hero, f32, 0xC18) < 35.0f)) {
            near = 1;
        }
        push_frames = FLD(hero, s16, 0x47C);
        state_ticks = FLD(hero, s32, 0x1B8);
        if (!(push_frames < state_ticks)) {
            break;
        }
        if (state_ticks == push_frames + 1) {
            if (FLD(hero, u8, 0x46D) != 0) {
                f32 ticks_left = (f32)(FLD(hero, s32, 0x400) - state_ticks);
                if (ticks_left > 0.0f) {
                    hero_anim_rate_to_frame(FLD(hero, f32, 0x408), ticks_left, FLD(hero, f32, 0x4E4), -1.0f);
                }
            } else if (FLD(hero, u32, 0x25C4) != 0xE) {
                hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks, FLD(hero, f32, 0x4F0));
                hero_anim_rate_to_frame(FLD(hero, f32, 0x498), (f32)apex_ticks, FLD(hero, f32, 0x4E4), -1.0f);
                if (FLD(hero, f32, 0xC00) > 1.5f) {
                    FLD(hero, f32, 0xC00) = 1.5f;
                }
            }
            break;
        }
        if ((FLD(hero, u8, 0x46D) != 0) && (state_ticks >= FLD(hero, s32, 0x400)) && (state_ticks < FLD(hero, s32, 0x404))) {
            f32 ticks_left = (f32)(FLD(hero, s32, 0x410) - FLD(hero, s32, 0x400));
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame(FLD(hero, f32, 0x498), ticks_left, FLD(hero, f32, 0x4E4), -1.0f);
            }
            break;
        }
        if (FLD(hero, s32, 0x358) == 1) {
            hero_play_sound(0xC, 0);
            hero_water_splash(3, 0x18, 1);
        }
        {
            u8 landed_count = FLD(hero, u8, 0x46C);
            if (landed_count != 0) {
                FLD(hero, u8, 0x46C) = landed_count + 1;
            } else if ((FLD(hero, s16, 0x36E) == 0) && (FLD(hero, u8, 0x46E) != 0) && (near == 0)) {
                hero_footstep_with_delayed_entry();
                FLD(hero, u8, 0x46C) = 1;
                FLD(hero, s8, 0x285F) = 0;
                if ((FLD(hero, f32, 0x2838) < 0.2f) && (FLD(hero, f32, 0x1B4) > 0.050000004f)) {
                    FLD(hero, f32, 0x1B4) = 0.050000004f;
                }
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                if (near == 0) {
                    s32 k = (s32)(FLD(hero, f32, 0x4A0)) + 2;
                    if (FLD(hero, f32, 0xC18) < FLD(hero, f32, 0x49C) - 1.5f) {
                        hero_anim_set(hero_sequence_passthrough(FLD(ratchet_moby, u8, 0x43)), k, 6.0f);
                    }
                }
            }
        }
        if (FLD(hero, u8, 0x46C) != 0) {
            FLD(hero, f32, 0xC00) = 1.0f;
        } else if (FLD(hero, u8, 0x46E) != 0) {
            s32 cur;
            if ((s32)FLD(ratchet_moby, u8, 0x41) < (s32)(FLD(hero, f32, 0x4A0))) {
                if ((FLD(hero, u32, 0x25C4) == 0xE) && (FLD(hero, f32, 0xC18) < 37.0f)) {
                    approach_float((f32 *)(hero + 0xC00), 1.0f, 0.216000021f);
                } else {
                    FLD(hero, s16, 0x47E) = (s32)(hero_ticks_to_land(60.0f, FLD(hero, f32, 0x4F0), -1.0f));
                    hero_anim_rate_to_frame(FLD(hero, f32, 0x49C), (f32)FLD(hero, s16, 0x47E), FLD(hero, f32, 0x4E4), 0.288000017f);
                }
                if (near == 0) {
                    s32 k = (s32)(FLD(hero, f32, 0x4A0)) + 2;
                    if (FLD(hero, f32, 0xC00) > 1.8f) {
                        hero_anim_set(hero_sequence_passthrough(FLD(ratchet_moby, u8, 0x43)), k, (f32)(FLD(hero, s16, 0x47E) + 3));
                    }
                }
                if (FLD(hero, f32, 0xC00) < 0.2f) {
                    FLD(hero, f32, 0xC00) = 0.2f;
                }
                if (FLD(hero, f32, 0xC00) > 2.7f) {
                    FLD(hero, f32, 0xC00) = 2.7f;
                }
            }
            cur = FLD(hero, u32, 0x25C4);
            if ((cur == 9) && ((FLD(hero, f32, 0x49C) - FLD(hero, f32, 0xC18)) > 6.0f) && ((hero_sequence_passthrough(FLD(ratchet_moby, u8, 0x42)) == 8) || (hero_sequence_passthrough(FLD(ratchet_moby, u8, 0x42)) == cur)) && (FLD(ratchet_moby, u8, 0x42) == FLD(ratchet_moby, u8, 0x43)) && (FLD(hero, f32, 0x1B0) < hero_walk_tunables[5] * 0.0200000014f * 0.1f) && (FLD(hero, f32, 0x174) < 0.050000004f)) {
                f32 rate = 7.0f / FLD(hero, f32, 0xC00);
                s32 at;
                if (rate > 8.0f) {
                    rate = 8.0f;
                }
                at = (s32)(FLD(hero, f32, 0xC18)) + 4;
                hero_anim_set(7, at / 2, rate);
                FLD(hero, s32, 0x25C4) = 7;
            }
            {
                s32 a = (s32)(FLD(hero, f32, 0xC18));
                if (a == (s32)(FLD(hero, f32, 0x49C))) {
                    FLD(hero, s32, 0xC00) = 0;
                }
            }
        }
        if (FLD(hero, u8, 0x46C) != 0) {
            if (FLD(hero, u32, 0x25C4) == 0xA) {
                if (hero_change_state_aquatos_base(3, 0) != 0) {
                    hero_anim_set(5, 0, -2.0f);
                    vec_scale(hero + 0x160, hero + 0x160, 0.8f);
                }
                break;
            }
            if ((FLD(hero, u8, 0x147C) == 0) && (FLD(hero, s16, 0x1E0) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (FLD(hero, s16, 0x36E) < 7)) {
                if (((FLD(hero, s16, 0x1434) != 0) || ((FLD(hero, s32, 0x16B0) == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (FLD(hero, f32, 0x2838) > 0.9f) && (hero_strafe_side() != 2)) {
                    hero_change_state_aquatos_base(0xB, 1);
                } else if (!(FLD(hero, f32, 0x1B0) > hero_walk_tunables[2])) {
                    hero_change_state_aquatos_base(7, 1);
                } else if (angle_between(FLD(hero, f32, 0x1A0), FLD(hero, f32, 0x98)) < 1.04719758f) {
                    if (hero_walk_tunables[5] * 0.0200000014f * 0.85f < FLD(hero, f32, 0x174)) {
                        hero_change_state_aquatos_base(9, 1);
                    } else {
                        hero_change_state_aquatos_base(7, 1);
                    }
                } else {
                    hero_change_state_aquatos_base(7, 1);
                }
                break;
            }
        }
        if ((FLD(hero, u8, 0x46C) >= 2) && (FLD(hero, u32, 0x25C4) != 0xA)) {
            hero_stand_transitions();
        } else if ((FLD(hero, u8, 0x46E) != 0) && (FLD(hero, s32, 0x1B8) >= FLD(hero, s16, 0x4FA)) && (FLD(hero, f32, 0x33C) > FLD(hero, f32, 0x4E0))) {
            hero_change_state_aquatos_base(6, 1);
        }
        if ((FLD(hero, u32, 0x25C4) == 0x10) && (FLD(hero, s32, 0x1B8) >= 0x33) && (FLD(hero, f32, 0x33C) > 1.5f)) {
            hero_change_state_aquatos_base(6, 1);
            break;
        }
        {
            u32 s = FLD(hero, u32, 0x25C4);
            s32 ok = 0;
            if ((s == 7) || (s == 9) || (s == 0x11)) {
                ok = 1;
            }
            if ((FLD(hero, s32, 0x1D4) != 0) && (FLD(hero, u8, 0x46C) == 0) && (ok != 0) && ((FLD(hero, u32, 0x25C4) != 0x11) || (FLD(hero, s32, 0x1B8) >= 0x16)) && (pad_pressed_within(pad_button_for(0x40, 0), 6, &jump_press_age, 0) != 0) && (jump_press_age < FLD(hero, s32, 0x1B8))) {
                hero_change_state_aquatos_base(0x11, 1);
                break;
            }
        }
        if (((FLD(hero, u32, 0x25C4) == 0xA) || (FLD(hero, u32, 0x25C4) == 0x10)) && (FLD(hero, s32, 0x1B8) >= 0x16) && (FLD(hero, s16, 0x36A) != 0)) {
            FLD(hero, s16, 0x4F6) = 0x11;
        }
        sc = FLD(hero, u32, 0x25C4);
        lim = 0x11;
        if (sc == 0x10) {
            lim = 7;
        }
        if ((sc == 0xE) && (FLD(hero, f32, 0x33C) > 4.0f)) {
            if ((FLD(hero, u8, 0x46E) == 0) && (FLD(hero, f32, 0xC00) < 1.3f)) {
                approach_float((f32 *)(hero + 0xC00), 1.3f, 0.120000005f);
            }
            lim = 0xE;
            FLD(hero, s16, 0x4F6) = lim;
        }
        press_window = FLD(hero, s32, 0x1B8) - 4;
        if (press_window <= 1) {
            press_window = 2;
        }
        if (press_window >= 0x1A) {
            press_window = 0x19;
        }
        if (!(FLD(hero, long, 0x468) & 0xFF0000FF00000000L)) {
            if ((pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) || (FLD(hero, u32, 0x25C4) == 0xE) || (FLD(hero, u32, 0x25C4) == 0xF) || (FLD(hero, u32, 0x25C4) == 0xD)) {
                if ((FLD(hero, u32, 0x25C4) != 0xE) && (FLD(hero, u8, 0x25E9) == 0) && ((FLD(hero, u8, 0x147C) == 0) || !(FLD(hero, f32, 0x33C) < 0.4f)) && (FLD(hero, u8, 0x4FF) != 0) && (FLD(hero, s32, 0x1B8) >= 0xD) && ((FLD(hero, u8, 0x46E) == 0) || ((FLD(hero, f32, 0x33C) > 0.7f) && (fabs_asm(hero_up_component((s8 *)(hero + 0xF0))) < 0.116000012f)))) {
                    hero_change_state_aquatos_base(0xE, 1);
                } else if ((heli_pack_owned[0] != 0) && (hero_item_in_slot(3) != 4) && (FLD(hero, s16, 0x2884) == 0) && (FLD(hero_pad, s32, 0x1A0) & pad_button_for(0x40, 0)) && (lim < FLD(hero, s32, 0x1B8)) && (FLD(hero, s16, 0x4F6) < FLD(hero, s32, 0x1B8))) {
                    f32 min_height = 0.6f;
                    if ((FLD(hero, u32, 0x25C4) == 9) || (FLD(hero, u32, 0x25C4) == 7)) {
                        min_height = 1.0f;
                    }
                    if (FLD(hero, u32, 0x25C4) == 0xE) {
                        min_height = 1.5f;
                    }
                    if (min_height < FLD(hero, f32, 0x33C)) {
                        hero_change_state_aquatos_base(8, 1);
                    }
                }
            }
        }
        if ((FLD(hero, s32, 0x528) != 0) && (FLD(hero, u32, 0x25C4) != 0xB)) {
            hero_change_state_aquatos_base(0x17, 1);
        }
        break;
    }
    case 0xB1:
        if (FLD(hero, s32, 0x1B8) >= 0x22) {
            if (FLD(hero, s32, 0x2850) <= 0) {
                hero_change_state_aquatos_base(0x39, 1);
            } else {
                hero_change_state_aquatos_base(0, 1);
            }
        }
        break;
    case 0x16:
        if ((FLD(hero, f32, 0xC18) > 12.5f) && (FLD(hero, u8, 0x2877) == 0) && (FLD(hero, s16, 0x36E) != 0) && (FLD(hero, f32, 0x33C) > 1.0f)) {
            if (FLD(hero, s32, 0x25D0) == 0xB0) {
                if (FLD(hero, s32, 0x2850) <= 0) {
                    hero_change_state_aquatos_base(0x79, 1);
                } else {
                    hero_change_state_aquatos_base(0xB0, 0);
                    hero_anim_set(0x7A, 0, 9.0f);
                }
            } else {
                hero_change_state_aquatos_base(6, 1);
            }
            break;
        }
        if (FLD(hero, s32, 0x1B8) >= 0x17) {
            if (FLD(hero, s32, 0x2850) <= 0) {
                if (FLD(hero, s32, 0x25D0) == 0xB0) {
                    hero_change_state_aquatos_base(0x79, 1);
                } else {
                    hero_change_state_aquatos_base(0x39, 1);
                }
            } else if (FLD(hero, u8, 0x2877) != 0) {
                hero_change_state_aquatos_base(0x87, 1);
            } else if (FLD(hero, s32, 0x25D0) == 0xB0) {
                hero_change_state_aquatos_base(0xB0, 1);
            } else {
                hero_change_state_aquatos_base(0, 0);
            }
        }
        break;
    case 0x91:
        if (FLD(hero, s32, 0xC08) & 2) {
            hero_anim_set(0x75, 0, 2.0f);
        }
        if ((FLD(hero, s32, 0x1B8) >= 0x2B) && (FLD(hero, s16, 0x1E0) == 0)) {
            if (FLD(hero, s32, 0x2850) <= 0) {
                hero_change_state_aquatos_base(0x39, 1);
            } else if (hero_change_state_aquatos_base(0, 0) != 0) {
                hero_anim_set(hero_idle_anim(0), 0, 11.0f);
            }
        }
        break;
    case 0x3F:
    {
        s16 s = FLD(hero, s16, 0x28A8);
        if (s >= 0x24) {
            hero_anim_set(0x12, 0, 8.0f);
            break;
        }
        if ((s == 0) && (FLD(hero, s32, 0xC08) & 2)) {
            if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != hero_idle_anim(0)) {
                hero_anim_set(hero_idle_anim(0), 0, 10.0f);
            } else if (rand_range(0.0f, 1.0f) < 0.15f) {
                hero_anim_set(0x15, 0, 7.0f);
            }
        }
        if (FLD(hero, u8, 0x147C) != 0) {
            hero_change_state_aquatos_base(0x4E, 1);
            break;
        }
        if ((FLD(hero_pad, s32, 0x1A0) & hero_pad_button_for(pad_button_for(4, 0))) && ((FLD(hero, u8, 0x25E4) != 0) || (camera_setting[0] != 2) || (FLD(hero, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_aquatos_base(1, 1);
            break;
        }
        if (FLD(hero, s16, 0x36E) != 0) {
            hero_change_state_aquatos_base(0x41, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x4D, 1);
            break;
        }
        hero_stick_move(0, 1.0f);
        if ((FLD(hero, f32, 0x2838) > 0.2f) && (FLD(hero, f32, 0x1B0) > 0.0f)) {
            hero_change_state_aquatos_base(0x40, 1);
            break;
        }
        if ((FLD(hero, s16, 0x28A8) == 0) && (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) == 0x12)) {
            hero_anim_set(hero_idle_anim(0), 0, 10.0f);
        }
        break;
    }
    case 0x4D:
    {
        u8 *row;
        s32 press_window;
        if (FLD(hero, u8, 0x147C) != 0) {
            hero_change_state_aquatos_base(0x4E, 1);
            break;
        }
        row = (u8 *)&hero_attack_rows[FLD(hero, s16, 0xBDC)];
        if (FLD(hero, s32, 0xC0C) == 0) {
            if ((f32)FLD(row, s32, 0x18) < FLD(hero, f32, 0xC18)) {
                hero_change_state_aquatos_base(0x3F, 0);
            }
            if ((FLD(hero, s32, 0xC0C) == 0) && ((f32)FLD(row, s32, 0x10) <= FLD(hero, f32, 0xC18))) {
                s32 n = (s32)FLD(hero, f32, 0xC18) - FLD(row, s32, 0xC);
                if (n <= 0) {
                    n = 1;
                }
                if (n >= 0xD) {
                    n = 0xC;
                }
                if (pad_pressed_within(0x80, n, 0, 0) != 0) {
                    hero_change_state_aquatos_base(0x4D, 1);
                }
            }
        }
        press_window = ((s32)FLD(hero, f32, 0xC18) - FLD(row, s32, 0xC)) * 2;
        if (((f32)FLD(row, s32, 0x14) < FLD(hero, f32, 0xC18)) && (FLD(hero, s32, 0xC0C) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0)) {
            hero_change_state_aquatos_base(0x45, 1);
        }
        break;
    }
    case 0x45:
    case 0x48:
    {
        s16 push_frames = FLD(hero, s16, 0x47C);
        s32 state_ticks = FLD(hero, s32, 0x1B8);
        if (!(push_frames < state_ticks)) {
            break;
        }
        if (state_ticks == push_frames + 1) {
            hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks_45, FLD(hero, f32, 0x4F0));
            hero_anim_rate_to_frame(FLD(hero, f32, 0x498), (f32)apex_ticks_45, FLD(hero, f32, 0x4E4), 0.36f);
            break;
        }
        if ((FLD(hero, u8, 0x46D) != 0) && (state_ticks >= FLD(hero, s32, 0x400)) && (state_ticks < FLD(hero, s32, 0x404))) {
            f32 ticks_left = (f32)(FLD(hero, s32, 0x410) - FLD(hero, s32, 0x400));
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame(FLD(hero, f32, 0x498), ticks_left, FLD(hero, f32, 0x4E4), -1.0f);
            }
            break;
        }
        {
            u8 landed_count = FLD(hero, u8, 0x46C);
            if (landed_count != 0) {
                FLD(hero, u8, 0x46C) = landed_count + 1;
            } else if ((FLD(hero, s16, 0x36E) == 0) && (FLD(hero, u8, 0x46E) != 0)) {
                s32 k = (s32)(FLD(hero, f32, 0x4A0)) + 3;
                FLD(hero, u8, 0x46C) = 1;
                if (FLD(hero, f32, 0xC18) < FLD(hero, f32, 0x49C)) {
                    hero_anim_set(FLD(ratchet_moby, u8, 0x43), k, 5.0f);
                }
            }
        }
        if (FLD(hero, u8, 0x46C) != 0) {
            FLD(hero, f32, 0xC00) = 1.0f;
        } else if (FLD(hero, u8, 0x46E) != 0) {
            if ((s32)FLD(ratchet_moby, u8, 0x41) < (s32)(FLD(hero, f32, 0x4A0))) {
                s32 k;
                FLD(hero, s16, 0x47E) = (s32)(hero_ticks_to_land(60.0f, FLD(hero, f32, 0x4F0), -1.0f));
                hero_anim_rate_to_frame(FLD(hero, f32, 0x49C), (f32)FLD(hero, s16, 0x47E), FLD(hero, f32, 0x4E4), -1.0f);
                k = (s32)(FLD(hero, f32, 0x4A0)) + 1;
                if (FLD(hero, f32, 0xC00) > 1.8f) {
                    hero_anim_set(FLD(ratchet_moby, u8, 0x43), k, (f32)(FLD(hero, s16, 0x47E) + 2));
                }
                if (FLD(hero, f32, 0xC00) < 0.2f) {
                    FLD(hero, f32, 0xC00) = 0.2f;
                }
                if (FLD(hero, f32, 0xC00) > 2.7f) {
                    FLD(hero, f32, 0xC00) = 2.7f;
                }
            }
            {
                s32 a = (s32)(FLD(hero, f32, 0xC18));
                if (a == (s32)(FLD(hero, f32, 0x49C))) {
                    FLD(hero, s32, 0xC00) = 0;
                }
            }
        }
        if ((FLD(hero, u8, 0x46C) != 0) && (FLD(hero, s16, 0x1E0) == 0) && (FLD(hero, u8, 0x147C) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 3, 0, 0) != 0) && (FLD(hero, s16, 0x36E) < 3)) {
            hero_stick_move(0, 1.0f);
            hero_change_state_aquatos_base(0x45, 1);
            break;
        }
        if (FLD(hero, u8, 0x46C) >= 2) {
            FLD(hero, s32, 0x280C) = 0;
            hero_stick_move(0, 1.0f);
            if ((FLD(hero, f32, 0x1B0) > hero_walk_tunables[2]) && (FLD(hero, f32, 0x2838) > 0.5f) && (FLD(hero, u8, 0x147C) == 0) && (FLD(hero, s16, 0x1E0) == 0) && (angle_between(FLD(hero, f32, 0x1A0), FLD(hero, f32, 0x98)) < 1.57079637f)) {
                hero_change_state_aquatos_base(0x40, 1);
            } else if (FLD(hero, u8, 0x46C) >= 0xB) {
                hero_change_state_aquatos_base(0x3F, 1);
            }
        }
        if ((FLD(hero, f32, 0x33C) > 2.0f) && (FLD(hero, u8, 0x46E) != 0) && (FLD(hero, s32, 0x1B8) >= 0x22)) {
            hero_change_state_aquatos_base(0x41, 1);
            break;
        }
        if ((FLD(hero, u8, 0x46E) != 0) && (FLD(hero, f32, 0x33C) < 0.2f) && (pad_pressed_within(0x80, 4, 0, 0) != 0)) {
            hero_change_state_aquatos_base(0x4D, 1);
            break;
        }
        if (FLD(hero, s32, 0x528) != 0) {
            hero_change_state_aquatos_base(0x46, 1);
            break;
        }
        if (FLD(hero, u32, 0x25C4) == 0x48) {
            break;
        }
        if ((pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && (FLD(hero, f32, 0x33C) > 0.55f)) {
            hero_change_state_aquatos_base(0x4B, 1);
        }
        break;
    }
    case 0x4B:
        if ((FLD(hero, s32, 0x1B8) >= 0x1A) && !(FLD(hero_pad, s32, 0x1A0) & pad_button_for(0x40, 0))) {
            hero_change_state_aquatos_base(0x41, 1);
            break;
        }
        if (FLD(hero, s32, 0x528) != 0) {
            hero_change_state_aquatos_base(0x46, 1);
            break;
        }
        if ((FLD(hero, s16, 0x36E) != 0) && !((FLD(hero, f32, 0x88) - FLD(hero, f32, 0x338)) < 0.0f)) {
            break;
        }
        if (FLD(hero, s32, 0x1B8) < 8) {
            FLD(hero, s16, 0x1EE) = 0xA - FLD(hero, u16, 0x1B8);
        }
        if (FLD(hero, f32, 0x2838) > 0.3f) {
            hero_change_state_aquatos_base(0x40, 1);
            break;
        }
        if (FLD(hero, s16, 0x36E) == 0) {
            hero_change_state_aquatos_base(0x3F, 1);
        }
        break;
    case 0x4F:
        if (FLD(hero, f32, 0xC18) > 23.0f) {
            hero_change_state_aquatos_base(0x3F, 0);
            hero_anim_set(0x21, 7, 4.0f);
        }
        break;
    case 0x41:
        if (FLD(hero, s16, 0x36E) == 0) {
            if (FLD(hero, f32, 0x118) < -0.180000007f) {
                FLD(hero, f32, 0x118) = -0.180000007f;
            }
            if (FLD(hero, f32, 0xF8) < -0.180000007f) {
                FLD(hero, f32, 0xF8) = -0.180000007f;
            }
            if (FLD(hero, s32, 0x2850) <= 0) {
                hero_change_state_aquatos_base(0x43, 1);
            } else if ((FLD(hero, f32, 0x2838) > 0.5f) && (FLD(hero, s16, 0x1E0) == 0)) {
                hero_change_state_aquatos_base(0x40, 1);
            } else {
                hero_change_state_aquatos_base(0x3F, 1);
            }
            break;
        }
        if (FLD(hero, s32, 0x2850) <= 0) {
            break;
        }
        if (FLD(hero, s32, 0x528) != 0) {
            hero_change_state_aquatos_base(0x46, 1);
            break;
        }
        if ((pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && (FLD(hero, f32, 0x33C) > 0.6f)) {
            hero_change_state_aquatos_base(0x4B, 1);
        }
        break;
    case 0x44:
        if ((FLD(hero, f32, 0xF8) < 0.0f) && (FLD(hero, s32, 0x360) != 0)) {
            hero_change_state_aquatos_base(0x3F, 1);
        }
        break;
    case 0x4E:
        if (FLD(hero, s32, 0x1B8) >= 0xFB) {
            hero_death_done();
        }
        if (FLD(hero, u8, 0x147C) == 0) {
            if (FLD(hero, s16, 0x36E) != 0) {
                hero_change_state_aquatos_base(0x41, 1);
            } else {
                hero_change_state_aquatos_base(0x3F, 1);
            }
        }
        break;
    case 0x40:
    {
        f32 ground_speed;
        if (FLD(hero, u8, 0x147C) != 0) {
            hero_change_state_aquatos_base(0x4E, 1);
            break;
        }
        if ((FLD(hero, s32, 0xC0C) == 0) && (FLD(hero, f32, 0x170) < 0.0330000035f) && (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != 0x19)) {
            u8 *h = FLD(hero, u8 *, 0x25C0);
            u8 *t = FLD(h, u8 *, 0x24);
            s32 n = FLD(FLD(t, u8 *, 0xAC), u8, 0x10);
            hero_anim_set(0x19, (FLD(h, u8, 0x41) * n / FLD(FLD(t, u8 *, 0xB0), u8, 0x10) + 1) % n, 7.0f);
        } else if ((FLD(hero, s32, 0xC0C) == 0) && (FLD(hero, f32, 0x170) > 0.0396000072f) && (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != 0x1A)) {
            u8 *h = FLD(hero, u8 *, 0x25C0);
            u8 *t = FLD(h, u8 *, 0x24);
            s32 n = FLD(FLD(t, u8 *, 0xB0), u8, 0x10);
            hero_anim_set(0x1A, (FLD(h, u8, 0x41) * n / FLD(FLD(t, u8 *, 0xAC), u8, 0x10) + 7) % n, 7.0f);
        }
        ground_speed = FLD(hero, f32, 0x170);
        if (FLD(hero, u8, 0x3EF) != 0) {
            ground_speed = 0.0660000071f;
        }
        if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) == 0x19) {
            FLD(hero, f32, 0xC00) = ground_speed * 75.0f;
        } else if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) == 0x1A) {
            FLD(hero, f32, 0xC00) = ground_speed * 16.666666f;
        }
        if (FLD(hero, f32, 0xC00) < 0.569999993f) {
            FLD(hero, f32, 0xC00) = 0.569999993f;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x4D, 1);
            break;
        }
        if ((FLD(hero, s16, 0x36E) >= 4) && ((FLD(hero, f32, 0x33C) > 0.8f) || (FLD(hero, f32, 0x340) > 0.87266463f))) {
            hero_change_state_aquatos_base(0x41, 1);
            break;
        }
        if ((FLD(hero, s16, 0x36E) == 0) && (FLD(hero, f32, 0x2838) < 0.17f)) {
            hero_change_state_aquatos_base(0x3F, 1);
        }
        break;
    }
    case 0x42:
        if ((FLD(hero, s32, 0x1B8) >= 0x1B) && (FLD(hero, s16, 0x36E) != 0) && (FLD(hero, f32, 0x33C) > 1.0f)) {
            hero_change_state_aquatos_base(0x41, 1);
            break;
        }
        if (FLD(hero, s32, 0x1B8) >= 0x16) {
            if (FLD(hero, s32, 0x2850) <= 0) {
                hero_change_state_aquatos_base(0x43, 1);
            } else {
                hero_change_state_aquatos_base(0x3F, 0);
            }
        }
        break;
    case 0x46:
        if (FLD(hero, s32, 0xC08) & 2) {
            hero_change_state_aquatos_base(0x47, 1);
        }
        break;
    case 0x47:
        hero_stick_move(0, 1.0f);
        *(s128 *)point = *(s128 *)(hero + 0x80);
        if (hero_detect_ledge((s8 *)point, (s8 *)(hero + 0x90), NULL) == 0) {
            hero_change_state_aquatos_base(0x41, 1);
            FLD(hero, s16, 0x1D0) = 8;
            break;
        }
        if (((FLD(hero, f32, 0x2838) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(FLD(hero, f32, 0x1A0), FLD(hero, f32, 0x98)) > 2.3561945f)) || (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0))) {
            hero_change_state_aquatos_base(0x41, 1);
            FLD(hero, s16, 0x1D0) = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x48, 1);
            break;
        }
        if (FLD(hero, f32, 0x2838) > 0.5f) {
            if (angle_between(FLD(hero, f32, 0x1A0), angle_add(FLD(hero, f32, 0x98), 1.57079637f)) < 0.785398185f) {
                *(s128 *)point_b = *(s128 *)(hero + 0x80);
                point_b[0] += fast_cos(angle_add(FLD(hero, f32, 0x98), 1.57079637f)) * 0.3f;
                point_b[1] += fast_sin(angle_add(FLD(hero, f32, 0x98), 1.57079637f)) * 0.3f;
                if (hero_detect_ledge((s8 *)point_b, (s8 *)(hero + 0x90), NULL) != 0) {
                    hero_change_state_aquatos_base(0x49, 1);
                }
                break;
            }
        }
        if (FLD(hero, f32, 0x2838) > 0.5f) {
            if (angle_between(FLD(hero, f32, 0x1A0), angle_add(FLD(hero, f32, 0x98), -1.57079637f)) < 0.785398185f) {
                *(s128 *)point_b = *(s128 *)(hero + 0x80);
                point_b[0] += fast_cos(angle_add(FLD(hero, f32, 0x98), -1.57079637f)) * 0.3f;
                point_b[1] += fast_sin(angle_add(FLD(hero, f32, 0x98), -1.57079637f)) * 0.3f;
                if (hero_detect_ledge((s8 *)point_b, (s8 *)(hero + 0x90), NULL) != 0) {
                    hero_change_state_aquatos_base(0x4A, 1);
                }
            }
        }
        break;
    case 0x49:
    case 0x4A:
    {
        f32 side;
        *(s128 *)point = FLD(hero + 0x80, s128, 0);
        side = 1.57079637f;
        if (FLD(hero, u32, 0x25C4) == 0x4A) {
            side = -1.57079637f;
        }
        point[0] += fast_cos(angle_add(FLD(hero, f32, 0x98), side)) * 0.3f;
        point[1] += fast_sin(angle_add(FLD(hero, f32, 0x98), side)) * 0.3f;
        hero_stick_move(0, 1.0f);
        if ((FLD(hero, f32, 0x2838) < 0.5f) || (angle_between(FLD(hero, f32, 0x1A0), angle_add(FLD(hero, f32, 0x98), side)) > 0.785398185f) || (hero_detect_ledge((s8 *)point, (s8 *)(hero + 0x90), NULL) == 0)) {
            if (FLD(hero, s32, 0xC08) & 2) {
                hero_change_state_aquatos_base(0x47, 1);
                break;
            }
        }
        if ((FLD(hero, f32, 0x2838) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(FLD(hero, f32, 0x1A0), FLD(hero, f32, 0x98)) > 2.3561945f)) {
            hero_change_state_aquatos_base(0x41, 1);
            FLD(hero, s16, 0x1D0) = 0x21;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x48, 1);
        }
        break;
    }
    case 0x51:
        if (FLD(hero, s32, 0xC08) & 2) {
            if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != 1) {
                hero_anim_set(1, 0, 10.0f);
            } else if (rand_range(0.0f, 1.0f) < 0.5f) {
                hero_anim_set(2, 0, 7.0f);
            }
        }
        if ((FLD(hero_pad, s32, 0x1A0) & hero_pad_button_for(pad_button_for(4, 0))) && ((FLD(hero, u8, 0x25E4) != 0) || (camera_setting[0] != 2) || (FLD(hero, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_aquatos_base(1, 1);
            break;
        }
        if (FLD(hero, s16, 0x36E) != 0) {
            hero_change_state_aquatos_base(0x53, 1);
            break;
        }
        if (FLD(hero, s16, 0x1E0) != 0) {
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x54, 1);
            break;
        }
        if (FLD(hero_pad, s32, 0x1A4) & 0x20) {
            hero_change_state_aquatos_base(0x59, 1);
            break;
        }
        if (pad_pressed_within(0x80, 6, 0, 0) != 0) {
            if (FLD(hero, s16, 0x288C) == 0) {
                FLD(hero, s16, 0x2888) = 1;
                FLD(hero, s16, 0x288C) = 0x12;
                FLD(hero, s16, 0x288A) = 1;
            }
            hero_item_switch(0);
            break;
        }
        hero_stick_move(0, 1.0f);
        if ((FLD(hero, f32, 0x2838) > 0.22f) && (FLD(hero, f32, 0x1B0) > 0.0f)) {
            hero_change_state_aquatos_base(0x52, 1);
        }
        break;
    case 0x57:
        if (FLD(hero, s32, 0x1B8) >= 0xFB) {
            hero_death_done();
        }
        if (FLD(hero, u8, 0x147C) == 0) {
            if (FLD(hero, s16, 0x36E) != 0) {
                hero_change_state_aquatos_base(0x53, 1);
            } else {
                hero_change_state_aquatos_base(0x51, 1);
            }
        }
        break;
    case 0x59:
        if ((FLD(hero, s32, 0x1B8) >= 0x26) && !(FLD(hero_pad, s32, 0x1A0) & 0x20)) {
            hero_change_state_aquatos_base(0x51, 0);
            hero_anim_set(1, 0, 17.0f);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x54, 1);
        }
        break;
    case 0x58:
        FLD(hero, s8, 0x25ED) = 1;
        break;
    case 0x54:
    {
        s16 push_frames = FLD(hero, s16, 0x47C);
        s32 state_ticks = FLD(hero, s32, 0x1B8);
        if (!(push_frames < state_ticks)) {
            break;
        }
        if (state_ticks == push_frames + 1) {
            hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks_54, FLD(hero, f32, 0x4F0));
            hero_anim_rate_to_frame(FLD(hero, f32, 0x498), (f32)apex_ticks_54, FLD(hero, f32, 0x4E4), 0.36f);
            break;
        }
        if ((FLD(hero, u8, 0x46D) != 0) && (state_ticks >= FLD(hero, s32, 0x400)) && (state_ticks < FLD(hero, s32, 0x404))) {
            f32 ticks_left = (f32)(FLD(hero, s32, 0x410) - FLD(hero, s32, 0x400));
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame(FLD(hero, f32, 0x498), ticks_left, FLD(hero, f32, 0x4E4), -1.0f);
            }
            break;
        }
        {
            u8 landed_count = FLD(hero, u8, 0x46C);
            if (landed_count != 0) {
                FLD(hero, u8, 0x46C) = landed_count + 1;
            } else if ((FLD(hero, s16, 0x36E) == 0) && (FLD(hero, u8, 0x46E) != 0)) {
                s32 k = (s32)(FLD(hero, f32, 0x4A0)) + 3;
                FLD(hero, u8, 0x46C) = 1;
                if (FLD(hero, f32, 0xC18) < FLD(hero, f32, 0x49C)) {
                    hero_anim_set(FLD(ratchet_moby, u8, 0x43), k, 5.0f);
                }
            }
        }
        if (FLD(hero, u8, 0x46C) != 0) {
            FLD(hero, f32, 0xC00) = 1.0f;
        } else if (FLD(hero, u8, 0x46E) != 0) {
            if ((s32)FLD(ratchet_moby, u8, 0x41) < (s32)(FLD(hero, f32, 0x4A0))) {
                s32 k;
                FLD(hero, s16, 0x47E) = (s32)(hero_ticks_to_land(60.0f, FLD(hero, f32, 0x4F0), -1.0f));
                hero_anim_rate_to_frame(FLD(hero, f32, 0x49C), (f32)FLD(hero, s16, 0x47E), FLD(hero, f32, 0x4E4), -1.0f);
                k = (s32)(FLD(hero, f32, 0x4A0)) + 1;
                if (FLD(hero, f32, 0xC00) > 1.8f) {
                    hero_anim_set(FLD(ratchet_moby, u8, 0x43), k, (f32)(FLD(hero, s16, 0x47E) + 2));
                }
                if (FLD(hero, f32, 0xC00) < 0.2f) {
                    FLD(hero, f32, 0xC00) = 0.2f;
                }
                if (FLD(hero, f32, 0xC00) > 2.7f) {
                    FLD(hero, f32, 0xC00) = 2.7f;
                }
            }
            {
                s32 a = (s32)(FLD(hero, f32, 0xC18));
                if (a == (s32)(FLD(hero, f32, 0x49C))) {
                    FLD(hero, s32, 0xC00) = 0;
                }
            }
        }
        if ((FLD(hero, u8, 0x46C) != 0) && (FLD(hero, s16, 0x1E0) == 0) && (FLD(hero, u8, 0x147C) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 3, 0, 0) != 0) && (FLD(hero, s16, 0x36E) < 3)) {
            hero_stick_move(0, 1.0f);
            hero_change_state_aquatos_base(0x54, 1);
            break;
        }
        if (FLD(hero, u8, 0x46C) >= 2) {
            FLD(hero, s32, 0x280C) = 0;
            hero_stick_move(0, 1.0f);
            if ((FLD(hero, f32, 0x1B0) > hero_walk_tunables[2]) && (FLD(hero, f32, 0x2838) > 0.5f) && (FLD(hero, u8, 0x147C) == 0) && (FLD(hero, s16, 0x1E0) == 0) && (angle_between(FLD(hero, f32, 0x1A0), FLD(hero, f32, 0x98)) < 1.57079637f)) {
                hero_change_state_aquatos_base(0x52, 1);
            } else if (FLD(hero, u8, 0x46C) >= 0xB) {
                hero_change_state_aquatos_base(0x51, 1);
            }
        }
        if ((FLD(hero, f32, 0x33C) > 2.0f) && (FLD(hero, u8, 0x46E) != 0) && (FLD(hero, s32, 0x1B8) >= 0x22)) {
            hero_change_state_aquatos_base(0x53, 1);
        }
        break;
    }
    case 0x53:
        if (FLD(hero, s16, 0x36E) == 0) {
            if (FLD(hero, f32, 0x118) < -0.180000007f) {
                FLD(hero, f32, 0x118) = -0.180000007f;
            }
            if (FLD(hero, f32, 0xF8) < -0.180000007f) {
                FLD(hero, f32, 0xF8) = -0.180000007f;
            }
            if (FLD(hero, s32, 0x2850) <= 0) {
                hero_change_state_aquatos_base(0x56, 1);
                break;
            }
            if ((FLD(hero, f32, 0x2838) > 0.5f) && (FLD(hero, s32, 0x1B8) < 0x21) && (FLD(hero, s16, 0x1E0) == 0)) {
                hero_change_state_aquatos_base(0x52, 1);
                break;
            }
            hero_change_state_aquatos_base(0x51, 0);
            hero_anim_set(0x16, 0, -1.0f);
            FLD(hero, f32, 0xC00) = 0.35f;
            FLD(hero, s16, 0x1E0) = 0x11;
        }
        break;
    case 0x52:
        FLD(hero, f32, 0xC00) = FLD(hero, f32, 0x170) * D_L27_001DBCD0;
        if (FLD(hero, f32, 0xC00) < 1.0f) {
            FLD(hero, f32, 0xC00) = 1.0f;
        }
        if ((FLD(hero, s16, 0x36E) >= 4) && ((FLD(hero, f32, 0x33C) > 0.8f) || (FLD(hero, f32, 0x340) > 0.87266463f))) {
            hero_change_state_aquatos_base(0x53, 1);
            break;
        }
        if (FLD(hero, s16, 0x1E0) != 0) {
            hero_change_state_aquatos_base(0x51, 1);
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_aquatos_base(0x54, 1);
            break;
        }
        if (pad_pressed_within(0x80, 6, 0, 0) != 0) {
            if (FLD(hero, s16, 0x288C) == 0) {
                FLD(hero, s16, 0x2888) = 1;
                FLD(hero, s16, 0x288C) = 0x12;
                FLD(hero, s16, 0x288A) = 1;
            }
            hero_item_switch(0);
            break;
        }
        if (FLD(hero_pad, s32, 0x1A4) & 0x20) {
            hero_change_state_aquatos_base(0x59, 1);
            break;
        }
        if ((FLD(hero, s16, 0x36E) == 0) && (FLD(hero, f32, 0x2838) < 0.17f)) {
            hero_change_state_aquatos_base(0x51, 1);
        }
        break;
    case 0x55:
        if ((FLD(hero, s32, 0x1B8) >= 0x1B) && (FLD(hero, s16, 0x36E) != 0) && (FLD(hero, f32, 0x33C) > 1.0f)) {
            hero_change_state_aquatos_base(0x53, 1);
            break;
        }
        if (FLD(hero, s32, 0xC08) & 2) {
            hero_change_state_aquatos_base(0x51, 1);
            break;
        }
        if (FLD(hero, s32, 0x1B8) >= 0x26) {
            if (FLD(hero, s32, 0x2850) <= 0) {
                hero_change_state_aquatos_base(0x56, 1);
            } else {
                hero_change_state_aquatos_base(0x51, 0);
            }
        }
        break;
    case 0x1D:
        if ((FLD(hero, u8, 0x25E4) == 0) && ((FLD(hero, u8, 0x25EB) == 0) || (FLD(hero, u8, 0x25E5) != 0))) {
            if (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0)) {
                hero_anim_set(0xD, 0, 7.0f);
            } else {
                hero_anim_set(hero_idle_anim(1), 0, 7.0f);
            }
        }
        if (!(FLD(hero_pad, s32, 0x1A0) & pad_button_for(4, 0))) {
            if (FLD(hero, u32, 0x25C4) == 0x1D) {
                s32 anim;
                hero_change_state_aquatos_base(0, 0);
                anim = hero_idle_anim(1);
                if (FLD(FLD(hero, u8 *, 0x25C0), u8, 0x43) != anim) {
                    hero_anim_set(anim, 0, 7.0f);
                }
            }
            D_001D60F8 = 0;
        }
        break;

    case 0x22:
        if (FLD(hero, f32, 0xC18) > 19.0f) {
            if (pad_pressed_within(pad_button_for(0x40, 0), 9, 0, 0) != 0) {
                if (FLD(hero_pad, s32, 0x1A0) & pad_button_for(8, 0)) {
                    hero_crouch_jump();
                    break;
                }
                hero_change_state_aquatos_base(7, 1);
                break;
            }
        }
        if (FLD(hero, f32, 0xC18) >= 21.0f) {
            hero_change_state_aquatos_base(0, 0);
        }
        break;

    default:
        break;
    }
/* Cleanup for whatever changed this frame: sounds when the state type changed, and per-state
   counters. */
end:
    if (entry_state_type != FLD(hero, s32, 0x25CC)) {
        hero_sounds_stop();
    }
    prev_state = FLD(hero, s32, 0x25D0);
    if (((prev_state == 0x3C) && (FLD(hero, s32, 0x25C4) != 0x3D)) || ((prev_state == 0x3D) && (FLD(hero, s32, 0x1A04) != 0))) {
        hero_show_back_mobys();
    }
    if (entry_substate != FLD(hero, s32, 0x25C8)) {
        FLD(hero, s32, 0x1C0) = 0;
    }
    if (anim != FLD(ratchet_moby, u8, 0x43)) {
        FLD(hero, s32, 0x1C4) = 0;
    }
}
/* localdecomp:end func_L27_004D7CD8 */

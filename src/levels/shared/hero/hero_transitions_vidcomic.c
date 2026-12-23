#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l30_001d6740.h"
#include "names/levels/single/d_l30_001dbcc0.h"

/* localdecomp:start func_L30_004D7368 */
/* `hero_transitions_vidcomic` (the vid-comic levels, 7 places): the hero's per-frame state dispatcher,
 * `hero_transitions` plus the states 0x9A-0xAD; a member of the 0x110 dispatcher family (docs/prep/FAMILIES.md; rac2 twin
 * func_L20_002DEBE0). Hero fields are read through the `hero` array, which gives retail's
 * per-block `addiu $x,$s3,%lo(`hero`)`; the vector library's VU0 adds, quadword zero and
 * abs.s come from include/vu0.h, and qcopy is the library's plain quadword copy (its pointer
 * parameters are what keeps &v10 in a saved register across calls). `hero_position` (the hero's
 * position, +0x80) and `hero_walk_speed_tunables` are small-data symbols (docs/GLOBALS.md). The file needs
 * -mvu0-use-vf0-vf2 and @ps2as, and its div.s padding row (config/levels/divs_nops.txt). */
#include "vu0.h"
extern u8 *hero_pad;
extern u8 item_weapon_rows[];
extern u8 hero[];
extern u8 hero_position[] __attribute__((section(".sdata")));
extern u8 camera_setting[];
extern u8 D_00143A05[];
extern s32 gravity_cylinder_mode;
extern f32 level_death_height;
extern s32 message_slots __attribute__((section(".data")));
extern s32 game_mode_frames;
extern u8 hero_fidget_table[];
extern u8 hero_joint_springs[];
extern u8 weapon_table_vidcomic[];
extern u8 camera_transform_vidcomic[];
s32 timer_tick(void *);
f32 vec_distance(void *, void *);
f32 angle_between(f32 a0, f32 a1);
void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
void quick_select_ring_init(u8 *object);
void quick_select_ring_update(s8 *);
s32 quick_select_ring_draw(s8 *);
void clank_ring_init(void *a0);
void clank_ring_update(u8 *object);
void clank_ring_draw();
void moby_anim_blend(u8 *object, s32 animation, s32 frame, s32 rate);
s32 rand_int(s32 a0, s32 a1);
s32 pad_button_for(s32, s32);
void hud_bolts_show(s32 argument);
void hud_health_show(s32 argument);
s32 camera_look_blocked(s32);
s32 pad_pressed_within(s32, s32, void *, s32);
s32 hero_l30_idle_sequence(s32 arg);
u32 hero_sequence_passthrough(u32 param_1);
void hero_footstep_sound(s32 kind, s32 side, s32 play_sound, s32 duration);
void hero_sounds_stop(void);
s32 hero_item_in_slot(s32 index);
void hero_fire_stop(void);
s32 hero_strafe_off_camera(f32 x);
void hero_stick_move_vidcomic(s32, f32);
s32 hero_glove_throw_check(void);
s32 hero_attack_start(void);
s32 hero_walk_jump(s32 arg0, s32 arg1);
void hero_show_back_mobys(void);
s32 hero_fidget_pick(s32 *selected);
void hero_lock_on(void);
void hero_quick_switch_button(void);
void hero_quick_switch(void);
void clank_fidget(void);
void hero_anim_set(s32 a0, s32 a1, f32 f12);
void hero_clear_queued_sequence(void);
s32 hero_pad_button_for(s32);
s32 hero_handle_hit_vidcomic(s32);
s32 hero_change_state_vidcomic(s32, s32);
void timer_tick_short(void *);
void hero_death_done(void);
s32 moby_is_wrench(u8 *);
s32 hero_camera_allowed(void);
void hero_change_to_idle_vidcomic(s32);
void hero_walk_target(void);
f32 hero_ticks_to_land(f32 time, f32 acceleration, f32 height);
void hero_anim_rate_to_frame(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
s32 hero_crouch_jump(void);
void hero_anim_jump_next_step(s32 value);
typedef struct { s32 w[11]; } HeroAttackRowVidcomic;
extern HeroAttackRowVidcomic hero_attack_rows[];
extern s32 hero_walk_start_keyframes[2];
__asm__(".extern D_L30_001DBCC0, 8");
s32 hero_ground_ahead(void);
f32 vec_length_xy(void *);
s32 func_L01_00507268(void);
void hero_walk_anim(void);
void vec_clamp_length(f32 *, f32);
s32 hero_play_sound(s32 index, s32 flags);
f32 vec_length(void *);
s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
void moby_point_position(s8 *a0, s32 a1, s8 *a2);
void *particle_spawn_jet(s8 *object, void *position, f32 *velocity, s32 *config, s32 flag);
f32 vec_distance_xy(void *, void *);
extern s32 hero_jet_puff_config_first_vidcomic[2];
__asm__(".extern D_L30_001DBB50, 8");
extern s32 hero_jet_puff_config_second_vidcomic[2];
__asm__(".extern D_L30_001DBB60, 8");
extern s32 level_custom_gravity;
extern u8 sound_slots_base[];
void sound_stop(s32 a0);
void moby_set_triggered(u8 *entity, s32 enabled);
void mat3_from_euler_vu0(f32 *, f32 *);
void vec_rotate_by_matrix(f32 *, f32 *, f32 *);
s32 coll_sphere_push(void *, s32, void *, f32);
f32 fast_cos(f32);
f32 fast_sin(f32);
s32 coll_line(void *, void *, s32, void *, s32);
void vec_set_length(void *, void *, f32);
f32 ballistic_launch_vz(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
f32 jump_apex_height(f32 *a0, f32 *a1, s32 *a2, f32 factor);
f32 angle_add(f32 a0, f32 a1);
s32 spline_advance(void *path, void *out, s32 *index, f32 *offset, s32 wrap, f32 step);
void vec_scale(void *, void *, f32);
s32 rail_nearest(s8 *, void **, vu0_q *, void *, void *, s32 *, void *, s32, s32);
s32 spline_nearest(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
f32 hero_up_component(s8 *in);
f32 hero_ticks_to_apex(f32 *a0, f32 *a1, s32 *out, f32 scale);
s32 anim_frame_crossed(f32);
extern s32 level_current;
void wrench_spark_burst(void *, s32);
s32 hero_detect_ledge(s8 *, s8 *, s8 *);
void hero_footstep_with_delayed_entry(void);
void configure_hero_point_effect_emission(s16, u8, u8, u8, f32, f32);
void hero_set_up_component(void *dst, void *src, f32 k);
extern u8 item_owned[];
extern f32 hero_walk_speed_threshold_vidcomic;
extern s32 hero_walk_start_keyframe_second;
s32 hero_flip_window(void);
s32 hero_strafe_side(void);
void hero_sound_stop(s32);
void hero_water_splash(s32 dust, s32 debris, s32 model);
f32 approach_float(f32 *value, f32 target, f32 step);
void hero_land_transitions(void);
extern f32 hero_walk_speed_tunables[2];
f32 rand_range(f32 a0, f32 a1);
void hero_item_switch(s32);
extern f32 hero_disguise_anim_rate_scale;
__asm__(".extern D_L30_001DBBD0, 4");
extern u8 D_L30_001D60F8;


s32 hero_enter_water(void);
s32 hero_leave_water(void);

void vidcomic_update_aim_pose(void);
void moby_remove(void *);
s32 vidcomic_find_ledge(s8 *, s8 *, s8 *);
f32 fast_atan2(f32, f32);
void pad_history_clear(s32);
f32 raycast_down_height_front(void *, s32, s32, f32);
s32 vidcomic_wall_jump_ready(void);
s32 vidcomic_armed_sequence(s32);
s32 vidcomic_pick_fidget(s32 *);
void vidcomic_start_swing(void);
void vidcomic_melee_hit(void);
extern u8 vidcomic_fidget_slots[];
extern f32 D_L30_001E2248[];

/* Copies one 16-byte vector from src to dst. */
static __inline__ void qcopy_4D7368(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

/* The hero's per-frame state dispatcher in the vid-comic levels. After the shared checks
   (attacks, water, lock-on, quick switch, the weapon ring and long falls) it switches on the
   hero's state and picks the next one from the pad, timers and surroundings, also steering the
   hero's animation and its rate. It is hero_transitions with extra states 0x9A to 0xAD for these
   levels. */
void hero_transitions_vidcomic(void) {
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    f32 puff_velocity[4] __attribute__((aligned(16)));
    f32 rotation_matrix[4] __attribute__((aligned(16)));
    f32 rotation_matrix_row1[4] __attribute__((aligned(16)));
    f32 rotation_matrix_row2[4] __attribute__((aligned(16)));
    s32 fidget_index;
    s32 unused_press_age;
    s32 rail_segment;
    f32 rail_offset;
    void *found_rail;
    s32 sp80;
    s32 sp84;
    s32 found_rail_wraps;
    s32 apex_ticks_rail;
    s32 apex_ticks_state_3e;
    s32 apex_ticks_jump;
    s32 press_age;
    s32 apex_ticks_state_45;
    s32 apex_ticks_state_54;
    s32 vidcomic_fidget_index;
    s32 apex_ticks_state_a2;
    u8 *ratchet_moby;
    s32 entry_state_type;
    s32 entry_substate;
    s32 entry_sequence;

    ratchet_moby = (((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v);
    entry_state_type = (((struct { u8 pad[0x25CC]; s32 v; } *)hero)->v);
    entry_substate = (((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v);
    entry_sequence = (((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v);
    if ((((struct { u8 pad[0x234]; s32 v; } *)hero)->v) != 0) {
        hero_handle_hit_vidcomic(0);
    } else if (hero_handle_hit_vidcomic(1) != 0) {
        goto end;
    }
    hero_lock_on();
    if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0) || ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 2)) {
            hero_change_state_vidcomic(0x39, 1);
            goto end;
        }
    }
    if (hero_attack_start() != 0) {
        goto end;
    }
    if (hero_enter_water() != 0) {
        goto end;
    }
    if (hero_leave_water() != 0) {
        goto end;
    }
    if (hero_glove_throw_check() != 0) {
        goto end;
    }
    if ((((((struct { u8 pad[0x1A4]; s32 v; } *)hero_pad)->v) & 0x10) || ((((struct { u8 pad[0x1C4]; s32 v; } *)hero_pad)->v) & 0x10)) && ((((struct { u8 pad[0x121C]; u8 v; } *)hero)->v) != 2) && (message_slots == 0) && (D_00143A05[1] == 0) && (game_mode_frames >= 8) && ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0x58)) {
        if ((((((struct { u8 pad[0x25ED]; u8 v; } *)hero)->v) == 0) || ((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) == 1) || ((((struct { u8 pad[0x1D2]; s16 v; } *)hero)->v) != 0))
            && (((((struct { u8 pad[0x25E8]; u8 v; } *)hero)->v) == 0) || ((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) == 1) || ((((struct { u8 pad[0x1D2]; s16 v; } *)hero)->v) != 0))) {
            switch ((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v)) {
            case 0:
            case 3:
                if ((((struct { u8 pad[0x2882]; s16 v; } *)hero)->v) != 0) {
                    (((struct { u8 pad[0x287E]; s16 v; } *)hero)->v) = 0x16;
                } else {
                    (((struct { u8 pad[0x287E]; s16 v; } *)hero)->v) = 0xC;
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
    if ((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) < level_death_height) {
        if (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 2.0f) && ((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 2) && ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0x79)) {
            hero_change_state_vidcomic(0x79, 1);
            goto end;
        }
    }
    switch ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v)) {
    case 0x0:
    {
        s32 not_crouching;
        s32 anim;
        u8 *obj;
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & hero_pad_button_for(pad_button_for(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) || (camera_setting[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        hero_clear_queued_sequence();
        if ((((struct { u8 pad[0x2877]; u8 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x87, 1);
            break;
        }
        not_crouching = (((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) == 0;
        {
        s32 one = 1;
        (((struct { u8 pad[0x1436]; s8 v; } *)hero)->v) = 0;
        if ((((struct { u8 pad[0x1314]; s32 v; } *)hero)->v) == 2) {
            obj = (((struct { u8 pad[0x12F0]; u8 * v; } *)hero)->v);
            if ((obj != 0) && ((((struct { u8 pad[0x60]; u8 v; } *)obj)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)obj)->v) != one)) {
                moby_anim_blend(obj, one, 0, 6);
            }
            obj = (((struct { u8 pad[0x12F4]; u8 * v; } *)hero)->v);
            if ((obj != 0) && ((((struct { u8 pad[0x60]; u8 v; } *)obj)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)obj)->v) != 1)) {
                moby_anim_blend(obj, 1, 0, 6);
            }
        }
        }
        if (((((struct { u8 pad[0x258]; f32 v; } *)hero_joint_springs)->v) > 0.61086524f) || ((((struct { u8 pad[0x254]; f32 v; } *)hero_joint_springs)->v) > 0.43633232f)) {
            obj = (((struct { u8 pad[0x12F0]; u8 * v; } *)hero)->v);
            if ((obj != 0) && ((((struct { u8 pad[0x43]; u8 v; } *)obj)->v) != 1)) {
                moby_anim_blend(obj, 1, 0, 0xA);
            }
            obj = (((struct { u8 pad[0x12F4]; u8 * v; } *)hero)->v);
            if ((obj != 0) && ((((struct { u8 pad[0x43]; u8 v; } *)obj)->v) != 1)) {
                moby_anim_blend(obj, 1, 0, 0xA);
            }
        }
        anim = hero_sequence_passthrough((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v));
        if ((anim == hero_l30_idle_sequence(0)) && not_crouching && ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) != 0x12)) {
            if (hero_fidget_pick(&fidget_index) != 0) {
                u8 *rec;
                (((struct { u8 pad[0x27F8]; s32 v; } *)hero)->v) = fidget_index;
                (((struct { u8 pad[0x208]; s16 v; } *)hero)->v) = 0x64;
                rec = hero_fidget_table + fidget_index * 0x70;
                (((struct { u8 pad[0x60]; s32 v; } *)rec)->v) = (((struct { u8 pad[0x5C]; f32 v; } *)rec)->v) * 50.0f;
                if ((((struct { u8 pad[0x44]; s32 v; } *)rec)->v) != 0) {
                    hero_change_state_vidcomic(0x3C, 1);
                } else {
                    hero_anim_set((((struct { u8 pad[0x48]; s32 v; } *)rec)->v), 0, 10.0f);
                }
            }
        } else if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            s32 keep_sequence = 0;
            if (((((struct { u8 pad[0x25E9]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x25EB]; u8 v; } *)hero)->v) != 0) && (((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == (((struct { u8 pad[0x2830]; s32 v; } *)hero)->v)) || ((((struct { u8 pad[0xE78]; s32 v; } *)hero)->v) != 0))) {
                keep_sequence = 1;
            }
            if (keep_sequence == 0) {
                (((struct { u8 pad[0x25E9]; s8 v; } *)hero)->v) = 0;
                if (hero_l30_idle_sequence(0) == 0x4A) {
                    hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f);
                } else {
                    hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
                }
            }
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 9) {
            u8 *second_item_moby = (((struct { u8 pad[0x12F4]; u8 * v; } *)hero)->v);
            if ((second_item_moby != 0) && ((((struct { u8 pad[0x43]; u8 v; } *)second_item_moby)->v) == 1) && (timer_tick(hero + 0x2870) != 0) && ((((struct { u8 pad[0x258]; f32 v; } *)hero_joint_springs)->v) < 0.55850536f) && ((((struct { u8 pad[0x254]; f32 v; } *)hero_joint_springs)->v) < 0.34906584f) && ((((struct { u8 pad[0x1314]; s32 v; } *)hero)->v) == 2)) {
                (((struct { u8 pad[0x2870]; s32 v; } *)hero)->v) = rand_int(0x5C, 0xE1);
                clank_fidget();
            }
        }
        if (((((struct { u8 pad[0x25E9]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x25EB]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x2874]; s16 v; } *)hero)->v) == 0)
            && ((camera_setting[0] != 1) || (fabs_asm((((struct { u8 pad[0x15A0]; f32 v; } *)hero)->v)) < 0.17453292f))) {
            s32 slot = hero_item_in_slot(0);
            if (slot != (((struct { u8 pad[0x2834]; s32 v; } *)hero)->v)) {
                hero_fire_stop();
            } else {
                s32 item_sequence = (((struct { u8 pad[0x24]; s32 v; } *)(weapon_table_vidcomic + item_weapon_rows[slot] * 0xF0))->v);
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != item_sequence) {
                    if ((((struct { u8 pad[0xE78]; s32 v; } *)hero)->v) != 0) {
                        (((struct { u8 pad[0xE84]; s32 v; } *)hero)->v) = 1;
                    }
                    (((struct { u8 pad[0x2830]; s32 v; } *)hero)->v) = item_sequence;
                    hero_anim_set(item_sequence, 0, -4.0f);
                }
            }
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x36C]; s16 v; } *)hero)->v) == 0)) {
            hero_change_state_vidcomic(0x7B, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) >= 4) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.4f)) {
            if (((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) != 8) || ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xC)) {
                hero_change_state_vidcomic(6, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) != 0) {
            break;
        }
        {
            s32 ok = 1;
            if (((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 1) || ((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 0x1D)) {
                if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) <= 3) {
                    ok = 0;
                }
            }
            if (ok && ((((struct { u8 pad[0x368]; s16 v; } *)hero)->v) != 1)) {
                if (hero_walk_jump(((((struct { u8 pad[0x1EE]; s16 v; } *)hero)->v) != 0) ? 1 : 6, 0) != 0) {
                    break;
                }
            }
        }
        if (((((struct { u8 pad[0x368]; s16 v; } *)hero)->v) == 1) && (gravity_cylinder_mode == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0)) {
            hero_change_state_vidcomic(0x73, 1);
            break;
        }
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0)) && ((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) != 0)) {
            if (((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != 0x1A) || !((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) < 108.0f)) {
                hero_change_state_vidcomic(4, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0x5DC]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x27, 1);
            break;
        }
        if (((((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x340]; f32 v; } *)hero)->v) > 0.08726646f)) {
            hero_change_state_vidcomic(0x2E, 1);
            break;
        }
        {
            s32 go = 1;
            s32 strafe_turning;
            if ((((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 1) || ((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 0x1D)) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x14) && ((((struct { u8 pad[0x368]; s16 v; } *)hero)->v) != 1)) {
                hero_stick_move_vidcomic(0, 1.0f);
                if ((angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x18]; f32 v; } *)camera_transform_vidcomic)->v)) > 1.2217305f) && (vec_distance(hero + 0x80, camera_transform_vidcomic) < 2.5f)) {
                    go = 0;
                }
            }
            strafe_turning = hero_strafe_off_camera(0.17453292f);
            if (go == 0) {
                break;
            }
            if ((strafe_turning != 0) || ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.22f)) {
                s32 side = (((struct { u8 pad[0x147F]; u8 v; } *)hero)->v);
                hero_footstep_sound(side, 0, 0, 0x1E);
                hero_footstep_sound(side, 1, 0, 0x1E);
                hero_change_state_vidcomic(2, 1);
            }
        }
        break;
    }
    case 0x3C:
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & hero_pad_button_for(pad_button_for(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) || (camera_setting[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) || ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(0x40, 0)) || ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(0x3D, 1);
            break;
        }
        hero_walk_target();
        if ((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) > 0.0f) {
            hero_change_state_vidcomic(0x3D, 1);
            break;
        }
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            hero_show_back_mobys();
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x3D:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 8) {
            break;
        }
        hero_show_back_mobys();
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        if (hero_walk_jump(6, 0) != 0) {
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0)) {
            hero_change_state_vidcomic(4, 1);
            break;
        }
        hero_walk_target();
        if ((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) > 0.0f) {
            hero_change_state_vidcomic(2, 1);
            break;
        }
        hero_change_state_vidcomic(0, 1);
        break;
    /* These states wait for the running sequence to end (flag 0x2 at hero +0xC08), then finish
       through hero_death_done. */
    case 0x39:
    case 0x43:
    case 0x56:
    case 0x63:
    case 0x6C:
    case 0x82:
    case 0x84:
    case 0x9F:
    case 0xA0:
        if (((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) || ((((struct { u8 pad[0x25F1]; u8 v; } *)hero)->v) != 0)) {
            if ((((struct { u8 pad[0x21E]; s16 v; } *)hero)->v) != 0) {
                (((struct { u8 pad[0x25F1]; u8 v; } *)hero)->v) = 1;
                (((struct { u8 pad[0xC00]; s32 v; } *)hero)->v) = 0;
                timer_tick_short(hero + 0x21E);
                return;
            }
            if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xA0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x44)) {
                return;
            }
            hero_death_done();
            return;
        }
        if (timer_tick(hero + 0x23C) == 2) {
            hero_death_done();
        }
        break;
    case 0x81:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0xB8) {
            break;
        }
        hero_death_done();
        return;
    case 0x50:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0xB8) {
            break;
        }
        hero_death_done();
        return;
    case 0x32:
    case 0x34:
    {
        u32 cur_state = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
        if (cur_state == 0x32) {
            f32 h;
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = (((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) * 12.5f;
            if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.25f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.25f;
            }
            if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 0.75f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.75f;
            }
            if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == cur_state) && !((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 0xC0) && ((h = (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) > 9.0f) && (h < 19.0f) && ((((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v) != 1) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.1f) && ((((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) < 0.040000003f)) {
                hero_change_state_vidcomic(0x33, 1);
                break;
            }
        }
        if (((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 0xA)) {
            if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x32) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x12)) {
                hero_change_state_vidcomic(0x34, 1);
                break;
            }
        } else if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x34) {
            if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) {
                hero_change_state_vidcomic(0x32, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x34) {
            s32 buttons = (((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v);
            if (!(buttons & 0xC0) && ((((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v) != 1) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.7f) && !(buttons & 0xA)) {
                hero_change_state_vidcomic(0x33, 1);
            }
        }
        break;
    }
    case 0x33:
    {
        s32 buttons;
        if (((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != 0x37)) {
            hero_anim_set(0x37, 0, 9.0f);
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.2f) || ((buttons = (((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v)) & 0xC0) || (((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) == 0) && (buttons & 0xA))) {
            if ((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x32, 1);
            } else if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 0xA) {
                hero_change_state_vidcomic(0x34, 1);
            } else {
                hero_change_state_vidcomic(0x32, 1);
            }
        }
        break;
    }
    case 0x36:
        if (((((struct { u8 pad[0x1F8]; s16 v; } *)hero)->v) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 9)) {
            hero_change_state_vidcomic(0x12, 1);
            break;
        }
        (((struct { u8 pad[0x25E8]; u8 v; } *)hero)->v) = 1;
        if (((((struct { u8 pad[0x1FE]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x120]; s32 v; } *)((((struct { u8 pad[0x24]; u8 * v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v)))->v) != 0)) {
            if ((pad_pressed_within(0x80, 6, 0, 0) != 0) || (((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) == 0) && (pad_pressed_within(0xA, 6, 0, 0) != 0))) {
                if ((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) != 0) {
                    hero_change_state_vidcomic(0x32, 1);
                } else if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 0xA) {
                    hero_change_state_vidcomic(0x34, 1);
                } else {
                    hero_change_state_vidcomic(0x32, 1);
                }
                break;
            }
        }
        if (((((struct { u8 pad[0x25EA]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x2848]; f32 v; } *)hero)->v) < 0.4f) && (hero_change_state_vidcomic(0, 0) != 0)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f);
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.2f) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 9)) {
            hero_change_state_vidcomic(0x35, 1);
        }
        break;
    case 0x35:
        if (((((struct { u8 pad[0x1F8]; s16 v; } *)hero)->v) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0)) {
            hero_change_state_vidcomic(0x12, 1);
            break;
        }
        if (((((struct { u8 pad[0x1FE]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x120]; s32 v; } *)((((struct { u8 pad[0x24]; u8 * v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v)))->v) != 0) && (pad_pressed_within(0x80, 6, 0, 0) != 0)) {
            if ((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x32, 1);
            } else if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 0xA) {
                hero_change_state_vidcomic(0x34, 1);
            } else {
                hero_change_state_vidcomic(0x32, 1);
            }
            break;
        }
        if (((((struct { u8 pad[0x25EA]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x2848]; f32 v; } *)hero)->v) < 0.7f)) {
            hero_change_state_vidcomic(0x75, 0);
            hero_anim_set(((((struct { u8 pad[0x188]; s32 v; } *)((((struct { u8 pad[0x24]; u8 * v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v)))->v) == 0) ? 3 : 0x50, 0, 14.0f);
            (((struct { u8 pad[0xF8]; s32 v; } *)hero)->v) = 0;
            (((struct { u8 pad[0x118]; s32 v; } *)hero)->v) = 0;
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.1f) && ((((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) == 0.0f) && ((((struct { u8 pad[0x728]; s32 v; } *)hero)->v) == 0)) {
            hero_change_state_vidcomic(0x36, 1);
        }
        break;
    case 0x78:
        if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
            hero_change_state_vidcomic(0x6C, 1);
            hero_anim_set(0x4F, 0x28, 15.0f);
        } else if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            hero_change_state_vidcomic(0x33, 1);
        } else if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x2B) {
            hero_change_state_vidcomic(0x33, 0);
        }
        break;
    case 0x77:
        if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
            hero_change_state_vidcomic(0x6C, 1);
            hero_anim_set(0x4F, 0x25, 15.0f);
        } else if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x2B) {
            hero_change_state_vidcomic(0x36, 0);
        }
        break;
    case 0x1:
    {
        u8 *hand_moby;
        s32 ok;
        s32 timed_out;
        s32 anim;
        if (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) == 0) && (((((struct { u8 pad[0x25EB]; u8 v; } *)hero)->v) == 0) || ((((struct { u8 pad[0x25E5]; u8 v; } *)hero)->v) != 0))) {
            if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0)) {
                hero_anim_set(0xD, 0, 7.0f);
            } else {
                s32 a = hero_l30_idle_sequence(1);
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != a) {
                    hero_anim_set(a, 0, 7.0f);
                }
            }
        }
        hand_moby = (((struct { u8 pad[0x1200]; u8 * v; } *)hero)->v);
        ok = 1;
        if ((hand_moby != 0) && (moby_is_wrench(hand_moby) != 0)) {
            if ((((struct { u8 pad[0x20]; u8 v; } *)hand_moby)->v) != 0) {
                if (hero_camera_allowed() == 0) {
                    ok = 0;
                }
            }
        }
        timed_out = 0;
        if ((((struct { u8 pad[0x25E5]; u8 v; } *)hero)->v) == 0) {
            timed_out = (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x1A;
        }
        if ((!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(4, 0)) && ok) || timed_out) {
            if ((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) {
                hero_change_to_idle_vidcomic(0);
            } else if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0)) {
                hero_change_state_vidcomic(4, 1);
            } else {
                hero_change_state_vidcomic(0, 0);
                anim = hero_l30_idle_sequence(1);
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != anim) {
                    hero_anim_set(anim, 0, 7.0f);
                }
            }
        }
        break;
    }
    case 0x2F:
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & (((struct { u8 pad[0x1210]; s32 v; } *)hero)->v)) && ((((struct { u8 pad[0x1EC]; s16 v; } *)hero)->v) == 0)) {
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x31) {
                hero_change_state_vidcomic(0, 0);
            } else {
                hero_change_state_vidcomic(0, 1);
            }
        }
        break;
    case 0x14:
    {
        u8 *rec;
        s32 press_window;
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x14) {
            s32 n = hero_ticks_to_land(60.0f, 0.052f, -1.0f);
            f32 c00 = (((struct { u8 pad[0xBE0]; f32 v; } *)hero)->v);
            s32 top = 0x1A;
            if (c00 == 0.0f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.33f;
            } else if ((c00 != 0.0f) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) && (n != 0) && (((f32)top - (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) > 1.0f)) {
                hero_anim_rate_to_frame((f32)top, (f32)n, 0.5f, -1.0f);
                if (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.7f) && ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.75f)) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.75f;
                }
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) < (f32)top)) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 2.0f;
            } else {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.0f;
            }
        }
        rec = (u8 *)&hero_attack_rows[(((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v)];
        press_window = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) - (((struct { u8 pad[0xC]; s32 v; } *)rec)->v)) * 2;
        if ((f32)(((struct { u8 pad[0x14]; s32 v; } *)rec)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) != 0) {
                break;
            }
            if (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) {
                if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
                    hero_change_state_vidcomic(7, 1);
                    break;
                }
                if (hero_crouch_jump() != 0) {
                    break;
                }
            }
        }
        if (((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0) && ((f32)(((struct { u8 pad[0x18]; s32 v; } *)rec)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v))) {
            hero_change_state_vidcomic(0, 0);
        }
        break;
    }
    case 0x13:
    case 0x15:
    {
        u8 *rec = (u8 *)&hero_attack_rows[(((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v)];
        s32 press_window = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) - (((struct { u8 pad[0xC]; s32 v; } *)rec)->v)) * 2;
        u32 cur_state = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
        s32 lim;
        f32 h;
        if (cur_state == 0x15) {
            press_window = 7;
        }
        if ((f32)(((struct { u8 pad[0x14]; s32 v; } *)rec)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) != 0) {
                goto tail13;
            }
            if ((cur_state != 0x15) || ((((struct { u8 pad[0x368]; s16 v; } *)hero)->v) != 1)) {
                if (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) {
                    if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
                        hero_change_state_vidcomic(7, 1);
                        break;
                    }
                    if (hero_crouch_jump() != 0) {
                        break;
                    }
                }
            }
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) != 0) {
            goto tail13;
        }
        if (((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 34.0f) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.9f)) {
            hero_change_state_vidcomic(2, 0);
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 2) {
                hero_anim_set(3, hero_walk_start_keyframes[(((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v)], 11.0f);
            }
            break;
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) != 0) {
            goto tail13;
        }
        lim = (((struct { u8 pad[0x18]; s32 v; } *)rec)->v);
        h = (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v);
        if ((f32)lim < h) {
            if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.8f) {
                hero_change_state_vidcomic(2, 1);
                break;
            }
            if ((f32)(lim + 5) < h) {
                hero_change_state_vidcomic(0, 0);
                break;
            }
            if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
                hero_change_state_vidcomic(0, 0);
            }
            break;
        }
    tail13:
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x15) && ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) != 9) && ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) != 0x7F)) {
            hero_change_state_vidcomic(0, 1);
            break;
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x15) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x54) && ((((struct { u8 pad[0xC24]; s32 v; } *)hero)->v) < 0x1A)) {
            hero_anim_jump_next_step(2);
            (((struct { u8 pad[0xC24]; s32 v; } *)hero)->v) = 0x1A;
        }
        break;
    }
    case 0x88:
        if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 37.0f) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) != 0) {
                goto tail88;
            }
            if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) {
                if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
                    hero_change_state_vidcomic(7, 1);
                    break;
                }
                if (hero_crouch_jump() != 0) {
                    break;
                }
            }
        }
        if (((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 37.0f)) {
            hero_change_state_vidcomic(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, 12.0f);
            break;
        }
    tail88:
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x15) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x54) && ((((struct { u8 pad[0xC24]; s32 v; } *)hero)->v) < 0x1A)) {
            hero_anim_jump_next_step(2);
            (((struct { u8 pad[0xC24]; s32 v; } *)hero)->v) = 0x1A;
        }
        break;
    case 0x7C:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x75:
    {
        s32 n;
        s32 strafe_turning;
        u32 cur_state;
        if (((((struct { u8 pad[0x3EE]; u8 v; } *)hero)->v) != 0) && (((((struct { u8 pad[0x44]; f32 v; } *)ratchet_moby)->v) > 0.9f) || ((((struct { u8 pad[0x42]; u8 v; } *)ratchet_moby)->v) != 0xFF))) {
            (((struct { u8 pad[0x3EE]; u8 v; } *)hero)->v) = 0;
        }
        if (((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x36C]; s16 v; } *)hero)->v) == 0)) {
            hero_change_state_vidcomic(0x7B, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) >= 6) && (((((struct { u8 pad[0x25D4]; s32 v; } *)hero)->v) != 0x12) || ((((struct { u8 pad[0x25EA]; u8 v; } *)hero)->v) == 0)) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 1.35f) && (hero_ground_ahead() == 0)) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        n = 7;
        if ((((struct { u8 pad[0x1EE]; s16 v; } *)hero)->v) != 0) {
            n = 1;
        }
        if ((pad_pressed_within(pad_button_for(0x40, 0), n, 0, 0) != 0) && (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) < 7) || ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.5f) || ((((struct { u8 pad[0x202]; s16 v; } *)hero)->v) != 0))) {
            hero_stick_move_vidcomic(0, 1.0f);
            if (hero_walk_jump(n, 1) != 0) {
                break;
            }
            if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.85f) {
                if (((((struct { u8 pad[0x1434]; s16 v; } *)hero)->v) == 0) && (((((struct { u8 pad[0x16B0]; s32 v; } *)hero)->v) != 1) || (pad_pressed_within(0x28, 2, 0, 0) == 0))) {
                    hero_change_state_vidcomic(9, 1);
                } else {
                    hero_change_state_vidcomic(7, 1);
                }
            } else {
                hero_change_state_vidcomic(7, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
            break;
        }
        if ((((((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) == 0) || (((((struct { u8 pad[0x174]; f32 v; } *)hero)->v) < 0.040000003f) && ((((struct { u8 pad[0x340]; f32 v; } *)hero)->v) < 0.08726646f)))
            && ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & hero_pad_button_for(pad_button_for(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) || (camera_setting[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0)) {
            hero_change_state_vidcomic(4, 1);
            break;
        }
        if (((((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x2E)) {
            f32 speed = vec_length_xy(hero + 0x110);
            s32 anim;
            if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.17f) && (((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x32) || ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x7B) || (((anim = (((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v)) == hero_l30_idle_sequence(0)) && ((((struct { u8 pad[0x340]; f32 v; } *)hero)->v) > 0.08726646f))) && ((((struct { u8 pad[0x1CC]; s32 v; } *)hero)->v) >= 8) && ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0)) {
                hero_anim_set(0x54, 0, 12.0f);
            } else if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.3f) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != 0x32) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != 0x7B) && ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0)) {
                if ((((((struct { u8 pad[0x1434]; s16 v; } *)hero)->v) != 0) || (((((struct { u8 pad[0x16B0]; s32 v; } *)hero)->v) == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && ((((struct { u8 pad[0x1436]; u8 v; } *)hero)->v) != 0)) {
                    hero_anim_set(0x7B, 0, 12.0f);
                } else {
                    hero_anim_set(0x32, 0, 12.0f);
                }
            } else if (((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x54) && ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.17f) && ((((struct { u8 pad[0x340]; f32 v; } *)hero)->v) < 0.08726646f) && (speed < 0.034f)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 17.0f);
            }
        }
        cur_state = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
        if ((cur_state == 2) || (cur_state == 0x80)) {
            if ((((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x2E, 1);
            }
        } else if (cur_state == 0x2E) {
            if ((((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) == 0) {
                hero_change_state_vidcomic(2, 1);
            }
        }
        if ((((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) != 0) {
            if ((((((struct { u8 pad[0x1434]; s16 v; } *)hero)->v) != 0) || (((((struct { u8 pad[0x16B0]; s32 v; } *)hero)->v) == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && ((((struct { u8 pad[0x1436]; u8 v; } *)hero)->v) != 0)) {
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x32) {
                    hero_anim_set(0x7B, 0, 7.0f);
                }
            } else {
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x7B) {
                    hero_anim_set(0x32, 0, 6.0f);
                }
            }
        }
        cur_state = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
        if (cur_state == 2) {
            if ((((struct { u8 pad[0x25EA]; u8 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x75, 1);
            }
        } else if (cur_state == 0x75) {
            if ((((struct { u8 pad[0x25EA]; u8 v; } *)hero)->v) == 0) {
                hero_change_state_vidcomic(2, 1);
            }
        }
        if ((((struct { u8 pad[0x5DC]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x27, 1);
            break;
        }
        strafe_turning = hero_strafe_off_camera(0.034906585f);
        cur_state = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
        if (cur_state == 2) {
            if ((((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.17f) || ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) != 0)) && (strafe_turning == 0) && (((((struct { u8 pad[0x3F0]; s32 v; } *)hero)->v) == 0) || (fabs_asm((((struct { u8 pad[0x1A8]; f32 v; } *)hero)->v)) < 0.017453292f))) {
                s32 anim;
                if (func_L01_00507268() != 0) {
                    break;
                }
                if (hero_change_state_vidcomic(0, 0) != 0) {
                    vec_clamp_length((f32 *)(hero + 0x160), 0.030000001f);
                    if ((((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) > 0.030000001f) {
                        (((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) = 0.030000001f;
                    }
                    anim = hero_l30_idle_sequence(1);
                    if (anim == 0x4A) {
                        hero_anim_set(0x4A, 0, 12.0f);
                    } else {
                        hero_anim_set(anim, 0, -1.0f);
                    }
                }
            } else {
                hero_walk_anim();
            }
        } else if (cur_state == 0x2E) {
            if (((((struct { u8 pad[0x1D4]; s32 v; } *)hero_pad)->v) != 0) && (vec_length_xy(hero + 0xF0) < 0.001f) && ((((struct { u8 pad[0x340]; f32 v; } *)hero)->v) < 0.08726646f) && (hero_change_state_vidcomic(0, 0) != 0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 14.0f);
            }
            if (((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v) == 0x32) || ((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v) == 0x7B)) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = (1.0f - (((struct { u8 pad[0x3E0]; f32 v; } *)hero)->v)) * 2.0f;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 1.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.7f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.75f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.75f;
                }
            } else if ((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v) == 0x54) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = (((struct { u8 pad[0x170]; f32 v; } *)hero)->v) * 8.333333f;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 1.1f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.1f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.3f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.3f;
                }
            }
        } else if (cur_state == 0x75) {
            if (((((struct { u8 pad[0x1D4]; s32 v; } *)hero_pad)->v) != 0) && (vec_length_xy(hero + 0xF0) < 0.064f) && (hero_change_state_vidcomic(0, 0) != 0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 14.0f);
            }
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = (((struct { u8 pad[0x170]; f32 v; } *)hero)->v) * 29.166666f;
            if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.6f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.6f;
            }
            if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 1.05f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.05f;
            }
        }
        if (((((struct { u8 pad[0x368]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1278]; s32 v; } *)hero)->v) == 0xD) && ((((struct { u8 pad[0x2634]; s32 v; } *)hero)->v) != 0)) {
            (((struct { u8 pad[0x2650]; s32 v; } *)hero)->v) = 1;
        }
        break;
    }
    case 0x80:
    {
        s32 one = 1;
        s32 flag = 0;
        if ((((struct { u8 pad[0x368]; s16 v; } *)hero)->v) != 0) {
            flag = 1;
        }
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
            if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x33) {
                flag = one;
            }
        }
        if ((((struct { u8 pad[0x25E9]; u8 v; } *)hero)->v) != 0) {
            flag = one;
        }
        if (flag != 0) {
            if ((((struct { u8 pad[0x2634]; s32 v; } *)hero)->v) != 0) {
                (((struct { u8 pad[0x2650]; s32 v; } *)hero)->v) = one;
            }
            hero_play_sound(9, 0);
            (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 0x19;
            hero_change_state_vidcomic(3, 0);
            hero_anim_set(6, 4, 9.0f);
        } else if ((((struct { u8 pad[0x984]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
        } else {
            if ((((struct { u8 pad[0x2A7]; u8 v; } *)hero)->v) != 0) {
                f32 a = vec_length(hero + 0x110);
                if (a < vec_length(hero + 0xF0) * 0.75f) {
                    hero_change_state_vidcomic(0x7C, 1);
                    break;
                }
                if (hero_wall_probe(0, 1.0f, 1.25f) != 0) {
                    hero_change_state_vidcomic(0x7C, 1);
                    break;
                }
            }
            *(vu0_q *)puff_velocity = 0;
            puff_velocity[0] = -0.10000001f;
            moby_point_position((((struct { u8 pad[0x25C0]; s8 * v; } *)hero)->v), 0x16, (s8 *)vec_a);
            moby_point_position((((struct { u8 pad[0x25C0]; s8 * v; } *)hero)->v), 0x17, (s8 *)vec_b);
            particle_spawn_jet((((struct { u8 pad[0x25C0]; s8 * v; } *)hero)->v), vec_a, puff_velocity, (s32 *)hero_jet_puff_config_first_vidcomic, 1);
            particle_spawn_jet((((struct { u8 pad[0x25C0]; s8 * v; } *)hero)->v), vec_a, puff_velocity, (s32 *)hero_jet_puff_config_second_vidcomic, 1);
            particle_spawn_jet((((struct { u8 pad[0x25C0]; s8 * v; } *)hero)->v), vec_b, puff_velocity, (s32 *)hero_jet_puff_config_first_vidcomic, 1);
            particle_spawn_jet((((struct { u8 pad[0x25C0]; s8 * v; } *)hero)->v), vec_b, puff_velocity, (s32 *)hero_jet_puff_config_second_vidcomic, 1);
        }
        break;
    }
    case 0x66:
        if (level_custom_gravity != 0) {
            if (vec_distance(hero + 0x80, hero + 0x1B40) < 0.4f) {
                if ((((struct { u8 pad[0x170]; f32 v; } *)hero)->v) < 0.054000005f) {
                    hero_change_state_vidcomic(0x68, 1);
                    break;
                }
                if (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x170]; f32 v; } *)hero)->v) >= 0.054000005f)) {
                    hero_change_state_vidcomic(0x67, 1);
                }
                break;
            }
        } else {
            if (vec_distance_xy(hero + 0x80, hero + 0x1B40) < 0.3f) {
                if (((((struct { u8 pad[0x170]; f32 v; } *)hero)->v) < 0.054000005f) && (angle_between((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), (((struct { u8 pad[0x1B4C]; f32 v; } *)hero)->v)) < 0.034906585f)) {
                    hero_change_state_vidcomic(0x68, 1);
                    break;
                }
                if (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x170]; f32 v; } *)hero)->v) >= 0.054000005f)) {
                    hero_change_state_vidcomic(0x67, 1);
                }
                break;
            }
        }
        hero_walk_anim();
        break;
    case 0x67:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            hero_change_state_vidcomic(0x66, 1);
        }
        break;
    case 0x68:
        if (((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) || ((((struct { u8 pad[0x1B50]; s32 v; } *)hero)->v) != 0)) {
            hero_change_state_vidcomic(0, 1);
        }
        if (level_custom_gravity != 0) {
            if (vec_distance(hero + 0x80, hero + 0x1B40) > 0.4f) {
                hero_change_state_vidcomic(0x66, 1);
            }
        } else {
            if (vec_distance_xy(hero + 0x80, hero + 0x1B40) > 0.3f) {
                hero_change_state_vidcomic(0x66, 1);
            }
        }
        break;
    case 0x6A:
    {
        s32 t = (((struct { u8 pad[0x1B70]; s32 v; } *)hero)->v);
        if ((t < 3) && (((t * 6) + 8) < (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v)) && (pad_pressed_within(pad_button_for(0x40, 0), 6, &unused_press_age, 0) != 0)) {
            hero_change_state_vidcomic(0x6B, 1);
        }
        if ((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) < ((((struct { u8 pad[0x354]; f32 v; } *)hero)->v) - 1.2f)) {
            hero_death_done();
            return;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x8F) {
            break;
        }
        hero_death_done();
        return;
    }
    case 0x7D:
        if ((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) < ((((struct { u8 pad[0x354]; f32 v; } *)hero)->v) - 1.2f)) {
            hero_death_done();
            return;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x7E) {
            break;
        }
        hero_death_done();
        return;
    case 0x7E:
        if ((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) < ((((struct { u8 pad[0x354]; f32 v; } *)hero)->v) - 1.2f)) {
            hero_death_done();
            return;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x54) {
            break;
        }
        hero_death_done();
        return;
    case 0x7F:
        if ((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) < ((((struct { u8 pad[0x354]; f32 v; } *)hero)->v) - 0.8f)) {
            hero_death_done();
            return;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x7E) {
            break;
        }
        hero_death_done();
        return;
    case 0x72:
        if ((f32)hero_attack_rows[(((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v)].w[6] < (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x30:
        if ((((((struct { u8 pad[0x1475]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x200]; s16 v; } *)hero)->v) == 0)) || ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 1.0f)) {
            s32 slot = (((struct { u8 pad[0x2794]; s32 v; } *)hero)->v);
            if (slot != -1) {
                u8 *ent = sound_slots_base + slot * 0x80;
                if (((((struct { u8 pad[0xDC]; s32 v; } *)ent)->v) == (((struct { u8 pad[0x25C0]; s32 v; } *)hero)->v)) && ((((struct { u8 pad[0xD0]; u8 v; } *)ent)->v) != 0)) {
                    sound_stop(slot);
                }
            }
            (((struct { u8 pad[0x2794]; s32 v; } *)hero)->v) = -1;
            if (hero_change_state_vidcomic(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 14.0f);
                (((struct { u8 pad[0x160]; vu0_q v; } *)hero)->v) = (((struct { u8 pad[0x150]; vu0_q v; } *)hero)->v);
            }
        }
        break;
    case 0x3:
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & hero_pad_button_for(pad_button_for(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) || (camera_setting[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if (((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1A4]; s32 v; } *)hero_pad)->v) & pad_button_for(0x40, 0))) {
            hero_change_state_vidcomic(7, 1);
            break;
        }
        if (((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(4, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) >= 8) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.3f)) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            hero_change_state_vidcomic(0, 1);
            break;
        }
        if ((((struct { u8 pad[0x5DC]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x27, 1);
            break;
        }
        if (!((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.2f) || ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) != 0)) {
            break;
        }
        if (hero_l30_idle_sequence(0) != 0x4A) {
            if ((((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) == 0.0f) {
                hero_change_state_vidcomic(0, 0);
                break;
            }
        } else if (((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 10.0f) && (hero_change_state_vidcomic(0, 0) != 0)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 14.0f);
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) {
            hero_change_state_vidcomic(2, 1);
        }
        break;
    case 0x4:
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & hero_pad_button_for(pad_button_for(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) || (camera_setting[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xA) && !((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
            break;
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) != 0) {
            if ((((struct { u8 pad[0x36C]; s16 v; } *)hero)->v) == 0) {
                hero_change_state_vidcomic(0x7B, 1);
                break;
            }
        } else if (hero_crouch_jump() != 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 0xC, 0, 0) != 0) && ((((struct { u8 pad[0x121A]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) == 9)) {
            hero_change_state_vidcomic(0x15, 1);
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) >= 8) {
            if (((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) != 8) || ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xC)) {
                hero_change_state_vidcomic(6, 1);
            }
        }
        break;
    case 0x8F:
        if ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) != 0xB) {
            hero_change_state_vidcomic(0, 1);
            break;
        }
        if ((((struct { u8 pad[0xA9C]; s32 v; } *)hero)->v) != 0) {
            u8 *obj = (((struct { u8 pad[0xA90]; u8 * v; } *)hero)->v);
            if (obj != 0) {
                moby_set_triggered(obj, 1);
            }
            hero_change_state_vidcomic(0x90, 1);
        }
        break;
    case 0x90:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x4C) {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x23:
        if ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) != 0xB) {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x24:
    {
        s32 go;
        hero_anim_rate_to_frame(10.0f, (((struct { u8 pad[0xA2C]; f32 v; } *)hero)->v), 0.5f, -1.0f);
        if (((((struct { u8 pad[0xA2C]; f32 v; } *)hero)->v) < 18.0f) && ((((struct { u8 pad[0xA2C]; f32 v; } *)hero)->v) < 25.0f)) {
            hero_anim_set(0xA, 0, 13.0f);
        }
        go = 0;
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & (((struct { u8 pad[0x1210]; s32 v; } *)hero)->v))) {
            if ((((struct { u8 pad[0xA2C]; f32 v; } *)hero)->v) > 21.0f) {
                (((struct { u8 pad[0xA48]; s32 v; } *)hero)->v) = 1;
            }
            go = 1;
        }
        if (((((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v) == 1) && ((((struct { u8 pad[0xA20]; f32 v; } *)hero)->v) < 0.080000006f)) {
            go = 1;
        }
        if (go != 0) {
            (((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) = (((struct { u8 pad[0xA20]; f32 v; } *)hero)->v);
            if ((((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) > 0.14000002f) {
                (((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) = 0.14000002f;
            }
            if ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.3f) {
                hero_change_state_vidcomic(0, 0);
                hero_anim_set(hero_l30_idle_sequence(0), 0, 25.0f);
                break;
            }
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0xA) {
                hero_change_state_vidcomic(6, 0);
            } else {
                hero_change_state_vidcomic(6, 0);
                hero_anim_set(0xA, 0, 14.0f);
            }
            (((struct { u8 pad[0xA04]; f32 v; } *)hero)->v) = 0.016800001f;
            (((struct { u8 pad[0xA00]; f32 v; } *)hero)->v) = 0.011600001f;
            (((struct { u8 pad[0x280C]; s32 v; } *)hero)->v) = 0;
        }
        break;
    }
    case 0x25:
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & (((struct { u8 pad[0x1210]; s32 v; } *)hero)->v))) {
            (((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) = (((struct { u8 pad[0xA20]; f32 v; } *)hero)->v);
            if ((((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) > 0.14000002f) {
                (((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) = 0.14000002f;
            }
            if ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.4f) {
                hero_change_state_vidcomic(0, 1);
            } else {
                hero_change_state_vidcomic(6, 1);
                (((struct { u8 pad[0x280C]; s32 v; } *)hero)->v) = 0;
            }
        }
        break;
    case 0x2B:
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & (((struct { u8 pad[0x1210]; s32 v; } *)hero)->v))) {
            s32 t = (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v);
            if (t >= 9) {
                if (t < 0x21) {
                    (((struct { u8 pad[0xA48]; s32 v; } *)hero)->v) = 1;
                }
                hero_change_state_vidcomic(0x2C, 1);
                (((struct { u8 pad[0xA04]; f32 v; } *)hero)->v) = 0.0028000001f;
                (((struct { u8 pad[0xA00]; f32 v; } *)hero)->v) = 0.0108f;
            }
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
    {
        u32 cur_state;
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x3E) {
            (((struct { u8 pad[0x62E]; s16 v; } *)hero)->v) = 0;
        }
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x2A) {
            (((struct { u8 pad[0x1219]; s8 v; } *)hero)->v) = 2;
        }
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0x3E) {
            s32 probe_hit = 0;
            if ((((struct { u8 pad[0x2A7]; u8 v; } *)hero)->v) != 0) {
                f32 half = 0.5f;
                f32 probe_height = 0.02f;
                if ((u32)((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) - 0x28) < 2) {
                    probe_height = 0.45f;
                }
                qzero(vec_a);
                vec_a[1] = -(((struct { u8 pad[0x5F0]; f32 v; } *)hero)->v);
                vec_a[2] = (((struct { u8 pad[0x5EC]; f32 v; } *)hero)->v);
                mat3_from_euler_vu0(rotation_matrix, vec_a);
                *(vu0_q *)vec_b = 0;
                vec_b[0] = 0.25f;
                vec_b[2] = probe_height + half;
                vec_rotate_by_matrix(vec_b, vec_b, rotation_matrix);
                vec_add_ba(vec_b, vec_b, hero + 0x80);
                probe_hit = coll_sphere_push(vec_b, 2, 0, half) != 0;
            }
            if ((probe_hit != 0) || ((((struct { u8 pad[0x62E]; s16 v; } *)hero)->v) != 0)) {
                s32 clear = 1;
                if ((((struct { u8 pad[0x2A7]; u8 v; } *)hero)->v) != 0) {
                    qcopy_4D7368(vec_a, hero + 0x570);
                    vec_a[2] += 1.5f;
                    vec_b[0] = fast_cos((((struct { u8 pad[0x5EC]; f32 v; } *)hero)->v)) * 5.0f;
                    vec_b[1] = fast_sin((((struct { u8 pad[0x5EC]; f32 v; } *)hero)->v)) * 5.0f;
                    vec_b[2] = 0.0f;
                    vec_add_ab(vec_b, vec_b, vec_a);
                    if (coll_line(vec_a, vec_b, 2, 0, 0) != 0) {
                        clear = 0;
                    }
                }
                (((struct { u8 pad[0x62E]; s16 v; } *)hero)->v) = 0;
                if (clear == 0) {
                    vec_set_length(hero + 0x120, hero + 0x10, 0.26000002f);
                    (((struct { u8 pad[0x128]; f32 v; } *)hero)->v) = 0.20000002f;
                    hero_change_state_vidcomic(0x16, 1);
                    (((struct { u8 pad[0x1F4]; s16 v; } *)hero)->v) = 0x3A;
                    (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 0x3A;
                } else {
                    hero_change_state_vidcomic(0x3E, 1);
                }
                break;
            }
        }
        cur_state = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
        if (cur_state == 0x27) {
            s32 a;
            s32 b;
            if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) {
                if ((((struct { u8 pad[0x628]; s32 v; } *)hero)->v) != 0) {
                    (((struct { u8 pad[0x630]; s32 v; } *)hero)->v) = 1;
                } else {
                    hero_change_state_vidcomic(0x28, 1);
                }
                break;
            }
            a = (((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v);
            if ((a >= 5) || ((b = (((struct { u8 pad[0x668]; s32 v; } *)hero)->v)) >= 5)) {
                if ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 8.0f) {
                    (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 0x3A;
                }
                (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 0x3A;
                hero_change_state_vidcomic(6, 1);
                (((struct { u8 pad[0x1F4]; s16 v; } *)hero)->v) = 7;
                (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 0x3A;
                break;
            }
            if ((a == 0) && (b == 0) && (pad_pressed_within(0x80, 8, 0, 0) != 0)) {
                hero_change_state_vidcomic(0x2A, 1);
                break;
            }
            if ((((struct { u8 pad[0x61C]; s32 v; } *)hero)->v) == -1) {
                s32 anim = (((struct { u8 pad[0x5FC]; s32 v; } *)hero)->v) + 0x2C;
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != anim) {
                    hero_anim_set(anim, 0, 10.0f);
                }
            } else {
                s32 anim = (((struct { u8 pad[0x61C]; s32 v; } *)hero)->v) + 0x42;
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != anim) {
                    hero_anim_set(anim, 0, 10.0f);
                }
            }
            if (((((struct { u8 pad[0x62C]; s16 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x630]; s32 v; } *)hero)->v) != 0)) {
                f32 h;
                f32 t;
                hero_change_state_vidcomic(0x28, 1);
                (((struct { u8 pad[0x634]; s32 v; } *)hero)->v) = 1;
                h = ballistic_launch_vz((f32 *)(hero + 0x80), (f32 *)(hero + 0x5C0), 0, (((struct { u8 pad[0x174]; f32 v; } *)hero)->v), -(((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v));
                *(vu0_q *)vec_b = 0;
                vec_b[2] = h;
                *(vu0_q *)vec_a = 0;
                t = jump_apex_height(vec_a, vec_b, 0, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v));
                (((struct { u8 pad[0x4D8]; f32 v; } *)hero)->v) = t;
                (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v) = (((struct { u8 pad[0x638]; f32 v; } *)hero)->v);
                (((struct { u8 pad[0x478]; f32 v; } *)hero)->v) = t;
                (((struct { u8 pad[0x4DC]; f32 v; } *)hero)->v) = t + 0.05f;
            }
            (((struct { u8 pad[0x628]; s32 v; } *)hero)->v) = 0;
            (((struct { u8 pad[0x62C]; s16 v; } *)hero)->v) = 0;
        } else if (cur_state == 0x2A) {
            s32 top;
            if ((pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && ((f32)hero_attack_rows[(((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v)].w[5] <= (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v))) {
                hero_change_state_vidcomic(0x28, 1);
                break;
            }
            top = 0xE;
            if ((((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v) == 0) {
                top = 0x17;
            }
            if (((((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x668]; s32 v; } *)hero)->v) == 0) && (pad_pressed_within(0x80, 8, 0, 0) != 0)) {
                if ((f32)top < (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) {
                    hero_change_state_vidcomic(0x2A, 1);
                }
                break;
            }
            if ((f32)hero_attack_rows[(((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v)].w[6] < (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) {
                hero_change_state_vidcomic(0x27, 1);
                break;
            }
            if (((((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v) >= 5) || ((((struct { u8 pad[0x668]; s32 v; } *)hero)->v) >= 5)) {
                hero_change_state_vidcomic(6, 1);
                (((struct { u8 pad[0x1F4]; s16 v; } *)hero)->v) = 7;
                (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 0x3A;
            }
        } else if ((u32)(cur_state - 0x28) < 2) {
            s32 takeoff_frame;
            s32 state_timer;
            if ((((((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v) >= 5) || ((((struct { u8 pad[0x634]; s32 v; } *)hero)->v) != 0)) && ((((struct { u8 pad[0x5DC]; s32 v; } *)hero)->v) != 0) && (((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) - (((struct { u8 pad[0x578]; f32 v; } *)hero)->v)) < 0.35f)) {
                hero_change_state_vidcomic(0x27, 1);
                break;
            }
            if ((((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v) >= 5) {
                hero_change_state_vidcomic(6, 1);
                break;
            }
            if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x28) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 8) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && ((((struct { u8 pad[0x600]; s32 v; } *)hero)->v) == 0)) {
                hero_stick_move_vidcomic(0, 1.0f);
                if (angle_between(angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x5EC]; f32 v; } *)hero)->v)), 1.5707964f) < 1.2217305f) {
                    f32 ang;
                    f32 probe_distance;
                    f32 lim;
                    f32 *probe_direction;
                    f32 *probe_point;
                    ang = angle_add((((struct { u8 pad[0x5EC]; f32 v; } *)hero)->v), 1.5707964f);
                    if (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), ang) > 1.5707964f) {
                        ang = angle_add((((struct { u8 pad[0x5EC]; f32 v; } *)hero)->v), -1.5707964f);
                    }
                    lim = 4.5f;
                    probe_direction = vec_b;
                    probe_point = vec_a;
                    for (probe_distance = 2.0f; probe_distance <= lim; probe_distance += 0.75f) {
                        *(vu0_q *)vec_a = (((struct { u8 pad[0x80]; vu0_q v; } *)hero)->v);
                        rail_segment = (((struct { u8 pad[0x5D4]; s32 v; } *)hero)->v);
                        rail_offset = (((struct { u8 pad[0x5D8]; f32 v; } *)hero)->v);
                        if (spline_advance((((struct { u8 pad[0x5D0]; void * v; } *)hero)->v), probe_point, &rail_segment, &rail_offset, (((struct { u8 pad[0x5F4]; s32 v; } *)hero)->v), (((struct { u8 pad[0x170]; f32 v; } *)hero)->v) * 0.0f) != 0) {
                            vec_scale(probe_direction, hero + 0x110, 40.0f);
                            vec_add_ba(vec_a, hero + 0x80, vec_b);
                        }
                        vec_a[0] += fast_cos(ang) * probe_distance;
                        vec_a[1] += fast_sin(ang) * probe_distance;
                        if (rail_nearest((s8 *)probe_point, &found_rail, (vu0_q *)probe_direction, &sp80, &sp84, &found_rail_wraps, (((struct { u8 pad[0x5D0]; void * v; } *)hero)->v), 0, 1) != 0) {
                            (((struct { u8 pad[0x604]; void * v; } *)hero)->v) = (((struct { u8 pad[0x5D0]; void * v; } *)hero)->v);
                            (((struct { u8 pad[0x608]; s32 v; } *)hero)->v) = (((struct { u8 pad[0x5D4]; s32 v; } *)hero)->v);
                            (((struct { u8 pad[0x60C]; f32 v; } *)hero)->v) = (((struct { u8 pad[0x5D8]; f32 v; } *)hero)->v);
                            (((struct { u8 pad[0x610]; s32 v; } *)hero)->v) = (((struct { u8 pad[0x5F4]; s32 v; } *)hero)->v);
                            (((struct { u8 pad[0x5B0]; vu0_q v; } *)hero)->v) = (((struct { u8 pad[0x570]; vu0_q v; } *)hero)->v);
                            (((struct { u8 pad[0x5D0]; void * v; } *)hero)->v) = found_rail;
                            (((struct { u8 pad[0x5F4]; s32 v; } *)hero)->v) = found_rail_wraps;
                            spline_nearest(found_rail, hero_position, hero + 0x570, (s32 *)(hero + 0x5D4), (f32 *)(hero + 0x5D8), found_rail_wraps, 999.0f, 2.0f, 0.0f);
                            (((struct { u8 pad[0x600]; s32 v; } *)hero)->v) = 1;
                            (((struct { u8 pad[0x618]; s32 v; } *)hero)->v) = 0;
                            hero_change_state_vidcomic(0x29, 1);
                            break;
                        }
                    }
                }
            }
            if (((((struct { u8 pad[0x47C]; s16 v; } *)hero)->v) < (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v)) && (hero_up_component((s8 *)(hero + 0xF0)) < 0.001f)) {
                (((struct { u8 pad[0x46E]; s8 v; } *)hero)->v) = 1;
            }
            takeoff_frame = (((struct { u8 pad[0x47C]; s16 v; } *)hero)->v);
            state_timer = (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v);
            if ((state_timer >= takeoff_frame + 1) && (state_timer < takeoff_frame + 7) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0)) {
                hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks_rail, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v));
                hero_anim_rate_to_frame((((struct { u8 pad[0x498]; f32 v; } *)hero)->v), (f32)apex_ticks_rail, 0.5f, 0.36f);
                if ((((struct { u8 pad[0x600]; s32 v; } *)hero)->v) != 0) {
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 2.0f) {
                        (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 2.0f;
                    }
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.5f) {
                        (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.5f;
                    }
                }
            } else if (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) == 0)) {
                (((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) = 0x19;
                if ((((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v) == 0) {
                    (((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) = (s32)hero_ticks_to_land(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x578]; f32 v; } *)hero)->v));
                }
                if ((((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) != 0) {
                    hero_anim_rate_to_frame((((struct { u8 pad[0x49C]; f32 v; } *)hero)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)hero)->v), 0.5f, 0.36f);
                }
                if ((((struct { u8 pad[0x600]; s32 v; } *)hero)->v) != 0) {
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 2.0f) {
                        (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 2.0f;
                    }
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.5f) {
                        (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.5f;
                    }
                }
                if (((((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x668]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.5f)) {
                    f32 hero_z = (((struct { u8 pad[0x88]; f32 v; } *)hero)->v);
                    f32 ground_z = (((struct { u8 pad[0x578]; f32 v; } *)hero)->v);
                    if (hero_z + (((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) < ground_z) {
                        (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = 1;
                        (((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) = ground_z - hero_z;
                        (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.0f;
                    }
                }
                if (((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) - (((struct { u8 pad[0x578]; f32 v; } *)hero)->v)) < -2.5f) {
                    hero_change_state_vidcomic(6, 1);
                    (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 0x3A;
                    (((struct { u8 pad[0x1F4]; s16 v; } *)hero)->v) = 7;
                    (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 0x3A;
                    break;
                }
            }
            if ((((struct { u8 pad[0x69C]; s32 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x76, 1);
                break;
            }
            if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) {
                if (++(((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) >= 3) {
                    (((struct { u8 pad[0x25C4]; s32 v; } *)hero)->v) = 0x27;
                    hero_anim_set((((struct { u8 pad[0x5FC]; s32 v; } *)hero)->v) + 0x2C, 0, 6.0f);
                    break;
                }
            }
            if (((((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) && (hero_change_state_vidcomic(0, 0) != 0)) {
                hero_anim_set(0xC, 4, 5.0f);
            }
        } else if (cur_state == 0x3E) {
            if ((((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) > 0.0f) {
                hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks_state_3e, 0.0092f);
                hero_anim_rate_to_frame(9.0f, (f32)apex_ticks_state_3e, 0.5f, -1.0f);
            }
            if (((((struct { u8 pad[0x5E0]; s32 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) != 0)) {
                if (hero_change_state_vidcomic(0, 0) != 0) {
                    hero_anim_set(0xC, 4, 5.0f);
                }
                break;
            }
            if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
                hero_change_state_vidcomic(0x27, 1);
                break;
            }
            if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 9) {
                break;
            }
            if (((((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) < 0.0f) && (fabs_asm((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) - (((struct { u8 pad[0x578]; f32 v; } *)hero)->v)) < 0.3f)) {
                hero_change_state_vidcomic(0x27, 1);
            }
        }
        break;
    }
    case 0x76:
        if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x5A) {
            if (anim_frame_crossed(11.0f) != 0) {
                if (level_current != 2) {
                    hero_play_sound(0xA, 0);
                } else {
                    hero_play_sound(0x16, 0);
                }
                wrench_spark_burst(hero + 0x670, 4);
            }
            if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
                hero_anim_set(0x53, 0, 25.0f);
            }
        }
        if ((((struct { u8 pad[0x6A0]; s32 v; } *)hero)->v) >= 5) {
            hero_change_state_vidcomic(6, 1);
            (((struct { u8 pad[0x204]; s16 v; } *)hero)->v) = 0x19;
        }
        break;
    case 0x17:
        if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 12.0f) {
            hero_change_state_vidcomic(0x18, 0);
        }
        break;
    case 0x18:
        if (((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x20)) {
            hero_anim_set(0x21, 0, 4.0f);
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (hero_detect_ledge((s8 *)(hero + 0x80), (s8 *)(hero + 0x90), 0) == 0) {
            hero_change_state_vidcomic(6, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 8;
            break;
        }
        if ((((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) > 2.3561945f)) || ((((struct { u8 pad[0x1A4]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(6, 1);
            (((struct { u8 pad[0x25F0]; s8 v; } *)hero)->v) = 1;
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 0xE, 0, 0) != 0) {
            hero_change_state_vidcomic(0x1B, 1);
            break;
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) {
            if (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), 1.5707964f)) < 0.7853982f) {
                qcopy_4D7368(vec_a, hero + 0x80);
                vec_a[0] += fast_cos(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), 1.5707964f)) * 0.3f;
                vec_a[1] += fast_sin(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), 1.5707964f)) * 0.3f;
                if (hero_detect_ledge((s8 *)vec_a, (s8 *)(hero + 0x90), 0) != 0) {
                    hero_change_state_vidcomic(0x19, 1);
                }
                break;
            }
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) {
            if (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), -1.5707964f)) < 0.7853982f) {
                qcopy_4D7368(vec_a, hero + 0x80);
                vec_a[0] += fast_cos(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), -1.5707964f)) * 0.3f;
                vec_a[1] += fast_sin(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), -1.5707964f)) * 0.3f;
                if (hero_detect_ledge((s8 *)vec_a, (s8 *)(hero + 0x90), 0) != 0) {
                    hero_change_state_vidcomic(0x1A, 1);
                }
            }
        }
        break;
    case 0x19:
    case 0x1A:
    {
        f32 side;
        qcopy_4D7368(vec_a, hero + 0x80);
        side = 1.5707964f;
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x1A) {
            side = -1.5707964f;
        }
        vec_a[0] += fast_cos(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), side)) * 0.3f;
        vec_a[1] += fast_sin(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), side)) * 0.3f;
        hero_stick_move_vidcomic(0, 1.0f);
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.5f) || (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), side)) > 0.7853982f) || (hero_detect_ledge((s8 *)vec_a, (s8 *)(hero + 0x90), 0) == 0)) {
            if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
                hero_change_state_vidcomic(0x18, 1);
                break;
            }
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) > 2.3561945f)) {
            hero_change_state_vidcomic(6, 1);
            (((struct { u8 pad[0x25F0]; s8 v; } *)hero)->v) = 1;
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 0x21;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x1B, 1);
        }
        break;
    }
    case 0x7B:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xFB) {
            hero_death_done();
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) {
            if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(6, 1);
            } else {
                hero_change_state_vidcomic(0, 1);
            }
        }
        break;
    case 0x6:
    case 0x2C:
        if (((((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v) == 0) && (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xF) || ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 1.75f))) {
            hero_anim_set(0xB, 0, 13.0f);
            (((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v) = 1;
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x2C) {
                (((struct { u8 pad[0x280C]; s32 v; } *)hero)->v) = 7;
            } else {
                (((struct { u8 pad[0x280C]; s32 v; } *)hero)->v) = 0;
            }
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) {
            hero_footstep_with_delayed_entry();
            if ((((struct { u8 pad[0x118]; f32 v; } *)hero)->v) < -0.18f) {
                (((struct { u8 pad[0x118]; f32 v; } *)hero)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) < -0.18f) {
                (((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                hero_change_state_vidcomic(0x39, 1);
            } else {
                s32 one = 1;
                s32 low = (((struct { u8 pad[0x35C]; s32 v; } *)hero)->v) == 0;
                if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x4B) {
                    if (hero_change_state_vidcomic(0, 0) != 0) {
                        hero_anim_set(0xC, 4, 5.0f);
                    }
                    if (low != 0) {
                        (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 0x12;
                    }
                    configure_hero_point_effect_emission(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if ((((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v) == one) {
                    if (hero_change_state_vidcomic(0, 0) != 0) {
                        hero_anim_set(0xC, 9, -1.0f);
                    }
                    hero_set_up_component(hero + 0x160, hero + 0x160, 0.0f);
                    vec_clamp_length((f32 *)(hero + 0x160), 0.14000002f);
                    (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 6;
                    if ((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 0x2C) {
                        (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 8;
                    }
                    if ((low != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x2B)) {
                        (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 0xF;
                    }
                    configure_hero_point_effect_emission(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0)) {
                    hero_change_state_vidcomic(2, 1);
                    configure_hero_point_effect_emission(7, 2, 0, 1, 0.016f, 0.002f);
                } else if ((((struct { u8 pad[0x174]; f32 v; } *)hero)->v) > 0.060000002f) {
                    if (hero_change_state_vidcomic(3, 0) != 0) {
                        hero_anim_set(6, 0, 10.0f);
                        vec_clamp_length((f32 *)(hero + 0x160), 0.15400001f);
                    }
                } else {
                    hero_change_state_vidcomic(0, 1);
                    configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) > 0) {
            if (((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(0x40, 0)) && (item_owned[2] != 0) && (hero_item_in_slot(3) != 4) && ((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.6f)) {
                hero_change_state_vidcomic(8, 1);
                break;
            }
            if (((((struct { u8 pad[0x202]; s16 v; } *)hero)->v) >= 0x22) && (hero_walk_jump(((((struct { u8 pad[0x1EE]; s16 v; } *)hero)->v) != 0) ? 1 : 5, 0) != 0)) {
                break;
            }
            if ((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x17, 1);
                break;
            }
            if ((((struct { u8 pad[0x5DC]; s32 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x27, 1);
                break;
            }
            if ((((struct { u8 pad[0x69C]; s32 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x76, 1);
                break;
            }
        }
        break;
    case 0x79:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x65) {
            break;
        }
        hero_death_done();
        return;
    case 0xB0:
        if ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 3.0f) {
            hero_change_state_vidcomic(8, 1);
        }
        break;
    case 0x8:
        if (((((struct { u8 pad[0x1D4]; s32 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 7)) {
            s32 prev_state = (((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v);
            s32 ok = 0;
            if ((prev_state == 7) || (prev_state == 9) || (prev_state == 0xE) || (prev_state == 0x11)) {
                ok = 1;
            }
            if (ok != 0) {
                hero_change_state_vidcomic(0x11, 1);
            }
            break;
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x1A) && ((((struct { u8 pad[0x22C]; s16 v; } *)hero)->v) == 0) && !((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(0x40, 0)) && !((((struct { u8 pad[0x1C0]; s32 v; } *)hero_pad)->v) & pad_button_for(0x40, 0))) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        if ((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x17, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) && !((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.4f)) {
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 8) {
            (((struct { u8 pad[0x1EE]; s16 v; } *)hero)->v) = 0xA - (((struct { u8 pad[0x1B8]; u16 v; } *)hero)->v);
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 0x10) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 3)) {
            if (hero_change_state_vidcomic(3, 0) != 0) {
                hero_anim_set(5, 0, -1.0f);
                (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 0x1C;
            }
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0)) {
            hero_change_state_vidcomic(4, 1);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((hero_walk_speed_threshold_vidcomic < (((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v)) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) < 1.5707964f)) {
            if (((((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) != 0) || ((((struct { u8 pad[0x25EA]; u8 v; } *)hero)->v) != 0)) {
                hero_change_state_vidcomic(2, 1);
                break;
            }
            hero_change_state_vidcomic(2, 0);
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 2) {
                (((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v) = 1;
                hero_anim_set(4, 2, 7.0f);
                (((struct { u8 pad[0x3EE]; s8 v; } *)hero)->v) = 1;
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_walk_speed_threshold_vidcomic < (((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v)) {
            if (((((struct { u8 pad[0x1474]; u8 v; } *)hero)->v) != 0) || ((((struct { u8 pad[0x25EA]; u8 v; } *)hero)->v) != 0)) {
                hero_change_state_vidcomic(2, 1);
                break;
            }
            hero_change_state_vidcomic(2, 0);
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 2) {
                (((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v) = 1;
                hero_anim_set(4, hero_walk_start_keyframe_second, 10.0f);
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) {
            if (hero_change_state_vidcomic(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero_change_state_vidcomic(0, 0) != 0) {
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
        s16 takeoff_frame;
        s32 state_timer;
        u32 sa;
        u32 sc;
        s32 lim;
        s32 press_window;
        if ((((struct { u8 pad[0x4FE]; u8 v; } *)hero)->v) != 0) {
            s32 n = hero_flip_window();
            if ((n > 0) && (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < n) || ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0)) && ((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) != 0)) {
                if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0xB) || (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0)) {
                    s32 go = 1;
                    if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x1B) || ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0)) {
                        if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) == 0) {
                            go = 0;
                        }
                    }
                    if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xB) {
                        if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) == 0) {
                            go = 0;
                        }
                    }
                    if ((go != 0) && (pad_pressed_within(0x1F000, 4, 0, 0) != 0) && ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
                        hero_change_state_vidcomic(0xB, 1);
                        break;
                    }
                }
            }
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x1B) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xC) && ((((struct { u8 pad[0x298]; f32 v; } *)hero)->v) > 1.3f)) {
            (((struct { u8 pad[0x25F0]; s8 v; } *)hero)->v) = 0;
            (((struct { u8 pad[0x25ED]; s8 v; } *)hero)->v) = 0;
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 2) && (pad_pressed_within(pad_button_for(8, 0), 2, 0, 0) != 0) && ((sa = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v)) != 0x10) && (sa != 0xA) && (sa != 0x12) && (sa != 0x38) && (sa != 0x11) && (sa != 0xE) && (sa != 0x6B)) {
            if ((hero_item_in_slot(3) == 2) && (item_owned[2] != 0) && ((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x178]; f32 v; } *)hero)->v) > 0.018000001f)) {
                hero_change_state_vidcomic(0xA, 1);
            } else if ((hero_item_in_slot(3) == 3) && ((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x178]; f32 v; } *)hero)->v) > 0.018000001f) && ((((struct { u8 pad[0x1E4]; s16 v; } *)hero)->v) == 0)) {
                hero_change_state_vidcomic(0x10, 1);
            }
        }
        if ((((struct { u8 pad[0x5DC]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x27, 1);
            break;
        }
        if ((((struct { u8 pad[0x69C]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x76, 1);
            break;
        }
        if ((((struct { u8 pad[0x4EA]; s16 v; } *)hero)->v) < (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v)) {
            if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) == 0) {
                hero_change_state_vidcomic(6, 1);
                break;
            }
        } else if (((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) == 0) && (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xA) || ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x10)) && ((((struct { u8 pad[0x298]; f32 v; } *)hero)->v) < 0.9f) && ((((struct { u8 pad[0x2A7]; u8 v; } *)hero)->v) != 0) && (vec_length(hero + 0xF0) > 0.14000002f)) {
            f32 a = vec_length(hero + 0x110);
            if ((a < vec_length(hero + 0xF0) * 0.5f) && ((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 2.0f)) {
                hero_sound_stop(0x19);
                hero_change_state_vidcomic(0x7C, 1);
                break;
            }
        }
        near = 0;
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xE) && ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) < 35.0f)) {
            near = 1;
        }
        takeoff_frame = (((struct { u8 pad[0x47C]; s16 v; } *)hero)->v);
        state_timer = (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v);
        if (!(takeoff_frame < state_timer)) {
            break;
        }
        if (state_timer == takeoff_frame + 1) {
            if ((((struct { u8 pad[0x46D]; u8 v; } *)hero)->v) != 0) {
                f32 ticks_left = (f32)((((struct { u8 pad[0x400]; s32 v; } *)hero)->v) - state_timer);
                if (ticks_left > 0.0f) {
                    hero_anim_rate_to_frame((((struct { u8 pad[0x408]; f32 v; } *)hero)->v), ticks_left, (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), -1.0f);
                }
            } else if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0xE) {
                hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks_jump, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v));
                hero_anim_rate_to_frame((((struct { u8 pad[0x498]; f32 v; } *)hero)->v), (f32)apex_ticks_jump, (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), -1.0f);
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 1.5f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.5f;
                }
            }
            break;
        }
        if (((((struct { u8 pad[0x46D]; u8 v; } *)hero)->v) != 0) && (state_timer >= (((struct { u8 pad[0x400]; s32 v; } *)hero)->v)) && (state_timer < (((struct { u8 pad[0x404]; s32 v; } *)hero)->v))) {
            f32 ticks_left = (f32)((((struct { u8 pad[0x410]; s32 v; } *)hero)->v) - (((struct { u8 pad[0x400]; s32 v; } *)hero)->v));
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame((((struct { u8 pad[0x498]; f32 v; } *)hero)->v), ticks_left, (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), -1.0f);
            }
            break;
        }
        if ((((struct { u8 pad[0x358]; s32 v; } *)hero)->v) == 1) {
            hero_play_sound(0xC, 0);
            hero_water_splash(3, 0x18, 1);
        }
        {
            u8 c = (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v);
            if (c != 0) {
                (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = c + 1;
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && (near == 0)) {
                hero_footstep_with_delayed_entry();
                (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = 1;
                (((struct { u8 pad[0x285F]; s8 v; } *)hero)->v) = 0;
                if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.2f) && ((((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) > 0.050000004f)) {
                    (((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) = 0.050000004f;
                }
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                if (near == 0) {
                    s32 keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) + 2;
                    if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) < (((struct { u8 pad[0x49C]; f32 v; } *)hero)->v) - 1.5f) {
                        hero_anim_set(hero_sequence_passthrough((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v)), keyframe, 6.0f);
                    }
                }
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) {
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.0f;
        } else if ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) {
            u32 air_state;
            if ((s32)(((struct { u8 pad[0x41]; u8 v; } *)ratchet_moby)->v) < (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v)) {
                if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xE) && ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) < 37.0f)) {
                    approach_float((f32 *)(hero + 0xC00), 1.0f, 0.21600002f);
                } else {
                    (((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) = (s32)hero_ticks_to_land(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v), -1.0f);
                    hero_anim_rate_to_frame((((struct { u8 pad[0x49C]; f32 v; } *)hero)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)hero)->v), (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), 0.28800002f);
                }
                if (near == 0) {
                    s32 keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) + 2;
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 1.8f) {
                        hero_anim_set(hero_sequence_passthrough((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v)), keyframe, (f32)((((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) + 3));
                    }
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.2f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.2f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 2.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 2.7f;
                }
            }
            air_state = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
            if ((air_state == 9) && (((((struct { u8 pad[0x49C]; f32 v; } *)hero)->v) - (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) > 6.0f) && ((hero_sequence_passthrough((((struct { u8 pad[0x42]; u8 v; } *)ratchet_moby)->v)) == 8) || (hero_sequence_passthrough((((struct { u8 pad[0x42]; u8 v; } *)ratchet_moby)->v)) == air_state)) && ((((struct { u8 pad[0x42]; u8 v; } *)ratchet_moby)->v) == (((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v)) && ((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) < hero_walk_speed_tunables[1] * 0.020000001f * 0.1f) && ((((struct { u8 pad[0x174]; f32 v; } *)hero)->v) < 0.050000004f)) {
                f32 blend_ticks = 7.0f / (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v);
                s32 at;
                if (blend_ticks > 8.0f) {
                    blend_ticks = 8.0f;
                }
                at = (s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) + 4;
                hero_anim_set(7, at / 2, blend_ticks);
                (((struct { u8 pad[0x25C4]; s32 v; } *)hero)->v) = 7;
            }
            if ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) == (s32)(((struct { u8 pad[0x49C]; f32 v; } *)hero)->v)) {
                (((struct { u8 pad[0xC00]; s32 v; } *)hero)->v) = 0;
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) {
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xA) {
                if (hero_change_state_vidcomic(3, 0) != 0) {
                    hero_anim_set(5, 0, -2.0f);
                    vec_scale(hero + 0x160, hero + 0x160, 0.8f);
                }
                break;
            }
            if (((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) < 7)) {
                if ((((((struct { u8 pad[0x1434]; s16 v; } *)hero)->v) != 0) || (((((struct { u8 pad[0x16B0]; s32 v; } *)hero)->v) == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.9f) && (hero_strafe_side() != 2)) {
                    hero_change_state_vidcomic(0xB, 1);
                } else if (!((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) > hero_walk_speed_threshold_vidcomic)) {
                    hero_change_state_vidcomic(7, 1);
                } else if (!(angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) < 1.0471976f)) {
                    hero_change_state_vidcomic(7, 1);
                } else if (hero_walk_speed_tunables[1] * 0.020000001f * 0.85f < (((struct { u8 pad[0x174]; f32 v; } *)hero)->v)) {
                    hero_change_state_vidcomic(9, 1);
                } else {
                    hero_change_state_vidcomic(7, 1);
                }
                break;
            }
        }
        if (((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) >= 2) && ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0xA)) {
            hero_land_transitions();
        } else if (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= (((struct { u8 pad[0x4FA]; s16 v; } *)hero)->v)) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > (((struct { u8 pad[0x4E0]; f32 v; } *)hero)->v))) {
            hero_change_state_vidcomic(6, 1);
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x10) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x33) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 1.5f)) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        {
            u32 s = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
            s32 ok = 0;
            if ((s == 7) || (s == 9) || (s == 0x11)) {
                ok = 1;
            }
            if (((((struct { u8 pad[0x1D4]; s32 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) == 0) && (ok != 0) && (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0x11) || ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x16)) && (pad_pressed_within(pad_button_for(0x40, 0), 6, &press_age, 0) != 0) && (press_age < (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v))) {
                hero_change_state_vidcomic(0x11, 1);
                break;
            }
        }
        if ((((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xA) || ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x10)) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x16) && ((((struct { u8 pad[0x36A]; s16 v; } *)hero)->v) != 0)) {
            (((struct { u8 pad[0x4F6]; s16 v; } *)hero)->v) = 0x11;
        }
        sc = (((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v);
        lim = 0x11;
        if (sc == 0x10) {
            lim = 7;
        }
        if ((sc == 0xE) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 4.0f)) {
            if (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 1.3f)) {
                approach_float((f32 *)(hero + 0xC00), 1.3f, 0.120000005f);
            }
            lim = 0xE;
            (((struct { u8 pad[0x4F6]; s16 v; } *)hero)->v) = lim;
        }
        press_window = (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) - 4;
        if (press_window <= 1) {
            press_window = 2;
        }
        if (press_window >= 0x1A) {
            press_window = 0x19;
        }
        if (!((((struct { u8 pad[0x468]; long v; } *)hero)->v) & 0xFF0000FF00000000L)) {
            if ((pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) || ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xE) || ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xF) || ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xD)) {
                if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0xE) && ((((struct { u8 pad[0x25E9]; u8 v; } *)hero)->v) == 0) && (((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) || !((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.4f)) && ((((struct { u8 pad[0x4FF]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xD) && (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) == 0) || (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.7f) && (fabs_asm(hero_up_component((s8 *)(hero + 0xF0))) < 0.11600001f)))) {
                    hero_change_state_vidcomic(0xE, 1);
                } else if ((item_owned[2] != 0) && (hero_item_in_slot(3) != 4) && ((((struct { u8 pad[0x2884]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(0x40, 0)) && (lim < (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v)) && ((((struct { u8 pad[0x4F6]; s16 v; } *)hero)->v) < (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v))) {
                    f32 need = 0.6f;
                    if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 9) || ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 7)) {
                        need = 1.0f;
                    }
                    if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xE) {
                        need = 1.5f;
                    }
                    if (need < (((struct { u8 pad[0x33C]; f32 v; } *)hero)->v)) {
                        hero_change_state_vidcomic(8, 1);
                    }
                }
            }
        }
        if (((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0xB)) {
            hero_change_state_vidcomic(0x17, 1);
        }
        break;
    }
    case 0xB1:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x22) {
            break;
        }
        if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
            hero_change_state_vidcomic(0x39, 1);
        } else {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x16:
        if (((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 12.5f) && ((((struct { u8 pad[0x2877]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 1.0f)) {
            if ((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 0xB0) {
                if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                    hero_change_state_vidcomic(0x79, 1);
                } else {
                    hero_change_state_vidcomic(0xB0, 0);
                    hero_anim_set(0x7A, 0, 9.0f);
                }
            } else {
                hero_change_state_vidcomic(6, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x17) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                if ((((struct { u8 pad[0x1477]; u8 v; } *)hero)->v) != 0) {
                    hero_change_state_vidcomic(0x7E, 1);
                } else if ((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 0xB0) {
                    hero_change_state_vidcomic(0x79, 1);
                } else {
                    hero_change_state_vidcomic(0x39, 1);
                }
            } else if ((((struct { u8 pad[0x2877]; u8 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x87, 1);
            } else if ((((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v) == 0xB0) {
                hero_change_state_vidcomic(0xB0, 1);
            } else {
                hero_change_state_vidcomic(0, 0);
            }
        }
        break;
    case 0x91:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            hero_anim_set(0x75, 0, 2.0f);
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x2B) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0)) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                hero_change_state_vidcomic(0x39, 1);
            } else if (hero_change_state_vidcomic(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 11.0f);
            }
        }
        break;
    case 0x3F:
    {
        s16 t = (((struct { u8 pad[0x28A8]; s16 v; } *)hero)->v);
        if (t >= 0x24) {
            hero_anim_set(0x12, 0, 8.0f);
            break;
        }
        if ((t == 0) && ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2)) {
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != hero_l30_idle_sequence(0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f);
            } else if (rand_range(0.0f, 1.0f) < 0.15f) {
                hero_anim_set(0x15, 0, 7.0f);
            }
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x4E, 1);
            break;
        }
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & hero_pad_button_for(pad_button_for(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) || (camera_setting[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x4D, 1);
            break;
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.2f) && ((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) > 0.0f)) {
            hero_change_state_vidcomic(0x40, 1);
            break;
        }
        if (((((struct { u8 pad[0x28A8]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x12)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f);
        }
        break;
    }
    case 0x4D:
    {
        u8 *rec;
        s32 press_window;
        if ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x4E, 1);
            break;
        }
        rec = (u8 *)&hero_attack_rows[(((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v)];
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0) {
            s32 busy;
            if ((f32)(((struct { u8 pad[0x18]; s32 v; } *)rec)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) {
                hero_change_state_vidcomic(0x3F, 0);
            }
            busy = (((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v);
            if ((busy == 0) && ((f32)(((struct { u8 pad[0x10]; s32 v; } *)rec)->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v))) {
                s32 n = (s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) - (((struct { u8 pad[0xC]; s32 v; } *)rec)->v);
                if (n < 1) {
                    n = 1;
                }
                if (pad_pressed_within(0x80, (n < 0xD) ? n : 0xC, 0, 0) != 0) {
                    hero_change_state_vidcomic(0x4D, 1);
                }
            }
        }
        press_window = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) - (((struct { u8 pad[0xC]; s32 v; } *)rec)->v)) * 2;
        if (((f32)(((struct { u8 pad[0x14]; s32 v; } *)rec)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v)) && ((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0)) {
            hero_change_state_vidcomic(0x45, 1);
        }
        break;
    }
    case 0x45:
    case 0x48:
    {
        s16 takeoff_frame = (((struct { u8 pad[0x47C]; s16 v; } *)hero)->v);
        s32 state_timer = (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v);
        if (!(takeoff_frame < state_timer)) {
            break;
        }
        if (state_timer == takeoff_frame + 1) {
            hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks_state_45, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v));
            hero_anim_rate_to_frame((((struct { u8 pad[0x498]; f32 v; } *)hero)->v), (f32)apex_ticks_state_45, (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), 0.36f);
            break;
        }
        if (((((struct { u8 pad[0x46D]; u8 v; } *)hero)->v) != 0) && (state_timer >= (((struct { u8 pad[0x400]; s32 v; } *)hero)->v)) && (state_timer < (((struct { u8 pad[0x404]; s32 v; } *)hero)->v))) {
            f32 ticks_left = (f32)((((struct { u8 pad[0x410]; s32 v; } *)hero)->v) - (((struct { u8 pad[0x400]; s32 v; } *)hero)->v));
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame((((struct { u8 pad[0x498]; f32 v; } *)hero)->v), ticks_left, (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), -1.0f);
            }
            break;
        }
        {
            u8 c = (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v);
            if (c != 0) {
                (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = c + 1;
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0)) {
                s32 keyframe;
                (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = 1;
                keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) + 3;
                if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) < (((struct { u8 pad[0x49C]; f32 v; } *)hero)->v)) {
                    hero_anim_set((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v), keyframe, 5.0f);
                }
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) {
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.0f;
        } else if ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) {
            if ((s32)(((struct { u8 pad[0x41]; u8 v; } *)ratchet_moby)->v) < (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v)) {
                s32 keyframe;
                (((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) = (s32)hero_ticks_to_land(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v), -1.0f);
                hero_anim_rate_to_frame((((struct { u8 pad[0x49C]; f32 v; } *)hero)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)hero)->v), (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), -1.0f);
                keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) + 1;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 1.8f) {
                    hero_anim_set((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v), keyframe, (f32)((((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) + 2));
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.2f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.2f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 2.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 2.7f;
                }
            }
            if ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) == (s32)(((struct { u8 pad[0x49C]; f32 v; } *)hero)->v)) {
                (((struct { u8 pad[0xC00]; s32 v; } *)hero)->v) = 0;
            }
        }
        if (((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 3, 0, 0) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) < 3)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic(0x45, 1);
            break;
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) >= 2) {
            (((struct { u8 pad[0x280C]; s32 v; } *)hero)->v) = 0;
            hero_stick_move_vidcomic(0, 1.0f);
            if (((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) > hero_walk_speed_threshold_vidcomic) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) < 1.5707964f)) {
                hero_change_state_vidcomic(0x40, 1);
            } else if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) >= 0xB) {
                hero_change_state_vidcomic(0x3F, 1);
            }
        }
        if (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 2.0f) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x22)) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.2f) && (pad_pressed_within(0x80, 4, 0, 0) != 0)) {
            hero_change_state_vidcomic(0x4D, 1);
            break;
        }
        if ((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x46, 1);
            break;
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0x48) && (pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.55f)) {
            hero_change_state_vidcomic(0x4B, 1);
        }
        break;
    }
    case 0x4B:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x1A) && !((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(0x40, 0))) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if ((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x46, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) && !(((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) - (((struct { u8 pad[0x338]; f32 v; } *)hero)->v)) < 0.0f)) {
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 8) {
            (((struct { u8 pad[0x1EE]; s16 v; } *)hero)->v) = 0xA - (((struct { u8 pad[0x1B8]; u16 v; } *)hero)->v);
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.3f) {
            hero_change_state_vidcomic(0x40, 1);
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) {
            hero_change_state_vidcomic(0x3F, 1);
        }
        break;
    case 0x4F:
        if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 23.0f) {
            hero_change_state_vidcomic(0x3F, 0);
            hero_anim_set(0x21, 7, 4.0f);
        }
        break;
    case 0x41:
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) {
            if ((((struct { u8 pad[0x118]; f32 v; } *)hero)->v) < -0.18f) {
                (((struct { u8 pad[0x118]; f32 v; } *)hero)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) < -0.18f) {
                (((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                hero_change_state_vidcomic(0x43, 1);
            } else if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) {
                if ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) {
                    hero_change_state_vidcomic(0x40, 1);
                } else {
                    hero_change_state_vidcomic(0x3F, 1);
                }
            } else {
                hero_change_state_vidcomic(0x3F, 1);
            }
        } else if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) > 0) {
            if ((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x46, 1);
                break;
            }
            if ((pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.6f)) {
                hero_change_state_vidcomic(0x4B, 1);
            }
        }
        break;
    case 0x44:
        if (((((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) < 0.0f) && ((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) != 0)) {
            hero_change_state_vidcomic(0x3F, 1);
        }
        break;
    case 0x4E:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xFB) {
            hero_death_done();
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) {
            if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x41, 1);
            } else {
                hero_change_state_vidcomic(0x3F, 1);
            }
        }
        break;
    case 0x40:
    {
        f32 speed;
        u8 *body_moby;
        s32 anim;
        if ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x4E, 1);
            break;
        }
        if (((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x170]; f32 v; } *)hero)->v) < 0.033000004f) && ((((struct { u8 pad[0x43]; u8 v; } *)(body_moby = (((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != 0x19)) {
            u8 *moby_class = (((struct { u8 pad[0x24]; u8 * v; } *)body_moby)->v);
            s32 n = (((struct { u8 pad[0x10]; u8 v; } *)((((struct { u8 pad[0xAC]; u8 * v; } *)moby_class)->v)))->v);
            hero_anim_set(0x19, ((((struct { u8 pad[0x41]; u8 v; } *)body_moby)->v) * n / (((struct { u8 pad[0x10]; u8 v; } *)((((struct { u8 pad[0xB0]; u8 * v; } *)moby_class)->v)))->v) + 1) % n, 7.0f);
        } else if (((((struct { u8 pad[0xC0C]; s32 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x170]; f32 v; } *)hero)->v) > 0.039600007f) && ((((struct { u8 pad[0x43]; u8 v; } *)(body_moby = (((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != 0x1A)) {
            u8 *moby_class = (((struct { u8 pad[0x24]; u8 * v; } *)body_moby)->v);
            s32 n = (((struct { u8 pad[0x10]; u8 v; } *)((((struct { u8 pad[0xB0]; u8 * v; } *)moby_class)->v)))->v);
            hero_anim_set(0x1A, ((((struct { u8 pad[0x41]; u8 v; } *)body_moby)->v) * n / (((struct { u8 pad[0x10]; u8 v; } *)((((struct { u8 pad[0xAC]; u8 * v; } *)moby_class)->v)))->v) + 7) % n, 7.0f);
        }
        speed = (((struct { u8 pad[0x170]; f32 v; } *)hero)->v);
        if ((((struct { u8 pad[0x3EF]; u8 v; } *)hero)->v) != 0) {
            speed = 0.06600001f;
        }
        anim = (((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v);
        if (anim == 0x19) {
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = speed * 75.0f;
        } else if (anim == 0x1A) {
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = speed * 16.666666f;
        }
        if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.57f) {
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.57f;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x4D, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) >= 4) && (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.8f) || ((((struct { u8 pad[0x340]; f32 v; } *)hero)->v) > 0.87266463f))) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.17f)) {
            hero_change_state_vidcomic(0x3F, 1);
        }
        break;
    }
    case 0x42:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x1B) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 1.0f)) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x16) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                hero_change_state_vidcomic(0x43, 1);
            } else {
                hero_change_state_vidcomic(0x3F, 0);
            }
        }
        break;
    case 0x46:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            hero_change_state_vidcomic(0x47, 1);
        }
        break;
    case 0x47:
        hero_stick_move_vidcomic(0, 1.0f);
        qcopy_4D7368(vec_a, hero + 0x80);
        if (hero_detect_ledge((s8 *)vec_a, (s8 *)(hero + 0x90), 0) == 0) {
            hero_change_state_vidcomic(0x41, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 8;
            break;
        }
        if ((((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) > 2.3561945f)) || ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(0x41, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x48, 1);
            break;
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) {
            if (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), 1.5707964f)) < 0.7853982f) {
                qcopy_4D7368(vec_b, hero + 0x80);
                vec_b[0] += fast_cos(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), 1.5707964f)) * 0.3f;
                vec_b[1] += fast_sin(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), 1.5707964f)) * 0.3f;
                if (hero_detect_ledge((s8 *)vec_b, (s8 *)(hero + 0x90), 0) != 0) {
                    hero_change_state_vidcomic(0x49, 1);
                }
                break;
            }
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) {
            if (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), -1.5707964f)) < 0.7853982f) {
                qcopy_4D7368(vec_b, hero + 0x80);
                vec_b[0] += fast_cos(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), -1.5707964f)) * 0.3f;
                vec_b[1] += fast_sin(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), -1.5707964f)) * 0.3f;
                if (hero_detect_ledge((s8 *)vec_b, (s8 *)(hero + 0x90), 0) != 0) {
                    hero_change_state_vidcomic(0x4A, 1);
                }
            }
        }
        break;
    case 0x49:
    case 0x4A:
    {
        f32 side;
        qcopy_4D7368(vec_a, hero + 0x80);
        side = 1.5707964f;
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x4A) {
            side = -1.5707964f;
        }
        vec_a[0] += fast_cos(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), side)) * 0.3f;
        vec_a[1] += fast_sin(angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), side)) * 0.3f;
        hero_stick_move_vidcomic(0, 1.0f);
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.5f) || (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), angle_add((((struct { u8 pad[0x98]; f32 v; } *)hero)->v), side)) > 0.7853982f) || (hero_detect_ledge((s8 *)vec_a, (s8 *)(hero + 0x90), 0) == 0)) {
            if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
                hero_change_state_vidcomic(0x47, 1);
                break;
            }
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) > 2.3561945f)) {
            hero_change_state_vidcomic(0x41, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 0x21;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x48, 1);
        }
        break;
    }
    case 0x9D:
    {
        s32 sequence_ended = (((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2;
        s32 go = 0;
        if (sequence_ended || (((f32 *)&(((struct { u8 pad[0x1AEC]; u8 v; } *)hero)->v))[(((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v)] <= (((struct { u8 pad[0xC18]; f32 v; } *)hero)->v))) {
            go = 1;
        }
        if ((((((struct { u8 pad[0xBDC]; u16 v; } *)hero)->v) < 2) && ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 11.0f)) || (((((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v) == 2) && ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 13.0f))) {
            if (pad_pressed_within(pad_button_for(0x40, 0), 0x11, 0, 0) != 0) {
                hero_change_state_vidcomic(0xA2, 1);
                break;
            }
        }
        if (go) {
            if ((((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) != 0) || ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) < 0.35f)) && (pad_pressed_within(0x80, 0x11, 0, 0) != 0)) {
                if ((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) != 0) {
                    moby_remove((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v));
                }
                (((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) = 0;
                hero_change_state_vidcomic(0x9D, 1);
                break;
            }
        }
        if ((((((struct { u8 pad[0xBDC]; u16 v; } *)hero)->v) < 2) && ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 15.0f)) || (((((struct { u8 pad[0xBDC]; s16 v; } *)hero)->v) == 2) && ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 17.0f))) {
            if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.8f) {
                hero_change_state_vidcomic(0x9B, 1);
                break;
            }
        }
        if (sequence_ended) {
            hero_change_state_vidcomic(0x9A, 1);
        }
        break;
    }
    case 0xA3:
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 8)) {
            f32 a = fabs_asm((((struct { u8 pad[0x2260]; f32 v; } *)hero)->v));
            if (a > 0.3f) {
                hero_change_state_vidcomic(0x9B, 1);
                break;
            }
            if (((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) == 0) || !((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) || !(a < 0.3f)) {
                hero_change_state_vidcomic(0x9A, 1);
                break;
            }
        }
        vidcomic_update_aim_pose();
        break;
    case 0xAB:
        if (((((struct { u8 pad[0x2264]; f32 v; } *)hero)->v) < -0.3f) && ((((struct { u8 pad[0x88]; f32 v; } *)hero)->v) < ((((struct { u8 pad[0x18]; f32 v; } *)((((struct { u8 pad[0x1B30]; u8 * v; } *)hero)->v)))->v) + 0.1f))) {
            hero_change_state_vidcomic(0x9A, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 1);
            (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 0x15;
        }
        break;
    case 0xAD:
        if (((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x45)) {
            hero_anim_set(0x43, 0, 6.0f);
        }
        if ((((struct { u8 pad[0x6A0]; s32 v; } *)hero)->v) >= 5) {
            hero_change_state_vidcomic(0x9C, 1);
            (((struct { u8 pad[0x204]; s16 v; } *)hero)->v) = 0x19;
        }
        break;
    case 0xA8:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 7) {
            hero_change_state_vidcomic(0xA9, 0);
        }
        break;
    case 0xA9:
    {
        s32 side = 0;
        f32 ang;
        hero_stick_move_vidcomic(0, 1.0f);
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) > 1.5707964f)) {
            side = 1;
        }
        if (side) {
            if (((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v) == 0x33) || ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 10.0f)) {
                hero_anim_set(0x42, 0, 7.0f);
            }
        } else if ((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v) == 0x42) {
            hero_anim_set(0x33, 0, 7.0f);
        }
        if (((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == 0x34)) {
            if (side) {
                hero_anim_set(0x42, 0, 7.0f);
            } else {
                hero_anim_set(0x33, 0, 4.0f);
            }
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (vidcomic_find_ledge((s8 *)(hero + 0x80), (s8 *)(hero + 0x90), 0) == 0) {
            hero_change_state_vidcomic(0x9C, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 8;
            break;
        }
        ang = angle_between(fast_atan2((((struct { u8 pad[0x2260]; f32 v; } *)hero)->v), -(((struct { u8 pad[0x2264]; f32 v; } *)hero)->v)), 1.5707964f);
        if ((((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (ang < 0.7853982f)) || ((((struct { u8 pad[0x1A4]; s32 v; } *)hero_pad)->v) & 8)) {
            pad_history_clear(0);
            hero_change_state_vidcomic(0x9C, 1);
            (((struct { u8 pad[0x25F0]; s8 v; } *)hero)->v) = 1;
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 8;
            break;
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) > 2.3561945f)) {
            hero_change_state_vidcomic(0x9C, 1);
            (((struct { u8 pad[0x25F0]; s8 v; } *)hero)->v) = 1;
            (((struct { u8 pad[0x1D0]; s16 v; } *)hero)->v) = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 0xE, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 0);
            hero_anim_set(0xC, 5, 3.0f);
            (((struct { u8 pad[0x49C]; f32 v; } *)hero)->v) = 16.0f;
            (((struct { u8 pad[0x498]; f32 v; } *)hero)->v) = 12.0f;
            (((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) = 16.0f;
        }
        break;
    }
    case 0x9C:
    case 0xA1:
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) != 0xA1) {
            if ((raycast_down_height_front(hero + 0x80, 0, 0, 0.5f) < 1.0f) && ((((struct { u8 pad[0x1B3E]; s16 v; } *)hero)->v) == 0) && ((D_L30_001E2248[0] - (((struct { u8 pad[0x88]; f32 v; } *)hero)->v)) > 10.0f)) {
                hero_change_state_vidcomic(0xA1, 1);
            }
        }
        if ((((struct { u8 pad[0x69C]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0xAD, 1);
            break;
        }
        if ((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0xA8, 1);
            break;
        }
        if (((((struct { u8 pad[0x202]; s16 v; } *)hero)->v) >= 0x12) && (pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0)) {
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if ((vidcomic_wall_jump_ready() != 0) && (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0)) {
            hero_change_state_vidcomic(0xA7, 1);
            break;
        }
        if ((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) == 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 6, 0, 0) != 0) && ((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1B3C]; s16 v; } *)hero)->v) == 0)) {
            hero_change_state_vidcomic(0x9D, 1);
            break;
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.2f) {
            if ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) {
                hero_change_state_vidcomic(0x9B, 1);
            } else {
                hero_change_state_vidcomic(0x9A, 1);
            }
        } else {
            hero_change_state_vidcomic(0x9A, 1);
        }
        break;
    case 0x9E:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x1B) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 1.0f)) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xD) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                hero_change_state_vidcomic(0x9F, 1);
            } else {
                hero_change_state_vidcomic(0x9A, 0);
            }
        }
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                hero_change_state_vidcomic(0x9F, 1);
            } else {
                hero_change_state_vidcomic(0x9A, 1);
            }
        }
        break;
    case 0x9A:
    {
        s32 anim = vidcomic_armed_sequence(1);
        f32 a;
        if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) == anim) {
            vidcomic_fidget_index = 0;
            if (vidcomic_pick_fidget(&vidcomic_fidget_index) != 0) {
                u8 *rec = vidcomic_fidget_slots + vidcomic_fidget_index * 0x70;
                (((struct { u8 pad[0x208]; s16 v; } *)hero)->v) = 0x7D;
                (((struct { u8 pad[0x60]; s32 v; } *)rec)->v) = (((struct { u8 pad[0x5C]; f32 v; } *)rec)->v) * 50.0f;
                hero_anim_set((((struct { u8 pad[0x48]; s32 v; } *)rec)->v), 0, 7.0f);
            }
        }
        if (((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != anim)) {
            hero_anim_set(anim, 0, 12.0f);
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) != 0) {
            break;
        }
        if (pad_pressed_within(0x80, 0xB, 0, 0) != 0) {
            if ((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) != 0) {
                moby_remove((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v));
            }
            (((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) = 0;
            hero_change_state_vidcomic(0x9D, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 8) {
            hero_change_state_vidcomic(0xA3, 1);
        }
        hero_stick_move_vidcomic(0, 1.0f);
        a = fabs_asm((((struct { u8 pad[0x2260]; f32 v; } *)hero)->v));
        if (a > 0.3f) {
            if ((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) > 0.0f) {
                hero_change_state_vidcomic(0x9B, 1);
            }
            break;
        }
        if (((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.9f) && (a < 0.2f)) {
            hero_change_state_vidcomic(0xA3, 1);
        }
        break;
    }
    case 0xA2:
    case 0xA7:
    case 0xAC:
    {
        s32 takeoff_frame;
        s32 state_timer;
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) == 0x11) {
            (((struct { u8 pad[0x1B2C]; s32 v; } *)hero)->v) = (((struct { u8 pad[0x1B28]; s16 v; } *)hero)->v) == 0;
        }
        if (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 10.0f) && ((D_L30_001E2248[0] - (((struct { u8 pad[0x88]; f32 v; } *)hero)->v)) > 13.0f)) {
            hero_change_state_vidcomic(0xA1, 1);
        }
        if ((((struct { u8 pad[0x69C]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0xAD, 1);
            break;
        }
        if ((((struct { u8 pad[0x528]; s32 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0xA8, 1);
            break;
        }
        if ((vidcomic_wall_jump_ready() != 0) && (pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 9)) {
            hero_change_state_vidcomic(0xA7, 1);
            break;
        }
        if (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x2A7]; u8 v; } *)hero)->v) != 0) && (hero_wall_probe(0, 1.0f, 2.0f) != 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.9f)) {
            hero_change_state_vidcomic(0x9C, 1);
            (((struct { u8 pad[0x1B3E]; s16 v; } *)hero)->v) = 1;
            if ((((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) < 0.0f) {
                (((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) = 0.0f;
            }
            break;
        }
        if (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) == 0) || ((((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) >= 8)) {
            if (pad_pressed_within(0x80, 6, 0, 0) != 0) {
                vidcomic_start_swing();
            }
        }
        vidcomic_melee_hit();
        takeoff_frame = (((struct { u8 pad[0x47C]; s16 v; } *)hero)->v);
        state_timer = (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v);
        if (!(takeoff_frame < state_timer)) {
            break;
        }
        if ((state_timer >= takeoff_frame + 1) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) == 0)) {
            hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks_state_a2, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v));
            hero_anim_rate_to_frame((((struct { u8 pad[0x498]; f32 v; } *)hero)->v), (f32)apex_ticks_state_a2, (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), 0.24480002f);
            if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 1.3f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.3f;
            }
            if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.1f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.1f;
            }
            break;
        }
        {
            u8 c = (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v);
            if (c != 0) {
                (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = c + 1;
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0)) {
                s32 keyframe;
                (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = 1;
                keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) + 3;
                if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) < (((struct { u8 pad[0x49C]; f32 v; } *)hero)->v)) {
                    hero_anim_set((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v), keyframe, 4.0f);
                }
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) {
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.0f;
        } else if ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) {
            if ((s32)(((struct { u8 pad[0x41]; u8 v; } *)ratchet_moby)->v) < (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v)) {
                s32 keyframe;
                (((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) = (s32)hero_ticks_to_land(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v), -1.0f);
                hero_anim_rate_to_frame((((struct { u8 pad[0x49C]; f32 v; } *)hero)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)hero)->v), (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), -1.0f);
                keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) + 3;
                if (((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 0.8f) && ((((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) < 4)) {
                    hero_anim_set((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v), keyframe, (f32)((((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) + 2));
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 2.5f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 2.5f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.2f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.2f;
                }
            }
            if ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) == (s32)(((struct { u8 pad[0x49C]; f32 v; } *)hero)->v)) {
                (((struct { u8 pad[0xC00]; s32 v; } *)hero)->v) = 0;
            }
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0xAC) && (((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) || (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) != 0))) && ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0)) {
            hero_change_state_vidcomic(0x9F, 1);
            break;
        }
        if (((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) < 3)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if (((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) != 0)) {
            if ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.2f) {
                hero_change_state_vidcomic(0x9B, 1);
            } else {
                hero_change_state_vidcomic(0x9A, 0);
            }
        }
        break;
    }
    case 0x9B:
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x9A, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if (((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x360]; s32 v; } *)hero)->v) != 0) && (pad_pressed_within(0x80, 0xB, 0, 0) != 0)) {
            if ((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) != 0) {
                moby_remove((((struct { u8 pad[0x1B24]; void * v; } *)hero)->v));
            }
            (((struct { u8 pad[0x1B24]; void * v; } *)hero)->v) = 0;
            hero_change_state_vidcomic(0x9D, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) >= 4) && (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.8f) || ((((struct { u8 pad[0x340]; f32 v; } *)hero)->v) > 0.87266463f))) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 8) {
            hero_change_state_vidcomic(0xA3, 1);
        }
        if (fabs_asm((((struct { u8 pad[0x2260]; f32 v; } *)hero)->v)) < 0.17f) {
            hero_change_state_vidcomic(0x9A, 1);
        }
        break;
    case 0xA6:
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) >= 4) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.8f)) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x1A) && ((((struct { u8 pad[0x1B4]; f32 v; } *)hero)->v) < 0.020000001f) && ((((struct { u8 pad[0x1B20]; s16 v; } *)hero)->v) == 0)) {
            hero_change_state_vidcomic(0x9A, 1);
            break;
        }
        if ((((struct { u8 pad[0x1B22]; s16 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x9A, 1);
        }
        break;
    case 0x51:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != 1) {
                hero_anim_set(1, 0, 10.0f);
            } else if (rand_range(0.0f, 1.0f) < 0.5f) {
                hero_anim_set(2, 0, 7.0f);
            }
        }
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & hero_pad_button_for(pad_button_for(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) != 0) || (camera_setting[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)hero)->v) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x53, 1);
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) != 0) {
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x54, 1);
            break;
        }
        if ((((struct { u8 pad[0x1A4]; s32 v; } *)hero_pad)->v) & 0x20) {
            hero_change_state_vidcomic(0x59, 1);
            break;
        }
        if (pad_pressed_within(0x80, 6, 0, 0) != 0) {
            if ((((struct { u8 pad[0x288C]; s16 v; } *)hero)->v) == 0) {
                (((struct { u8 pad[0x2888]; s16 v; } *)hero)->v) = 1;
                (((struct { u8 pad[0x288C]; s16 v; } *)hero)->v) = 0x12;
                (((struct { u8 pad[0x288A]; s16 v; } *)hero)->v) = 1;
            }
            hero_item_switch(0);
            break;
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (!((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.22f)) {
            break;
        }
        if ((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) > 0.0f) {
            hero_change_state_vidcomic(0x52, 1);
        }
        break;
    case 0x57:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0xFB) {
            hero_death_done();
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) {
            if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) {
                hero_change_state_vidcomic(0x53, 1);
            } else {
                hero_change_state_vidcomic(0x51, 1);
            }
        }
        break;
    case 0x59:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x26) && !((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & 0x20)) {
            hero_change_state_vidcomic(0x51, 0);
            hero_anim_set(1, 0, 17.0f);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x54, 1);
        }
        break;
    case 0x58:
        (((struct { u8 pad[0x25ED]; u8 v; } *)hero)->v) = 1;
        break;
    case 0x54:
    {
        s16 takeoff_frame = (((struct { u8 pad[0x47C]; s16 v; } *)hero)->v);
        s32 state_timer = (((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v);
        if (!(takeoff_frame < state_timer)) {
            break;
        }
        if (state_timer == takeoff_frame + 1) {
            hero_ticks_to_apex((f32 *)(hero + 0x80), (f32 *)(hero + 0xF0), &apex_ticks_state_54, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v));
            hero_anim_rate_to_frame((((struct { u8 pad[0x498]; f32 v; } *)hero)->v), (f32)apex_ticks_state_54, (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), 0.36f);
            break;
        }
        if (((((struct { u8 pad[0x46D]; u8 v; } *)hero)->v) != 0) && (state_timer >= (((struct { u8 pad[0x400]; s32 v; } *)hero)->v)) && (state_timer < (((struct { u8 pad[0x404]; s32 v; } *)hero)->v))) {
            f32 ticks_left = (f32)((((struct { u8 pad[0x410]; s32 v; } *)hero)->v) - (((struct { u8 pad[0x400]; s32 v; } *)hero)->v));
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame((((struct { u8 pad[0x498]; f32 v; } *)hero)->v), ticks_left, (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), -1.0f);
            }
            break;
        }
        {
            u8 c = (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v);
            if (c != 0) {
                (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = c + 1;
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0)) {
                s32 keyframe;
                (((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) = 1;
                keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) + 3;
                if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) < (((struct { u8 pad[0x49C]; f32 v; } *)hero)->v)) {
                    hero_anim_set((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v), keyframe, 5.0f);
                }
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) {
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.0f;
        } else if ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) {
            if ((s32)(((struct { u8 pad[0x41]; u8 v; } *)ratchet_moby)->v) < (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v)) {
                s32 keyframe;
                (((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) = (s32)hero_ticks_to_land(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)hero)->v), -1.0f);
                hero_anim_rate_to_frame((((struct { u8 pad[0x49C]; f32 v; } *)hero)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)hero)->v), (((struct { u8 pad[0x4E4]; f32 v; } *)hero)->v), -1.0f);
                keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)hero)->v) + 1;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 1.8f) {
                    hero_anim_set((((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v), keyframe, (f32)((((struct { u8 pad[0x47E]; s16 v; } *)hero)->v) + 2));
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 0.2f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.2f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) > 2.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 2.7f;
                }
            }
            if ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) == (s32)(((struct { u8 pad[0x49C]; f32 v; } *)hero)->v)) {
                (((struct { u8 pad[0xC00]; s32 v; } *)hero)->v) = 0;
            }
        }
        if (((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 3, 0, 0) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) < 3)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic(0x54, 1);
            break;
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) >= 2) {
            (((struct { u8 pad[0x280C]; s32 v; } *)hero)->v) = 0;
            hero_stick_move_vidcomic(0, 1.0f);
            if (((((struct { u8 pad[0x1B0]; f32 v; } *)hero)->v) > hero_walk_speed_threshold_vidcomic) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && ((((struct { u8 pad[0x147C]; u8 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0) && (angle_between((((struct { u8 pad[0x1A0]; f32 v; } *)hero)->v), (((struct { u8 pad[0x98]; f32 v; } *)hero)->v)) < 1.5707964f)) {
                hero_change_state_vidcomic(0x52, 1);
            } else if ((((struct { u8 pad[0x46C]; u8 v; } *)hero)->v) >= 0xB) {
                hero_change_state_vidcomic(0x51, 1);
            }
        }
        if (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 2.0f) && ((((struct { u8 pad[0x46E]; u8 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x22)) {
            hero_change_state_vidcomic(0x53, 1);
        }
        break;
    }
    case 0x53:
        if ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) {
            if ((((struct { u8 pad[0x118]; f32 v; } *)hero)->v) < -0.18f) {
                (((struct { u8 pad[0x118]; f32 v; } *)hero)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) < -0.18f) {
                (((struct { u8 pad[0xF8]; f32 v; } *)hero)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                hero_change_state_vidcomic(0x56, 1);
            } else if (((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) > 0.5f) && ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) < 0x21) && ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) == 0)) {
                hero_change_state_vidcomic(0x52, 1);
            } else {
                hero_change_state_vidcomic(0x51, 0);
                hero_anim_set(0x16, 0, -1.0f);
                (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 0.35f;
                (((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) = 0x11;
            }
        }
        break;
    case 0x52:
        (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = (((struct { u8 pad[0x170]; f32 v; } *)hero)->v) * hero_disguise_anim_rate_scale;
        if ((((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) < 1.0f) {
            (((struct { u8 pad[0xC00]; f32 v; } *)hero)->v) = 1.0f;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) >= 4) && (((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 0.8f) || ((((struct { u8 pad[0x340]; f32 v; } *)hero)->v) > 0.87266463f))) {
            hero_change_state_vidcomic(0x53, 1);
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)hero)->v) != 0) {
            hero_change_state_vidcomic(0x51, 1);
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x54, 1);
            break;
        }
        if (pad_pressed_within(0x80, 6, 0, 0) != 0) {
            if ((((struct { u8 pad[0x288C]; s16 v; } *)hero)->v) == 0) {
                (((struct { u8 pad[0x2888]; s16 v; } *)hero)->v) = 1;
                (((struct { u8 pad[0x288C]; s16 v; } *)hero)->v) = 0x12;
                (((struct { u8 pad[0x288A]; s16 v; } *)hero)->v) = 1;
            }
            hero_item_switch(0);
            break;
        }
        if ((((struct { u8 pad[0x1A4]; s32 v; } *)hero_pad)->v) & 0x20) {
            hero_change_state_vidcomic(0x59, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)hero)->v) < 0.17f)) {
            hero_change_state_vidcomic(0x51, 1);
        }
        break;
    case 0x55:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x1B) && ((((struct { u8 pad[0x36E]; s16 v; } *)hero)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)hero)->v) > 1.0f)) {
            hero_change_state_vidcomic(0x53, 1);
            break;
        }
        if ((((struct { u8 pad[0xC08]; s32 v; } *)hero)->v) & 2) {
            hero_change_state_vidcomic(0x51, 1);
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)hero)->v) >= 0x26) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)hero)->v) <= 0) {
                hero_change_state_vidcomic(0x56, 1);
            } else {
                hero_change_state_vidcomic(0x51, 0);
            }
        }
        break;
    case 0x1D:
        if (((((struct { u8 pad[0x25E4]; u8 v; } *)hero)->v) == 0) && (((((struct { u8 pad[0x25EB]; u8 v; } *)hero)->v) == 0) || ((((struct { u8 pad[0x25E5]; u8 v; } *)hero)->v) != 0))) {
            if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0)) {
                hero_anim_set(0xD, 0, 7.0f);
            } else {
                hero_anim_set(hero_l30_idle_sequence(1), 0, 7.0f);
            }
        }
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(4, 0))) {
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)hero)->v) == 0x1D) {
                s32 anim;
                hero_change_state_vidcomic(0, 0);
                anim = hero_l30_idle_sequence(1);
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)hero)->v)))->v) != anim) {
                    hero_anim_set(anim, 0, 7.0f);
                }
            }
            D_L30_001D60F8 = 0;
        }
        break;
    case 0x22:
        if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) > 19.0f) {
            if (pad_pressed_within(pad_button_for(0x40, 0), 9, 0, 0) != 0) {
                if ((((struct { u8 pad[0x1A0]; s32 v; } *)hero_pad)->v) & pad_button_for(8, 0)) {
                    hero_crouch_jump();
                    break;
                }
                hero_change_state_vidcomic(7, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0xC18]; f32 v; } *)hero)->v) >= 21.0f) {
            hero_change_state_vidcomic(0, 0);
        }
        break;
/*NEXT*/
    default:
        break;
    }
end:
    if (entry_state_type != (((struct { u8 pad[0x25CC]; s32 v; } *)hero)->v)) {
        hero_sounds_stop();
    }
    {
        s32 prev_state = (((struct { u8 pad[0x25D0]; s32 v; } *)hero)->v);
        if (((prev_state == 0x3C) && ((((struct { u8 pad[0x25C4]; s32 v; } *)hero)->v) != 0x3D)) || ((prev_state == 0x3D) && ((((struct { u8 pad[0x1A04]; s32 v; } *)hero)->v) != 0))) {
            hero_show_back_mobys();
        }
    }
    if (entry_substate != (((struct { u8 pad[0x25C8]; s32 v; } *)hero)->v)) {
        (((struct { u8 pad[0x1C0]; s32 v; } *)hero)->v) = 0;
    }
    if (entry_sequence != (((struct { u8 pad[0x43]; u8 v; } *)ratchet_moby)->v)) {
        (((struct { u8 pad[0x1C4]; s32 v; } *)hero)->v) = 0;
    }
}
/* localdecomp:end func_L30_004D7368 */
